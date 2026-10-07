// O que aparece na tela: a janela do console com as abas Console, Painel, Variáveis e Ajuda.
#include "comum.h"

#include "imgui.h"
#include "imgui_impl_dx9.h"
#include "imgui_impl_win32.h"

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

// Cores: fundo de ardósia escura e um âmbar de destaque.
static const ImVec4 COR_DESTAQUE(0.96f, 0.62f, 0.14f, 1.00f);
static const ImVec4 CORES_DAS_LINHAS[] = {
    ImVec4(0.86f, 0.88f, 0.90f, 1.00f),     // normal
    ImVec4(0.96f, 0.62f, 0.14f, 1.00f),     // o que foi digitado
    ImVec4(0.55f, 0.82f, 0.98f, 1.00f),     // resposta do servidor
    ImVec4(0.98f, 0.45f, 0.42f, 1.00f),     // erro
    ImVec4(0.98f, 0.83f, 0.40f, 1.00f),     // aviso
    ImVec4(0.52f, 0.88f, 0.56f, 1.00f),     // feito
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
    estilo.GrabRounding = 4.0f;
    estilo.TabRounding = 4.0f;
    estilo.ScrollbarRounding = 6.0f;
    estilo.WindowPadding = ImVec2(12, 10);
    estilo.FramePadding = ImVec2(8, 5);
    estilo.ItemSpacing = ImVec2(8, 7);
    estilo.ItemInnerSpacing = ImVec2(6, 5);
    estilo.ScrollbarSize = 13.0f;
    estilo.WindowBorderSize = 1.0f;
    estilo.FrameBorderSize = 0.0f;
    estilo.WindowTitleAlign = ImVec2(0.0f, 0.5f);
    estilo.ScaleAllSizes(g_escala);
    // O ajuste acima arredonda para baixo o tamanho da seta desenhada pelo console: com a escala menor que 1
    // (tela com menos de 1000 pontos de altura) ele virava zero, e a seta sumia. Ela nunca fica menor que o normal.
    estilo.MouseCursorScale = g_escala < 1.0f ? 1.0f : g_escala;

    ImVec4* c = estilo.Colors;
    const ImVec4 fundo(0.075f, 0.085f, 0.105f, 1.00f);
    const ImVec4 painel(0.105f, 0.120f, 0.150f, 1.00f);
    const ImVec4 campo(0.150f, 0.170f, 0.210f, 1.00f);
    const ImVec4 campoVivo(0.200f, 0.225f, 0.275f, 1.00f);
    c[ImGuiCol_Text] = ImVec4(0.90f, 0.92f, 0.94f, 1.00f);
    c[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.54f, 0.60f, 1.00f);
    c[ImGuiCol_WindowBg] = fundo;
    c[ImGuiCol_ChildBg] = ImVec4(0.055f, 0.062f, 0.078f, 1.00f);
    c[ImGuiCol_PopupBg] = ImVec4(0.090f, 0.100f, 0.125f, 0.98f);
    c[ImGuiCol_Border] = ImVec4(0.24f, 0.27f, 0.33f, 1.00f);
    c[ImGuiCol_FrameBg] = campo;
    c[ImGuiCol_FrameBgHovered] = campoVivo;
    c[ImGuiCol_FrameBgActive] = ImVec4(0.25f, 0.28f, 0.34f, 1.00f);
    c[ImGuiCol_TitleBg] = painel;
    c[ImGuiCol_TitleBgActive] = painel;
    c[ImGuiCol_TitleBgCollapsed] = painel;
    c[ImGuiCol_ScrollbarBg] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_ScrollbarGrab] = ImVec4(0.26f, 0.29f, 0.35f, 1.00f);
    c[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.34f, 0.38f, 0.45f, 1.00f);
    c[ImGuiCol_ScrollbarGrabActive] = COR_DESTAQUE;
    c[ImGuiCol_CheckMark] = COR_DESTAQUE;
    c[ImGuiCol_SliderGrab] = COR_DESTAQUE;
    c[ImGuiCol_SliderGrabActive] = ImVec4(1.00f, 0.74f, 0.30f, 1.00f);
    c[ImGuiCol_Button] = ImVec4(0.19f, 0.22f, 0.27f, 1.00f);
    c[ImGuiCol_ButtonHovered] = ImVec4(0.82f, 0.52f, 0.12f, 1.00f);
    c[ImGuiCol_ButtonActive] = COR_DESTAQUE;
    c[ImGuiCol_Header] = ImVec4(0.17f, 0.20f, 0.25f, 1.00f);
    c[ImGuiCol_HeaderHovered] = ImVec4(0.25f, 0.29f, 0.36f, 1.00f);
    c[ImGuiCol_HeaderActive] = ImVec4(0.30f, 0.34f, 0.42f, 1.00f);
    c[ImGuiCol_Separator] = ImVec4(0.22f, 0.25f, 0.31f, 1.00f);
    c[ImGuiCol_ResizeGrip] = ImVec4(0.26f, 0.29f, 0.35f, 0.60f);
    c[ImGuiCol_ResizeGripHovered] = COR_DESTAQUE;
    c[ImGuiCol_ResizeGripActive] = COR_DESTAQUE;
    c[ImGuiCol_Tab] = ImVec4(0.13f, 0.15f, 0.19f, 1.00f);
    c[ImGuiCol_TabHovered] = ImVec4(0.82f, 0.52f, 0.12f, 1.00f);
    c[ImGuiCol_TabActive] = ImVec4(0.70f, 0.44f, 0.10f, 1.00f);
    c[ImGuiCol_TabUnfocused] = c[ImGuiCol_Tab];
    c[ImGuiCol_TabUnfocusedActive] = c[ImGuiCol_TabActive];
    c[ImGuiCol_TableHeaderBg] = painel;
    c[ImGuiCol_TableBorderStrong] = ImVec4(0.22f, 0.25f, 0.31f, 1.00f);
    c[ImGuiCol_TableBorderLight] = ImVec4(0.16f, 0.18f, 0.23f, 1.00f);
    c[ImGuiCol_TableRowBgAlt] = ImVec4(1.00f, 1.00f, 1.00f, 0.025f);
    c[ImGuiCol_TextSelectedBg] = ImVec4(0.96f, 0.62f, 0.14f, 0.35f);
    c[ImGuiCol_NavHighlight] = COR_DESTAQUE;
}

static void CarregarFontes() {
    ImGuiIO& io = ImGui::GetIO();
    char pasta[MAX_PATH] = { 0 };
    GetWindowsDirectoryA(pasta, MAX_PATH);
    std::string fontes = std::string(pasta) + "\\Fonts\\";
    const ImWchar* letras = io.Fonts->GetGlyphRangesDefault();      // latim básico e acentos do português
    std::string interfaceTtf = fontes + "segoeui.ttf", negritoTtf = fontes + "segoeuib.ttf", consoleTtf = fontes + "consola.ttf";
    if (ArquivoExiste(interfaceTtf)) {
        g_fonteInterface = io.Fonts->AddFontFromFileTTF(interfaceTtf.c_str(), 18.5f * g_escala, nullptr, letras);
    }
    if (!g_fonteInterface) {
        g_fonteInterface = io.Fonts->AddFontDefault();
    }
    if (ArquivoExiste(consoleTtf)) {
        g_fonteConsole = io.Fonts->AddFontFromFileTTF(consoleTtf.c_str(), 15.5f * g_escala, nullptr, letras);
    }
    if (ArquivoExiste(negritoTtf)) {
        g_fonteTitulo = io.Fonts->AddFontFromFileTTF(negritoTtf.c_str(), 20.0f * g_escala, nullptr, letras);
    }
    if (!g_fonteConsole) g_fonteConsole = g_fonteInterface;
    if (!g_fonteTitulo) g_fonteTitulo = g_fonteInterface;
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
    if (!Entrada_Instalar(janela)) {
        return false;
    }
    Dados_Carregar();
    Painel_Carregar(g_painel);
    g_painelCarregado = true;
    g_iniciadoEm = GetTickCount();
    Vigia_Iniciar();
    Console_Linha(COR_COMANDO, "Console WarOne %s", CONSOLE_VERSAO);
    Console_Linha(COR_NORMAL, "Digite o nome de uma variável para ver o valor, ou nome e valor para mudar. Exemplo: cl_fov 80");
    Console_Linha(COR_NORMAL, "Comandos de administrador vão para o servidor. Exemplos: pausar, soltar, item gold, ajuda");
    Console_Linha(COR_NORMAL, "Tab completa o nome. Seta para cima repete o que já foi digitado. Esc ou %s fecha.", Entrada_NomeDaTecla());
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
        Console_Linha(COR_AVISO, "Uso: procurar texto. Exemplo: procurar fov");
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
            Console_Linha(COR_NORMAL, "  %s = %s%s", g_variaveis[i].nome.c_str(), valor.c_str(), g_variaveis[i].protegida ? "   (protegida)" : "");
        }
    }
    if (achadas == 0) {
        Console_Linha(COR_AVISO, "Nenhuma variável do jogo tem %s no nome.", busca.c_str());
    } else if (achadas > 40) {
        Console_Linha(COR_AVISO, "%d variáveis têm %s no nome; mostrei 40. A aba Variáveis mostra todas.", achadas, busca.c_str());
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

static void AbaConsole() {
    float alturaDaEntrada = ImGui::GetFrameHeightWithSpacing() + 4.0f * g_escala;
    ImGui::PushFont(g_fonteConsole);
    ImGui::BeginChild("linhas", ImVec2(0, -alturaDaEntrada), true, ImGuiWindowFlags_HorizontalScrollbar);
    EnterCriticalSection(&g_trava.secao);
    ImGuiListClipper cortador;
    cortador.Begin((int)g_linhas.size());
    while (cortador.Step()) {
        for (int i = cortador.DisplayStart; i < cortador.DisplayEnd; i++) {
            ImGui::PushStyleColor(ImGuiCol_Text, CORES_DAS_LINHAS[g_linhas[i].cor]);
            ImGui::TextUnformatted(g_linhas[i].texto.c_str());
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
    ImGui::TextUnformatted(">");
    ImGui::PopStyleColor();
    ImGui::SameLine();
    float larguraDoBotao = ImGui::CalcTextSize("Enviar").x + ImGui::GetStyle().FramePadding.x * 2.0f;
    ImGui::SetNextItemWidth(-(larguraDoBotao + ImGui::GetStyle().ItemSpacing.x));
    if (g_focarEntrada) {
        ImGui::SetKeyboardFocusHere();
        g_focarEntrada = false;
    }
    ImVec2 cantoDaEntrada = ImGui::GetCursorScreenPos();
    bool enviar = ImGui::InputTextWithHint("##entrada", "variável, comando do jogo ou comando de administrador", g_entrada, sizeof(g_entrada),
                                           ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_CallbackCompletion | ImGuiInputTextFlags_CallbackHistory,
                                           AoEditarEntrada);
    float larguraDaEntrada = ImGui::GetItemRectSize().x;
    ImGui::SameLine();
    enviar = ImGui::Button("Enviar") || enviar;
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
        for (size_t i = 0; i < g_sugestoes.size(); i++) {
            const Variavel* variavel = AcharVariavel(g_sugestoes[i]);
            if (variavel) {
                std::string valor;
                Motor_Valor(*variavel, valor, nullptr);
                ImGui::TextUnformatted(variavel->nome.c_str());
                ImGui::SameLine();
                ImGui::TextDisabled("= %s%s", valor.c_str(), variavel->protegida ? "   (protegida)" : "");
            } else {
                ImGui::TextUnformatted(g_sugestoes[i].c_str());
                ImGui::SameLine();
                bool administrador = false;
                for (int k = 0; COMANDOS_DE_ADMINISTRADOR[k]; k++) {
                    administrador = administrador || g_sugestoes[i] == COMANDOS_DE_ADMINISTRADOR[k];
                }
                ImGui::TextDisabled(administrador ? "comando de administrador" : "comando");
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
    char texto[128];
    strcpy_s(texto, campo.valor.size() < sizeof(texto) ? campo.valor.c_str() : "");
    ImGui::SetNextItemWidth(largura);
    if (ImGui::InputTextWithHint("##texto", campo.rotulo.c_str(), texto, sizeof(texto))) {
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

// Lista de escolha de um botão. As opções vêm do arquivo de dados (itens, caixas, conquistas), do servidor
// (missões) ou da própria linha do painel. As listas grandes têm um campo de busca em cima.
static void CampoDeEscolha(Controle& controle, Campo& campo, float largura) {
    if (campo.lista == LISTA_MISSOES && campo.tipo == CAMPO_DADOS) {
        AcertarMissaoEscolhida(campo);
    }
    bool semEscolha = campo.valor.empty();
    std::string previa = semEscolha ? campo.rotulo : campo.mostrado;
    ImGui::SetNextItemWidth(largura);
    ImGui::SetNextWindowSizeConstraints(ImVec2(440.0f * g_escala, 0.0f), ImVec2(900.0f * g_escala, 420.0f * g_escala));
    if (semEscolha) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyle().Colors[ImGuiCol_TextDisabled]);
    }
    bool aberta = ImGui::BeginCombo("##escolha", previa.c_str(), ImGuiComboFlags_HeightLargest);
    if (semEscolha) {
        ImGui::PopStyleColor();
    }
    if (!aberta) {
        return;
    }

    if (campo.tipo == CAMPO_OPCOES) {
        for (size_t i = 0; i < campo.opcoes.size(); i++) {
            if (ImGui::Selectable(campo.opcoes[i].rotulo.c_str(), campo.opcoes[i].valor == campo.valor)) {
                campo.valor = campo.opcoes[i].valor;
                campo.mostrado = campo.opcoes[i].rotulo;
            }
        }
    } else if (campo.lista == LISTA_MISSOES) {
        // ao abrir a lista, pede ao servidor se ainda não tem nenhuma ou se a que está aqui tem mais de meio minuto
        if (ImGui::IsWindowAppearing() && (!g_missoesPedidasEm || GetTickCount() - g_missoesPedidasEm > 30000)) {
            PedirMissoes();
        }
        if (ImGui::Button("Atualizar a lista")) {
            PedirMissoes();
        }
        ImGui::SameLine();
        ImGui::TextDisabled("as missões de agora, vindas do servidor");
        if (g_missoes.empty()) {
            bool esperando = g_missoesPedidasEm && GetTickCount() - g_missoesPedidasEm < 4000;
            ImGui::TextWrapped("%s", esperando ? "Pedindo a lista ao servidor..."
                                               : "O servidor não mandou a lista. É preciso estar no saguão do jogo com a conta de administrador.");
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
            ImGui::TextWrapped("Lista vazia: falta o arquivo dados.txt na pasta ConsoleWarOne. Reinstale o console.");
        } else {
            if (ImGui::IsWindowAppearing()) {
                ImGui::SetKeyboardFocusHere();
            }
            ImGui::SetNextItemWidth(-1.0f);
            ImGui::InputTextWithHint("##filtro", "digite para procurar", campo.filtro, sizeof(campo.filtro));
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
            ImGui::TextDisabled("%d de %d", (int)visiveis.size(), (int)dados.size());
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

static void DesenharEntrega(Controle& controle) {
    Campo& apelido = controle.campos[0];
    Campo& item = controle.campos[1];
    Campo& forma = controle.campos[2];
    Campo& valor = controle.campos[3];

    ImGui::PushID(0);
    CampoDeTexto(apelido, 130.0f * g_escala);
    ImGui::PopID();
    ImGui::SameLine();
    ImGui::PushID(1);
    CampoDeEscolha(controle, item, 250.0f * g_escala);
    ImGui::PopID();
    ImGui::SameLine();
    ImGui::PushID(2);
    CampoDeEscolha(controle, forma, 200.0f * g_escala);
    ImGui::PopID();
    bool precisaDeValor = forma.valor == "e" || forma.valor == "q";
    if (precisaDeValor) {
        // só o prazo e a quantidade pedem um valor; nas formas definitivas o comando leva zero
        valor.rotulo = forma.valor == "e" ? "prazo: 7d, 12h, 1m" : "quantidade";
        if (valor.valor == "0") {
            valor.valor.clear();
        }
        ImGui::SameLine();
        ImGui::PushID(3);
        CampoDeTexto(valor, 130.0f * g_escala);
        ImGui::PopID();
    }
    std::string quem = Aparar(apelido.valor), quanto = precisaDeValor ? Aparar(valor.valor) : "0";
    bool completo = !quem.empty() && !item.valor.empty() && !forma.valor.empty() && !quanto.empty();
    std::string linha = controle.alvo + " " + quem + " " + item.valor + " " + forma.valor + " " + quanto;
    ImGui::SameLine();
    ImGui::BeginDisabled(!completo);
    if (ImGui::Button("Entregar")) {
        Console_Linha(COR_COMANDO, "> %s", linha.c_str());
        Motor_Enfileirar(linha);
    }
    ImGui::EndDisabled();
    Dica(completo ? linha : std::string("Preencha o apelido (ou @online, ou @all), escolha o item e a forma da entrega"));
}

static void DesenharBotao(Controle& controle) {
    bool completo = true;
    std::string linha = controle.alvo, apoio;
    for (size_t i = 0; i < controle.campos.size(); i++) {
        Campo& campo = controle.campos[i];
        ImGui::PushID((int)i);
        float largura = (campo.tipo == CAMPO_TEXTO ? (controle.campos.size() > 2 ? 120.0f : 150.0f) : 270.0f) * g_escala;
        if (campo.tipo == CAMPO_TEXTO) {
            CampoDeTexto(campo, largura);
        } else {
            CampoDeEscolha(controle, campo, largura);
        }
        ImGui::PopID();
        ImGui::SameLine();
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
    ImGui::BeginDisabled(!completo);
    if (ImGui::Button(controle.campos.empty() ? "Executar" : "Enviar")) {
        Console_Linha(COR_COMANDO, "> %s", linha.c_str());
        Motor_Enfileirar(linha);
    }
    ImGui::EndDisabled();
    Dica(completo ? linha : std::string("Preencha os campos"));
    if (!apoio.empty()) {
        // o que importa da caixa escolhida: a chance da arma definitiva e da Gold
        ImGui::PushStyleColor(ImGuiCol_Text, CORES_DAS_LINHAS[COR_AVISO]);
        ImGui::TextWrapped("%s", apoio.c_str());
        ImGui::PopStyleColor();
    }
}

static void DesenharControle(Controle& controle, int numero) {
    ImGui::PushID(numero);
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(0);

    if (controle.tipo == CTL_NOTA) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyle().Colors[ImGuiCol_TextDisabled]);
        ImGui::TextWrapped("%s", controle.rotulo.c_str());
        ImGui::PopStyleColor();
        ImGui::PopID();
        return;
    }

    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(controle.rotulo.c_str());
    Dica(controle.dica);
    ImGui::TableSetColumnIndex(1);

    if (controle.tipo == CTL_BOTAO) {
        DesenharBotao(controle);
        ImGui::PopID();
        return;
    }
    if (controle.tipo == CTL_ENTREGA) {
        DesenharEntrega(controle);
        ImGui::PopID();
        return;
    }

    const Variavel* variavel = AcharVariavel(controle.alvo);
    if (!variavel) {
        ImGui::AlignTextToFramePadding();
        ImGui::TextDisabled(Motor_Reconhecido() ? "o jogo não tem a variável %s" : "%s (jogo não reconhecido)", controle.alvo.c_str());
        ImGui::PopID();
        return;
    }
    std::string atual;
    double numeroAtual = 0;
    Motor_Valor(*variavel, atual, &numeroAtual);
    ImGui::BeginDisabled(variavel->protegida);
    ImGui::SetNextItemWidth(260.0f * g_escala);

    if (controle.tipo == CTL_CAIXA) {
        bool ligada = MesmoValor(atual, controle.valorLigado);
        if (ImGui::Checkbox("##caixa", &ligada)) {
            Motor_Enfileirar(controle.alvo + " " + (ligada ? controle.valorLigado : controle.valorDesligado));
        }
    } else if (controle.tipo == CTL_BARRA) {
        // enquanto arrasta, vale o valor da barra; ao soltar, a linha vai para o jogo
        static std::map<ImGuiID, float> emEdicao;
        ImGuiID id = ImGui::GetID("##barra");
        float valor = emEdicao.count(id) ? emEdicao[id] : (float)numeroAtual;
        std::string formato = FormatarNumero(valor, controle.passo);
        if (ImGui::SliderFloat("##barra", &valor, (float)controle.minimo, (float)controle.maximo, formato.c_str(), ImGuiSliderFlags_AlwaysClamp)) {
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
    } else if (controle.tipo == CTL_LISTA) {
        std::string mostrado = "outro valor: " + atual;
        for (size_t i = 0; i < controle.opcoes.size(); i++) {
            if (MesmoValor(atual, controle.opcoes[i].valor)) {
                mostrado = controle.opcoes[i].rotulo;
            }
        }
        if (ImGui::BeginCombo("##lista", mostrado.c_str())) {
            for (size_t i = 0; i < controle.opcoes.size(); i++) {
                bool escolhida = MesmoValor(atual, controle.opcoes[i].valor);
                if (ImGui::Selectable(controle.opcoes[i].rotulo.c_str(), escolhida) && !escolhida) {
                    Motor_Enfileirar(controle.alvo + " " + controle.opcoes[i].valor);
                }
            }
            ImGui::EndCombo();
        }
    } else if (controle.tipo == CTL_TEXTO && !controle.campos.empty()) {
        Campo& campo = controle.campos[0];
        char texto[200];
        strcpy_s(texto, campo.valor.size() < sizeof(texto) ? campo.valor.c_str() : "");
        bool enter = ImGui::InputTextWithHint("##texto", atual.c_str(), texto, sizeof(texto), ImGuiInputTextFlags_EnterReturnsTrue);
        campo.valor = texto;
        ImGui::SameLine();
        if ((ImGui::Button("Aplicar") || enter) && !Aparar(campo.valor).empty()) {
            Motor_Enfileirar(controle.alvo + " " + Aparar(campo.valor));
            campo.valor.clear();
        }
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::TextDisabled(variavel->protegida ? "%s  (protegida)" : "%s", variavel->nome.c_str());
    Dica(variavel->protegida ? "Variável protegida (CHEAT): o jogo só deixa mudar em modo de desenvolvimento." : controle.dica);
    ImGui::PopID();
}

static void AbaPainel() {
    if (ImGui::Button("Recarregar")) {
        Dados_Carregar();
        Painel_Carregar(g_painel);
        Motor_PedirLista();
    }
    Dica("Lê de novo o arquivo do painel, os dados das listas e as variáveis do jogo");
    ImGui::SameLine();
    ImGui::TextDisabled("Os controles vêm de %s", g_painel.caminho.c_str());
    for (size_t i = 0; i < g_painel.erros.size(); i++) {
        ImGui::TextColored(CORES_DAS_LINHAS[COR_ERRO], "Não entendi a %s", g_painel.erros[i].c_str());
    }
    ImGui::BeginChild("controles", ImVec2(0, 0), false);
    int numero = 0;
    for (size_t s = 0; s < g_painel.secoes.size(); s++) {
        Secao& secao = g_painel.secoes[s];
        ImGui::PushFont(g_fonteTitulo);
        bool aberta = ImGui::CollapsingHeader(secao.titulo.c_str(), ImGuiTreeNodeFlags_DefaultOpen);
        ImGui::PopFont();
        if (!aberta) {
            numero += (int)secao.controles.size();
            continue;
        }
        if (ImGui::BeginTable(secao.titulo.c_str(), 2, ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_RowBg | ImGuiTableFlags_NoSavedSettings)) {
            ImGui::TableSetupColumn("controle", ImGuiTableColumnFlags_WidthFixed, 240.0f * g_escala);
            ImGui::TableSetupColumn("valor", ImGuiTableColumnFlags_WidthStretch);
            for (size_t c = 0; c < secao.controles.size(); c++) {
                DesenharControle(secao.controles[c], numero++);
            }
            ImGui::EndTable();
        }
    }
    ImGui::EndChild();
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
        case VAR_INTEIRO: return "inteiro";
        case VAR_REAL: return "número";
        case VAR_TEXTO: return "texto";
        case VAR_GRUPO: return "grupo";
        default: return "?";
    }
}

static void AbaVariaveis() {
    ImGui::SetNextItemWidth(280.0f * g_escala);
    ImGui::InputTextWithHint("##filtro", "procurar pelo nome", g_filtro, sizeof(g_filtro));
    ImGui::SameLine();
    ImGui::Checkbox("Só as que dá para mudar", &g_soAsLivres);
    ImGui::SameLine();
    if (ImGui::Button("Reler do jogo")) {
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
    ImGui::SameLine();
    ImGui::TextDisabled("%d de %d variáveis", (int)g_filtradas.size(), (int)g_variaveis.size());

    float alturaDoEditor = g_selecionada >= 0 ? ImGui::GetFrameHeightWithSpacing() * 2.0f + 6.0f * g_escala : 0.0f;
    ImGui::PushFont(g_fonteConsole);
    if (ImGui::BeginTable("variaveis", 3, ImGuiTableFlags_ScrollY | ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_Resizable |
                                          ImGuiTableFlags_NoSavedSettings, ImVec2(0, -alturaDoEditor))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("Nome", ImGuiTableColumnFlags_WidthStretch, 0.48f);
        ImGui::TableSetupColumn("Valor", ImGuiTableColumnFlags_WidthStretch, 0.34f);
        ImGui::TableSetupColumn("Tipo", ImGuiTableColumnFlags_WidthStretch, 0.18f);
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
                ImGui::TextUnformatted(variavel.protegida ? "protegida" : NomeDoTipo(variavel.tipo));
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
        ImGui::TextDisabled("%s, agora em %s", NomeDoTipo(variavel.tipo), valor.c_str());
        ImGui::BeginDisabled(variavel.protegida);
        ImGui::SetNextItemWidth(260.0f * g_escala);
        bool enter = ImGui::InputTextWithHint("##valorNovo", "valor novo", g_valorNovo, sizeof(g_valorNovo), ImGuiInputTextFlags_EnterReturnsTrue);
        ImGui::SameLine();
        if ((ImGui::Button("Aplicar") || enter) && g_valorNovo[0]) {
            std::string linha = variavel.nome + " " + Aparar(g_valorNovo);
            Console_Linha(COR_COMANDO, "> %s", linha.c_str());
            Motor_Enfileirar(linha);
        }
        ImGui::EndDisabled();
        if (variavel.protegida) {
            ImGui::SameLine();
            ImGui::TextDisabled("Variável protegida (CHEAT): o jogo só deixa mudar em modo de desenvolvimento.");
        } else {
            ImGui::SameLine();
            ImGui::TextDisabled("O resultado aparece na aba Console.");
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

static void AbaAjuda() {
    ImGui::BeginChild("ajuda", ImVec2(0, 0), false);
    Topico("Abrir e fechar");
    ImGui::TextWrapped("Para abrir e fechar: %s (aspas é a tecla embaixo do Esc). Esc também fecha. Com o console aberto, Shift mais a "
                       "tecla das aspas escreve as aspas em vez de fechar. Enquanto ele está aberto o jogo não recebe teclado nem mouse.",
                       Entrada_NomeDaTecla());
    ImGui::TextWrapped("A seta do mouse: no saguão é a do próprio Windows. Dentro da partida, onde o jogo esconde a seta para o mouse "
                       "girar a câmera, o console desenha a dele. Para usar sempre a do console, escreva seta_do_mouse = console no "
                       "arquivo config.txt da pasta ConsoleWarOne.");
    Topico("Aba Console");
    ImGui::BulletText("Nome de uma variável mostra o valor. Exemplo: cl_fov");
    ImGui::BulletText("Nome e valor muda a variável. Exemplo: cl_fov 80");
    ImGui::BulletText("Tab completa o nome. Seta para cima e para baixo repetem o que já foi digitado.");
    ImGui::BulletText("procurar texto lista as variáveis que têm o texto no nome. limpar apaga a tela. fechar fecha o console.");
    ImGui::BulletText("Variável protegida o jogo não deixa mudar: o console avisa e o valor fica como estava.");
    Topico("Comandos de administrador");
    ImGui::TextWrapped("Vão para o servidor pelo mesmo caminho do chat, e a resposta aparece aqui e no chat. Pode escrever só o nome "
                       "(pausar) ou do jeito do chat (/remote pausar). Só as contas de administrador podem usar: em outra conta o "
                       "servidor desconecta quem tentar.");
    ImGui::BulletText("ajuda lista todos; ajuda nome explica um e mostra exemplos.");
    ImGui::BulletText("pausar e soltar: param e soltam os inimigos da partida da sua sala.");
    ImGui::BulletText("item texto: procura um item pelo nome. giveitem apelido item tipo valor: entrega.");
    ImGui::BulletText("premios caixa: os prêmios de uma caixa e a chance de cada um. caixas apelido: a contagem da garantia.");
    ImGui::BulletText("online, kick, ban, king, observer, funmap, findachievements, giveachievement, screen.");
    Topico("Aba Painel");
    ImGui::TextWrapped("Botões, caixas de marcar, barras e listas prontos para usar. Missão, arma, equipamento, caixa e conquista "
                       "se escolhem numa lista com busca, pelo nome: só o apelido do jogador e os valores (quantidade, prazo) são digitados. "
                       "Os controles vêm do arquivo abaixo, que você pode editar no Bloco de Notas: as instruções estão no começo dele. "
                       "Depois de salvar, aperte Recarregar na aba Painel.");
    ImGui::TextDisabled("%s", g_painel.caminho.c_str());
    Topico("Aba Variáveis");
    ImGui::TextWrapped("Todas as variáveis do console do jogo, com o valor de agora. Clique em uma para mudar. As protegidas aparecem apagadas.");
    Topico("Estado");
    ImGui::BulletText("%s", Motor_Estado());
    ImGui::BulletText("%d variáveis lidas do jogo, %d protegidas, %d comandos do jogo", (int)g_variaveis.size(), Motor_ContarProtegidas(), (int)g_comandosDoJogo.size());
    ImGui::BulletText(Entrada_BloqueioDoJogoAtivo() ? "Teclado e mouse do jogo seguros enquanto o console está aberto"
                                                    : "Ainda não vi o jogo ler o teclado pelo DirectInput: pode ser que ele receba o que você digita");
    ImGui::BulletText("Configuração, painel, dados e registro ficam na pasta ConsoleWarOne, ao lado do executável do jogo");
    ImGui::TextDisabled("Console WarOne %s. Ferramenta da equipe: este arquivo não vai para os jogadores.", CONSOLE_VERSAO);
    ImGui::EndChild();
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
            ImGui::Begin("##aviso", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_AlwaysAutoResize |
                                             ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav);
            ImGui::TextColored(COR_DESTAQUE, "Console WarOne");
            ImGui::SameLine();
            ImGui::Text("aperte %s para abrir", Entrada_NomeDaTecla());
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
            ImGui::Begin("##memoria", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_AlwaysAutoResize |
                                               ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav);
            ImGui::TextColored(CORES_DAS_LINHAS[Vigia_Estado() == MEMORIA_CRITICA ? COR_ERRO : COR_AVISO], "%s", memoria);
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
    ImGui::SetNextWindowSizeConstraints(ImVec2(560.0f * g_escala, 320.0f * g_escala), ImVec2(largura, altura));
    ImGui::SetNextWindowBgAlpha(g_config.opacidade);

    // A letra do título é posta antes de abrir a janela e tirada só depois de fechá-la; a do conteúdo entra e sai
    // dentro da janela. Cada janela tem a própria pilha de letras, e tirar numa o que foi posto em outra deixa o
    // texto sem a folha de letras (ele vira retângulo cheio).
    bool continuarAberto = true;
    ImGui::PushFont(g_fonteTitulo);
    bool visivel = ImGui::Begin("Console WarOne", &continuarAberto, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings);
    ImGui::PushFont(g_fonteInterface);
    if (visivel) {
        if (!Motor_Reconhecido()) {
            ImGui::TextColored(CORES_DAS_LINHAS[COR_AVISO], "%s", Motor_Estado());
        }
        char memoria[256];
        if (Vigia_Texto(memoria, sizeof(memoria))) {
            ImGui::PushStyleColor(ImGuiCol_Text, CORES_DAS_LINHAS[Vigia_Estado() == MEMORIA_CRITICA ? COR_ERRO : COR_AVISO]);
            ImGui::TextWrapped("%s", memoria);
            ImGui::PopStyleColor();
        }
        if (ImGui::BeginTabBar("abas")) {
            // no uso normal nenhuma aba é forçada; o roteiro de teste pede uma por alguns quadros
            int forcada = g_quadrosDaAbaPedida > 0 ? g_abaPedida : -1;
            if (g_quadrosDaAbaPedida > 0) {
                g_quadrosDaAbaPedida--;
            }
            if (ImGui::BeginTabItem("Console", nullptr, forcada == 0 ? ImGuiTabItemFlags_SetSelected : 0)) {
                AbaConsole();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Painel", nullptr, forcada == 1 ? ImGuiTabItemFlags_SetSelected : 0)) {
                AbaPainel();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Variáveis", nullptr, forcada == 2 ? ImGuiTabItemFlags_SetSelected : 0)) {
                AbaVariaveis();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Ajuda", nullptr, forcada == 3 ? ImGuiTabItemFlags_SetSelected : 0)) {
                AbaAjuda();
                ImGui::EndTabItem();
            }
            ImGui::EndTabBar();
        }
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
