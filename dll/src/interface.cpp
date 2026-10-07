// O que aparece na tela: a janela do console com as abas Console, Painel, Variáveis e Ajuda.
#include "comum.h"

#include "imgui.h"
#include "imgui_impl_dx9.h"
#include "imgui_impl_win32.h"
#include "tema.h"
#include "bandeiras.h"

#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>

// ---- estado ------------------------------------------------------------------------------------------------
struct LinhaDoConsole {
    CorDaLinha cor;
    std::string texto;
};

struct TravaDaInterface {
    CRITICAL_SECTION secao;
    TravaDaInterface() { InitializeCriticalSection(&secao); }
};
static TravaDaInterface g_trava;

static std::vector<LinhaDoConsole> g_linhas;
static bool g_rolarParaOFim = true;

static IDirect3DDevice9* g_dispositivo = nullptr;
static HWND g_janela = nullptr;
static bool g_iniciado = false, g_falhou = false;
static DWORD g_iniciadoEm = 0;
static float g_escala = 1.0f;
static ImFont* g_fonteInterface = nullptr;
static ImFont* g_fonteConsole = nullptr;
static ImFont* g_fonteTitulo = nullptr;

static char g_entrada[512] = "";
static std::vector<std::string> g_historico;
static int g_posicaoNoHistorico = -1;
static bool g_focarEntrada = false;
static std::vector<std::string> g_sugestoes;

static std::vector<Variavel> g_variaveis;
static std::vector<std::string> g_comandosDoJogo;
static std::map<std::string, int> g_indicePorNome;
static unsigned g_versaoDaLista = 0xFFFFFFFF;

static Painel g_painel;
static bool g_painelCarregado = false;
static std::vector<Opcao> g_missoes;          // missões PvE que o servidor devolveu
static unsigned g_versaoDasMissoes = 0xFFFFFFFF;

static char g_filtro[96] = "";
static bool g_soAsLivres = false;
static int g_selecionada = -1;
static char g_valorNovo[256] = "";
static std::vector<int> g_filtradas;
static std::string g_filtroAplicado = "\x01";
static bool g_soAsLivresAplicado = false;

static const char* const COMANDOS_DE_ADMINISTRADOR[] = {
    "ajuda", "pausar", "soltar", "item", "giveitem", "caixas", "premios", "findachievements", "giveachievement", "online",
    "kick", "ban", "king", "observer", "funmap", "screen", nullptr };
static const char* const COMANDOS_DO_CONSOLE[] = { "limpar", "procurar", "fechar", nullptr };

// As cores e as medidas moram em tema.h. Aqui ficam só os dois nomes que o resto do arquivo já usava.
static const ImVec4 COR_DESTAQUE = tema::Destaque;
static const ImVec4 CORES_DAS_LINHAS[] = {
    tema::TextoDoConsole,   // normal
    tema::Destaque,         // o que foi digitado
    tema::Servidor,         // resposta do servidor
    tema::Erro,             // erro
    tema::Aviso,            // aviso
    tema::Feito,            // feito
};

void Console_Linha(CorDaLinha cor, const char* formato, ...) {
    char texto[1200];
    va_list argumentos;
    va_start(argumentos, formato);
    _vsnprintf_s(texto, sizeof(texto), _TRUNCATE, formato, argumentos);
    va_end(argumentos);
    LinhaDoConsole linha;
    linha.cor = cor;
    linha.texto = texto;
    EnterCriticalSection(&g_trava.secao);
    g_linhas.push_back(linha);
    if (g_linhas.size() > 1500) {
        g_linhas.erase(g_linhas.begin(), g_linhas.begin() + 300);
    }
    g_rolarParaOFim = true;
    LeaveCriticalSection(&g_trava.secao);
}

static int g_abaPedida = -1;        // aba a selecionar nos próximos quadros (roteiro de teste)
static void CriarBandeiras();
static int g_quadrosDaAbaPedida = 0;
static void Enviar(const std::string& bruta);

void Interface_AoAbrir() {
    g_focarEntrada = true;
}

void Interface_SelecionarAba(int aba) {
    g_abaPedida = aba;
    g_quadrosDaAbaPedida = 3;
}

void Interface_Texto(const char* texto) {
    strcpy_s(g_entrada, texto ? texto : "");
}

void Interface_Enviar(const char* linha) {
    Enviar(linha ? linha : "");
}

void Interface_PorMouse(float x, float y) {
    if (ImGui::GetCurrentContext()) {
        ImGui::GetIO().AddMousePosEvent(x, y);
    }
}

// Roteiro de teste: aperta e solta o botão esquerdo onde o mouse do console está, e digita um texto no campo
// que estiver com o teclado.
void Interface_Clique() {
    if (ImGui::GetCurrentContext()) {
        ImGui::GetIO().AddMouseButtonEvent(0, true);
        ImGui::GetIO().AddMouseButtonEvent(0, false);
    }
}

void Interface_Digitar(const char* texto) {
    if (ImGui::GetCurrentContext() && texto) {
        ImGui::GetIO().AddInputCharactersUTF8(texto);
    }
}

// Roteiro de teste: pede um tamanho para a janela do console, para conferir o painel em várias larguras.
static ImVec2 g_tamanhoPedido(0.0f, 0.0f);

void Interface_Tamanho(float largura, float altura) {
    g_tamanhoPedido = ImVec2(largura, altura);
}

void Interface_Rolar(float passos) {
    if (ImGui::GetCurrentContext()) {
        ImGui::GetIO().AddMouseWheelEvent(0.0f, passos);
    }
}

// Onde o mouse do console está: no quadro desenhado e no ponto correspondente da janela.
static float g_escalaDaJanelaX = 1.0f, g_escalaDaJanelaY = 1.0f;

void Interface_PosicaoDoMouse(int* noQuadro, int* naJanela) {
    noQuadro[0] = noQuadro[1] = naJanela[0] = naJanela[1] = -1;
    if (!ImGui::GetCurrentContext()) {
        return;
    }
    ImVec2 ponto = ImGui::GetIO().MousePos;
    if (ponto.x < -100000.0f || ponto.y < -100000.0f) {
        return;
    }
    noQuadro[0] = (int)(ponto.x + 0.5f);
    noQuadro[1] = (int)(ponto.y + 0.5f);
    naJanela[0] = (int)(ponto.x / g_escalaDaJanelaX + 0.5f);
    naJanela[1] = (int)(ponto.y / g_escalaDaJanelaY + 0.5f);
}

// ---- aparência -----------------------------------------------------------------------------------------------
static void AplicarEstilo() {
    ImGuiStyle& estilo = ImGui::GetStyle();
    estilo = ImGuiStyle();
    estilo.WindowRounding = 6.0f;
    estilo.ChildRounding = 4.0f;
    estilo.FrameRounding = 4.0f;
    estilo.PopupRounding = 4.0f;
    estilo.GrabRounding = 3.0f;
    estilo.TabRounding = 4.0f;
    estilo.ScrollbarRounding = 6.0f;
    estilo.WindowPadding = ImVec2(12, 10);
    estilo.FramePadding = ImVec2(10, 7);
    estilo.ItemSpacing = ImVec2(8, 8);
    estilo.ItemInnerSpacing = ImVec2(6, 5);
    estilo.ScrollbarSize = 13.0f;
    estilo.WindowBorderSize = 1.0f;
    estilo.PopupBorderSize = 1.0f;
    estilo.FrameBorderSize = 0.0f;          // só os campos têm borda: ver ComBorda
    estilo.TabBorderSize = 0.0f;
    estilo.WindowTitleAlign = ImVec2(0.0f, 0.5f);
    estilo.ButtonTextAlign = ImVec2(0.5f, 0.5f);
    estilo.ScaleAllSizes(g_escala);
    // O ajuste acima arredonda para baixo o tamanho da seta desenhada pelo console: com a escala menor que 1
    // (tela com menos de 1000 pontos de altura) ele virava zero, e a seta sumia. Ela nunca fica menor que o normal.
    estilo.MouseCursorScale = g_escala < 1.0f ? 1.0f : g_escala;

    ImVec4* c = estilo.Colors;
    const ImVec4 nada(0, 0, 0, 0);
    c[ImGuiCol_Text] = tema::Texto;
    c[ImGuiCol_TextDisabled] = tema::TextoDeApoio;      // a biblioteca usa esta cor em dicas e textos de apoio
    c[ImGuiCol_WindowBg] = tema::FundoJanela;
    c[ImGuiCol_ChildBg] = nada;
    c[ImGuiCol_PopupBg] = tema::FundoElevado;
    c[ImGuiCol_Border] = tema::BordaDoCampo;
    c[ImGuiCol_FrameBg] = tema::FundoCampo;
    c[ImGuiCol_FrameBgHovered] = tema::FundoCampoVivo;
    c[ImGuiCol_FrameBgActive] = tema::FundoCampoAtivo;
    c[ImGuiCol_TitleBg] = tema::FundoSuperficie;
    c[ImGuiCol_TitleBgActive] = tema::FundoSuperficie;
    c[ImGuiCol_TitleBgCollapsed] = tema::FundoSuperficie;
    c[ImGuiCol_ScrollbarBg] = nada;
    c[ImGuiCol_ScrollbarGrab] = tema::FundoBotao;
    c[ImGuiCol_ScrollbarGrabHovered] = tema::FundoBotaoApertado;
    c[ImGuiCol_ScrollbarGrabActive] = tema::Destaque;
    c[ImGuiCol_CheckMark] = tema::Destaque;
    c[ImGuiCol_SliderGrab] = tema::Texto;
    c[ImGuiCol_SliderGrabActive] = ImVec4(1, 1, 1, 1);
    c[ImGuiCol_Button] = tema::FundoBotao;
    c[ImGuiCol_ButtonHovered] = tema::FundoBotaoVivo;       // cinza: o âmbar fica só na ação principal, com texto escuro
    c[ImGuiCol_ButtonActive] = tema::FundoBotaoApertado;
    c[ImGuiCol_Header] = tema::FundoElevado;
    c[ImGuiCol_HeaderHovered] = tema::FundoBotaoVivo;
    c[ImGuiCol_HeaderActive] = tema::FundoBotaoApertado;
    c[ImGuiCol_Separator] = tema::Divisor;
    c[ImGuiCol_ResizeGrip] = ImVec4(tema::FundoBotao.x, tema::FundoBotao.y, tema::FundoBotao.z, 0.60f);
    c[ImGuiCol_ResizeGripHovered] = tema::Destaque;
    c[ImGuiCol_ResizeGripActive] = tema::Destaque;
    c[ImGuiCol_Tab] = nada;                                 // a aba ativa é marcada por um sublinhado âmbar, não por preenchimento
    c[ImGuiCol_TabHovered] = tema::FundoElevado;
    c[ImGuiCol_TabActive] = nada;
    c[ImGuiCol_TabUnfocused] = nada;
    c[ImGuiCol_TabUnfocusedActive] = nada;
    c[ImGuiCol_TableHeaderBg] = tema::FundoSuperficie;
    c[ImGuiCol_TableBorderStrong] = tema::Divisor;
    c[ImGuiCol_TableBorderLight] = tema::Divisor;
    c[ImGuiCol_TableRowBgAlt] = ImVec4(1.00f, 1.00f, 1.00f, 0.025f);
    c[ImGuiCol_TextSelectedBg] = ImVec4(tema::Destaque.x, tema::Destaque.y, tema::Destaque.z, 0.35f);
    c[ImGuiCol_NavHighlight] = tema::Foco;
}

// Os ícones usados na interface. Só estes glifos da Font Awesome entram na folha de letras.
static const char* const ICONES_USADOS =
    ICON_FA_BOLT ICON_FA_TERMINAL ICON_FA_SLIDERS ICON_FA_TABLE_LIST ICON_FA_CIRCLE_QUESTION ICON_FA_FLAG_CHECKERED ICON_FA_GIFT
    ICON_FA_BOX_OPEN ICON_FA_TROPHY ICON_FA_USERS ICON_FA_DISPLAY ICON_FA_VOLUME_HIGH ICON_FA_COMPUTER_MOUSE ICON_FA_CAMERA ICON_FA_PAUSE
    ICON_FA_PLAY ICON_FA_CROWN ICON_FA_PAPER_PLANE ICON_FA_BAN ICON_FA_LOCK ICON_FA_ROTATE ICON_FA_MAGNIFYING_GLASS
    ICON_FA_TRIANGLE_EXCLAMATION ICON_FA_CIRCLE_XMARK ICON_FA_CIRCLE_INFO ICON_FA_CHECK ICON_FA_MEMORY ICON_FA_CLOCK ICON_FA_XMARK
    ICON_FA_ANGLE_RIGHT ICON_FA_ARROW_LEFT ICON_FA_CIRCLE ICON_FA_MAP ICON_FA_USER_SLASH ICON_FA_EYE ICON_FA_COINS ICON_FA_STAR
    ICON_FA_DICE ICON_FA_GEAR ICON_FA_KEYBOARD ICON_FA_USER_SHIELD ICON_FA_CIRCLE_CHECK ICON_FA_GAMEPAD ICON_FA_LANGUAGE ICON_FA_IMAGE
    ICON_FA_CHEVRON_DOWN;

static ImVector<ImWchar> g_faixaDosIcones;
static void* g_iconesDados = nullptr;
static int g_iconesTamanho = 0;

// A fonte de ícones mora dentro da DLL (recurso FONTE_DE_ICONES), para a instalação continuar sendo um arquivo só.
static void AcharIcones() {
    HRSRC recurso = FindResourceA(g_modulo, "FONTE_DE_ICONES", RT_RCDATA);
    HGLOBAL carregado = recurso ? LoadResource(g_modulo, recurso) : nullptr;
    g_iconesDados = carregado ? LockResource(carregado) : nullptr;
    g_iconesTamanho = g_iconesDados ? (int)SizeofResource(g_modulo, recurso) : 0;
    if (!g_iconesDados || g_iconesTamanho <= 0) {
        g_iconesDados = nullptr;
        Registrar("aviso: a fonte de icones nao esta na DLL; os icones aparecem como interrogacao");
        return;
    }
    ImFontGlyphRangesBuilder construtor;
    construtor.AddText(ICONES_USADOS);
    construtor.BuildRanges(&g_faixaDosIcones);
}

// As letras que cada fonte carrega. O chinês tem milhares de caracteres: entram só os que a tabela de idiomas
// usa, tirados da fonte do Windows (Microsoft YaHei). A folha de letras mora na memória de um jogo de 32 bits.
static ImVector<ImWchar> g_faixaDeLetras, g_faixaChinesa;
static std::string g_fonteChinesa;

static void JuntarChines(float tamanho) {
    if (g_fonteChinesa.empty() || g_faixaChinesa.empty()) {
        return;
    }
    ImFontConfig opcoes;
    opcoes.MergeMode = true;
    opcoes.PixelSnapH = true;
    ImGui::GetIO().Fonts->AddFontFromFileTTF(g_fonteChinesa.c_str(), tamanho, &opcoes, g_faixaChinesa.Data);
}

// Junta os ícones e o chinês à letra que acabou de ser carregada, para tudo sair na mesma linha de texto.
static void JuntarIcones(float tamanho) {
    JuntarChines(tamanho);
    if (!g_iconesDados) {
        return;
    }
    ImFontConfig opcoes;
    opcoes.MergeMode = true;
    opcoes.FontDataOwnedByAtlas = false;        // a memória é da DLL: a biblioteca não pode liberar
    opcoes.PixelSnapH = true;
    opcoes.GlyphMinAdvanceX = tamanho * 1.05f;  // todos os ícones com a mesma largura: os textos ao lado alinham
    opcoes.GlyphOffset = ImVec2(0.0f, tamanho * 0.04f);
    ImGui::GetIO().Fonts->AddFontFromMemoryTTF(g_iconesDados, g_iconesTamanho, tamanho * 0.84f, &opcoes, g_faixaDosIcones.Data);
}

static void CarregarFontes() {
    ImGuiIO& io = ImGui::GetIO();
    char pasta[MAX_PATH] = { 0 };
    GetWindowsDirectoryA(pasta, MAX_PATH);
    std::string fontes = std::string(pasta) + "\\Fonts\\";
    // latim com os acentos do português e do espanhol, e o cirílico do russo: as três fontes do Windows têm
    ImFontGlyphRangesBuilder construtor;
    construtor.AddRanges(io.Fonts->GetGlyphRangesDefault());
    construtor.AddRanges(io.Fonts->GetGlyphRangesCyrillic());
    construtor.BuildRanges(&g_faixaDeLetras);
    const ImWchar* letras = g_faixaDeLetras.Data;
    ImFontGlyphRangesBuilder chines;
    chines.AddText(Idioma_Letras(IDIOMA_ZH).c_str());
    chines.BuildRanges(&g_faixaChinesa);
    if (ArquivoExiste(fontes + "msyh.ttc")) {
        g_fonteChinesa = fontes + "msyh.ttc";
    } else {
        Registrar("aviso: sem a fonte Microsoft YaHei; o texto em chines aparece como interrogacao");
    }
    std::string interfaceTtf = fontes + "segoeui.ttf", negritoTtf = fontes + "segoeuib.ttf", consoleTtf = fontes + "consola.ttf";
    AcharIcones();
    if (ArquivoExiste(interfaceTtf)) {
        g_fonteInterface = io.Fonts->AddFontFromFileTTF(interfaceTtf.c_str(), 18.5f * g_escala, nullptr, letras);
    }
    if (!g_fonteInterface) {
        g_fonteInterface = io.Fonts->AddFontDefault();
    }
    JuntarIcones(18.5f * g_escala);
    if (ArquivoExiste(consoleTtf)) {
        g_fonteConsole = io.Fonts->AddFontFromFileTTF(consoleTtf.c_str(), 15.5f * g_escala, nullptr, letras);
        if (g_fonteConsole) {
            JuntarIcones(15.5f * g_escala);
        }
    }
    if (ArquivoExiste(negritoTtf)) {
        g_fonteTitulo = io.Fonts->AddFontFromFileTTF(negritoTtf.c_str(), 20.0f * g_escala, nullptr, letras);
        if (g_fonteTitulo) {
            JuntarIcones(20.0f * g_escala);
        }
    }
    if (!g_fonteConsole) g_fonteConsole = g_fonteInterface;
    if (!g_fonteTitulo) g_fonteTitulo = g_fonteInterface;
}

// ---- peças da interface ------------------------------------------------------------------------------------------
static ImVec4 ComOpacidade(const ImVec4& cor, float alfa) {
    return ImVec4(cor.x, cor.y, cor.z, cor.w * alfa);
}

// Campo de digitar, lista e caixa de marcar levam borda; botão não. Enquanto um destes existe, a borda vale.
struct ComBorda {
    ComBorda() { ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f); }
    ~ComBorda() { ImGui::PopStyleVar(); }
};

// A ação principal da linha: âmbar com texto escuro. O texto claro sobre o âmbar não passava de 2,5:1.
static bool BotaoPrincipal(const char* rotulo, const ImVec2& tamanho = ImVec2(0, 0)) {
    ImGui::PushStyleColor(ImGuiCol_Button, tema::Destaque);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, tema::DestaqueVivo);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, tema::DestaqueApertado);
    ImGui::PushStyleColor(ImGuiCol_Text, tema::TextoNoDestaque);
    bool clicou = ImGui::Button(rotulo, tamanho);
    ImGui::PopStyleColor(4);
    return clicou;
}

// Ação que não tem volta fácil: contorno vermelho; depois de pedida a confirmação, vermelho cheio.
static bool BotaoDeRisco(const char* rotulo, bool cheio) {
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
    ImGui::PushStyleColor(ImGuiCol_Border, tema::Erro);
    ImGui::PushStyleColor(ImGuiCol_Button, cheio ? tema::Erro : ImVec4(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, cheio ? ImVec4(1.0f, 0.55f, 0.52f, 1.0f) : ImVec4(tema::Erro.x, tema::Erro.y, tema::Erro.z, 0.14f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, cheio ? tema::Erro : ImVec4(tema::Erro.x, tema::Erro.y, tema::Erro.z, 0.24f));
    ImGui::PushStyleColor(ImGuiCol_Text, cheio ? tema::TextoNoErro : tema::Erro);
    bool clicou = ImGui::Button(rotulo);
    ImGui::PopStyleColor(5);
    ImGui::PopStyleVar();
    return clicou;
}

// A primeira letra em maiúscula: os nomes dos campos vêm do painel.txt em minúsculas, e na tela são rótulos.
static std::string Maiuscula(const std::string& texto) {
    std::string saida = texto;
    if (!saida.empty() && saida[0] >= 'a' && saida[0] <= 'z') {
        saida[0] = (char)(saida[0] - 32);
    }
    return saida;
}

// Monta um texto a partir de um formato, como o printf, e devolve numa cadeia.
static std::string Formatar(const char* formato, ...) {
    char texto[1024];
    va_list argumentos;
    va_start(argumentos, formato);
    _vsnprintf_s(texto, sizeof(texto), _TRUNCATE, formato, argumentos);
    va_end(argumentos);
    return texto;
}

// Ícone e texto, com o espaço de sempre entre os dois.
static std::string ComIcone(const char* icone, const char* texto) {
    return std::string(icone) + "  " + texto;
}

bool Interface_Iniciar(IDirect3DDevice9* dispositivo, HWND janela) {
    Config_Carregar();
    IDirect3DSurface9* fundo = nullptr;
    float altura = 900.0f;
    if (SUCCEEDED(dispositivo->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &fundo)) && fundo) {
        D3DSURFACE_DESC descricao;
        if (SUCCEEDED(fundo->GetDesc(&descricao))) {
            altura = (float)descricao.Height;
        }
        fundo->Release();
    }
    g_escala = g_config.escala > 0.0f ? g_config.escala : altura / 1000.0f;
    if (g_escala < 0.85f) g_escala = 0.85f;
    if (g_escala > 1.60f && g_config.escala <= 0.0f) g_escala = 1.60f;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;       // nenhum arquivo de posição de janela é gravado
    io.LogFilename = nullptr;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    // A seta do Windows é acertada em entrada.cpp, na linha de execução da janela, e não pelo ImGui.
    io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;
    CarregarFontes();
    AplicarEstilo();
    if (!ImGui_ImplWin32_Init(janela) || !ImGui_ImplDX9_Init(dispositivo)) {
        Registrar("ERRO: o ImGui nao iniciou");
        return false;
    }
    g_dispositivo = dispositivo;
    g_janela = janela;
    CriarBandeiras();
    if (!Entrada_Instalar(janela)) {
        return false;
    }
    Dados_Carregar();
    Imagens_Carregar();
    Painel_Carregar(g_painel);
    g_painelCarregado = true;
    g_iniciadoEm = GetTickCount();
    Vigia_Iniciar();
    Console_Linha(COR_COMANDO, "Console WarOne %s", CONSOLE_VERSAO);
    Console_Linha(COR_NORMAL, T("Digite o nome de uma variável para ver o valor, ou nome e valor para mudar. Exemplo: cl_fov 80"));
    Console_Linha(COR_NORMAL, T("Comandos de administrador vão para o servidor. Exemplos: pausar, soltar, item gold, ajuda"));
    Console_Linha(COR_NORMAL, T("Tab completa o nome. Seta para cima repete o que já foi digitado. Esc ou %s fecha."), Entrada_NomeDaTecla());
    Registrar("interface pronta: escala %.2f, altura da tela %.0f", g_escala, altura);
    return true;
}

// ---- listas vindas do jogo --------------------------------------------------------------------------------------
// Chamada a cada quadro. As listas só são copiadas quando a versão delas muda: são quase duas mil variáveis, e
// copiar tudo a cada quadro seria um gasto de memória à toa.
static void AtualizarListas() {
    if (Motor_VersaoDasMissoes() != g_versaoDasMissoes) {
        std::vector<Opcao> missoes;
        g_versaoDasMissoes = Motor_Missoes(missoes);
        g_missoes.swap(missoes);
    }
    if (Motor_VersaoDasListas() == g_versaoDaLista) {
        return;
    }
    std::vector<Variavel> variaveis;
    std::vector<std::string> comandos;
    unsigned versao = Motor_Listas(variaveis, comandos);
    g_versaoDaLista = versao;
    g_variaveis.swap(variaveis);
    g_comandosDoJogo.swap(comandos);
    g_indicePorNome.clear();
    for (size_t i = 0; i < g_variaveis.size(); i++) {
        g_indicePorNome[g_variaveis[i].busca] = (int)i;
    }
    g_filtroAplicado = "\x01";
    g_selecionada = -1;
}

static const Variavel* AcharVariavel(const std::string& nome) {
    std::map<std::string, int>::const_iterator achado = g_indicePorNome.find(Minusculas(nome));
    return achado == g_indicePorNome.end() ? nullptr : &g_variaveis[achado->second];
}

// ---- aba Console -------------------------------------------------------------------------------------------------
static void Candidatos(const std::string& comeco, std::vector<std::string>& saida, size_t maximo) {
    saida.clear();
    std::string busca = Minusculas(comeco);
    if (busca.empty()) {
        return;
    }
    // primeiro os que começam com o texto, depois os que só contêm
    for (int passada = 0; passada < 2 && saida.size() < maximo; passada++) {
        for (int i = 0; COMANDOS_DE_ADMINISTRADOR[i] && saida.size() < maximo; i++) {
            size_t onde = std::string(COMANDOS_DE_ADMINISTRADOR[i]).find(busca);
            if ((passada == 0 && onde == 0) || (passada == 1 && onde != 0 && onde != std::string::npos)) {
                saida.push_back(COMANDOS_DE_ADMINISTRADOR[i]);
            }
        }
        for (int i = 0; COMANDOS_DO_CONSOLE[i] && saida.size() < maximo; i++) {
            size_t onde = std::string(COMANDOS_DO_CONSOLE[i]).find(busca);
            if ((passada == 0 && onde == 0) || (passada == 1 && onde != 0 && onde != std::string::npos)) {
                saida.push_back(COMANDOS_DO_CONSOLE[i]);
            }
        }
        for (size_t i = 0; i < g_comandosDoJogo.size() && saida.size() < maximo; i++) {
            size_t onde = Minusculas(g_comandosDoJogo[i]).find(busca);
            if ((passada == 0 && onde == 0) || (passada == 1 && onde != 0 && onde != std::string::npos)) {
                saida.push_back(g_comandosDoJogo[i]);
            }
        }
        for (size_t i = 0; i < g_variaveis.size() && saida.size() < maximo; i++) {
            size_t onde = g_variaveis[i].busca.find(busca);
            if ((passada == 0 && onde == 0) || (passada == 1 && onde != 0 && onde != std::string::npos)) {
                saida.push_back(g_variaveis[i].nome);
            }
        }
    }
}

static int AoEditarEntrada(ImGuiInputTextCallbackData* dados) {
    if (dados->EventFlag == ImGuiInputTextFlags_CallbackHistory) {
        int antes = g_posicaoNoHistorico;
        if (dados->EventKey == ImGuiKey_UpArrow) {
            if (g_posicaoNoHistorico == -1) {
                g_posicaoNoHistorico = (int)g_historico.size() - 1;
            } else if (g_posicaoNoHistorico > 0) {
                g_posicaoNoHistorico--;
            }
        } else if (dados->EventKey == ImGuiKey_DownArrow) {
            if (g_posicaoNoHistorico != -1 && ++g_posicaoNoHistorico >= (int)g_historico.size()) {
                g_posicaoNoHistorico = -1;
            }
        }
        if (antes != g_posicaoNoHistorico) {
            dados->DeleteChars(0, dados->BufTextLen);
            dados->InsertChars(0, g_posicaoNoHistorico >= 0 ? g_historico[g_posicaoNoHistorico].c_str() : "");
        }
    } else if (dados->EventFlag == ImGuiInputTextFlags_CallbackCompletion) {
        // completa só a primeira palavra (o nome da variável ou do comando)
        std::string texto(dados->Buf, dados->BufTextLen);
        if (texto.find(' ') != std::string::npos || texto.empty()) {
            return 0;
        }
        std::vector<std::string> candidatos;
        Candidatos(texto, candidatos, 400);
        std::vector<std::string> comecam;
        std::string busca = Minusculas(texto);
        for (size_t i = 0; i < candidatos.size(); i++) {
            if (Minusculas(candidatos[i]).find(busca) == 0) {
                comecam.push_back(candidatos[i]);
            }
        }
        if (comecam.empty()) {
            if (candidatos.size() == 1) {
                dados->DeleteChars(0, dados->BufTextLen);
                dados->InsertChars(0, (candidatos[0] + " ").c_str());
            }
            return 0;
        }
        // maior começo em comum entre os candidatos
        std::string comum = comecam[0];
        for (size_t i = 1; i < comecam.size(); i++) {
            size_t n = 0;
            while (n < comum.size() && n < comecam[i].size() && tolower((unsigned char)comum[n]) == tolower((unsigned char)comecam[i][n])) {
                n++;
            }
            comum.resize(n);
        }
        if (comecam.size() == 1) {
            comum += " ";
        }
        if (comum.size() > texto.size() || comecam.size() == 1) {
            dados->DeleteChars(0, dados->BufTextLen);
            dados->InsertChars(0, comum.c_str());
        }
    }
    return 0;
}

static void ProcurarVariaveis(const std::string& pedaco) {
    std::string busca = Minusculas(Aparar(pedaco));
    if (busca.empty()) {
        Console_Linha(COR_AVISO, T("Uso: procurar texto. Exemplo: procurar fov"));
        return;
    }
    int achadas = 0;
    for (size_t i = 0; i < g_variaveis.size(); i++) {
        if (g_variaveis[i].busca.find(busca) == std::string::npos) {
            continue;
        }
        if (++achadas <= 40) {
            std::string valor;
            Motor_Valor(g_variaveis[i], valor, nullptr);
            Console_Linha(COR_NORMAL, "  %s = %s%s", g_variaveis[i].nome.c_str(), valor.c_str(), g_variaveis[i].protegida ? T("   (protegida)") : "");
        }
    }
    if (achadas == 0) {
        Console_Linha(COR_AVISO, T("Nenhuma variável do jogo tem %s no nome."), busca.c_str());
    } else if (achadas > 40) {
        Console_Linha(COR_AVISO, T("%d variáveis têm %s no nome; mostrei 40. A aba Variáveis mostra todas."), achadas, busca.c_str());
    }
}

static void Enviar(const std::string& bruta) {
    std::string linha = Aparar(bruta);
    if (linha.empty()) {
        return;
    }
    if (g_historico.empty() || g_historico.back() != linha) {
        g_historico.push_back(linha);
        if (g_historico.size() > 200) {
            g_historico.erase(g_historico.begin());
        }
    }
    g_posicaoNoHistorico = -1;
    Console_Linha(COR_COMANDO, "> %s", linha.c_str());

    std::string minuscula = Minusculas(linha);
    if (minuscula == "limpar" || minuscula == "clear") {
        EnterCriticalSection(&g_trava.secao);
        g_linhas.clear();
        LeaveCriticalSection(&g_trava.secao);
        return;
    }
    if (minuscula == "fechar") {
        g_aberto = false;
        return;
    }
    if (minuscula == "procurar" || minuscula.find("procurar ") == 0) {
        ProcurarVariaveis(linha.size() > 8 ? linha.substr(8) : "");
        return;
    }
    Motor_Enfileirar(linha);
}

// Cada tipo de linha leva uma marca na primeira coluna, além da cor: quem não distingue as cores lê a marca.
static const char* const MARCAS_DAS_LINHAS[] = { "", ICON_FA_ANGLE_RIGHT, ICON_FA_ARROW_LEFT, ICON_FA_XMARK, ICON_FA_TRIANGLE_EXCLAMATION, ICON_FA_CHECK };

static void AbaConsole() {
    float alturaDaEntrada = ImGui::GetFrameHeightWithSpacing() + 2.0f * g_escala;
    ImGui::PushFont(g_fonteConsole);
    ImGui::PushStyleColor(ImGuiCol_ChildBg, tema::FundoAfundado);
    ImGui::PushStyleColor(ImGuiCol_Border, tema::Divisor);
    ImGui::BeginChild("linhas", ImVec2(0, -alturaDaEntrada), true, ImGuiWindowFlags_HorizontalScrollbar);
    float colunaDoTexto = ImGui::GetStyle().WindowPadding.x + 20.0f * g_escala;
    EnterCriticalSection(&g_trava.secao);
    ImGuiListClipper cortador;
    cortador.Begin((int)g_linhas.size());
    while (cortador.Step()) {
        for (int i = cortador.DisplayStart; i < cortador.DisplayEnd; i++) {
            const char* texto = g_linhas[i].texto.c_str();
            if (g_linhas[i].cor == COR_COMANDO && texto[0] == '>' && texto[1] == ' ') {
                texto += 2;         // a marca da coluna já diz que a linha foi digitada
            }
            ImGui::PushStyleColor(ImGuiCol_Text, CORES_DAS_LINHAS[g_linhas[i].cor]);
            ImGui::TextUnformatted(MARCAS_DAS_LINHAS[g_linhas[i].cor]);
            ImGui::SameLine(colunaDoTexto);
            ImGui::TextUnformatted(texto);
            ImGui::PopStyleColor();
        }
    }
    bool rolar = g_rolarParaOFim;
    g_rolarParaOFim = false;
    LeaveCriticalSection(&g_trava.secao);
    if (rolar) {
        ImGui::SetScrollHereY(1.0f);
    }
    ImGui::EndChild();
    ImGui::PopStyleColor(2);

    // sugestões enquanto digita a primeira palavra
    std::string digitado = g_entrada;
    g_sugestoes.clear();
    if (!digitado.empty() && digitado.find(' ') == std::string::npos && digitado[0] != '/') {
        Candidatos(digitado, g_sugestoes, 7);
        if (g_sugestoes.size() == 1 && Minusculas(g_sugestoes[0]) == Minusculas(digitado)) {
            g_sugestoes.clear();
        }
    }

    ImGui::PushStyleColor(ImGuiCol_Text, COR_DESTAQUE);
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(ICON_FA_ANGLE_RIGHT);
    ImGui::PopStyleColor();
    ImGui::SameLine();
    std::string enviarComIcone = ComIcone(ICON_FA_PAPER_PLANE, T("Enviar"));
    const char* rotuloDeEnviar = enviarComIcone.c_str();
    float larguraDoBotao = ImGui::CalcTextSize(rotuloDeEnviar).x + ImGui::GetStyle().FramePadding.x * 2.0f;
    ImGui::SetNextItemWidth(-(larguraDoBotao + ImGui::GetStyle().ItemSpacing.x));
    if (g_focarEntrada) {
        ImGui::SetKeyboardFocusHere();
        g_focarEntrada = false;
    }
    ImVec2 cantoDaEntrada = ImGui::GetCursorScreenPos();
    bool enviar;
    {
        ComBorda borda;
        enviar = ImGui::InputTextWithHint("##entrada", T("Variável, comando do jogo ou comando de administrador"), g_entrada, sizeof(g_entrada),
                                          ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_CallbackCompletion | ImGuiInputTextFlags_CallbackHistory,
                                          AoEditarEntrada);
    }
    float larguraDaEntrada = ImGui::GetItemRectSize().x;
    ImGui::SameLine();
    enviar = BotaoPrincipal(rotuloDeEnviar) || enviar;
    ImGui::PopFont();
    if (enviar) {
        Enviar(g_entrada);
        g_entrada[0] = 0;
        g_focarEntrada = true;
    }

    if (!g_sugestoes.empty()) {
        float alturaDaLinha = ImGui::GetTextLineHeightWithSpacing();
        float altura = alturaDaLinha * (float)g_sugestoes.size() + ImGui::GetStyle().WindowPadding.y * 2.0f;
        ImGui::SetNextWindowPos(ImVec2(cantoDaEntrada.x, cantoDaEntrada.y - altura - 4.0f * g_escala));
        ImGui::SetNextWindowSize(ImVec2(larguraDaEntrada, altura));
        ImGui::Begin("##sugestoes", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
                                             ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav | ImGuiWindowFlags_Tooltip);
        ImGui::PushFont(g_fonteConsole);
        float colunaDoValor = 250.0f * g_escala;
        for (size_t i = 0; i < g_sugestoes.size(); i++) {
            const Variavel* variavel = AcharVariavel(g_sugestoes[i]);
            if (variavel) {
                std::string valor;
                Motor_Valor(*variavel, valor, nullptr);
                ImGui::TextUnformatted(variavel->nome.c_str());
                ImGui::SameLine(colunaDoValor);
                ImGui::TextColored(tema::Servidor, "%s", valor.c_str());
                if (variavel->protegida) {
                    ImGui::SameLine();
                    ImGui::TextDisabled("%s", ComIcone(ICON_FA_LOCK, T("Protegida")).c_str());
                }
            } else {
                ImGui::TextUnformatted(g_sugestoes[i].c_str());
                ImGui::SameLine(colunaDoValor);
                bool administrador = false;
                for (int k = 0; COMANDOS_DE_ADMINISTRADOR[k]; k++) {
                    administrador = administrador || g_sugestoes[i] == COMANDOS_DE_ADMINISTRADOR[k];
                }
                ImGui::TextDisabled(administrador ? T("Comando de administrador") : T("Comando do jogo"));
            }
        }
        ImGui::PopFont();
        ImGui::End();
    }
}

// ---- aba Painel --------------------------------------------------------------------------------------------------
static bool MesmoValor(const std::string& a, const std::string& b) {
    char* fimA = nullptr;
    char* fimB = nullptr;
    double numeroA = strtod(a.c_str(), &fimA), numeroB = strtod(b.c_str(), &fimB);
    if (fimA && *fimA == 0 && fimB && *fimB == 0 && !a.empty() && !b.empty()) {
        double diferenca = numeroA - numeroB;
        return diferenca < 0.0005 && diferenca > -0.0005;
    }
    return a == b;
}

static void Dica(const std::string& texto) {
    if (!texto.empty() && ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled)) {
        ImGui::SetTooltip("%s", texto.c_str());
    }
}

static std::string FormatarNumero(double valor, double passo) {
    char texto[64];
    if (passo >= 1.0 || (passo == 0.0 && valor == (double)(long long)valor)) {
        sprintf_s(texto, "%.0f", valor);
    } else if (passo >= 0.1) {
        sprintf_s(texto, "%.1f", valor);
    } else if (passo >= 0.01 || passo == 0.0) {
        sprintf_s(texto, "%.2f", valor);
    } else {
        sprintf_s(texto, "%.3f", valor);
    }
    return texto;
}

// Campo de digitar de um botão.
static void CampoDeTexto(Campo& campo, float largura) {
    ComBorda borda;
    char texto[128];
    strcpy_s(texto, campo.valor.size() < sizeof(texto) ? campo.valor.c_str() : "");
    ImGui::SetNextItemWidth(largura);
    if (ImGui::InputTextWithHint("##texto", Tr(Maiuscula(campo.rotulo)).c_str(), texto, sizeof(texto))) {
        campo.valor = texto;
        campo.mostrado = texto;
    }
}

// Na entrega de item, escolher o item já deixa a forma sugerida para ele (a mesma com que a loja vende).
static void AplicarFormaSugerida(Controle& controle, const std::string& sugestao) {
    if (controle.tipo != CTL_ENTREGA || controle.campos.size() < 4 || sugestao.empty()) {
        return;
    }
    size_t espaco = sugestao.find(' ');
    std::string letra = sugestao.substr(0, espaco);
    std::string valor = espaco == std::string::npos ? "0" : Aparar(sugestao.substr(espaco + 1));
    Campo& forma = controle.campos[2];
    for (size_t i = 0; i < forma.opcoes.size(); i++) {
        if (forma.opcoes[i].valor == letra) {
            forma.valor = letra;
            forma.mostrado = forma.opcoes[i].rotulo;
        }
    }
    controle.campos[3].valor = (letra == "e" || letra == "q") ? valor : "0";
}

static void EscolherDado(Controle& controle, Campo& campo, const Dado& dado) {
    campo.valor = dado.valor;
    campo.mostrado = dado.rotulo;
    campo.extra = campo.lista == LISTA_CAIXAS ? dado.extra : "";
    if (campo.lista == LISTA_ITENS || campo.lista == LISTA_ARMAS || campo.lista == LISTA_EQUIPAMENTOS) {
        AplicarFormaSugerida(controle, dado.extra);
    }
}

// A lista de missões vem do servidor, que troca as missões de tempos em tempos. O painel pede sozinho, em
// silêncio (nada aparece no console nem no chat), quando a pessoa abre a lista. Nada é mandado ao servidor só
// por o painel estar na tela: o console não sabe em que ponto do jogo a conta está, e antes do saguão um
// comando de administrador não tem para onde ir.
static DWORD g_missoesPedidasEm = 0;

static void PedirMissoes() {
    if (!Motor_ChatPronto()) {
        return;
    }
    DWORD tempo = GetTickCount();
    g_missoesPedidasEm = tempo ? tempo : 1;
    Motor_PedirMissoes();
}

// O número escolhido continua valendo depois de a lista ser trocada? Acerta o nome mostrado, ou tira a escolha.
static void AcertarMissaoEscolhida(Campo& campo) {
    if (campo.valor.empty() || g_missoes.empty()) {
        return;
    }
    for (size_t i = 0; i < g_missoes.size(); i++) {
        if (g_missoes[i].valor == campo.valor) {
            campo.mostrado = g_missoes[i].rotulo;
            return;
        }
    }
    campo.valor.clear();
    campo.mostrado.clear();
}

// ---- a imagem da opção sob o mouse ---------------------------------------------------------------------------------
// A chave da imagem de uma opção: o nome interno do item ou da caixa, ou # e o número da conquista.
static std::string ChaveDaImagem(int lista, const std::string& valor) {
    if (lista == LISTA_CONQUISTAS) {
        return "#" + valor;
    }
    if (lista == LISTA_ITENS || lista == LISTA_ARMAS || lista == LISTA_EQUIPAMENTOS || lista == LISTA_CAIXAS) {
        return Minusculas(valor);
    }
    return "";
}

// O quadro com a imagem, o nome e uma linha de apoio. Com "aoLado" ele encosta na lista aberta, à direita dela (ou
// à esquerda, quando não cabe) e na altura da linha: assim não cobre as opções. Sem "aoLado" ele acompanha o mouse.
// Sem imagem para a chave, nada é desenhado.
static void PreviaDaImagem(int lista, const std::string& valor, const std::string& titulo, const std::string& apoio, bool aoLado, float esquerda,
                           float direita, float topo) {
    Imagem imagem;
    std::string chave = ChaveDaImagem(lista, valor);
    if (chave.empty() || !Imagens_Achar(g_dispositivo, chave, imagem)) {
        return;
    }
    float e = g_escala, fator = e < 1.25f ? 1.0f : e;      // até 125% a imagem sai ponto a ponto, que é como fica mais nítida
    ImVec2 tamanho(imagem.largura * fator, imagem.altura * fator);
    float margem = 10.0f * e, larguraDoTexto = ImGui::CalcTextSize(titulo.c_str()).x;
    if (!apoio.empty() && ImGui::CalcTextSize(apoio.c_str()).x > larguraDoTexto) {
        larguraDoTexto = ImGui::CalcTextSize(apoio.c_str()).x;
    }
    float miolo = tamanho.x > larguraDoTexto ? tamanho.x : larguraDoTexto;
    if (aoLado) {
        ImVec2 tela = ImGui::GetIO().DisplaySize;
        float largura = miolo + margem * 2.0f;
        float altura = tamanho.y + margem * 2.0f + ImGui::GetTextLineHeightWithSpacing() * (apoio.empty() ? 1.0f : 2.0f) + 6.0f * e;
        float x = direita + 6.0f * e, y = topo;
        if (x + largura > tela.x - 4.0f) {
            x = esquerda - 6.0f * e - largura;
        }
        if (x < 4.0f) x = 4.0f;
        if (y + altura > tela.y - 4.0f) y = tela.y - 4.0f - altura;
        if (y < 4.0f) y = 4.0f;
        ImGui::SetNextWindowPos(ImVec2(x, y), ImGuiCond_Always);
    }
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(margem, margem));
    ImGui::BeginTooltip();
    if (miolo > tamanho.x + 1.0f) {
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (miolo - tamanho.x) * 0.5f);     // texto mais largo: a imagem vai para o meio
    }
    ImGui::Image((ImTextureID)imagem.textura, tamanho);
    ImGui::Dummy(ImVec2(0.0f, 2.0f * e));
    ImGui::TextUnformatted(titulo.c_str());
    if (!apoio.empty()) {
        ImGui::PushStyleColor(ImGuiCol_Text, tema::TextoDeApoio);
        ImGui::TextUnformatted(apoio.c_str());
        ImGui::PopStyleColor();
    }
    ImGui::EndTooltip();
    ImGui::PopStyleVar();
}

// A linha de apoio da imagem: o que o item é e o nome interno, que é o que os comandos usam.
static std::string ApoioDoDado(int lista, const Dado& dado) {
    if (lista == LISTA_CONQUISTAS) {
        return "#" + dado.valor;
    }
    if (dado.grupo.empty() || dado.grupo == "Warbox") {
        return dado.valor;
    }
    return dado.grupo + "  \xC2\xB7  " + dado.valor;
}

// Roteiro de teste: põe o mouse do console sobre um campo do painel, ou sobre a primeira linha da lista aberta,
// sem depender de onde o campo foi parar na tela.
static std::string g_mouseSobreRotulo;
static int g_mouseSobreCampo = -1;
static bool g_mouseNaLinha = false;

void Interface_MouseSobre(const char* rotuloDoControle, int campo) {
    g_mouseSobreRotulo = rotuloDoControle ? rotuloDoControle : "";
    g_mouseSobreCampo = campo;
}

void Interface_MouseNaLinha() {
    g_mouseNaLinha = true;
}

static void MouseNoMeioDoItem() {
    ImVec2 a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
    float x = (a.x + b.x) * 0.5f, y = (a.y + b.y) * 0.5f;
    ImGui::GetIO().AddMousePosEvent(x, y);
    // a posição fingida é contada em pontos da janela, que pode ser menor que o quadro desenhado
    Entrada_FingirPosicao(x / g_escalaDaJanelaX, y / g_escalaDaJanelaY);
}

// Lista de escolha de um botão. As opções vêm do arquivo de dados (itens, caixas, conquistas), do servidor
// (missões) ou da própria linha do painel. As listas grandes têm um campo de busca em cima.
static void CampoDeEscolha(Controle& controle, Campo& campo, float largura) {
    ComBorda borda;
    if (campo.lista == LISTA_MISSOES && campo.tipo == CAMPO_DADOS) {
        AcertarMissaoEscolhida(campo);
    }
    bool semEscolha = campo.valor.empty();
    std::string previa = Tr(semEscolha ? Maiuscula(campo.rotulo) : campo.mostrado);
    ImGui::SetNextItemWidth(largura);
    ImGui::SetNextWindowSizeConstraints(ImVec2(440.0f * g_escala, 0.0f), ImVec2(900.0f * g_escala, 420.0f * g_escala));
    if (semEscolha) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyle().Colors[ImGuiCol_TextDisabled]);
    }
    bool aberta = ImGui::BeginCombo("##escolha", previa.c_str(), ImGuiComboFlags_HeightLargest);
    if (semEscolha) {
        ImGui::PopStyleColor();
    }
    if (g_mouseSobreCampo >= 0 && g_mouseSobreCampo < (int)controle.campos.size() && &controle.campos[g_mouseSobreCampo] == &campo &&
        controle.rotulo == g_mouseSobreRotulo) {
        g_mouseSobreCampo = -1;
        MouseNoMeioDoItem();
    }
    if (!aberta) {
        // lista fechada com algo escolhido: a imagem aparece junto do mouse
        if (!semEscolha && campo.tipo == CAMPO_DADOS && ImGui::IsItemHovered()) {
            PreviaDaImagem(campo.lista, campo.valor, campo.mostrado, "", false, 0.0f, 0.0f, 0.0f);
        }
        return;
    }
    ImVec2 cantoDaLista = ImGui::GetWindowPos(), tamanhoDaLista = ImGui::GetWindowSize();

    if (campo.tipo == CAMPO_OPCOES) {
        for (size_t i = 0; i < campo.opcoes.size(); i++) {
            if (ImGui::Selectable(Tr(campo.opcoes[i].rotulo).c_str(), campo.opcoes[i].valor == campo.valor)) {
                campo.valor = campo.opcoes[i].valor;
                campo.mostrado = campo.opcoes[i].rotulo;
            }
        }
    } else if (campo.lista == LISTA_MISSOES) {
        // ao abrir a lista, pede ao servidor se ainda não tem nenhuma ou se a que está aqui tem mais de meio minuto
        if (ImGui::IsWindowAppearing() && (!g_missoesPedidasEm || GetTickCount() - g_missoesPedidasEm > 30000)) {
            PedirMissoes();
        }
        if (ImGui::Button(T("Atualizar a lista"))) {
            PedirMissoes();
        }
        ImGui::SameLine();
        ImGui::TextDisabled(T("Missões de agora, vindas do servidor"));
        if (g_missoes.empty()) {
            bool esperando = g_missoesPedidasEm && GetTickCount() - g_missoesPedidasEm < 4000;
            ImGui::TextWrapped("%s", esperando ? T("Pedindo a lista ao servidor...")
                                               : T("O servidor não mandou a lista. É preciso estar no saguão do jogo com a conta de administrador."));
        }
        for (size_t i = 0; i < g_missoes.size(); i++) {
            ImGui::PushID((int)i);
            if (ImGui::Selectable(g_missoes[i].rotulo.c_str(), g_missoes[i].valor == campo.valor)) {
                campo.valor = g_missoes[i].valor;
                campo.mostrado = g_missoes[i].rotulo;
            }
            ImGui::PopID();
        }
    } else {
        const std::vector<Dado>& dados = Dados_Lista(campo.lista);
        if (dados.empty()) {
            ImGui::TextWrapped(T("Lista vazia: falta o arquivo dados.txt na pasta ConsoleWarOne. Reinstale o console."));
        } else {
            if (ImGui::IsWindowAppearing()) {
                ImGui::SetKeyboardFocusHere();
            }
            ImGui::SetNextItemWidth(-1.0f);
            ImGui::InputTextWithHint("##filtro", T("Digite para procurar"), campo.filtro, sizeof(campo.filtro));
            // todas as palavras digitadas têm de aparecer no nome
            std::vector<std::string> palavras;
            std::string busca = SemAcento(Aparar(campo.filtro));
            size_t inicio = 0;
            while (inicio < busca.size()) {
                size_t espaco = busca.find(' ', inicio);
                if (espaco == std::string::npos) {
                    espaco = busca.size();
                }
                if (espaco > inicio) {
                    palavras.push_back(busca.substr(inicio, espaco - inicio));
                }
                inicio = espaco + 1;
            }
            static std::vector<int> visiveis;
            visiveis.clear();
            for (size_t i = 0; i < dados.size(); i++) {
                bool serve = true;
                for (size_t p = 0; p < palavras.size() && serve; p++) {
                    serve = dados[i].busca.find(palavras[p]) != std::string::npos;
                }
                if (serve) {
                    visiveis.push_back((int)i);
                }
            }
            ImGui::TextDisabled(T("%d de %d"), (int)visiveis.size(), (int)dados.size());
            ImGui::BeginChild("##opcoes", ImVec2(0.0f, 300.0f * g_escala), false);
            ImGuiListClipper cortador;
            cortador.Begin((int)visiveis.size());
            while (cortador.Step()) {
                for (int linha = cortador.DisplayStart; linha < cortador.DisplayEnd; linha++) {
                    const Dado& dado = dados[visiveis[linha]];
                    ImGui::PushID(visiveis[linha]);
                    if (ImGui::Selectable(dado.rotulo.c_str(), dado.valor == campo.valor)) {
                        EscolherDado(controle, campo, dado);
                        ImGui::CloseCurrentPopup();
                    }
                    if (g_mouseNaLinha && linha == 0) {
                        g_mouseNaLinha = false;
                        MouseNoMeioDoItem();
                    }
                    if (ImGui::IsItemHovered()) {
                        PreviaDaImagem(campo.lista, dado.valor, dado.rotulo, ApoioDoDado(campo.lista, dado), true, cantoDaLista.x,
                                       cantoDaLista.x + tamanhoDaLista.x, ImGui::GetItemRectMin().y);
                    }
                    ImGui::SameLine();
                    ImGui::TextDisabled(dado.grupo.empty() || dado.grupo == "Warbox" || dado.grupo == "Conquista" ? "%s" : "%s, %s",
                                        dado.valor.c_str(), dado.grupo.c_str());
                    ImGui::PopID();
                }
            }
            ImGui::EndChild();
        }
    }
    ImGui::EndCombo();
}

// ---- o que o painel deduz de cada linha do arquivo -----------------------------------------------------------------
// O painel.txt não diz o ícone, o verbo do botão nem o risco de cada linha: isso sai do comando que a linha manda.
// Assim um arquivo antigo abre com o visual novo sem edição.

// O comando de administrador de uma linha ("/remote ban {apelido}" -> "ban"); vazio se a linha vai para o jogo.
static std::string ComandoDeAdministrador(const std::string& alvo) {
    if (alvo.compare(0, 8, "/remote ") != 0) {
        return "";
    }
    size_t fim = alvo.find(' ', 8);
    return Minusculas(alvo.substr(8, fim == std::string::npos ? std::string::npos : fim - 8));
}

// Grupo da equipe: fala com o servidor. Os outros mexem só no jogo de quem usa.
static bool GrupoDaEquipe(const Secao& secao) {
    for (size_t i = 0; i < secao.controles.size(); i++) {
        const Controle& controle = secao.controles[i];
        if (controle.tipo == CTL_ENTREGA || (controle.tipo == CTL_BOTAO && !ComandoDeAdministrador(controle.alvo).empty())) {
            return true;
        }
    }
    return false;
}

static const char* IconeDoGrupo(const Secao& secao, bool daEquipe) {
    static const struct { const char* pedaco; const char* icone; } conhecidos[] = {
        { "partida", ICON_FA_FLAG_CHECKERED }, { "iten", ICON_FA_GIFT }, { "item", ICON_FA_GIFT }, { "warbox", ICON_FA_BOX_OPEN },
        { "caixa", ICON_FA_BOX_OPEN }, { "conquista", ICON_FA_TROPHY }, { "jogador", ICON_FA_USERS }, { "imagem", ICON_FA_DISPLAY },
        { "video", ICON_FA_DISPLAY }, { "som", ICON_FA_VOLUME_HIGH }, { "audio", ICON_FA_VOLUME_HIGH }, { "mouse", ICON_FA_COMPUTER_MOUSE },
        { "controle", ICON_FA_COMPUTER_MOUSE }, { "teclado", ICON_FA_KEYBOARD }, { "captura", ICON_FA_CAMERA }, { "missao", ICON_FA_MAP },
        { "missoes", ICON_FA_MAP } };
    std::string titulo = SemAcento(secao.titulo);
    for (size_t i = 0; i < sizeof(conhecidos) / sizeof(conhecidos[0]); i++) {
        if (titulo.find(conhecidos[i].pedaco) != std::string::npos) {
            return conhecidos[i].icone;
        }
    }
    return daEquipe ? ICON_FA_USER_SHIELD : ICON_FA_GEAR;
}

static const char* IconeDaAcao(const std::string& alvo) {
    std::string comando = ComandoDeAdministrador(alvo);
    if (comando == "pausar") return ICON_FA_PAUSE;
    if (comando == "soltar") return ICON_FA_PLAY;
    if (comando == "king") return ICON_FA_CROWN;
    if (comando == "online") return ICON_FA_USERS;
    if (Minusculas(alvo).find("screenshot") != std::string::npos) return ICON_FA_CAMERA;
    return comando.empty() ? ICON_FA_GEAR : ICON_FA_USER_SHIELD;
}

// O que o botão de uma linha com campos faz, dito no próprio botão.
static const char* VerboDaLinha(const std::string& alvo) {
    std::string comando = ComandoDeAdministrador(alvo);
    if (comando == "kick") return T("Desconectar");
    if (comando == "ban") return T("Banir");
    if (comando == "observer") return T("Trocar");
    if (comando == "funmap") return T("Trocar missão");
    if (comando == "premios" || comando == "premio") return T("Ver prêmios");
    if (comando == "caixas" || comando == "caixa") return T("Ver contagem");
    if (comando == "giveachievement") return T("Entregar");
    if (comando == "giveitem") return alvo.find(":caixas}") != std::string::npos ? T("Abrir caixa") : T("Dar");
    if (comando == "item" || comando == "findachievements") return T("Procurar");
    return T("Enviar");
}

// Linha que mexe em muita gente ou não tem volta por comando: pede confirmação antes de sair.
static bool LinhaDeRisco(const std::string& linha) {
    return ComandoDeAdministrador(linha) == "ban" || linha.find("@all") != std::string::npos;
}

static ImGuiID g_confirmando = 0;           // o controle que está esperando a confirmação
static std::string g_linhaAConfirmar;

static void EnviarDoPainel(const std::string& linha) {
    Console_Linha(COR_COMANDO, "> %s", linha.c_str());
    Motor_Enfileirar(linha);
}

// Envia na hora, ou abre o pedido de confirmação se a linha é de risco.
static void PedirEnvio(ImGuiID controle, const std::string& linha) {
    if (LinhaDeRisco(linha)) {
        g_confirmando = controle;
        g_linhaAConfirmar = linha;
        return;
    }
    g_confirmando = 0;
    EnviarDoPainel(linha);
}

// ---- arrumação que se ajusta à largura ---------------------------------------------------------------------------------
// A janela pode ter qualquer tamanho. Cada linha do painel é uma fila de campos que quebra para a linha de baixo
// quando o próximo campo não cabe, em vez de ser cortada pela borda.

// Põe o próximo item na mesma linha se ele couber; se não couber, desce, na coluna dos campos.
static void MesmaLinhaSeCouber(float largura, float coluna) {
    ImGui::SameLine();
    if (ImGui::GetContentRegionAvail().x < largura) {
        ImGui::NewLine();
        ImGui::SetCursorPosX(coluna);
    }
}

// A largura pedida, sem passar do que uma linha inteira de campos tem.
static float LarguraQueCabe(float pedida, float coluna) {
    float linhaInteira = ImGui::GetContentRegionMax().x - coluna;
    if (linhaInteira < 60.0f * g_escala) linhaInteira = 60.0f * g_escala;
    return pedida < linhaInteira ? pedida : linhaInteira;
}

static float LarguraDoBotao(const char* rotulo) {
    return ImGui::CalcTextSize(rotulo).x + ImGui::GetStyle().FramePadding.x * 2.0f;
}

// Texto de apoio embaixo de uma linha: na letra da interface, na cor secundária, e quebrando na borda.
static void LinhaDeApoio(float coluna, const ImVec4& cor, const std::string& texto) {
    ImGui::SetCursorPosX(coluna);
    ImGui::PushStyleColor(ImGuiCol_Text, cor);
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextUnformatted(texto.c_str());
    ImGui::PopTextWrapPos();
    ImGui::PopStyleColor();
}

// A faixa de confirmação aparece logo abaixo da linha que pediu, sem janela por cima. Cancelar nasce com o foco.
static void FaixaDeConfirmacao(ImGuiID controle, const std::string& linhaAtual) {
    if (g_confirmando != controle) {
        return;
    }
    if (linhaAtual != g_linhaAConfirmar) {
        g_confirmando = 0;      // a pessoa mudou um campo: o que ia ser confirmado já não é o que está na tela
        return;
    }
    std::string comando = ComandoDeAdministrador(linhaAtual), pergunta;
    size_t ultimo = linhaAtual.rfind(' ');
    std::string alvoDoBan = ultimo == std::string::npos ? "" : linhaAtual.substr(ultimo + 1);
    if (comando == "ban") {
        pergunta = Formatar(T("Banir %s por cerca de 10 anos? Não existe comando para desfazer."), alvoDoBan.c_str());
    } else {
        pergunta = T("Isto vale para TODAS as contas do servidor. Enviar mesmo assim?");
    }
    std::string confirmar = comando == "ban" ? Formatar(T("Banir %s"), alvoDoBan.c_str()) : std::string(T("Enviar a todos"));
    float e = g_escala, margem = 10.0f * e;
    float largura = ImGui::GetContentRegionAvail().x - margem * 2.0f;
    float botoes = LarguraDoBotao(confirmar.c_str()) + LarguraDoBotao(T("Cancelar")) + ImGui::GetStyle().ItemSpacing.x;
    float texto = ImGui::CalcTextSize((std::string(ICON_FA_TRIANGLE_EXCLAMATION "  ") + pergunta).c_str(), nullptr, false, largura).y;
    bool emDuasLinhas = ImGui::CalcTextSize(pergunta.c_str()).x + botoes + 60.0f * e > largura;
    float altura = (emDuasLinhas ? texto + ImGui::GetFrameHeightWithSpacing() : ImGui::GetFrameHeight()) + 14.0f * e;
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(tema::Erro.x, tema::Erro.y, tema::Erro.z, 0.08f));
    ImGui::PushStyleColor(ImGuiCol_Border, tema::Erro);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(margem, 6.0f * e));
    ImGui::BeginChild("confirmacao", ImVec2(0, altura), true, ImGuiWindowFlags_AlwaysUseWindowPadding | ImGuiWindowFlags_NoScrollbar);
    if (!emDuasLinhas) {
        ImGui::AlignTextToFramePadding();
    }
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextUnformatted((std::string(ICON_FA_TRIANGLE_EXCLAMATION "  ") + pergunta).c_str());
    ImGui::PopTextWrapPos();
    if (!emDuasLinhas) {
        ImGui::SameLine(ImGui::GetWindowWidth() - botoes - margem);
    }
    if (BotaoDeRisco(confirmar.c_str(), true)) {
        g_confirmando = 0;
        EnviarDoPainel(linhaAtual);
    }
    ImGui::SameLine();
    if (ImGui::IsWindowAppearing()) {
        ImGui::SetKeyboardFocusHere();
    }
    {
        ComBorda borda;
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
        if (ImGui::Button(T("Cancelar"))) {
            g_confirmando = 0;
        }
        ImGui::PopStyleColor();
    }
    ImGui::EndChild();
    ImGui::PopStyleVar();
    ImGui::PopStyleColor(2);
}

static void DesenharEntrega(Controle& controle, float coluna) {
    Campo& apelido = controle.campos[0];
    Campo& item = controle.campos[1];
    Campo& forma = controle.campos[2];
    Campo& valor = controle.campos[3];
    float e = g_escala;

    ImGui::PushID(0);
    CampoDeTexto(apelido, LarguraQueCabe(150.0f * e, coluna));
    ImGui::PopID();
    float larguraDoItem = LarguraQueCabe(270.0f * e, coluna);
    MesmaLinhaSeCouber(larguraDoItem, coluna);
    ImGui::PushID(1);
    CampoDeEscolha(controle, item, larguraDoItem);
    ImGui::PopID();
    float larguraDaForma = LarguraQueCabe(230.0f * e, coluna);
    MesmaLinhaSeCouber(larguraDaForma, coluna);
    ImGui::PushID(2);
    CampoDeEscolha(controle, forma, larguraDaForma);
    ImGui::PopID();
    bool precisaDeValor = forma.valor == "e" || forma.valor == "q";
    if (precisaDeValor) {
        // só o prazo e a quantidade pedem um valor; nas formas definitivas o comando leva zero
        valor.rotulo = forma.valor == "e" ? T("Prazo: 7d, 12h, 1m") : T("Quantidade");
        if (valor.valor == "0") {
            valor.valor.clear();
        }
        float larguraDoValor = LarguraQueCabe(170.0f * e, coluna);
        MesmaLinhaSeCouber(larguraDoValor, coluna);
        ImGui::PushID(3);
        CampoDeTexto(valor, larguraDoValor);
        ImGui::PopID();
    }
    std::string quem = Aparar(apelido.valor), quanto = precisaDeValor ? Aparar(valor.valor) : "0";
    bool completo = !quem.empty() && !item.valor.empty() && !forma.valor.empty() && !quanto.empty();
    std::string linha = controle.alvo + " " + quem + " " + item.valor + " " + forma.valor + " " + quanto;
    ImGuiID id = ImGui::GetID("entrega");
    // o botão vem logo depois do último campo, sem espaço vazio no meio
    std::string entregarComIcone = ComIcone(ICON_FA_PAPER_PLANE, T("Entregar"));
    const char* rotuloDoBotao = entregarComIcone.c_str();
    MesmaLinhaSeCouber(LarguraDoBotao(rotuloDoBotao), coluna);
    ImGui::BeginDisabled(!completo);
    bool clicou = completo ? BotaoPrincipal(rotuloDoBotao) : ImGui::Button(rotuloDoBotao);
    ImGui::EndDisabled();
    if (clicou) {
        PedirEnvio(id, linha);
    }
    // a linha de apoio só aparece quando a pessoa já começou a preencher: três avisos iguais numa tela vazia só atrapalham
    if (completo) {
        LinhaDeApoio(coluna, tema::Servidor, Formatar(T("Vai enviar: %s"), linha.c_str()));
    } else if (!quem.empty() || !item.valor.empty()) {
        std::string falta;
        if (quem.empty()) falta += T("o apelido (ou @online, ou @all)");
        if (item.valor.empty()) falta += std::string(falta.empty() ? "" : ", ") + T("o item");
        if (forma.valor.empty()) falta += std::string(falta.empty() ? "" : ", ") + T("a forma da entrega");
        if (precisaDeValor && quanto.empty()) falta += std::string(falta.empty() ? "" : ", ") + (forma.valor == "e" ? T("o prazo") : T("a quantidade"));
        LinhaDeApoio(coluna, tema::TextoDeApoio, Formatar(T("Falta preencher: %s."), falta.c_str()));
    }
    FaixaDeConfirmacao(id, linha);
}

static void DesenharBotao(Controle& controle, float coluna) {
    bool completo = true;
    std::string linha = controle.alvo, apoio;
    float e = g_escala;
    for (size_t i = 0; i < controle.campos.size(); i++) {
        Campo& campo = controle.campos[i];
        float largura = LarguraQueCabe((campo.tipo == CAMPO_TEXTO ? (controle.campos.size() > 2 ? 140.0f : 170.0f) : 300.0f) * e, coluna);
        if (i > 0) {
            MesmaLinhaSeCouber(largura, coluna);
        }
        ImGui::PushID((int)i);
        if (campo.tipo == CAMPO_TEXTO) {
            CampoDeTexto(campo, largura);
        } else {
            CampoDeEscolha(controle, campo, largura);
        }
        ImGui::PopID();
        std::string valor = Aparar(campo.valor);
        completo = completo && !valor.empty();
        size_t onde = linha.find(campo.marca);
        if (onde != std::string::npos) {
            linha.replace(onde, campo.marca.size(), valor);
        }
        if (!campo.extra.empty()) {
            apoio = campo.extra;
        }
    }
    ImGuiID id = ImGui::GetID("botao");
    const char* verbo = VerboDaLinha(controle.alvo);
    bool risco = ComandoDeAdministrador(controle.alvo) == "ban";
    std::string rotuloDoBotao = risco ? std::string(ICON_FA_BAN "  ") + verbo : std::string(verbo);
    if (!controle.campos.empty()) {
        MesmaLinhaSeCouber(LarguraDoBotao(rotuloDoBotao.c_str()), coluna);
    }
    ImGui::BeginDisabled(!completo);
    bool clicou = risco ? BotaoDeRisco(rotuloDoBotao.c_str(), false) : ImGui::Button(rotuloDoBotao.c_str());
    ImGui::EndDisabled();
    if (clicou) {
        PedirEnvio(id, linha);
    }
    Dica(completo ? Formatar(T("Vai enviar: %s"), linha.c_str()) : std::string(T("Preencha os campos")));
    if (!apoio.empty()) {
        // o que importa da caixa escolhida: a chance da arma definitiva e da Gold
        LinhaDeApoio(coluna, tema::Aviso, apoio);
    }
    FaixaDeConfirmacao(id, linha);
}

// Botões sem campo, um atrás do outro, viram uma grade: cada botão leva o nome da ação, e não "Executar".
static void GradeDeAcoes(Secao& secao, size_t de, size_t ate, int primeiroNumero) {
    float disponivel = ImGui::GetContentRegionAvail().x, vao = ImGui::GetStyle().ItemSpacing.x;
    int colunas = (int)((disponivel + vao) / (tema::LarguraMinimaDaAcao * g_escala + vao));
    if (colunas < 1) colunas = 1;
    if (colunas > 4) colunas = 4;
    if (colunas > (int)(ate - de)) colunas = (int)(ate - de);
    // linhas equilibradas: quatro ações em três colunas viram duas e duas, e não três e uma sobrando
    int linhas = ((int)(ate - de) + colunas - 1) / colunas;
    colunas = ((int)(ate - de) + linhas - 1) / linhas;
    float largura = (disponivel - vao * (float)(colunas - 1)) / (float)colunas;
    ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(0.0f, 0.5f));
    ImGuiID pediuConfirmacao = 0;
    std::string linhaDaConfirmacao;
    for (size_t i = de; i < ate; i++) {
        Controle& controle = secao.controles[i];
        ImGui::PushID(primeiroNumero + (int)(i - de));
        if ((int)(i - de) % colunas != 0) {
            ImGui::SameLine();
        }
        ImGuiID id = ImGui::GetID("acao");
        std::string rotulo = std::string(IconeDaAcao(controle.alvo)) + "  " + Tr(controle.rotulo);
        if (ImGui::Button(rotulo.c_str(), ImVec2(largura, 0.0f))) {
            PedirEnvio(id, controle.alvo);
        }
        Dica(controle.dica.empty() ? Formatar(T("Vai enviar: %s"), controle.alvo.c_str()) : Tr(controle.dica));
        if (g_confirmando == id) {
            pediuConfirmacao = id;
            linhaDaConfirmacao = controle.alvo;
        }
        ImGui::PopID();
    }
    ImGui::PopStyleVar();
    if (pediuConfirmacao) {
        FaixaDeConfirmacao(pediuConfirmacao, linhaDaConfirmacao);
    }
}

// Barra de arrastar com a parte cheia em âmbar e o valor escrito ao lado, fora da barra.
static bool BarraDoPainel(const char* id, float* valor, float minimo, float maximo, float largura) {
    float e = g_escala;
    ImVec2 canto = ImGui::GetCursorScreenPos();
    float altura = ImGui::GetFrameHeight(), meio = canto.y + altura * 0.5f, grossura = 6.0f * e;
    float fracao = maximo > minimo ? (*valor - minimo) / (maximo - minimo) : 0.0f;
    if (fracao < 0.0f) fracao = 0.0f;
    if (fracao > 1.0f) fracao = 1.0f;
    ImDrawList* desenho = ImGui::GetWindowDrawList();
    float alfa = ImGui::GetStyle().Alpha;
    desenho->AddRectFilled(ImVec2(canto.x, meio - grossura * 0.5f), ImVec2(canto.x + largura, meio + grossura * 0.5f),
                           ImGui::GetColorU32(tema::FundoCampo), grossura * 0.5f);
    desenho->AddRect(ImVec2(canto.x, meio - grossura * 0.5f), ImVec2(canto.x + largura, meio + grossura * 0.5f),
                     ImGui::GetColorU32(tema::BordaDoCampo), grossura * 0.5f);
    float pino = ImGui::GetStyle().GrabMinSize;
    float cheio = canto.x + pino * 0.5f + fracao * (largura - pino);
    desenho->AddRectFilled(ImVec2(canto.x, meio - grossura * 0.5f), ImVec2(cheio, meio + grossura * 0.5f),
                           ImGui::GetColorU32(ImVec4(tema::Destaque.x, tema::Destaque.y, tema::Destaque.z, alfa)), grossura * 0.5f);
    // a barra da biblioteca por cima, só com o pino: o trilho e a parte cheia são os de cima
    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4(0, 0, 0, 0));
    ImGui::SetNextItemWidth(largura);
    bool mudou = ImGui::SliderFloat(id, valor, minimo, maximo, "", ImGuiSliderFlags_AlwaysClamp);
    ImGui::PopStyleColor(3);
    return mudou;
}

static void DesenharControle(Controle& controle, int numero) {
    ImGui::PushID(numero);
    float e = g_escala, margem = ImGui::GetCursorPosX();
    // janela estreita: o rótulo vai para cima dos campos, e os campos ficam com a largura toda
    bool empilhado = ImGui::GetContentRegionAvail().x < 640.0f * e;
    float coluna = empilhado ? margem : margem + tema::LarguraDoRotulo * e;

    if (controle.tipo == CTL_NOTA) {
        ImGui::PushStyleColor(ImGuiCol_Text, tema::TextoDeApoio);
        ImGui::TextWrapped("%s", Tr(controle.rotulo).c_str());
        ImGui::PopStyleColor();
        ImGui::PopID();
        return;
    }

    if (empilhado) {
        ImGui::PushTextWrapPos(0.0f);
        ImGui::TextUnformatted(Tr(controle.rotulo).c_str());
        ImGui::PopTextWrapPos();
        Dica(Tr(controle.dica));
    } else {
        // rótulo à esquerda; se não couber na coluna, quebra em duas linhas em vez de invadir os campos
        ImGui::AlignTextToFramePadding();
        ImGui::PushTextWrapPos(coluna - 10.0f * e);
        ImGui::TextUnformatted(Tr(controle.rotulo).c_str());
        ImGui::PopTextWrapPos();
        Dica(Tr(controle.dica));
        ImGui::SameLine(coluna);
    }

    if (controle.tipo == CTL_BOTAO) {
        DesenharBotao(controle, coluna);
        ImGui::PopID();
        return;
    }
    if (controle.tipo == CTL_ENTREGA) {
        DesenharEntrega(controle, coluna);
        ImGui::PopID();
        return;
    }

    const Variavel* variavel = AcharVariavel(controle.alvo);
    if (!variavel) {
        ImGui::AlignTextToFramePadding();
        ImGui::TextDisabled(Motor_Reconhecido() ? T("O jogo não tem a variável %s") : T("%s  (jogo não reconhecido)"), controle.alvo.c_str());
        ImGui::PopID();
        return;
    }
    std::string atual;
    double numeroAtual = 0;
    Motor_Valor(*variavel, atual, &numeroAtual);
    // ao lado do controle vão o valor (na barra) e o nome da variável; na janela estreita o nome fica só na dica
    std::string aoLado = variavel->protegida ? ComIcone(ICON_FA_LOCK, T("Protegida pelo jogo")) : variavel->nome;
    float reserva = (controle.tipo == CTL_BARRA ? 70.0f * e : 0.0f) + (empilhado ? 0.0f : ImGui::CalcTextSize(aoLado.c_str()).x + 24.0f * e);
    float larguraDoControle = LarguraQueCabe(320.0f * e, coluna);
    float cabe = ImGui::GetContentRegionMax().x - coluna - reserva;
    if (larguraDoControle > cabe) larguraDoControle = cabe;
    if (larguraDoControle < 120.0f * e) larguraDoControle = LarguraQueCabe(120.0f * e, coluna);
    ImGui::BeginDisabled(variavel->protegida);

    if (controle.tipo == CTL_CAIXA) {
        bool ligada = MesmoValor(atual, controle.valorLigado);
        {
            ComBorda borda;
            // marcada: fundo âmbar com o sinal escuro, para o estado não depender só de um risco fino
            ImGui::PushStyleColor(ImGuiCol_FrameBg, ligada ? tema::Destaque : tema::FundoCampo);
            ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ligada ? tema::DestaqueVivo : tema::FundoCampoVivo);
            ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ligada ? tema::DestaqueApertado : tema::FundoCampoAtivo);
            ImGui::PushStyleColor(ImGuiCol_CheckMark, tema::TextoNoDestaque);
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(4.0f * e, 4.0f * e));
            bool nova = ligada;
            if (ImGui::Checkbox("##caixa", &nova)) {
                Motor_Enfileirar(controle.alvo + " " + (nova ? controle.valorLigado : controle.valorDesligado));
            }
            ImGui::PopStyleVar();
            ImGui::PopStyleColor(4);
        }
        ImGui::SameLine();
        ImGui::TextUnformatted(ligada ? T("Ligado") : T("Desligado"));
    } else if (controle.tipo == CTL_BARRA) {
        // enquanto arrasta, vale o valor da barra; ao soltar, a linha vai para o jogo
        static std::map<ImGuiID, float> emEdicao;
        ImGuiID id = ImGui::GetID("##barra");
        float valor = emEdicao.count(id) ? emEdicao[id] : (float)numeroAtual;
        if (BarraDoPainel("##barra", &valor, (float)controle.minimo, (float)controle.maximo, larguraDoControle)) {
            if (controle.passo > 0.0) {
                double passos = (valor - controle.minimo) / controle.passo;
                valor = (float)(controle.minimo + controle.passo * (double)(long long)(passos + 0.5));
            }
            emEdicao[id] = valor;
        }
        if (ImGui::IsItemDeactivatedAfterEdit() && emEdicao.count(id)) {
            Motor_Enfileirar(controle.alvo + " " + FormatarNumero(emEdicao[id], controle.passo > 0.0 ? controle.passo : 0.001));
            emEdicao.erase(id);
        } else if (!ImGui::IsItemActive() && emEdicao.count(id)) {
            emEdicao.erase(id);
        }
        ImGui::SameLine();
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(FormatarNumero(valor, controle.passo).c_str());
    } else if (controle.tipo == CTL_LISTA) {
        std::string mostrado = Formatar(T("Outro valor: %s"), atual.c_str());
        for (size_t i = 0; i < controle.opcoes.size(); i++) {
            if (MesmoValor(atual, controle.opcoes[i].valor)) {
                mostrado = Tr(controle.opcoes[i].rotulo);
            }
        }
        ComBorda borda;
        ImGui::SetNextItemWidth(larguraDoControle);
        if (ImGui::BeginCombo("##lista", mostrado.c_str())) {
            for (size_t i = 0; i < controle.opcoes.size(); i++) {
                bool escolhida = MesmoValor(atual, controle.opcoes[i].valor);
                if (ImGui::Selectable(Tr(controle.opcoes[i].rotulo).c_str(), escolhida) && !escolhida) {
                    Motor_Enfileirar(controle.alvo + " " + controle.opcoes[i].valor);
                }
            }
            ImGui::EndCombo();
        }
    } else if (controle.tipo == CTL_TEXTO && !controle.campos.empty()) {
        Campo& campo = controle.campos[0];
        char texto[200];
        strcpy_s(texto, campo.valor.size() < sizeof(texto) ? campo.valor.c_str() : "");
        bool enter;
        {
            ComBorda borda;
            ImGui::SetNextItemWidth(larguraDoControle);
            enter = ImGui::InputTextWithHint("##texto", atual.c_str(), texto, sizeof(texto), ImGuiInputTextFlags_EnterReturnsTrue);
        }
        campo.valor = texto;
        MesmaLinhaSeCouber(LarguraDoBotao(T("Aplicar")), coluna);
        if ((ImGui::Button(T("Aplicar")) || enter) && !Aparar(campo.valor).empty()) {
            Motor_Enfileirar(controle.alvo + " " + Aparar(campo.valor));
            campo.valor.clear();
        }
    }
    ImGui::EndDisabled();

    // o nome da variável à direita, na cor secundária; a protegida diz o motivo por escrito
    if (!empilhado || variavel->protegida) {
        ImGui::SameLine(0.0f, 14.0f * e);
        ImGui::AlignTextToFramePadding();
        ImGui::TextColored(variavel->protegida ? tema::TextoDesligado : tema::TextoDeApoio, "%s", aoLado.c_str());
    }
    Dica(variavel->protegida ? Formatar(T("Variável protegida (CHEAT): o jogo só deixa mudar em modo de desenvolvimento. Variável: %s"), variavel->nome.c_str())
                             : (controle.dica.empty() ? Formatar(T("Variável do jogo: %s"), variavel->nome.c_str()) : Tr(controle.dica)));
    ImGui::PopID();
}

static int g_grupoPedido = -1;          // grupo clicado no trilho: o conteúdo rola até ele
static int g_grupoFixado = -1;          // fica destacado depois do clique, até a pessoa rolar o conteúdo
static int g_quadrosFixados = 0;
static float g_rolagemFixada = 0.0f;
static int g_grupoVisivel = 0;          // o grupo no alto do conteúdo

static void RotuloDoTrilho(const char* texto, bool compacto) {
    ImGui::Dummy(ImVec2(0.0f, 4.0f * g_escala));
    if (compacto) {
        // trilho só de ícones: no lugar do nome da seção, um risco
        ImVec2 canto = ImGui::GetCursorScreenPos();
        float largura = ImGui::GetContentRegionAvail().x;
        ImGui::GetWindowDrawList()->AddLine(ImVec2(canto.x + 6.0f * g_escala, canto.y), ImVec2(canto.x + largura - 6.0f * g_escala, canto.y),
                                            ImGui::GetColorU32(tema::BordaDaJanela));
        ImGui::Dummy(ImVec2(0.0f, 4.0f * g_escala));
        return;
    }
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 8.0f * g_escala);
    ImGui::TextColored(tema::TextoDeApoio, "%s", texto);
}

static void ItemDoTrilho(int indice, const Secao& secao, bool daEquipe, bool ativo, bool compacto) {
    float e = g_escala;
    ImGui::PushID(indice);
    ImVec2 canto = ImGui::GetCursorScreenPos();
    ImVec2 tamanho(ImGui::GetContentRegionAvail().x, tema::AlturaDoItemDoTrilho * e);
    if (ImGui::InvisibleButton("grupo", tamanho)) {
        g_grupoPedido = indice;
        g_grupoFixado = indice;
        g_quadrosFixados = 4;
    }
    bool sobOMouse = ImGui::IsItemHovered(), comFoco = ImGui::IsItemFocused() && ImGui::GetIO().NavVisible;
    if (compacto) {
        Dica(Tr(secao.titulo));     // sem o nome ao lado, o nome do grupo aparece ao parar o mouse
    }
    ImDrawList* desenho = ImGui::GetWindowDrawList();
    ImVec2 fim(canto.x + tamanho.x, canto.y + tamanho.y);
    if (ativo) {
        desenho->AddRectFilled(canto, fim, ImGui::GetColorU32(tema::FundoElevado), 4.0f * e);
        desenho->AddRectFilled(canto, ImVec2(canto.x + 3.0f * e, fim.y), ImGui::GetColorU32(tema::Destaque), 2.0f * e);
    } else if (sobOMouse) {
        desenho->AddRectFilled(canto, fim, ImGui::GetColorU32(ImVec4(1, 1, 1, 0.05f)), 4.0f * e);
    }
    if (comFoco) {
        desenho->AddRect(canto, fim, ImGui::GetColorU32(tema::Foco), 4.0f * e);
    }
    const char* icone = IconeDoGrupo(secao, daEquipe);
    float y = canto.y + (tamanho.y - ImGui::GetFontSize()) * 0.5f;
    ImU32 corDoIcone = ImGui::GetColorU32(ativo ? tema::Destaque : (sobOMouse ? tema::Texto : tema::TextoDeApoio));
    if (compacto) {
        desenho->AddText(ImVec2(canto.x + (tamanho.x - ImGui::CalcTextSize(icone).x) * 0.5f, y), corDoIcone, icone);
    } else {
        desenho->AddText(ImVec2(canto.x + 11.0f * e, y), corDoIcone, icone);
        desenho->AddText(ImVec2(canto.x + 40.0f * e, y), ImGui::GetColorU32(ativo || sobOMouse ? tema::Texto : tema::TextoDeApoio), Tr(secao.titulo).c_str());
    }
    ImGui::PopID();
}

static void Recarregar() {
    Dados_Carregar();
    Imagens_Carregar();
    Painel_Carregar(g_painel);
    Motor_PedirLista();
    g_confirmando = 0;
}

static void AbaPainel() {
    float e = g_escala;
    std::vector<bool> daEquipe(g_painel.secoes.size());
    for (size_t s = 0; s < g_painel.secoes.size(); s++) {
        daEquipe[s] = GrupoDaEquipe(g_painel.secoes[s]);
    }
    int destacado = g_grupoFixado >= 0 ? g_grupoFixado : g_grupoVisivel;
    // janela estreita: o trilho fica só com os ícones, e a largura vai para o conteúdo
    bool compacto = ImGui::GetContentRegionAvail().x < 900.0f * e;
    float larguraDoTrilho = (compacto ? tema::LarguraDoTrilhoCompacto : tema::LarguraDoTrilho) * e;

    // ---- o trilho: os grupos do arquivo, separados em o que fala com o servidor e o que mexe só no seu jogo
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ComOpacidade(tema::FundoSuperficie, g_config.opacidade));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2((compacto ? 6.0f : 8.0f) * e, 8.0f * e));
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8.0f * e, 2.0f * e));
    ImGui::BeginChild("trilho", ImVec2(larguraDoTrilho, 0.0f), false, ImGuiWindowFlags_AlwaysUseWindowPadding | ImGuiWindowFlags_NoScrollbar);
    for (int passada = 0; passada < 2; passada++) {
        bool primeiro = true;
        for (size_t s = 0; s < g_painel.secoes.size(); s++) {
            if (daEquipe[s] != (passada == 0)) {
                continue;
            }
            if (primeiro) {
                RotuloDoTrilho(passada == 0 ? T("EQUIPE") : T("MEU JOGO"), compacto);
                primeiro = false;
            }
            ItemDoTrilho((int)s, g_painel.secoes[s], daEquipe[s], (int)s == destacado, compacto);
        }
    }
    // o botão de recarregar fica no pé do trilho
    float pe = ImGui::GetWindowHeight() - ImGui::GetFrameHeight() - 8.0f * e;
    if (ImGui::GetCursorPosY() < pe) {
        ImGui::SetCursorPosY(pe);
    }
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
    {
        ComBorda borda;
        std::string recarregar = compacto ? std::string(ICON_FA_ROTATE "###recarregar") : ComIcone(ICON_FA_ROTATE, T("Recarregar")) + "###recarregar";
        if (ImGui::Button(recarregar.c_str(), ImVec2(ImGui::GetContentRegionAvail().x, 0.0f))) {
            Recarregar();
        }
    }
    ImGui::PopStyleColor();
    Dica(Formatar(T("Recarregar: lê de novo o painel.txt, os dados das listas e as variáveis do jogo. O arquivo fica em %s"), g_painel.caminho.c_str()));
    ImGui::EndChild();
    ImGui::PopStyleVar(3);
    ImGui::PopStyleColor();

    // ---- o conteúdo: todos os grupos numa rolagem só, na ordem do arquivo
    ImGui::SameLine(0.0f, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2((compacto ? 12.0f : 16.0f) * e, 12.0f * e));
    ImGui::BeginChild("conteudo", ImVec2(0.0f, 0.0f), false, ImGuiWindowFlags_AlwaysUseWindowPadding);
    for (size_t i = 0; i < g_painel.erros.size(); i++) {
        ImGui::PushStyleColor(ImGuiCol_Text, tema::Erro);
        ImGui::TextWrapped("%s", ComIcone(ICON_FA_TRIANGLE_EXCLAMATION, Formatar(T("Não entendi a %s do painel.txt"), g_painel.erros[i].c_str()).c_str()).c_str());
        ImGui::PopStyleColor();
    }
    float rolagem = ImGui::GetScrollY();
    int numero = 0, visivel = 0;
    for (size_t s = 0; s < g_painel.secoes.size(); s++) {
        Secao& secao = g_painel.secoes[s];
        if (s > 0) {
            ImGui::Dummy(ImVec2(0.0f, 2.0f * e));
            ImGui::Separator();
            ImGui::Dummy(ImVec2(0.0f, 2.0f * e));
        }
        if (g_grupoPedido == (int)s) {
            ImGui::SetScrollHereY(0.0f);
            g_grupoPedido = -1;
        }
        if (ImGui::GetCursorPosY() <= rolagem + 40.0f * e) {
            visivel = (int)s;
        }
        ImGui::PushFont(g_fonteTitulo);
        ImGui::TextColored(tema::Destaque, "%s", IconeDoGrupo(secao, daEquipe[s]));
        ImGui::SameLine();
        ImGui::TextUnformatted(Tr(secao.titulo).c_str());
        ImGui::PopFont();

        size_t c = 0;
        while (c < secao.controles.size()) {
            Controle& controle = secao.controles[c];
            if (controle.tipo == CTL_BOTAO && controle.campos.empty()) {
                size_t fim = c;
                while (fim < secao.controles.size() && secao.controles[fim].tipo == CTL_BOTAO && secao.controles[fim].campos.empty()) {
                    fim++;
                }
                GradeDeAcoes(secao, c, fim, numero);
                numero += (int)(fim - c);
                c = fim;
                continue;
            }
            DesenharControle(controle, numero++);
            c++;
        }
    }
    g_grupoVisivel = visivel;
    // depois do clique no trilho, o grupo clicado fica destacado até a pessoa rolar o conteúdo
    if (g_quadrosFixados > 0) {
        g_quadrosFixados--;
        g_rolagemFixada = ImGui::GetScrollY();
    } else if (g_grupoFixado >= 0 && (ImGui::GetScrollY() - g_rolagemFixada > 2.0f || g_rolagemFixada - ImGui::GetScrollY() > 2.0f)) {
        g_grupoFixado = -1;
    }
    ImGui::EndChild();
    ImGui::PopStyleVar();
}

// Roteiro de teste: preenche um campo de um controle do painel, como se alguém tivesse escolhido na lista.
void Interface_PreencherCampo(const char* rotuloDoControle, int indice, const char* valor) {
    for (size_t s = 0; s < g_painel.secoes.size(); s++) {
        for (size_t c = 0; c < g_painel.secoes[s].controles.size(); c++) {
            Controle& controle = g_painel.secoes[s].controles[c];
            if (controle.rotulo != rotuloDoControle || indice < 0 || indice >= (int)controle.campos.size()) {
                continue;
            }
            Campo& campo = controle.campos[indice];
            campo.valor = valor;
            campo.mostrado = valor;
            if (campo.tipo == CAMPO_DADOS) {
                const std::vector<Dado>& dados = Dados_Lista(campo.lista);
                for (size_t i = 0; i < dados.size(); i++) {
                    if (dados[i].valor == valor) {
                        EscolherDado(controle, campo, dados[i]);
                    }
                }
                for (size_t i = 0; i < g_missoes.size() && campo.lista == LISTA_MISSOES; i++) {
                    if (g_missoes[i].valor == valor) {
                        campo.mostrado = g_missoes[i].rotulo;
                    }
                }
            } else if (campo.tipo == CAMPO_OPCOES) {
                for (size_t i = 0; i < campo.opcoes.size(); i++) {
                    if (campo.opcoes[i].valor == valor) {
                        campo.mostrado = campo.opcoes[i].rotulo;
                    }
                }
            }
            return;
        }
    }
}

// ---- aba Variáveis -----------------------------------------------------------------------------------------------
static const char* NomeDoTipo(TipoDeVariavel tipo) {
    switch (tipo) {
        case VAR_INTEIRO: return T("Inteiro");
        case VAR_REAL: return T("Número");
        case VAR_TEXTO: return T("Texto");
        case VAR_GRUPO: return T("Grupo");
        default: return "?";
    }
}

static void AbaVariaveis() {
    float margem = ImGui::GetCursorPosX();
    {
        ComBorda borda;
        ImGui::SetNextItemWidth(LarguraQueCabe(280.0f * g_escala, margem));
        ImGui::InputTextWithHint("##filtro", T("Procurar pelo nome"), g_filtro, sizeof(g_filtro));
        MesmaLinhaSeCouber(ImGui::CalcTextSize(T("Só as que dá para mudar")).x + ImGui::GetFrameHeight() + 8.0f * g_escala, margem);
        ImGui::Checkbox(T("Só as que dá para mudar"), &g_soAsLivres);
    }
    MesmaLinhaSeCouber(LarguraDoBotao(T("Reler do jogo")), margem);
    if (ImGui::Button(T("Reler do jogo"))) {
        Motor_PedirLista();
    }
    if (g_filtroAplicado != g_filtro || g_soAsLivresAplicado != g_soAsLivres) {
        g_filtroAplicado = g_filtro;
        g_soAsLivresAplicado = g_soAsLivres;
        std::string busca = Minusculas(Aparar(g_filtro));
        g_filtradas.clear();
        for (size_t i = 0; i < g_variaveis.size(); i++) {
            if (g_soAsLivres && g_variaveis[i].protegida) {
                continue;
            }
            if (busca.empty() || g_variaveis[i].busca.find(busca) != std::string::npos) {
                g_filtradas.push_back((int)i);
            }
        }
    }
    MesmaLinhaSeCouber(150.0f * g_escala, margem);
    ImGui::AlignTextToFramePadding();
    ImGui::TextDisabled(T("%d de %d variáveis"), (int)g_filtradas.size(), (int)g_variaveis.size());

    float alturaDoEditor = g_selecionada >= 0 ? ImGui::GetFrameHeightWithSpacing() * 2.0f + 6.0f * g_escala : 0.0f;
    ImGui::PushFont(g_fonteConsole);
    if (ImGui::BeginTable("variaveis", 3, ImGuiTableFlags_ScrollY | ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_Resizable |
                                          ImGuiTableFlags_NoSavedSettings, ImVec2(0, -alturaDoEditor))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn(T("Nome"), ImGuiTableColumnFlags_WidthStretch, 0.48f);
        ImGui::TableSetupColumn(T("Valor"), ImGuiTableColumnFlags_WidthStretch, 0.34f);
        ImGui::TableSetupColumn(T("Tipo"), ImGuiTableColumnFlags_WidthStretch, 0.18f);
        ImGui::TableHeadersRow();
        ImGuiListClipper cortador;
        cortador.Begin((int)g_filtradas.size());
        while (cortador.Step()) {
            for (int linha = cortador.DisplayStart; linha < cortador.DisplayEnd; linha++) {
                int indice = g_filtradas[linha];
                const Variavel& variavel = g_variaveis[indice];
                std::string valor;
                Motor_Valor(variavel, valor, nullptr);
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                if (variavel.protegida) {
                    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyle().Colors[ImGuiCol_TextDisabled]);
                }
                if (ImGui::Selectable(variavel.nome.c_str(), g_selecionada == indice, ImGuiSelectableFlags_SpanAllColumns)) {
                    g_selecionada = indice;
                    strcpy_s(g_valorNovo, valor.size() < sizeof(g_valorNovo) ? valor.c_str() : "");
                }
                ImGui::TableSetColumnIndex(1);
                ImGui::TextUnformatted(valor.c_str());
                ImGui::TableSetColumnIndex(2);
                ImGui::TextUnformatted(variavel.protegida ? T("Protegida") : NomeDoTipo(variavel.tipo));
                if (variavel.protegida) {
                    ImGui::PopStyleColor();
                }
            }
        }
        ImGui::EndTable();
    }
    ImGui::PopFont();

    if (g_selecionada >= 0 && g_selecionada < (int)g_variaveis.size()) {
        const Variavel& variavel = g_variaveis[g_selecionada];
        std::string valor;
        Motor_Valor(variavel, valor, nullptr);
        ImGui::Separator();
        ImGui::AlignTextToFramePadding();
        ImGui::TextColored(COR_DESTAQUE, "%s", variavel.nome.c_str());
        ImGui::SameLine();
        ImGui::TextDisabled(T("%s, agora em %s"), NomeDoTipo(variavel.tipo), valor.c_str());
        ImGui::BeginDisabled(variavel.protegida);
        ImGui::SetNextItemWidth(260.0f * g_escala);
        bool enter;
        {
            ComBorda borda;
            enter = ImGui::InputTextWithHint("##valorNovo", T("Valor novo"), g_valorNovo, sizeof(g_valorNovo), ImGuiInputTextFlags_EnterReturnsTrue);
        }
        ImGui::SameLine();
        if ((ImGui::Button(T("Aplicar")) || enter) && g_valorNovo[0]) {
            std::string linha = variavel.nome + " " + Aparar(g_valorNovo);
            Console_Linha(COR_COMANDO, "> %s", linha.c_str());
            Motor_Enfileirar(linha);
        }
        ImGui::EndDisabled();
        if (variavel.protegida) {
            ImGui::SameLine();
            ImGui::TextDisabled(T("Variável protegida (CHEAT): o jogo só deixa mudar em modo de desenvolvimento."));
        } else {
            ImGui::SameLine();
            ImGui::TextDisabled(T("O resultado aparece na aba Console."));
        }
    }
}

// ---- aba Ajuda ---------------------------------------------------------------------------------------------------
static void Topico(const char* titulo) {
    ImGui::Spacing();
    ImGui::PushFont(g_fonteTitulo);
    ImGui::TextColored(COR_DESTAQUE, "%s", titulo);
    ImGui::PopFont();
}

static void Marcador(const char* texto) {
    ImGui::Bullet();
    ImGui::TextWrapped("%s", texto);
}

static void AbaAjuda() {
    ImGui::BeginChild("ajuda", ImVec2(0, 0), false);
    Topico(T("Abrir e fechar"));
    ImGui::TextWrapped(T("Para abrir e fechar: %s (aspas é a tecla embaixo do Esc). Esc também fecha. Com o console aberto, Shift mais a tecla das aspas escreve as aspas em vez de fechar. Enquanto ele está aberto o jogo não recebe teclado nem mouse."),
                       Entrada_NomeDaTecla());
    ImGui::TextWrapped("%s", T("A seta do mouse: no saguão é a do próprio Windows. Dentro da partida, onde o jogo esconde a seta para o mouse girar a câmera, o console desenha a dele. Para usar sempre a do console, escreva seta_do_mouse = console no arquivo config.txt da pasta ConsoleWarOne."));
    Topico(T("Idioma"));
    ImGui::TextWrapped("%s", T("O idioma da interface se troca no botão com a bandeira, no alto à direita. As respostas do servidor e os nomes dos itens continuam em português."));
    Topico(T("Aba Console"));
    Marcador(T("Nome de uma variável mostra o valor. Exemplo: cl_fov"));
    Marcador(T("Nome e valor muda a variável. Exemplo: cl_fov 80"));
    Marcador(T("Tab completa o nome. Seta para cima e para baixo repetem o que já foi digitado."));
    Marcador(T("procurar texto lista as variáveis que têm o texto no nome. limpar apaga a tela. fechar fecha o console."));
    Marcador(T("Variável protegida o jogo não deixa mudar: o console avisa e o valor fica como estava."));
    Topico(T("Comandos de administrador"));
    ImGui::TextWrapped("%s", T("Vão para o servidor pelo mesmo caminho do chat, e a resposta aparece aqui e no chat. Pode escrever só o nome (pausar) ou do jeito do chat (/remote pausar). Só as contas de administrador podem usar: em outra conta o servidor desconecta quem tentar."));
    Marcador(T("ajuda lista todos; ajuda nome explica um e mostra exemplos."));
    Marcador(T("pausar e soltar: param e soltam os inimigos da partida da sua sala."));
    Marcador(T("item texto: procura um item pelo nome. giveitem apelido item tipo valor: entrega."));
    Marcador(T("premios caixa: os prêmios de uma caixa e a chance de cada um. caixas apelido: a contagem da garantia."));
    Marcador("online, kick, ban, king, observer, funmap, findachievements, giveachievement, screen.");
    Topico(T("Aba Painel"));
    ImGui::TextWrapped("%s", T("Botões, caixas de marcar, barras e listas prontos para usar. Missão, arma, equipamento, caixa e conquista se escolhem numa lista com busca, pelo nome: só o apelido do jogador e os valores (quantidade, prazo) são digitados. Os controles vêm do arquivo abaixo, que você pode editar no Bloco de Notas: as instruções estão no começo dele. Depois de salvar, aperte Recarregar na aba Painel."));
    ImGui::PushStyleColor(ImGuiCol_Text, tema::TextoDeApoio);
    ImGui::TextWrapped("%s", g_painel.caminho.c_str());
    ImGui::PopStyleColor();
    ImGui::TextWrapped("%s", T("Com o arquivo imagens.bin na pasta ConsoleWarOne, a lista mostra a imagem do item, da caixa ou da conquista quando o mouse passa pela linha."));
    Topico(T("Aba Variáveis"));
    ImGui::TextWrapped("%s", T("Todas as variáveis do console do jogo, com o valor de agora. Clique em uma para mudar. As protegidas aparecem apagadas."));
    Topico(T("Estado"));
    Marcador(Tr(Motor_Estado()).c_str());
    Marcador(Formatar(T("%d variáveis lidas do jogo, %d protegidas, %d comandos do jogo"), (int)g_variaveis.size(), Motor_ContarProtegidas(),
                      (int)g_comandosDoJogo.size()).c_str());
    Marcador(T(Entrada_BloqueioDoJogoAtivo() ? "Teclado e mouse do jogo seguros enquanto o console está aberto"
                                             : "Ainda não vi o jogo ler o teclado pelo DirectInput: pode ser que ele receba o que você digita"));
    Marcador(Formatar(T("%d imagens prontas para as listas do painel"), Imagens_Quantas()).c_str());
    Marcador(T("Configuração, painel, dados e registro ficam na pasta ConsoleWarOne, ao lado do executável do jogo"));
    ImGui::PushStyleColor(ImGuiCol_Text, tema::TextoDeApoio);
    ImGui::TextWrapped(T("Console WarOne %s. Ferramenta da equipe: este arquivo não vai para os jogadores."), CONSOLE_VERSAO);
    ImGui::PopStyleColor();
    ImGui::EndChild();
}

// ---- o seletor de idioma -------------------------------------------------------------------------------------------
// As bandeiras são as do flag-icons, já desenhadas em pontos (bandeiras.h). Cada uma vira uma textura na criação
// do console; a memória é gerenciada pelo Direct3D, então elas sobrevivem quando o jogo reinicia o vídeo.
static IDirect3DTexture9* g_bandeiras[IDIOMAS] = { nullptr, nullptr, nullptr, nullptr, nullptr };

static void CriarBandeiras() {
    for (int i = 0; i < IDIOMAS; i++) {
        if (g_bandeiras[i] || FAILED(g_dispositivo->CreateTexture(BANDEIRA_LARGURA, BANDEIRA_ALTURA, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED,
                                                                  &g_bandeiras[i], nullptr))) {
            continue;
        }
        D3DLOCKED_RECT pontos;
        if (SUCCEEDED(g_bandeiras[i]->LockRect(0, &pontos, nullptr, 0))) {
            for (int y = 0; y < BANDEIRA_ALTURA; y++) {
                memcpy((unsigned char*)pontos.pBits + y * pontos.Pitch, BANDEIRAS[i] + y * BANDEIRA_LARGURA * 4, BANDEIRA_LARGURA * 4);
            }
            g_bandeiras[i]->UnlockRect(0);
        }
    }
}

static void DesenharBandeira(int idioma, const ImVec2& canto, const ImVec2& tamanho) {
    ImDrawList* desenho = ImGui::GetWindowDrawList();
    ImVec2 fim(canto.x + tamanho.x, canto.y + tamanho.y);
    if (idioma >= 0 && idioma < IDIOMAS && g_bandeiras[idioma]) {
        desenho->AddImageRounded((ImTextureID)g_bandeiras[idioma], canto, fim, ImVec2(0, 0), ImVec2(1, 1), IM_COL32_WHITE, 2.0f * g_escala);
    }
    desenho->AddRect(canto, fim, ImGui::GetColorU32(tema::BordaDaJanela), 2.0f * g_escala);
}

static void EscolherIdioma(int idioma) {
    if (idioma == g_idioma || idioma < 0 || idioma >= IDIOMAS) {
        return;
    }
    g_idioma = idioma;
    Config_GravarIdioma();
    if (!g_painel.erros.empty()) {
        Painel_Carregar(g_painel);      // os avisos de erro do painel.txt são escritos na hora da leitura
    }
    Console_Linha(COR_OK, "%s: %s", T("Idioma"), Idioma_Nome(idioma));
}

// Roteiro de teste: troca o idioma sem gravar no config.txt.
void Interface_Idioma(const char* codigo) {
    int idioma = Idioma_PeloCodigo(codigo ? codigo : "");
    if (idioma >= 0) {
        g_idioma = idioma;
    }
}

static ImVec2 TamanhoDaBandeira() {
    return ImVec2(26.0f * g_escala, 19.5f * g_escala);
}

static float LarguraDoSeletorDeIdioma(bool soBandeira) {
    float e = g_escala;
    float largura = TamanhoDaBandeira().x + 16.0f * e;
    if (!soBandeira) {
        largura += ImGui::CalcTextSize(Idioma_Nome(g_idioma)).x + ImGui::CalcTextSize(ICON_FA_CHEVRON_DOWN).x + 18.0f * e;
    }
    return largura;
}

static void SeletorDeIdioma(bool soBandeira) {
    float e = g_escala, altura = ImGui::GetFrameHeight(), largura = LarguraDoSeletorDeIdioma(soBandeira);
    ImVec2 bandeira = TamanhoDaBandeira(), canto = ImGui::GetCursorScreenPos();
    if (ImGui::InvisibleButton("idioma", ImVec2(largura, altura))) {
        ImGui::OpenPopup("idiomas");
    }
    bool sobOMouse = ImGui::IsItemHovered(), comFoco = ImGui::IsItemFocused() && ImGui::GetIO().NavVisible;
    Dica(std::string(T("Idioma")) + ": " + Idioma_Nome(g_idioma));
    ImDrawList* desenho = ImGui::GetWindowDrawList();
    ImVec2 fim(canto.x + largura, canto.y + altura);
    if (sobOMouse) {
        desenho->AddRectFilled(canto, fim, ImGui::GetColorU32(tema::FundoElevado), 4.0f * e);
    }
    desenho->AddRect(canto, fim, ImGui::GetColorU32(comFoco ? tema::Foco : tema::BordaDaJanela), 4.0f * e);
    DesenharBandeira(g_idioma, ImVec2(canto.x + 8.0f * e, canto.y + (altura - bandeira.y) * 0.5f), bandeira);
    if (!soBandeira) {
        float y = canto.y + (altura - ImGui::GetFontSize()) * 0.5f, x = canto.x + 8.0f * e + bandeira.x + 8.0f * e;
        desenho->AddText(ImVec2(x, y), ImGui::GetColorU32(tema::Texto), Idioma_Nome(g_idioma));
        desenho->AddText(ImVec2(fim.x - ImGui::CalcTextSize(ICON_FA_CHEVRON_DOWN).x - 8.0f * e, y), ImGui::GetColorU32(tema::TextoDeApoio), ICON_FA_CHEVRON_DOWN);
    }

    // a lista abre embaixo do botão, alinhada pela direita
    ImGui::SetNextWindowPos(ImVec2(fim.x, fim.y + 3.0f * e), ImGuiCond_Always, ImVec2(1.0f, 0.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(6.0f * e, 6.0f * e));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8.0f * e, 2.0f * e));
    if (ImGui::BeginPopup("idiomas")) {
        float larguraDaLinha = 190.0f * e;
        for (int i = 0; i < IDIOMAS; i++) {
            ImGui::PushID(i);
            ImVec2 linha = ImGui::GetCursorScreenPos();
            if (ImGui::Selectable("##idioma", i == g_idioma, 0, ImVec2(larguraDaLinha, altura))) {
                EscolherIdioma(i);
            }
            ImDrawList* lista = ImGui::GetWindowDrawList();
            DesenharBandeira(i, ImVec2(linha.x + 8.0f * e, linha.y + (altura - bandeira.y) * 0.5f), bandeira);
            float y = linha.y + (altura - ImGui::GetFontSize()) * 0.5f;
            lista->AddText(ImVec2(linha.x + 8.0f * e + bandeira.x + 10.0f * e, y), ImGui::GetColorU32(tema::Texto), Idioma_Nome(i));
            if (i == g_idioma) {
                lista->AddText(ImVec2(linha.x + larguraDaLinha - ImGui::CalcTextSize(ICON_FA_CHECK).x - 8.0f * e, y), ImGui::GetColorU32(tema::Destaque), ICON_FA_CHECK);
            }
            ImGui::PopID();
        }
        ImGui::EndPopup();
    }
    ImGui::PopStyleVar(2);
}

// ---- o rodapé de estado -------------------------------------------------------------------------------------------
// Como a barra de estado de um programa de trabalho: cada informação num segmento, com ícone e texto curto. À
// esquerda fica o que diz respeito ao jogo e ao servidor; à direita, os recursos. Na janela estreita os segmentos
// da direita somem primeiro, e o que sumiu continua na dica dos que ficaram.
struct SegmentoDoRodape {
    const char* icone;
    ImVec4 corDoIcone;
    std::string texto;
    std::string dica;
};

static float LarguraDoSegmento(const SegmentoDoRodape& segmento) {
    return ImGui::CalcTextSize(segmento.icone).x + ImGui::CalcTextSize(segmento.texto.c_str()).x + 34.0f * g_escala;
}

static void DesenharSegmento(int numero, const SegmentoDoRodape& segmento, float x, float altura, bool comDivisor) {
    float e = g_escala, largura = LarguraDoSegmento(segmento);
    ImVec2 origem = ImGui::GetWindowPos();
    ImDrawList* desenho = ImGui::GetWindowDrawList();
    float y = origem.y + (altura - ImGui::GetFontSize()) * 0.5f;
    if (comDivisor) {
        desenho->AddLine(ImVec2(origem.x + x, origem.y + 9.0f * e), ImVec2(origem.x + x, origem.y + altura - 9.0f * e),
                         ImGui::GetColorU32(tema::BordaDaJanela));
    }
    float larguraDoIcone = ImGui::CalcTextSize(segmento.icone).x;
    desenho->AddText(ImVec2(origem.x + x + 13.0f * e, y), ImGui::GetColorU32(segmento.corDoIcone), segmento.icone);
    desenho->AddText(ImVec2(origem.x + x + 13.0f * e + larguraDoIcone + 8.0f * e, y), ImGui::GetColorU32(tema::Texto), segmento.texto.c_str());
    // a explicação de cada segmento aparece ao parar o mouse nele
    ImGui::PushID(numero);
    ImGui::SetCursorPos(ImVec2(x, 0.0f));
    ImGui::InvisibleButton("segmento", ImVec2(largura, altura));
    Dica(segmento.dica);
    ImGui::PopID();
}

static void Rodape() {
    float altura = ImGui::GetWindowHeight(), largura = ImGui::GetWindowWidth();
    bool reconhecido = Motor_Reconhecido(), chat = reconhecido && Motor_ChatPronto();
    int controles = 0;
    for (size_t s = 0; s < g_painel.secoes.size(); s++) {
        controles += (int)g_painel.secoes[s].controles.size();
    }
    int livres = Vigia_LivresMb(), estado = Vigia_Estado();
    char texto[160];

    std::vector<SegmentoDoRodape> esquerda, direita;
    SegmentoDoRodape jogo = { reconhecido ? ICON_FA_CIRCLE_CHECK : ICON_FA_CIRCLE_XMARK, reconhecido ? tema::Feito : tema::Erro,
                              reconhecido ? T("Jogo reconhecido") : T("Jogo não reconhecido"),
                              reconhecido ? T("O console reconheceu esta versão do jogo e lê as variáveis dele.")
                                          : T("Este console serve ao cliente 1.11700.452.21500. Nada é enviado a um jogo que ele não reconhece.") };
    esquerda.push_back(jogo);
    SegmentoDoRodape administrador = { ICON_FA_USER_SHIELD, chat ? tema::Feito : tema::Aviso,
                                       chat ? T("Comandos de administrador prontos") : T("Comandos de administrador indisponíveis"),
                                       T("Os comandos vão para o servidor pelo mesmo caminho do chat. Só as contas de administrador podem usar.") };
    esquerda.push_back(administrador);

    _snprintf_s(texto, sizeof(texto), _TRUNCATE, T("Memória livre: %d,%d GB"), livres / 1000, (livres % 1000) / 100);
    SegmentoDoRodape memoria = { ICON_FA_MEMORY, estado == MEMORIA_CRITICA ? tema::Erro : (estado == MEMORIA_BAIXA ? tema::Aviso : tema::TextoDeApoio), texto,
                                 T("Memória que o Windows ainda tem para entregar. Quando ela acaba, o jogo fecha sozinho: o console avisa antes.") };
    direita.push_back(memoria);
    _snprintf_s(texto, sizeof(texto), _TRUNCATE, T("Painel: %d grupos, %d controles"), (int)g_painel.secoes.size(), controles);
    SegmentoDoRodape painel = { ICON_FA_SLIDERS, tema::TextoDeApoio, texto, Formatar(T("Lido de %s"), g_painel.caminho.c_str()) };
    direita.push_back(painel);

    // o que não cabe sai da direita para a esquerda: primeiro o resumo do painel, depois a memória, depois o administrador
    float ocupado = 0.0f;
    for (size_t i = 0; i < esquerda.size(); i++) ocupado += LarguraDoSegmento(esquerda[i]);
    for (size_t i = 0; i < direita.size(); i++) ocupado += LarguraDoSegmento(direita[i]);
    while (!direita.empty() && ocupado > largura) {
        ocupado -= LarguraDoSegmento(direita.back());
        direita.pop_back();
    }
    while (esquerda.size() > 1 && ocupado > largura) {
        ocupado -= LarguraDoSegmento(esquerda.back());
        esquerda.pop_back();
    }

    float x = 0.0f;
    int numero = 0;
    for (size_t i = 0; i < esquerda.size(); i++) {
        DesenharSegmento(numero++, esquerda[i], x, altura, i > 0);
        x += LarguraDoSegmento(esquerda[i]);
    }
    float daDireita = 0.0f;
    for (size_t i = 0; i < direita.size(); i++) daDireita += LarguraDoSegmento(direita[i]);
    x = largura - daDireita;
    for (size_t i = 0; i < direita.size(); i++) {
        DesenharSegmento(numero++, direita[i], x, altura, true);
        x += LarguraDoSegmento(direita[i]);
    }
}

// ---- a janela --------------------------------------------------------------------------------------------------
// O aviso das teclas aparece no alto da tela quando o jogo abre e some sozinho; o tempo vem da configuração.
static DWORD DuracaoDoAviso() {
    return (DWORD)(g_config.avisoSegundos * 1000.0f);
}

void Interface_Desenhar(float largura, float altura) {
    AtualizarListas();

    if (!g_aberto) {
        float topo = 14.0f * g_escala;
        // aviso de que o console está carregado, nos primeiros segundos
        DWORD passado = GetTickCount() - g_iniciadoEm, duracao = DuracaoDoAviso();
        if (passado < duracao) {
            float alfa = duracao - passado < 1200 ? (duracao - passado) / 1200.0f : 1.0f;
            // no alto e no meio: os cantos costumam ter o contador de quadros ou o aviso de outro programa
            ImGui::SetNextWindowPos(ImVec2(largura * 0.5f, topo), ImGuiCond_Always, ImVec2(0.5f, 0.0f));
            ImGui::SetNextWindowBgAlpha(0.80f * alfa);
            ImGui::PushStyleVar(ImGuiStyleVar_Alpha, alfa);
            ImGui::PushStyleColor(ImGuiCol_Border, tema::BordaDaJanela);
            ImGui::Begin("##aviso", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_AlwaysAutoResize |
                                             ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav);
            ImGui::PopStyleColor();
            ImGui::TextColored(COR_DESTAQUE, ICON_FA_TERMINAL "  Console WarOne");
            ImGui::SameLine();
            ImGui::Text(T("Aperte %s para abrir"), Entrada_NomeDaTecla());
            topo += ImGui::GetWindowHeight() + 6.0f * g_escala;
            ImGui::End();
            ImGui::PopStyleVar();
        }
        // aviso de memória: aparece quando o Windows está quase sem memória para entregar e some sozinho
        float opacidade = 1.0f;
        char memoria[256];
        if (Vigia_AvisoNaTela(&opacidade) && Vigia_Texto(memoria, sizeof(memoria))) {
            ImGui::SetNextWindowPos(ImVec2(largura * 0.5f, topo), ImGuiCond_Always, ImVec2(0.5f, 0.0f));
            ImGui::SetNextWindowBgAlpha(0.88f * opacidade);
            ImGui::PushStyleVar(ImGuiStyleVar_Alpha, opacidade);
            ImGui::PushStyleColor(ImGuiCol_Border, Vigia_Estado() == MEMORIA_CRITICA ? tema::Erro : tema::Aviso);
            ImGui::Begin("##memoria", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_AlwaysAutoResize |
                                               ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav);
            ImGui::PopStyleColor();
            ImGui::TextColored(Vigia_Estado() == MEMORIA_CRITICA ? tema::Erro : tema::Aviso, ICON_FA_MEMORY "  %s", memoria);
            ImGui::End();
            ImGui::PopStyleVar();
        }
        return;
    }

    float larguraDaJanela = largura * 0.74f, alturaDaJanela = altura * 0.64f;
    if (larguraDaJanela < 1000.0f * g_escala) larguraDaJanela = 1000.0f * g_escala;
    if (larguraDaJanela > largura - 24.0f) larguraDaJanela = largura - 24.0f;
    if (alturaDaJanela < 420.0f * g_escala) alturaDaJanela = 420.0f * g_escala;
    if (alturaDaJanela > altura - 24.0f) alturaDaJanela = altura - 24.0f;
    ImGui::SetNextWindowPos(ImVec2((largura - larguraDaJanela) * 0.5f, 12.0f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(larguraDaJanela, alturaDaJanela), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSizeConstraints(ImVec2(430.0f * g_escala, 300.0f * g_escala), ImVec2(largura, altura));
    ImGui::SetNextWindowBgAlpha(g_config.opacidade);
    if (g_tamanhoPedido.x > 0.0f) {
        ImGui::SetNextWindowSize(g_tamanhoPedido, ImGuiCond_Always);
        g_tamanhoPedido = ImVec2(0.0f, 0.0f);
    }

    // A letra do título é posta antes de abrir a janela e tirada só depois de fechá-la; a do conteúdo entra e sai
    // dentro da janela. Cada janela tem a própria pilha de letras, e tirar numa o que foi posto em outra deixa o
    // texto sem a folha de letras (ele vira retângulo cheio).
    // A janela não tem margem própria: a faixa das abas, o trilho do painel e o rodapé vão de borda a borda, e
    // cada parte de dentro põe a margem que precisa.
    float e = g_escala;
    bool continuarAberto = true;
    ImGui::PushFont(g_fonteTitulo);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
    ImGui::PushStyleColor(ImGuiCol_Border, tema::BordaDaJanela);
    bool visivel = ImGui::Begin(ICON_FA_TERMINAL "  Console WarOne   " CONSOLE_VERSAO "###ConsoleWarOne", &continuarAberto,
                                ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollbar |
                                ImGuiWindowFlags_NoScrollWithMouse);
    ImGui::PopStyleColor();
    ImGui::PopStyleVar();
    ImGui::PushFont(g_fonteInterface);
    if (visivel) {
        static int abaAtual = 0;
        ImVec4 superficie = ComOpacidade(tema::FundoSuperficie, g_config.opacidade);
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 0.0f));

        // ---- a faixa das abas
        ImGui::PushStyleColor(ImGuiCol_ChildBg, superficie);
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.0f * e, 4.0f * e));
        ImGui::BeginChild("faixa", ImVec2(0.0f, tema::AlturaDaFaixaDeAbas * e), false,
                          ImGuiWindowFlags_AlwaysUseWindowPadding | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8.0f * e, 8.0f * e));
        // o seletor de idioma fica no fim da faixa, à direita; na janela estreita, só com a bandeira
        bool soBandeira = ImGui::GetWindowWidth() < 720.0f * e;
        float larguraDoIdioma = LarguraDoSeletorDeIdioma(soBandeira);
        ImGui::BeginChild("abas", ImVec2(-(larguraDoIdioma + 8.0f * e), 0.0f), false, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(14.0f * e, 7.0f * e));
        if (ImGui::BeginTabBar("abas", ImGuiTabBarFlags_NoTooltip)) {
            static const char* const icones[4] = { ICON_FA_TERMINAL, ICON_FA_SLIDERS, ICON_FA_TABLE_LIST, ICON_FA_CIRCLE_QUESTION };
            static const char* const nomes[4] = { "Console", "Painel", "Variáveis", "Ajuda" };
            static const char* const marcas[4] = { "###console", "###painel", "###variaveis", "###ajuda" };
            // no uso normal nenhuma aba é forçada; o roteiro de teste pede uma por alguns quadros
            int forcada = g_quadrosDaAbaPedida > 0 ? g_abaPedida : -1;
            if (g_quadrosDaAbaPedida > 0) {
                g_quadrosDaAbaPedida--;
            }
            int escolhida = abaAtual;
            for (int i = 0; i < 4; i++) {
                // a aba que não está aberta fica na cor de apoio; a aberta, no texto claro com um sublinhado âmbar
                ImGui::PushStyleColor(ImGuiCol_Text, i == abaAtual ? tema::Texto : tema::TextoDeApoio);
                bool aberta = ImGui::BeginTabItem((ComIcone(icones[i], T(nomes[i])) + marcas[i]).c_str(), nullptr,
                                                  forcada == i ? ImGuiTabItemFlags_SetSelected : 0);
                ImGui::PopStyleColor();
                if (aberta) {
                    escolhida = i;
                    ImVec2 de = ImGui::GetItemRectMin(), ate = ImGui::GetItemRectMax();
                    ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(de.x + 4.0f * e, ate.y - 2.0f * e), ImVec2(ate.x - 4.0f * e, ate.y),
                                                              ImGui::GetColorU32(tema::Destaque));
                    ImGui::EndTabItem();
                }
            }
            abaAtual = escolhida;
            ImGui::EndTabBar();
        }
        ImGui::PopStyleVar();
        ImGui::EndChild();
        ImGui::SameLine();
        SeletorDeIdioma(soBandeira);
        ImGui::PopStyleVar();
        ImGui::EndChild();
        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor();

        // ---- avisos que valem para as quatro abas
        char memoria[256];
        bool semJogo = !Motor_Reconhecido(), poucaMemoria = Vigia_Texto(memoria, sizeof(memoria));
        if (semJogo || poucaMemoria) {
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(12.0f * e, 6.0f * e));
            float linhas = (semJogo ? 1.0f : 0.0f) + (poucaMemoria ? 1.0f : 0.0f);
            ImGui::BeginChild("avisos", ImVec2(0.0f, ImGui::GetTextLineHeightWithSpacing() * linhas + 12.0f * e), false,
                              ImGuiWindowFlags_AlwaysUseWindowPadding | ImGuiWindowFlags_NoScrollbar);
            if (semJogo) {
                ImGui::TextColored(tema::Aviso, "%s", ComIcone(ICON_FA_TRIANGLE_EXCLAMATION, T("Não reconheci este jogo. O console serve ao cliente 1.11700.452.21500.")).c_str());
            }
            if (poucaMemoria) {
                ImGui::TextColored(Vigia_Estado() == MEMORIA_CRITICA ? tema::Erro : tema::Aviso, ICON_FA_MEMORY "  %s", memoria);
            }
            ImGui::EndChild();
            ImGui::PopStyleVar();
        }

        // ---- o corpo: a aba escolhida. O painel não tem margem, porque o trilho dele encosta na borda.
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8.0f * e, 8.0f * e));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, abaAtual == 1 ? ImVec2(0.0f, 0.0f) : ImVec2(12.0f * e, 10.0f * e));
        ImGui::BeginChild("corpo", ImVec2(0.0f, -tema::AlturaDoRodape * e), false,
                          ImGuiWindowFlags_AlwaysUseWindowPadding | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        ImGui::PopStyleVar();
        switch (abaAtual) {
            case 0: AbaConsole(); break;
            case 1: AbaPainel(); break;
            case 2: AbaVariaveis(); break;
            default: AbaAjuda(); break;
        }
        ImGui::EndChild();
        ImGui::PopStyleVar();

        // ---- o rodapé de estado, sempre no mesmo lugar
        {
            ImVec2 canto = ImGui::GetCursorScreenPos();
            ImVec2 fim(ImGui::GetWindowPos().x + ImGui::GetWindowWidth(), ImGui::GetWindowPos().y + ImGui::GetWindowHeight());
            ImGui::GetWindowDrawList()->AddRectFilled(canto, fim, ImGui::GetColorU32(superficie), ImGui::GetStyle().WindowRounding,
                                                      ImDrawFlags_RoundCornersBottom);
            ImGui::GetWindowDrawList()->AddLine(canto, ImVec2(fim.x, canto.y), ImGui::GetColorU32(tema::BordaDaJanela));
        }
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
        ImGui::BeginChild("rodape", ImVec2(0.0f, 0.0f), false, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        Rodape();
        ImGui::EndChild();
        ImGui::PopStyleVar();

        ImGui::PopStyleVar();       // o espaçamento zero entre as partes da janela
    }
    ImGui::PopFont();
    ImGui::End();
    ImGui::PopFont();
    if (!continuarAberto) {
        g_aberto = false;
    }
}

// ---- ligação com o Direct3D ------------------------------------------------------------------------------------------
static HWND JanelaDo(IDirect3DDevice9* dispositivo) {
    D3DDEVICE_CREATION_PARAMETERS criacao;
    memset(&criacao, 0, sizeof(criacao));
    HWND janela = nullptr;
    if (SUCCEEDED(dispositivo->GetCreationParameters(&criacao))) {
        janela = criacao.hFocusWindow;
    }
    IDirect3DSwapChain9* cadeia = nullptr;
    if (SUCCEEDED(dispositivo->GetSwapChain(0, &cadeia)) && cadeia) {
        D3DPRESENT_PARAMETERS parametros;
        memset(&parametros, 0, sizeof(parametros));
        if (SUCCEEDED(cadeia->GetPresentParameters(&parametros)) && parametros.hDeviceWindow) {
            janela = parametros.hDeviceWindow;
        }
        cadeia->Release();
    }
    return janela;
}

void Quadro(IDirect3DDevice9* dispositivo) {
    if (g_falhou) {
        return;
    }
    if (!g_iniciado) {
        HWND janela = JanelaDo(dispositivo);
        if (!janela || !IsWindowVisible(janela)) {
            return;         // dispositivo de consulta ou janela ainda escondida: espera o de verdade
        }
        if (!Interface_Iniciar(dispositivo, janela)) {
            g_falhou = true;
            Registrar("ERRO: o console nao iniciou; o jogo segue sem ele");
            return;
        }
        g_iniciado = true;
    }
    if (dispositivo != g_dispositivo) {
        return;
    }

    Roteiro_Quadro();
    bool aberto = Entrada_Quadro();
    Motor_Quadro();
    Vigia_Quadro();
    if (!aberto && GetTickCount() - g_iniciadoEm >= DuracaoDoAviso() && !Roteiro_Ativo() && !Vigia_AvisoNaTela(nullptr)) {
        return;             // fechado e sem aviso: nada a desenhar, custo zero para o jogo
    }

    IDirect3DSurface9* fundo = nullptr;
    if (FAILED(dispositivo->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &fundo)) || !fundo) {
        return;
    }
    D3DSURFACE_DESC descricao;
    fundo->GetDesc(&descricao);
    float largura = (float)descricao.Width, altura = (float)descricao.Height;
    RECT cliente = { 0, 0, 0, 0 };
    GetClientRect(g_janela, &cliente);
    float escalaX = cliente.right > 0 ? largura / (float)cliente.right : 1.0f;
    float escalaY = cliente.bottom > 0 ? altura / (float)cliente.bottom : 1.0f;

    ImGuiIO& io = ImGui::GetIO();
    ImGui_ImplDX9_NewFrame();
    ImGui_ImplWin32_NewFrame();
    io.DisplaySize = ImVec2(largura, altura);
    g_escalaDaJanelaX = escalaX;
    g_escalaDaJanelaY = escalaY;
    io.MouseDrawCursor = aberto && Entrada_Mouse(escalaX, escalaY);
    ImGui::NewFrame();
    Interface_Desenhar(largura, altura);
    if (aberto) {
        Entrada_FormaDaSeta((int)ImGui::GetMouseCursor());
    }
    ImGui::EndFrame();
    ImGui::Render();

    // O quadro do jogo está pronto: guarda o estado do dispositivo, desenha por cima e devolve tudo como estava.
    IDirect3DStateBlock9* estado = nullptr;
    if (FAILED(dispositivo->CreateStateBlock(D3DSBT_ALL, &estado))) {
        estado = nullptr;
    }
    IDirect3DSurface9* alvos[4] = { nullptr, nullptr, nullptr, nullptr };
    for (DWORD i = 0; i < 4; i++) {
        if (FAILED(dispositivo->GetRenderTarget(i, &alvos[i]))) {
            alvos[i] = nullptr;
        }
    }
    IDirect3DSurface9* profundidade = nullptr;
    if (FAILED(dispositivo->GetDepthStencilSurface(&profundidade))) {
        profundidade = nullptr;
    }
    dispositivo->SetRenderTarget(0, fundo);
    for (DWORD i = 1; i < 4; i++) {
        if (alvos[i]) {
            dispositivo->SetRenderTarget(i, nullptr);
        }
    }
    dispositivo->SetDepthStencilSurface(nullptr);
    dispositivo->SetRenderState(D3DRS_SRGBWRITEENABLE, FALSE);
    dispositivo->SetRenderState(D3DRS_COLORWRITEENABLE, 0x0000000F);
    dispositivo->SetSamplerState(0, D3DSAMP_SRGBTEXTURE, FALSE);
    dispositivo->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    dispositivo->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);

    bool cena = SUCCEEDED(dispositivo->BeginScene());
    ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
    if (cena) {
        dispositivo->EndScene();
    }
    Roteiro_Foto(dispositivo, fundo);       // só grava alguma coisa durante o roteiro de teste

    for (DWORD i = 0; i < 4; i++) {
        if (alvos[i]) {
            dispositivo->SetRenderTarget(i, alvos[i]);
            alvos[i]->Release();
        }
    }
    dispositivo->SetDepthStencilSurface(profundidade);
    if (profundidade) {
        profundidade->Release();
    }
    if (estado) {
        estado->Apply();
        estado->Release();
    }
    fundo->Release();
}

void AntesDoReset(IDirect3DDevice9* dispositivo) {
    if (g_iniciado && dispositivo == g_dispositivo) {
        ImGui_ImplDX9_InvalidateDeviceObjects();
    }
}

void DepoisDoReset(IDirect3DDevice9* dispositivo, HRESULT resultado) {
    if (g_iniciado && dispositivo == g_dispositivo) {
        if (SUCCEEDED(resultado)) {
            ImGui_ImplDX9_CreateDeviceObjects();
        } else {
            Registrar("aviso: o reinicio do dispositivo falhou (0x%08lx)", (unsigned long)resultado);
        }
    }
}
