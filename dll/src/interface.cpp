// O que aparece na tela: a janela do console com as abas Console, Painel, Variáveis e Ajuda.
#include "comum.h"

#include "imgui.h"
#include "imgui_impl_dx9.h"
#include "imgui_impl_win32.h"
#include "tema.h"
#include "bandeiras.h"
#include "logs_dev20.h"

#include <cstdarg>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <map>
#include <utility>

// ---- estado ------------------------------------------------------------------------------------------------
struct LinhaDoConsole {
    CorDaLinha cor;
    std::string texto[IDIOMAS];     // a mesma linha em cada idioma: trocar o idioma troca também o que já está escrito
};
struct LinhaVisualConsole {
    CorDaLinha cor;
    std::string texto;
    bool continuacao;
};

struct TravaDaInterface {
    CRITICAL_SECTION secao;
    TravaDaInterface() { InitializeCriticalSection(&secao); }
};
static TravaDaInterface g_trava;

static std::vector<LinhaDoConsole> g_linhas;
static std::vector<LinhaVisualConsole> g_linhasVisuais;
static unsigned long long g_versaoLinhas = 0, g_versaoLinhasVisuais = ~0ull;
static float g_larguraLinhasVisuais = -1.0f;
static int g_idiomaLinhasVisuais = -1;
static bool g_rolarParaOFim = true;

static IDirect3DDevice9* g_dispositivo = nullptr;
static HWND g_janela = nullptr;
static bool g_iniciado = false, g_falhou = false;
static DWORD g_iniciadoEm = 0;
static float g_escala = 1.0f;
static INIT_ONCE g_renderOnce = INIT_ONCE_STATIC_INIT;
static CRITICAL_SECTION g_renderSection;
static bool g_resetEmAndamento = false;
static ImFont* g_fonteInterface = nullptr;
static ImFont* g_fonteConsole = nullptr;
static ImFont* g_fonteTitulo = nullptr;
static ImFont* g_fonteApoio = nullptr;       // texto de apoio, estado e versão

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
static char g_filtroPainel[128] = "";
static char g_filtroComandos[96] = "";
static char g_filtroCheats[96] = "";
static char g_argumentosComando[256] = "";
static bool g_mostrarComandosDoJogo = false;
struct NomeRuntimeRelacionado {
    std::string nome;
    int indice;
    bool cvar;
};
static std::vector<NomeRuntimeRelacionado> g_nomesRuntimeCheat;
static std::string g_buscaRuntimeCheatAplicada = "\x01";
static unsigned g_versaoNomesRuntimeCheat = 0xFFFFFFFF;
static int g_selecionada = -1;
static std::string g_comandoSelecionado;
static char g_valorNovo[256] = "";
static std::vector<int> g_filtradas;
static std::vector<int> g_comandosFiltrados;
static std::string g_filtroAplicado = "\x01";
static std::string g_filtroComandosAplicado = "\x01";
static unsigned g_versaoDosComandosFiltrados = 0xFFFFFFFF;
static std::string g_toastTexto;
static DWORD g_toastAte = 0;
static ImVec4 g_toastCor = tema::Destaque;
struct ToastPendente {
    EstadoToastWarOne estado;
    bool servidor;
    bool alteracao;
    std::string detalhe;
};
static SRWLOCK g_travaToast = SRWLOCK_INIT;
static std::deque<ToastPendente> g_toastsPendentes;
struct AlteracaoCVarPendente {
    std::string rotulo;
    std::string valor;
    DWORD enviadaEm;
    std::string detalheSucesso;
};
static std::map<std::string, AlteracaoCVarPendente> g_alteracoesCVarPendentes;
struct EstadoToggleComando {
    bool temPedido = false;
    bool pedidoLigado = false;
    bool esperandoReadback = false;
    DWORD enviadoEm = 0;
};
static std::map<std::string, EstadoToggleComando> g_togglesComando;
static bool MesmoValor(const std::string& a, const std::string& b);

static BOOL CALLBACK InicializarTravaRender(PINIT_ONCE, PVOID, PVOID*) {
    return InitializeCriticalSectionEx(&g_renderSection, 4000, 0);
}

bool Interface_TravarRender() {
    if (!InitOnceExecuteOnce(&g_renderOnce, InicializarTravaRender, nullptr, nullptr)) return false;
    EnterCriticalSection(&g_renderSection);
    return true;
}

void Interface_DestravarRender() {
    LeaveCriticalSection(&g_renderSection);
}

void Interface_DesativarAposExcecao() {
    g_falhou = true;
    g_aberto = false;
}

bool Interface_RenderDisponivel() {
    return !g_falhou;
}

static const char* const COMANDOS_DE_ADMINISTRADOR[] = {
    "ajuda", "help", "comandos", "pausar", "soltar", "item", "giveitem", "caixas", "premios", "findachievements", "giveachievement", "online",
    "kick", "ban", "king", "observer", "funmap", "screen", "chances", "test1", "tu", "estado", nullptr };
static const char* const COMANDOS_DO_CONSOLE[] = { "limpar", "procurar", "fechar", "?", "?help", "?hack", "warone", "ajuda-warone", nullptr };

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

// ---- as linhas do console, nos cinco idiomas -------------------------------------------------------------------------
// Uma linha é montada uma vez em cada idioma, na hora em que nasce: o formato e os textos que entram nela passam
// pela tabela de idiomas (e pela tabela de respostas do servidor). Assim, ao trocar o idioma, o que já está escrito
// no console troca junto. O que a pessoa digitou não é traduzido.
struct ArgumentoDaLinha {
    char tipo;              // 's' texto, 'i' inteiro, 'f' real
    const char* texto;
    long long inteiro;
    double real;
};

static void LerArgumentos(const char* formato, va_list lista, std::vector<ArgumentoDaLinha>& argumentos) {
    for (const char* f = formato; *f; f++) {
        if (*f != '%') {
            continue;
        }
        f++;
        if (*f == '%') {
            continue;
        }
        while (*f && strchr("-+ #0123456789.", *f)) {
            f++;
        }
        bool muitoLongo = false;
        if (*f == 'l') {
            f++;
            if (*f == 'l') {
                muitoLongo = true;
                f++;
            }
        }
        ArgumentoDaLinha a = { 'i', nullptr, 0, 0.0 };
        switch (*f) {
            case 's': a.tipo = 's'; a.texto = va_arg(lista, const char*); break;
            case 'd': case 'i': case 'u': case 'x': case 'X': case 'c':
                a.inteiro = muitoLongo ? va_arg(lista, long long) : (long long)va_arg(lista, int);
                break;
            case 'p': a.inteiro = (long long)(size_t)va_arg(lista, void*); break;
            case 'f': case 'g': case 'e': a.tipo = 'f'; a.real = va_arg(lista, double); break;
            default: return;        // formato que este leitor não conhece: para aqui, e o resto sai como está escrito
        }
        argumentos.push_back(a);
    }
}

// idioma negativo: nada é traduzido.
static std::string MontarLinha(const char* formato, const std::vector<ArgumentoDaLinha>& argumentos, int idioma) {
    std::string saida;
    size_t proximo = 0;
    for (const char* f = formato; *f; f++) {
        if (*f != '%') {
            saida += *f;
            continue;
        }
        const char* inicio = f++;
        if (*f == '%') {
            saida += '%';
            continue;
        }
        while (*f && strchr("-+ #0123456789.", *f)) {
            f++;
        }
        bool muitoLongo = false;
        if (*f == 'l') {
            f++;
            if (*f == 'l') {
                muitoLongo = true;
                f++;
            }
        }
        if (!*f) {
            break;
        }
        std::string pedido(inicio, (size_t)(f + 1 - inicio));
        if (proximo >= argumentos.size()) {
            saida += pedido;
            continue;
        }
        const ArgumentoDaLinha& a = argumentos[proximo++];
        char pedaco[1200];
        pedaco[0] = 0;
        if (a.tipo == 's') {
            std::string texto = idioma < 0 ? std::string(a.texto ? a.texto : "") : Idioma_Em(a.texto, idioma);
            _snprintf_s(pedaco, sizeof(pedaco), _TRUNCATE, pedido.c_str(), texto.c_str());
        } else if (a.tipo == 'f') {
            _snprintf_s(pedaco, sizeof(pedaco), _TRUNCATE, pedido.c_str(), a.real);
        } else if (muitoLongo) {
            _snprintf_s(pedaco, sizeof(pedaco), _TRUNCATE, pedido.c_str(), a.inteiro);
        } else {
            _snprintf_s(pedaco, sizeof(pedaco), _TRUNCATE, pedido.c_str(), (int)a.inteiro);
        }
        saida += pedaco;
    }
    return saida;
}

static void GuardarLinha(const LinhaDoConsole& linha) {
    EnterCriticalSection(&g_trava.secao);
    g_linhas.push_back(linha);
    if (g_linhas.size() > 1500) {
        g_linhas.erase(g_linhas.begin(), g_linhas.begin() + 300);
    }
    ++g_versaoLinhas;
    g_rolarParaOFim = true;
    LeaveCriticalSection(&g_trava.secao);
}

void Console_Linha(CorDaLinha cor, const char* formato, ...) {
    std::vector<ArgumentoDaLinha> argumentos;
    va_list lista;
    va_start(lista, formato);
    LerArgumentos(formato, lista, argumentos);
    va_end(lista);
    LinhaDoConsole linha;
    linha.cor = cor;
    for (int i = 0; i < IDIOMAS; i++) {
        if (cor == COR_COMANDO) {
            linha.texto[i] = MontarLinha(formato, argumentos, -1);
        } else {
            linha.texto[i] = MontarLinha(Idioma_Em(formato, i).c_str(), argumentos, i);
        }
    }
    GuardarLinha(linha);
}

// Linha que depende de mais do que a tabela (o nome das teclas de abrir): quem chama dá a função que escreve a
// linha, e ela é chamada uma vez com cada idioma em vigor.
static void Console_LinhaEmCadaIdioma(CorDaLinha cor, std::string (*escreve)()) {
    LinhaDoConsole linha;
    linha.cor = cor;
    int deAntes = g_idioma;
    for (int i = 0; i < IDIOMAS; i++) {
        g_idioma = i;
        linha.texto[i] = escreve();
    }
    g_idioma = deAntes;
    GuardarLinha(linha);
}

static int g_abaPedida = -1;        // aba a selecionar nos próximos quadros (roteiro de teste)
static void CriarBandeiras();
static int g_quadrosDaAbaPedida = 0;
static void Enviar(const std::string& bruta);
static void Dica(const std::string& texto);
static std::string RotuloDaMissao(const std::string& bruto);
static float LarguraNaLetraDeApoio(const char* texto);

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
    estilo.FramePadding = ImVec2(11, 5);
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
    ICON_FA_CHEVRON_DOWN ICON_FA_ERASER;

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

// Junta os ícones e o chinês à letra que acabou de ser carregada, para tudo sair na mesma linha de texto. "corpo" é o
// tamanho da letra como a proposta mede; "linha" é a altura que a biblioteca pede para essa mesma letra.
static void JuntarIcones(float corpo, float linha) {
    JuntarChines(linha);
    if (!g_iconesDados) {
        return;
    }
    ImFontConfig opcoes;
    opcoes.MergeMode = true;
    opcoes.FontDataOwnedByAtlas = false;        // a memória é da DLL: a biblioteca não pode liberar
    opcoes.PixelSnapH = true;
    opcoes.GlyphMinAdvanceX = corpo * 1.05f;    // todos os ícones com a mesma largura: os textos ao lado alinham
    opcoes.GlyphOffset = ImVec2(0.0f, corpo * 0.03f);
    ImGui::GetIO().Fonts->AddFontFromMemoryTTF(g_iconesDados, g_iconesTamanho, corpo * 0.86f, &opcoes, g_faixaDosIcones.Data);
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
    // A biblioteca mede a letra pela altura da linha inteira; a proposta visual mede pelo corpo, como um navegador.
    // Para a letra sair do tamanho que foi desenhado, o corpo é multiplicado pela razão entre as duas medidas, que
    // é de cada fonte: 1,33 na Segoe UI e 1,17 na Consolas. Sem isso tudo saía um quarto menor que na proposta.
    const float alturaDaSegoe = 1.33f, alturaDaConsolas = 1.17f;
    float corpoDaInterface = 18.5f * g_escala, corpoDoTitulo = 20.0f * g_escala, corpoDeApoio = 15.5f * g_escala, corpoDoConsole = 15.5f * g_escala;
    if (ArquivoExiste(interfaceTtf)) {
        g_fonteInterface = io.Fonts->AddFontFromFileTTF(interfaceTtf.c_str(), corpoDaInterface * alturaDaSegoe, nullptr, letras);
    }
    if (!g_fonteInterface) {
        g_fonteInterface = io.Fonts->AddFontDefault();
    }
    JuntarIcones(corpoDaInterface, corpoDaInterface * alturaDaSegoe);
    if (ArquivoExiste(consoleTtf)) {
        g_fonteConsole = io.Fonts->AddFontFromFileTTF(consoleTtf.c_str(), corpoDoConsole * alturaDaConsolas, nullptr, letras);
        if (g_fonteConsole) {
            JuntarIcones(corpoDoConsole, corpoDoConsole * 1.25f);
        }
    }
    if (ArquivoExiste(negritoTtf)) {
        g_fonteTitulo = io.Fonts->AddFontFromFileTTF(negritoTtf.c_str(), corpoDoTitulo * alturaDaSegoe, nullptr, letras);
        if (g_fonteTitulo) {
            JuntarIcones(corpoDoTitulo, corpoDoTitulo * alturaDaSegoe);
        }
    }
    if (ArquivoExiste(interfaceTtf)) {
        g_fonteApoio = io.Fonts->AddFontFromFileTTF(interfaceTtf.c_str(), corpoDeApoio * alturaDaSegoe, nullptr, letras);
        if (g_fonteApoio) {
            JuntarIcones(corpoDeApoio, corpoDeApoio * alturaDaSegoe);
        }
    }
    if (!g_fonteConsole) g_fonteConsole = g_fonteInterface;
    if (!g_fonteTitulo) g_fonteTitulo = g_fonteInterface;
    if (!g_fonteApoio) g_fonteApoio = g_fonteInterface;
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

void Interface_NotificarToast(EstadoToastWarOne estado, bool servidor, bool alteracao, const std::string& detalhe) {
    ToastPendente evento{ estado, servidor, alteracao, detalhe.substr(0, 180) };
    AcquireSRWLockExclusive(&g_travaToast);
    if (g_toastsPendentes.size() >= 8) g_toastsPendentes.pop_front();
    g_toastsPendentes.push_back(std::move(evento));
    ReleaseSRWLockExclusive(&g_travaToast);
}

static void NotificarEnvio(const std::string& descricao, bool servidor, bool alteracao = false) {
    UNREFERENCED_PARAMETER(descricao);
    Interface_NotificarToast(TOAST_NA_FILA, servidor, alteracao);
}

static bool EnfileirarAlteracaoCVar(const std::string& nome, const std::string& valor, const std::string& rotulo,
                                    const std::string& detalheSucesso = {}) {
    if (!Motor_Enfileirar(nome + " " + valor)) {
        Interface_NotificarToast(TOAST_FALHA_LOCAL, false, true, Formatar(T("Não enviado: %s"), Tr(rotulo).c_str()));
        return false;
    }
    g_alteracoesCVarPendentes[Minusculas(nome)] = { rotulo, valor, GetTickCount(), detalheSucesso };
    Interface_NotificarToast(TOAST_NA_FILA, false, true, Formatar(T("Solicitado: %s"), Tr(rotulo).c_str()));
    return true;
}

static void ConfirmarAlteracaoCVar(const std::string& nome, const std::string& valorAtual) {
    auto pendente = g_alteracoesCVarPendentes.find(Minusculas(nome));
    if (pendente == g_alteracoesCVarPendentes.end()) return;
    if (MesmoValor(valorAtual, pendente->second.valor)) {
        const std::string detalhe = pendente->second.detalheSucesso.empty()
            ? Formatar(T("Aplicado: %s"), Tr(pendente->second.rotulo).c_str()) : pendente->second.detalheSucesso;
        Interface_NotificarToast(TOAST_SUCESSO, false, true, detalhe);
        g_alteracoesCVarPendentes.erase(pendente);
    } else if (GetTickCount() - pendente->second.enviadaEm >= 2500) {
        Interface_NotificarToast(TOAST_FALHA_LOCAL, false, true, Formatar(T("Não confirmado: %s"), Tr(pendente->second.rotulo).c_str()));
        g_alteracoesCVarPendentes.erase(pendente);
    }
}

static void AtualizarConfirmacoesCVar() {
    std::vector<std::pair<std::string, std::string>> valores;
    valores.reserve(g_alteracoesCVarPendentes.size());
    for (const auto& pendente : g_alteracoesCVarPendentes) {
        Variavel variavel{};
        std::string atual;
        if (Motor_Achar(pendente.first, variavel)) Motor_Valor(variavel, atual, nullptr);
        valores.emplace_back(pendente.first, std::move(atual));
    }
    for (const auto& valor : valores) ConfirmarAlteracaoCVar(valor.first, valor.second);
}

static bool LinhaVaiParaServidor(const std::string& linha) {
    if (linha.compare(0, 8, "/remote ") == 0) return true;
    if (Minusculas(linha).compare(0, 14, "cl_ds_command ") == 0) return true;
    const size_t espaco = linha.find(' ');
    const std::string nome = Minusculas(espaco == std::string::npos ? linha : linha.substr(0, espaco));
    for (size_t i = 0; COMANDOS_DE_ADMINISTRADOR[i]; i++) {
        if (nome == COMANDOS_DE_ADMINISTRADOR[i]) return true;
    }
    return false;
}

static void DesenharToast() {
    ToastPendente evento{};
    bool recebeu = false;
    AcquireSRWLockExclusive(&g_travaToast);
    if (!g_toastsPendentes.empty()) {
        evento = std::move(g_toastsPendentes.back());
        g_toastsPendentes.clear();
        recebeu = true;
    }
    ReleaseSRWLockExclusive(&g_travaToast);

    if (recebeu) {
        const char* texto = T("Comando na fila");
        switch (evento.estado) {
            case TOAST_NA_FILA:
                texto = evento.servidor ? T("Pedido na fila do servidor")
                                        : (evento.alteracao ? T("Alteração na fila") : T("Comando na fila"));
                break;
            case TOAST_ENVIADO: texto = T("Pedido enviado"); break;
            case TOAST_SUCESSO: texto = evento.servidor ? T("Concluído, confira o Console") : T("Alteração aplicada"); break;
            case TOAST_PARCIAL: texto = T("Concluído parcialmente, confira o Console"); break;
            case TOAST_RECUSADO: texto = T("Solicitação recusada, confira o Console"); break;
            case TOAST_FALHA_LOCAL: texto = T("Falha local, confira o Console"); break;
            case TOAST_SEM_RESPOSTA: texto = T("Sem resposta do servidor, confira o Console"); break;
            case TOAST_RESPOSTA: texto = T("Dados recebidos, confira o Console"); break;
            default: break;
        }
        g_toastTexto = evento.detalhe.empty() ? texto : evento.detalhe;
        switch (evento.estado) {
            case TOAST_SUCESSO: g_toastCor = tema::Feito; break;
            case TOAST_PARCIAL: g_toastCor = tema::Aviso; break;
            case TOAST_RECUSADO:
            case TOAST_FALHA_LOCAL:
            case TOAST_SEM_RESPOSTA: g_toastCor = tema::Erro; break;
            case TOAST_RESPOSTA: g_toastCor = tema::Servidor; break;
            case TOAST_ENVIADO: g_toastCor = tema::Aviso; break;
            default: g_toastCor = evento.servidor ? tema::Aviso : tema::Destaque; break;
        }
        g_toastAte = GetTickCount() + 3200;
    }
    if (g_toastTexto.empty()) return;
    if (!g_fonteApoio) return;
    const DWORD agora = GetTickCount();
    if (static_cast<LONG>(agora - g_toastAte) >= 0) {
        g_toastTexto.clear();
        return;
    }

    const float e = g_escala > 0.0f ? g_escala : 1.0f;
    const ImVec2 tela = ImGui::GetIO().DisplaySize;
    if (tela.x < 120.0f * e || tela.y < 60.0f * e) return;
    const float larguraMaxima = std::min(420.0f * e, tela.x - 20.0f * e);
    const float margemTexto = 8.0f * e;
    const float recuoIcone = 25.0f * e;
    const float larguraTextoMaxima = std::max(1.0f, larguraMaxima - recuoIcone - 2.0f * margemTexto);
    const ImVec2 tamanhoTexto = g_fonteApoio->CalcTextSizeA(g_fonteApoio->FontSize, larguraTextoMaxima, 0.0f, g_toastTexto.c_str());
    const float largura = std::min(larguraMaxima, tamanhoTexto.x + recuoIcone + 2.0f * margemTexto);
    const float altura = std::min(tamanhoTexto.y + 12.0f * e, tela.y - 20.0f * e);
    const ImVec2 canto(std::max(8.0f * e, tela.x - largura - 12.0f * e), std::max(8.0f * e, tela.y - altura - 16.0f * e));
    const ImVec2 fim(canto.x + largura, canto.y + altura);
    ImDrawList* desenho = ImGui::GetForegroundDrawList();

    ImVec4 fundo = tema::FundoElevado;
    fundo.w = 0.96f;
    desenho->AddRectFilled(canto, fim, ImGui::GetColorU32(fundo), 5.0f * e);
    desenho->AddRect(canto, fim, ImGui::GetColorU32(g_toastCor), 5.0f * e, 0, 1.0f * e);
    const float y = canto.y + 6.0f * e;
    desenho->AddText(g_fonteApoio, g_fonteApoio->FontSize, ImVec2(canto.x + 9.0f * e, y),
                     ImGui::GetColorU32(g_toastCor), ICON_FA_CIRCLE_INFO);
    const ImVec4 recorte(canto.x + recuoIcone, canto.y + 4.0f * e, fim.x - margemTexto, fim.y - 4.0f * e);
    desenho->AddText(g_fonteApoio, g_fonteApoio->FontSize, ImVec2(canto.x + recuoIcone, y),
                     ImGui::GetColorU32(tema::Texto), g_toastTexto.c_str(), nullptr, larguraTextoMaxima, &recorte);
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
    LogsJogo_Iniciar();
    Console_Linha(COR_COMANDO, "Console WarOne %s", CONSOLE_VERSAO);
    Console_Linha(COR_NORMAL, T("Digite o nome de uma variável para ver o valor, nome e valor para mudar, ou ?texto para pesquisar nativos."));
    Console_Linha(COR_NORMAL, T("Comandos de administrador vão para o servidor. Exemplos: pausar, soltar, item gold, ajuda"));
    Console_LinhaEmCadaIdioma(COR_NORMAL, []() -> std::string {
        return Formatar(T("Tab completa o nome. Seta para cima repete o que já foi digitado. Esc ou %s fecha."), Entrada_NomeDaTecla());
    });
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

// Apaga as linhas do console. O que foi digitado antes continua na seta para cima.
static void LimparConsole() {
    EnterCriticalSection(&g_trava.secao);
    g_linhas.clear();
    ++g_versaoLinhas;
    LeaveCriticalSection(&g_trava.secao);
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
        LimparConsole();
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
    const bool consultaLocal = !linha.empty() && linha[0] == '?';
    const bool ajudaLocal = minuscula == "warone" || minuscula == "warone help" || minuscula == "ajuda-warone" || minuscula == "ajuda-console";
    if (Motor_Enfileirar(linha) && !consultaLocal && !ajudaLocal) NotificarEnvio(linha, LinhaVaiParaServidor(linha));
}

// Cada tipo de linha leva uma marca na primeira coluna, além da cor: quem não distingue as cores lê a marca.
static const char* const MARCAS_DAS_LINHAS[] = { "", ICON_FA_ANGLE_RIGHT, ICON_FA_ARROW_LEFT, ICON_FA_XMARK, ICON_FA_TRIANGLE_EXCLAMATION, ICON_FA_CHECK };

static void AdicionarLinhaQuebrada(std::vector<LinhaVisualConsole>& saida, CorDaLinha cor, const char* inicio, const char* fim, bool continuacao) {
    LinhaVisualConsole linha{};
    linha.cor = cor;
    linha.texto.assign(inicio, static_cast<size_t>(fim - inicio));
    linha.continuacao = continuacao;
    saida.push_back(std::move(linha));
}

static float EscalaFonteConsole() {
    if (!g_fonteConsole || g_fonteConsole->FontSize <= 0.0f) return 1.0f;
    const float escala = ImGui::GetFontSize() / g_fonteConsole->FontSize;
    return std::isfinite(escala) && escala > 0.0f ? escala : 1.0f;
}

static void QuebrarLinhaConsole(const LinhaDoConsole& origem, int idioma, float largura,
                                std::vector<LinhaVisualConsole>& saida) {
    const std::string& textoCompleto = origem.texto[idioma];
    const char* inicioTexto = textoCompleto.c_str();
    const char* fimTexto = inicioTexto + textoCompleto.size();
    if (origem.cor == COR_COMANDO && textoCompleto.size() >= 2 && textoCompleto[0] == '>' && textoCompleto[1] == ' ') {
        inicioTexto += 2;
    }
    if (inicioTexto == fimTexto) {
        AdicionarLinhaQuebrada(saida, origem.cor, inicioTexto, fimTexto, false);
        return;
    }

    bool continuacao = false;
    while (inicioTexto < fimTexto) {
        const char* fimLinha = std::find(inicioTexto, fimTexto, '\n');
        const char* cursor = inicioTexto;
        if (cursor == fimLinha) {
            AdicionarLinhaQuebrada(saida, origem.cor, cursor, cursor, continuacao);
            continuacao = true;
        }
        while (cursor < fimLinha) {
            const float escalaFonte = EscalaFonteConsole();
            const char* fimFragmento = g_fonteConsole->CalcWordWrapPositionA(escalaFonte, cursor, fimLinha, largura);
            if (fimFragmento <= cursor) {
                const unsigned char primeiro = static_cast<unsigned char>(*cursor);
                const size_t bytes = primeiro < 0x80 ? 1 : ((primeiro & 0xE0) == 0xC0 ? 2 : ((primeiro & 0xF0) == 0xE0 ? 3 : 4));
                const size_t restantes = static_cast<size_t>(fimLinha - cursor);
                fimFragmento = cursor + std::min(bytes, restantes);
            }
            AdicionarLinhaQuebrada(saida, origem.cor, cursor, fimFragmento, continuacao);
            continuacao = true;
            cursor = fimFragmento;
            while (cursor < fimLinha && (*cursor == ' ' || *cursor == '\t')) ++cursor;
        }
        if (fimLinha == fimTexto) break;
        inicioTexto = fimLinha + 1;
    }
}

static void AtualizarLinhasVisuais(float largura) {
    std::vector<LinhaDoConsole> copia;
    unsigned long long versao = 0;
    int idioma = 0;
    EnterCriticalSection(&g_trava.secao);
    versao = g_versaoLinhas;
    idioma = g_idioma;
    const bool desatualizada = versao != g_versaoLinhasVisuais || idioma != g_idiomaLinhasVisuais ||
        std::fabs(largura - g_larguraLinhasVisuais) > 1.0f;
    if (desatualizada) copia = g_linhas;
    LeaveCriticalSection(&g_trava.secao);
    if (!desatualizada) return;

    std::vector<LinhaVisualConsole> novas;
    novas.reserve(copia.size() * 2);
    for (const LinhaDoConsole& linha : copia) {
        QuebrarLinhaConsole(linha, idioma, std::max(32.0f, largura), novas);
    }
    g_linhasVisuais.swap(novas);
    g_versaoLinhasVisuais = versao;
    g_idiomaLinhasVisuais = idioma;
    g_larguraLinhasVisuais = largura;
}

static void AbaConsole() {
    float alturaDaEntrada = ImGui::GetFrameHeightWithSpacing() + 2.0f * g_escala;
    ImGui::PushFont(g_fonteConsole);
    ImGui::PushStyleColor(ImGuiCol_ChildBg, tema::FundoAfundado);
    ImGui::PushStyleColor(ImGuiCol_Border, tema::Divisor);
    ImGui::BeginChild("linhas", ImVec2(0, -alturaDaEntrada), true);
    float colunaDoTexto = ImGui::GetStyle().WindowPadding.x + 20.0f * g_escala;
    AtualizarLinhasVisuais(ImGui::GetContentRegionAvail().x - colunaDoTexto);
    bool rolar = false;
    EnterCriticalSection(&g_trava.secao);
    rolar = g_rolarParaOFim;
    g_rolarParaOFim = false;
    LeaveCriticalSection(&g_trava.secao);
    ImGuiListClipper cortador;
    cortador.Begin((int)g_linhasVisuais.size());
    while (cortador.Step()) {
        for (int i = cortador.DisplayStart; i < cortador.DisplayEnd; i++) {
            const LinhaVisualConsole& linha = g_linhasVisuais[i];
            ImGui::PushStyleColor(ImGuiCol_Text, CORES_DAS_LINHAS[linha.cor]);
            ImGui::TextUnformatted(linha.continuacao ? "" : MARCAS_DAS_LINHAS[linha.cor]);
            ImGui::SameLine(colunaDoTexto);
            ImGui::TextUnformatted(linha.texto.c_str());
            ImGui::PopStyleColor();
        }
    }
    if (rolar) {
        ImGui::SetScrollHereY(1.0f);
    }
    ImGui::EndChild();
    ImGui::PopStyleColor(2);
    ImGui::PopFont();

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
    // o botão de limpar leva o nome quando há largura; na janela estreita fica só o ícone
    std::string limpar = ImGui::GetContentRegionAvail().x > 560.0f * g_escala ? ComIcone(ICON_FA_ERASER, T("Limpar")) : std::string(ICON_FA_ERASER);
    float larguraDoLimpar = ImGui::CalcTextSize(limpar.c_str()).x + ImGui::GetStyle().FramePadding.x * 2.0f;
    ImGui::SetNextItemWidth(-(larguraDoBotao + larguraDoLimpar + ImGui::GetStyle().ItemSpacing.x * 2.0f));
    if (g_focarEntrada) {
        ImGui::SetKeyboardFocusHere();
        g_focarEntrada = false;
    }
    ImVec2 cantoDaEntrada = ImGui::GetCursorScreenPos();
    bool enviar;
    {
        ComBorda borda;
        // o que se digita sai na letra do console, num campo da mesma altura dos botões ao lado
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(ImGui::GetStyle().FramePadding.x, (ImGui::GetFrameHeight() - g_fonteConsole->FontSize) * 0.5f));
        ImGui::PushFont(g_fonteConsole);
        enviar = ImGui::InputTextWithHint("##entrada", T("CVar, comando nativo, ?texto ou comando de administrador"), g_entrada, sizeof(g_entrada),
                                          ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_CallbackCompletion | ImGuiInputTextFlags_CallbackHistory,
                                          AoEditarEntrada);
        ImGui::PopFont();
        ImGui::PopStyleVar();
    }
    float larguraDaEntrada = ImGui::GetItemRectSize().x;
    ImGui::SameLine();
    enviar = BotaoPrincipal(rotuloDeEnviar) || enviar;
    ImGui::SameLine();
    if (ImGui::Button((limpar + "###limpar").c_str())) {
        LimparConsole();
        g_focarEntrada = true;
    }
    Dica(T("Apaga as linhas do console. O que você digitou antes continua na seta para cima."));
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
                bool doConsole = false;
                for (int k = 0; COMANDOS_DO_CONSOLE[k]; k++) {
                    doConsole = doConsole || g_sugestoes[i] == COMANDOS_DO_CONSOLE[k];
                }
                ImGui::TextDisabled("%s", administrador ? T("Comando de administrador") : (doConsole ? T("Comando do console") : T("Comando do jogo")));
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
    if (texto.empty() || !ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled)) return;
    const float e = std::max(0.75f, g_escala);
    const float larguraDisponivel = std::max(80.0f * e, ImGui::GetIO().DisplaySize.x - 32.0f * e);
    const float larguraMaxima = std::min(480.0f * e, larguraDisponivel);
    ImGui::BeginTooltip();
    ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + larguraMaxima);
    ImGui::TextUnformatted(texto.c_str());
    ImGui::PopTextWrapPos();
    ImGui::EndTooltip();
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
    if (controle.tipo != CTL_ENTREGA || controle.campos.size() < 4) {
        return;
    }
    if (sugestao.empty()) {
        Campo& forma = controle.campos[2];
        forma.valor.clear();
        forma.mostrado.clear();
        controle.campos[3].valor.clear();
        controle.campos[3].mostrado.clear();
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

// Abre uma lista de escolha com a seta fina da proposta, no lugar do botão de seta da biblioteca.
static bool AbrirLista(const char* id, const char* previa, ImGuiComboFlags extras = 0) {
    ImDrawList* desenho = ImGui::GetWindowDrawList();
    ImVec2 de = ImGui::GetCursorScreenPos();
    float largura = ImGui::CalcItemWidth(), altura = ImGui::GetFrameHeight(), e = g_escala;
    bool aberta = ImGui::BeginCombo(id, previa, extras | ImGuiComboFlags_NoArrowButton);
    const char* seta = ICON_FA_CHEVRON_DOWN;
    ImVec2 tamanho = g_fonteApoio->CalcTextSizeA(g_fonteApoio->FontSize, 100000.0f, 0.0f, seta);
    ImVec2 fim(de.x + largura, de.y + altura);
    float x = fim.x - tamanho.x - 10.0f * e;
    // um fundo atrás da seta, para um nome comprido não passar por baixo dela
    desenho->AddRectFilled(ImVec2(x - 5.0f * e, de.y + 2.0f), ImVec2(fim.x - 2.0f, fim.y - 2.0f), ImGui::GetColorU32(ImGuiCol_FrameBg), 3.0f * e);
    desenho->AddText(g_fonteApoio, g_fonteApoio->FontSize, ImVec2(x, de.y + (altura - tamanho.y) * 0.5f), ImGui::GetColorU32(tema::TextoDeApoio), seta);
    return aberta;
}

static void AdicionarOpcaoUnica(std::vector<Opcao>& opcoes, const std::string& valor, const std::string& rotulo) {
    if (std::any_of(opcoes.begin(), opcoes.end(), [&](const Opcao& atual) { return atual.valor == valor; })) return;
    opcoes.push_back({rotulo, valor});
}

static std::string NomeDaClasseXml(char codigo) {
    switch (codigo) {
        case 'R': return T("Fuzileiro");
        case 'M': return T("Médico");
        case 'E': return T("Engenheiro");
        case 'S': return T("Sniper");
        default: return Formatar(T("Código %c, nome não validado"), codigo);
    }
}

static std::string NomeDoSlotXml(const std::string& slot) {
    if (slot == "helmet") return std::string(T("Capacete")) + " · helmet";
    if (slot == "vest") return std::string(T("Colete")) + " · vest";
    if (slot == "boots") return std::string(T("Botas")) + " · boots";
    if (slot == "gloves") return std::string(T("Luvas")) + " · gloves";
    return slot;
}

static void PrepararFiltrosXml(Campo& campo, const std::vector<Dado>& dados) {
    if (campo.filtrosXmlCarregados) return;
    campo.classesDisponiveis.clear();
    campo.categoriasDisponiveis.clear();
    campo.tiposDisponiveis.clear();
    campo.slotsDisponiveis.clear();
    campo.classesDisponiveis.push_back({T("Todas as classes"), ""});
    campo.categoriasDisponiveis.push_back({T("Todas as categorias"), ""});
    campo.tiposDisponiveis.push_back({T("Todos os tipos XML"), ""});
    campo.slotsDisponiveis.push_back({T("Todos os slots"), ""});

    bool temClasseVazia = false, temCodigoNaoMapeado = false, temCategoriaVazia = false, temTipoVazio = false, temSlotVazio = false;
    std::vector<char> codigos;
    for (const Dado& dado : dados) {
        if (dado.classesXml.empty()) temClasseVazia = true;
        if (dado.categoriaXml.empty()) temCategoriaVazia = true;
        if (dado.tipoRaizXml.empty()) temTipoVazio = true;
        if (dado.slotsXml.empty()) temSlotVazio = true;
        for (char codigo : dado.classesXml) {
            if (codigo < 'A' || codigo > 'Z') continue;
            if (std::find(codigos.begin(), codigos.end(), codigo) == codigos.end()) codigos.push_back(codigo);
            if (std::string("RMES").find(codigo) == std::string::npos) temCodigoNaoMapeado = true;
        }
        if (!dado.categoriaXml.empty()) {
            const std::string valor = Minusculas(dado.categoriaXml);
            std::string grupo = dado.grupo.empty() ? "" : Tr(dado.grupo);
            std::string rotulo = grupo.empty() || grupo == "Outros"
                                     ? dado.categoriaXml
                                     : grupo + " · " + dado.categoriaXml;
            AdicionarOpcaoUnica(campo.categoriasDisponiveis, valor, rotulo);
        }
        if (!dado.tipoRaizXml.empty()) {
            AdicionarOpcaoUnica(campo.tiposDisponiveis, Minusculas(dado.tipoRaizXml), dado.tipoRaizXml);
        }
        for (const std::string& slot : dado.slotsXml) {
            AdicionarOpcaoUnica(campo.slotsDisponiveis, Minusculas(slot), NomeDoSlotXml(slot));
        }
    }
    std::sort(codigos.begin(), codigos.end());
    for (char codigo : codigos) {
        AdicionarOpcaoUnica(campo.classesDisponiveis, std::string(1, codigo), NomeDaClasseXml(codigo));
    }
    AdicionarOpcaoUnica(campo.classesDisponiveis, "@classe-sed-sem-mapa", T("SED · compatibilidade sem dados"));
    if (temCodigoNaoMapeado) {
        AdicionarOpcaoUnica(campo.classesDisponiveis, "@nao-mapeada", T("Códigos sem classe validada"));
    }
    if (temClasseVazia) {
        AdicionarOpcaoUnica(campo.classesDisponiveis, "@sem-classe", T("Classe não informada"));
    }
    if (temCategoriaVazia) {
        AdicionarOpcaoUnica(campo.categoriasDisponiveis, "@sem-categoria", T("Categoria não informada"));
    }
    if (temTipoVazio) {
        AdicionarOpcaoUnica(campo.tiposDisponiveis, "@sem-tipo", T("Tipo XML não informado"));
    }
    if (temSlotVazio) {
        AdicionarOpcaoUnica(campo.slotsDisponiveis, "@sem-slot", T("Sem slot declarado"));
    }
    auto ordenar = [](std::vector<Opcao>& opcoes) {
        if (opcoes.size() > 1) {
            std::sort(opcoes.begin() + 1, opcoes.end(), [](const Opcao& a, const Opcao& b) {
                return Minusculas(a.rotulo) < Minusculas(b.rotulo);
            });
        }
    };
    ordenar(campo.classesDisponiveis);
    ordenar(campo.categoriasDisponiveis);
    ordenar(campo.tiposDisponiveis);
    ordenar(campo.slotsDisponiveis);
    campo.filtrosXmlCarregados = true;
}

static bool ComboFiltroXml(const char* id, const char* rotulo, const std::vector<Opcao>& opcoes, std::string& valor, float largura) {
    if (opcoes.size() < 2) return false;
    auto selecionada = std::find_if(opcoes.begin(), opcoes.end(), [&](const Opcao& opcao) { return opcao.valor == valor; });
    const std::string nome = valor.empty() ? std::string(T("Todas")) : (selecionada == opcoes.end() ? opcoes[0].rotulo : selecionada->rotulo);
    const std::string previa = valor.empty() ? std::string(rotulo) + ": " + nome : nome;
    ImGui::SetNextItemWidth(largura);
    if (!AbrirLista(id, previa.c_str(), ImGuiComboFlags_HeightLargest)) {
        Dica(nome);
        return false;
    }
    bool mudou = false;
    for (const Opcao& opcao : opcoes) {
        const bool ativa = opcao.valor == valor;
        if (ImGui::Selectable(opcao.rotulo.c_str(), ativa)) {
            valor = opcao.valor;
            mudou = true;
        }
    }
    ImGui::EndCombo();
    return mudou;
}

static bool DadoPassaClasseXml(const Dado& dado, const std::string& filtro) {
    if (filtro.empty()) return true;
    if (filtro == "@sem-classe") return dado.classesXml.empty();
    // SED existe como classe do jogo, mas esta build não expõe um código XML validado para associar itens.
    // A opção fica visível e retorna zero itens até haver metadado confiável.
    if (filtro == "@classe-sed-sem-mapa") return false;
    if (filtro == "@nao-mapeada") {
        return std::any_of(dado.classesXml.begin(), dado.classesXml.end(), [](char codigo) {
            return codigo < 'A' || codigo > 'Z' || std::string("RMES").find(codigo) == std::string::npos;
        });
    }
    return dado.classesXml.find(filtro) != std::string::npos;
}

static bool DadoPassaCategoriaXml(const Dado& dado, const std::string& filtro) {
    if (filtro.empty()) return true;
    if (filtro == "@sem-categoria") return dado.categoriaXml.empty();
    return Minusculas(dado.categoriaXml) == filtro;
}

static bool DadoPassaTipoXml(const Dado& dado, const std::string& filtro) {
    if (filtro.empty()) return true;
    if (filtro == "@sem-tipo") return dado.tipoRaizXml.empty();
    return Minusculas(dado.tipoRaizXml) == filtro;
}

static std::vector<Opcao> OpcoesXmlDependentes(const std::vector<Dado>& dados, const Campo& campo, int campoMeta) {
    std::vector<Opcao> opcoes;
    const std::vector<Opcao>* completas = nullptr;
    if (campoMeta == 0) completas = &campo.categoriasDisponiveis;
    else if (campoMeta == 1) completas = &campo.tiposDisponiveis;
    else completas = &campo.slotsDisponiveis;
    if (!completas || completas->empty()) return opcoes;
    opcoes.push_back(completas->front());

    bool semValor = false;
    for (const Dado& dado : dados) {
        if (!DadoPassaClasseXml(dado, campo.filtroClasseXml)) continue;
        if (campoMeta >= 1 && !DadoPassaCategoriaXml(dado, campo.filtroCategoriaXml)) continue;
        if (campoMeta >= 2 && !DadoPassaTipoXml(dado, campo.filtroTipoXml)) continue;

        if (campoMeta == 0) {
            if (dado.categoriaXml.empty()) semValor = true;
            else {
                const std::string valor = Minusculas(dado.categoriaXml);
                const std::string grupo = dado.grupo.empty() ? "" : Tr(dado.grupo);
                const std::string rotulo = grupo.empty() || grupo == "Outros" ? dado.categoriaXml : grupo + " · " + dado.categoriaXml;
                AdicionarOpcaoUnica(opcoes, valor, rotulo);
            }
        } else if (campoMeta == 1) {
            if (dado.tipoRaizXml.empty()) semValor = true;
            else AdicionarOpcaoUnica(opcoes, Minusculas(dado.tipoRaizXml), dado.tipoRaizXml);
        } else {
            if (dado.slotsXml.empty()) semValor = true;
            else for (const std::string& slot : dado.slotsXml) {
                AdicionarOpcaoUnica(opcoes, Minusculas(slot), NomeDoSlotXml(slot));
            }
        }
    }

    if (semValor) {
        const char* valorSem = campoMeta == 0 ? "@sem-categoria" : (campoMeta == 1 ? "@sem-tipo" : "@sem-slot");
        auto encontrado = std::find_if(completas->begin(), completas->end(), [&](const Opcao& opcao) { return opcao.valor == valorSem; });
        if (encontrado != completas->end()) opcoes.push_back(*encontrado);
    }
    if (opcoes.size() > 1) {
        std::sort(opcoes.begin() + 1, opcoes.end(), [](const Opcao& a, const Opcao& b) {
            return Minusculas(a.rotulo) < Minusculas(b.rotulo);
        });
    }
    return opcoes;
}

static bool FiltroXmlDisponivel(const std::vector<Opcao>& opcoes, const std::string& valor) {
    return valor.empty() || std::any_of(opcoes.begin(), opcoes.end(), [&](const Opcao& opcao) { return opcao.valor == valor; });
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
    if (!semEscolha && campo.lista == LISTA_MISSOES && campo.tipo == CAMPO_DADOS) {
        previa = RotuloDaMissao(campo.mostrado);
    }
    ImGui::SetNextItemWidth(largura);
    const ImVec2 tamanhoDaTela = ImGui::GetIO().DisplaySize;
    const float larguraMinimaLista = std::min(440.0f * g_escala, std::max(280.0f * g_escala, tamanhoDaTela.x - 24.0f * g_escala));
    const float larguraMaximaLista = std::max(larguraMinimaLista, std::min(900.0f * g_escala, tamanhoDaTela.x - 24.0f * g_escala));
    const float alturaMaximaLista = std::max(240.0f * g_escala, std::min(520.0f * g_escala, tamanhoDaTela.y - 24.0f * g_escala));
    ImGui::SetNextWindowSizeConstraints(ImVec2(larguraMinimaLista, 0.0f), ImVec2(larguraMaximaLista, alturaMaximaLista));
    if (semEscolha) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyle().Colors[ImGuiCol_TextDisabled]);
    }
    bool aberta = AbrirLista("##escolha", previa.c_str(), ImGuiComboFlags_HeightLargest);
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
            if (ImGui::Selectable(RotuloDaMissao(g_missoes[i].rotulo).c_str(), g_missoes[i].valor == campo.valor)) {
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
                campo.filtro[0] = 0;        // cada vez que a lista abre, a busca começa vazia
                ImGui::SetKeyboardFocusHere();
            }
            ImGui::SetNextItemWidth(-1.0f);
            ImGui::InputTextWithHint("##filtro", T("Digite para procurar"), campo.filtro, sizeof(campo.filtro));
            const bool listaComMetadados = campo.lista == LISTA_ITENS || campo.lista == LISTA_ARMAS || campo.lista == LISTA_EQUIPAMENTOS;
            if (listaComMetadados) {
                PrepararFiltrosXml(campo, dados);
                const bool temFiltrosXml = campo.classesDisponiveis.size() > 1 ||
                    campo.categoriasDisponiveis.size() > 1 || campo.tiposDisponiveis.size() > 1 || campo.slotsDisponiveis.size() > 1;
                if (temFiltrosXml) {
                    ImGui::PushID(&campo);
                    ImGui::TextDisabled("%s", T("Metadados do item"));
                    const float espaco = ImGui::GetStyle().ItemSpacing.x;
                    const float larguraFiltro = std::min(ImGui::GetContentRegionAvail().x,
                        std::max(180.0f * g_escala, (ImGui::GetContentRegionAvail().x - espaco) * 0.5f));
                    if (!campo.filtrosDependentesXmlCarregados || campo.classeDependenteCache != campo.filtroClasseXml) {
                        campo.categoriasDependentes = OpcoesXmlDependentes(dados, campo, 0);
                        campo.classeDependenteCache = campo.filtroClasseXml;
                    }
                    if (!FiltroXmlDisponivel(campo.categoriasDependentes, campo.filtroCategoriaXml)) campo.filtroCategoriaXml.clear();
                    if (!campo.filtrosDependentesXmlCarregados || campo.classeDependenteCache != campo.classeDependenteTipoCache ||
                        campo.categoriaDependenteCache != campo.filtroCategoriaXml) {
                        campo.tiposDependentes = OpcoesXmlDependentes(dados, campo, 1);
                        campo.classeDependenteTipoCache = campo.classeDependenteCache;
                        campo.categoriaDependenteCache = campo.filtroCategoriaXml;
                    }
                    if (!FiltroXmlDisponivel(campo.tiposDependentes, campo.filtroTipoXml)) campo.filtroTipoXml.clear();
                    if (!campo.filtrosDependentesXmlCarregados || campo.classeDependenteCache != campo.classeDependenteSlotCache ||
                        campo.categoriaDependenteCache != campo.categoriaDependenteSlotCache || campo.tipoDependenteCache != campo.filtroTipoXml) {
                        campo.slotsDependentes = OpcoesXmlDependentes(dados, campo, 2);
                        campo.classeDependenteSlotCache = campo.classeDependenteCache;
                        campo.categoriaDependenteSlotCache = campo.categoriaDependenteCache;
                        campo.tipoDependenteCache = campo.filtroTipoXml;
                    }
                    if (!FiltroXmlDisponivel(campo.slotsDependentes, campo.filtroSlotXml)) campo.filtroSlotXml.clear();
                    campo.filtrosDependentesXmlCarregados = true;
                    ComboFiltroXml("##classeXml", T("Classe"), campo.classesDisponiveis, campo.filtroClasseXml, larguraFiltro);
                    Dica(T("XML confirma R/M/E/S. H/A não mapeados; SED sem código XML confirmado nesta versão."));
                    ImGui::SameLine();
                    ComboFiltroXml("##categoriaXml", T("Categoria"), campo.categoriasDependentes, campo.filtroCategoriaXml, larguraFiltro);
                    ImGui::NewLine();
                    ComboFiltroXml("##tipoXml", T("Tipo XML"), campo.tiposDependentes, campo.filtroTipoXml, larguraFiltro);
                    ImGui::SameLine();
                    ComboFiltroXml("##slotXml", T("Slot"), campo.slotsDependentes, campo.filtroSlotXml, larguraFiltro);

                    if (campo.lista == LISTA_ITENS) {
                        const bool temCompatibilidade = std::any_of(dados.begin(), dados.end(), [](const Dado& item) {
                            return !item.compatibilidades.empty() || !item.ofertasVisuaisArma.empty();
                        });
                        if (temCompatibilidade) {
                            ImGui::NewLine();
                            ImGui::Spacing();
                            std::vector<Opcao> opcoesCompatibilidade = {
                                {T("Todas"), ""},
                                {T("Com relação XML"), "@com-relacao"},
                                {T("Sem relação conhecida"), "@sem-relacao"}
                            };
                            const float larguraCompat = std::min(220.0f * g_escala, ImGui::GetContentRegionAvail().x * 0.30f);
                            ComboFiltroXml("##compatibilidadeXml", T("Compatibilidade"), opcoesCompatibilidade,
                                           campo.filtroCompatibilidade, larguraCompat);
                            ImGui::SameLine();
                            ImGui::SetNextItemWidth(std::max(120.0f * g_escala, ImGui::GetContentRegionAvail().x * 0.34f));
                            ImGui::InputTextWithHint("##armaBaseCompat", T("Filtrar por ID da arma base"), campo.filtroArmaBase, sizeof(campo.filtroArmaBase));
                            ImGui::SameLine();
                            ImGui::SetNextItemWidth(-1.0f);
                            ImGui::InputTextWithHint("##ofertaVisualCompat", T("Filtrar skin pela oferta de arma"), campo.filtroOfertaVisual, sizeof(campo.filtroOfertaVisual));
                        }
                    }
                    ImGui::PopID();
                }
            }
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
                if (!campo.filtroClasseXml.empty()) {
                    serve = DadoPassaClasseXml(dados[i], campo.filtroClasseXml);
                }
                if (serve && !campo.filtroCategoriaXml.empty()) {
                    serve = campo.filtroCategoriaXml == "@sem-categoria" ? dados[i].categoriaXml.empty()
                                                                           : Minusculas(dados[i].categoriaXml) == campo.filtroCategoriaXml;
                }
                if (serve && !campo.filtroTipoXml.empty()) {
                    serve = campo.filtroTipoXml == "@sem-tipo" ? dados[i].tipoRaizXml.empty()
                                                               : Minusculas(dados[i].tipoRaizXml) == campo.filtroTipoXml;
                }
                if (serve && !campo.filtroSlotXml.empty()) {
                    if (campo.filtroSlotXml == "@sem-slot") {
                        serve = dados[i].slotsXml.empty();
                    } else {
                        serve = std::any_of(dados[i].slotsXml.begin(), dados[i].slotsXml.end(), [&](const std::string& slot) {
                            return Minusculas(slot) == campo.filtroSlotXml;
                        });
                    }
                }
                if (serve && campo.filtroCompatibilidade == "@com-relacao") {
                    serve = !dados[i].compatibilidades.empty() || !dados[i].ofertasVisuaisArma.empty();
                } else if (serve && campo.filtroCompatibilidade == "@sem-relacao") {
                    serve = dados[i].compatibilidades.empty() && dados[i].ofertasVisuaisArma.empty();
                }
                const std::string armaBase = Minusculas(Aparar(campo.filtroArmaBase));
                if (serve && !armaBase.empty()) {
                    serve = Dados_CompatibilidadeEncontrada(dados[i], armaBase);
                }
                const std::string ofertaVisual = Minusculas(Aparar(campo.filtroOfertaVisual));
                if (serve && !ofertaVisual.empty()) {
                    serve = Dados_VinculoVisualEncontrado(dados[i], ofertaVisual);
                }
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
        const std::string alvo = Minusculas(Aparar(controle.alvo));
        const bool comandoDoServidorDaPartida = alvo.compare(0, 14, "cl_ds_command ") == 0;
        if (controle.tipo == CTL_ENTREGA ||
            ((controle.tipo == CTL_BOTAO || controle.tipo == CTL_ALTERNAR_COMANDO) &&
             (!ComandoDeAdministrador(controle.alvo).empty() || comandoDoServidorDaPartida))) {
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
        { "combate", ICON_FA_BOLT }, { "bot", ICON_FA_USERS }, { "tela", ICON_FA_DISPLAY }, { "teste", ICON_FA_TERMINAL },
        { "observacao", ICON_FA_CIRCLE_QUESTION },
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
    if (comando == "screen") return ICON_FA_CAMERA;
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
    if (comando == "screen") return T("Capturar");
    if (comando == "premios" || comando == "premio") return T("Ver prêmios");
    if (comando == "caixas" || comando == "caixa") return T("Ver contagem");
    if (comando == "giveachievement") return T("Enviar");
    if (comando == "giveitem") return alvo.find(":caixas}") != std::string::npos ? T("Abrir") : T("Enviar");
    if (comando == "item" || comando == "findachievements") return T("Buscar");
    return T("Enviar");
}

// Linha que mexe em muita gente ou não tem volta por comando: pede confirmação antes de sair.
static bool LinhaDeRisco(const std::string& linha) {
#if defined(WARONE_DEV20)
    return ComandoDeAdministrador(linha) == "ban";
#else
    return ComandoDeAdministrador(linha) == "ban" || linha.find("@all") != std::string::npos;
#endif
}

static ImGuiID g_confirmando = 0;           // o controle que está esperando a confirmação
static std::string g_linhaAConfirmar;

// O último comando que um controle mandou ao servidor: o estado dele aparece junto do controle até a resposta chegar.
static ImGuiID g_enviouControle = 0;
static DWORD g_enviouEm = 0;
static std::string g_enviouComandoAdmin;
static unsigned long long g_versaoRespostaAdminAoEnviar = 0;

static void EnviarDoPainel(ImGuiID controle, const std::string& linha, const std::string& descricao = "") {
    Console_Linha(COR_COMANDO, "> %s", linha.c_str());
    const bool adminBackend = linha.compare(0, 8, "/remote ") == 0;
#if defined(WARONE_DEV20)
    unsigned long long versaoResposta = 0;
    std::string comandoResposta, textoResposta;
    if (adminBackend) {
        if (!Motor_ChatPronto()) {
            Console_Linha(COR_ERRO, T("Não enviei: o dispatcher admin_cmd do cliente não está pronto."));
            Interface_NotificarToast(TOAST_FALHA_LOCAL, true);
            g_enviouControle = 0;
            return;
        }
        versaoResposta = Motor_RespostaAdmin(comandoResposta, textoResposta);
    }
#endif
    if (!Motor_Enfileirar(linha)) {
        Interface_NotificarToast(TOAST_FALHA_LOCAL, adminBackend);
        g_enviouControle = 0;
        return;
    }
    const std::string minuscula = Minusculas(Aparar(linha));
    if ((minuscula.empty() || minuscula[0] != '?') && minuscula != "warone" && minuscula != "warone help" &&
        minuscula != "ajuda-warone" && minuscula != "ajuda-console") {
        const bool vaiParaServidor = LinhaVaiParaServidor(linha);
        if (!descricao.empty() && descricao != linha) {
            Interface_NotificarToast(TOAST_NA_FILA, vaiParaServidor, !vaiParaServidor,
                                     Formatar(T("Solicitado: %s"), descricao.c_str()));
        } else {
            NotificarEnvio(linha, vaiParaServidor);
        }
    }
    if (adminBackend) {
        g_enviouControle = controle;
        g_enviouEm = GetTickCount();
#if defined(WARONE_DEV20)
        g_versaoRespostaAdminAoEnviar = versaoResposta;
        g_enviouComandoAdmin = ComandoDeAdministrador(linha);
        if (g_enviouComandoAdmin == "ajuda" || g_enviouComandoAdmin == "comandos") g_enviouComandoAdmin = "help";
        else if (g_enviouComandoAdmin == "itens") g_enviouComandoAdmin = "item";
        else if (g_enviouComandoAdmin == "caixa") g_enviouComandoAdmin = "caixas";
        else if (g_enviouComandoAdmin == "premio") g_enviouComandoAdmin = "premios";
#endif
    }
}

// Enviado e esperando, ou sem resposta: escrito embaixo do controle que enviou. Some quando a resposta chega (ela
// fica na aba Console) ou no envio seguinte.
static void EstadoDoEnvio(ImGuiID controle, float coluna) {
    if (controle != g_enviouControle) {
        return;
    }
    DWORD passado = GetTickCount() - g_enviouEm;
#if defined(WARONE_DEV20)
    std::string comando, resultado;
    const unsigned long long versaoResposta = Motor_RespostaAdmin(comando, resultado);
    if (versaoResposta > g_versaoRespostaAdminAoEnviar && comando == g_enviouComandoAdmin) {
        g_enviouControle = 0;
        g_enviouComandoAdmin.clear();
        return;
    }
#endif
    if (passado > 20000) {
        g_enviouControle = 0;
        g_enviouComandoAdmin.clear();
        return;
    }
    bool esperando = passado < 15000;
    ImGui::SetCursorPosX(coluna);
    ImGui::PushFont(g_fonteApoio);
    ImGui::TextColored(esperando ? tema::Aviso : tema::Erro, "%s",
                       ComIcone(esperando ? ICON_FA_CLOCK : ICON_FA_CIRCLE_XMARK, T(esperando ? "Enviado, esperando o servidor" : "Sem resposta em 15 segundos")).c_str());
    ImGui::PopFont();
}

// Envia na hora, ou abre o pedido de confirmação se a linha é de risco.
static void PedirEnvio(ImGuiID controle, const std::string& linha, const std::string& descricao = "") {
    if (LinhaDeRisco(linha)) {
        g_confirmando = controle;
        g_linhaAConfirmar = linha;
        return;
    }
    g_confirmando = 0;
    EnviarDoPainel(controle, linha, descricao);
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
        EnviarDoPainel(controle, linhaAtual);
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

static void CampoDeEscolha(Controle& controle, Campo& campo, float largura);

// ---- as chances das caixas -----------------------------------------------------------------------------------------
// Tela do grupo Warbox: escolhe-se a caixa, o painel pede as chances ao servidor em silêncio e mostra uma tabela por
// grupo de prêmios, com o original ao lado do valor de agora. Mudar a chance de um prêmio ajusta os outros do grupo
// na mesma proporção, para a soma continuar em 100%. Nada vai para o servidor até apertar Aplicar; o ajuste mora
// num arquivo à parte do emulador, e Restaurar devolve a caixa ao que o jogo traz.
static Controle g_controleDasChances;           // só para reaproveitar a lista de escolha, com a busca
static std::string g_caixaDasChances;           // a caixa que está na tela
static ChancesDaCaixa g_chancesDoServidor;
static std::vector<double> g_chanceAgora;       // por prêmio, em por cento
static std::vector<int> g_garantiaAgora;        // por prêmio
static bool g_chancesChegaram = false;
static bool g_chancesFalhaLocal = false;
static unsigned g_versaoDasChancesVista = 0;
static DWORD g_repedirChancesEm = 0;
#if !defined(WARONE_DEV20)
static DWORD g_chancesPedidasEm = 0;
static bool g_chancesToastTimeoutEnviado = false;
#endif

static double SomaDoGrupo(int grupo, bool original) {
    double soma = 0.0;
    for (size_t i = 0; i < g_chancesDoServidor.premios.size(); i++) {
        const ChanceDaCaixa& p = g_chancesDoServidor.premios[i];
        if (p.grupo == grupo) {
            soma += original ? p.pesoOriginal : p.pesoAtual;
        }
    }
    return soma;
}

static void ChancesDoServidorParaATela() {
    g_chanceAgora.assign(g_chancesDoServidor.premios.size(), 0.0);
    g_garantiaAgora.assign(g_chancesDoServidor.premios.size(), 0);
    for (size_t i = 0; i < g_chancesDoServidor.premios.size(); i++) {
        const ChanceDaCaixa& p = g_chancesDoServidor.premios[i];
        double soma = SomaDoGrupo(p.grupo, false);
        g_chanceAgora[i] = soma > 0.0 ? p.pesoAtual * 100.0 / soma : 0.0;
        g_garantiaAgora[i] = p.garantiaAtual;
    }
}

// O número com vírgula nos idiomas que usam vírgula, e com as casas que o tamanho dele pede.
static std::string NumeroDaChance(double valor, bool comSinal) {
    char texto[48];
    sprintf_s(texto, valor > 0.0 && valor < 0.1 ? "%.3f" : "%.2f", valor);
    if (g_idioma == IDIOMA_PT || g_idioma == IDIOMA_ES || g_idioma == IDIOMA_RU) {
        for (char* p = texto; *p; p++) {
            if (*p == '.') *p = ',';
        }
    }
    return std::string(texto) + (comSinal ? "%" : "");
}

// "1 em 200", "1 em 82", "1 em 2,6": sem casas quando o número é grande, com uma quando é pequeno.
static std::string NumeroDaMedia(double valor) {
    char texto[48];
    sprintf_s(texto, valor >= 10.0 ? "%.0f" : "%.1f", valor);
    size_t tamanho = strlen(texto);
    if (tamanho > 2 && texto[tamanho - 2] == '.' && texto[tamanho - 1] == '0') {
        texto[tamanho - 2] = 0;
    }
    if (g_idioma == IDIOMA_PT || g_idioma == IDIOMA_ES || g_idioma == IDIOMA_RU) {
        for (char* p = texto; *p; p++) {
            if (*p == '.') *p = ',';
        }
    }
    return texto;
}

static std::string FormaDoPremio(const std::string& forma) {
    if (forma.compare(0, 2, "q:") == 0) {
        return Formatar(T("%d unidades"), atoi(forma.c_str() + 2));
    }
    if (forma.compare(0, 2, "e:") == 0) {
        int quanto = atoi(forma.c_str() + 2);
        if (forma.find("hour") != std::string::npos) return Formatar(T(quanto == 1 ? "Por %d hora" : "Por %d horas"), quanto);
        if (forma.find("month") != std::string::npos) return Formatar(T(quanto == 1 ? "Por %d mês" : "Por %d meses"), quanto);
        return Formatar(T(quanto == 1 ? "Por %d dia" : "Por %d dias"), quanto);
    }
    return T("Definitiva");
}

// "2026-10-07T21:40:00.000Z" vira o dia e a hora daqui: "07/10 18:40".
static std::string QuandoFoi(const std::string& iso) {
    SYSTEMTIME utc, local;
    memset(&utc, 0, sizeof(utc));
    int ano = 0, mes = 0, dia = 0, hora = 0, minuto = 0;
    if (sscanf_s(iso.c_str(), "%d-%d-%dT%d:%d", &ano, &mes, &dia, &hora, &minuto) != 5) {
        return iso;
    }
    utc.wYear = (WORD)ano; utc.wMonth = (WORD)mes; utc.wDay = (WORD)dia; utc.wHour = (WORD)hora; utc.wMinute = (WORD)minuto;
    if (!SystemTimeToTzSpecificLocalTime(nullptr, &utc, &local)) {
        local = utc;
    }
    return Formatar("%02d/%02d %02d:%02d", local.wDay, local.wMonth, local.wHour, local.wMinute);
}

// Muda a chance de um prêmio; os outros do mesmo grupo se ajustam na mesma proporção.
static void MudarChance(size_t qual, double nova) {
    if (nova < 0.0) nova = 0.0;
    if (nova > 100.0) nova = 100.0;
    int grupo = g_chancesDoServidor.premios[qual].grupo;
    double outros = 0.0;
    int quantos = 0;
    for (size_t i = 0; i < g_chanceAgora.size(); i++) {
        if (i != qual && g_chancesDoServidor.premios[i].grupo == grupo) {
            outros += g_chanceAgora[i];
            quantos++;
        }
    }
    for (size_t i = 0; i < g_chanceAgora.size(); i++) {
        if (i != qual && g_chancesDoServidor.premios[i].grupo == grupo) {
            g_chanceAgora[i] = outros > 0.0 ? g_chanceAgora[i] * (100.0 - nova) / outros : (100.0 - nova) / (double)quantos;
        }
    }
    g_chanceAgora[qual] = quantos ? nova : 100.0;
}

static bool GrupoMudou(int grupo) {
    for (size_t i = 0; i < g_chanceAgora.size(); i++) {
        const ChanceDaCaixa& p = g_chancesDoServidor.premios[i];
        if (p.grupo != grupo) {
            continue;
        }
        double soma = SomaDoGrupo(grupo, false), doServidor = soma > 0.0 ? p.pesoAtual * 100.0 / soma : 0.0;
        if (g_chanceAgora[i] - doServidor > 0.0005 || doServidor - g_chanceAgora[i] > 0.0005 || g_garantiaAgora[i] != p.garantiaAtual) {
            return true;
        }
    }
    return false;
}

static void TextoADireita(const ImVec4& cor, const std::string& texto) {
    float sobra = ImGui::GetContentRegionAvail().x - ImGui::CalcTextSize(texto.c_str()).x;
    if (sobra > 0.0f) {
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + sobra);
    }
    ImGui::TextColored(cor, "%s", texto.c_str());
}

// O campo em que se escolhe a caixa: criado na primeira vez que é pedido.
static Campo& CaixaDasChances() {
    if (g_controleDasChances.campos.empty()) {
        Campo campo = Campo();
        campo.rotulo = "Caixa";
        campo.tipo = CAMPO_DADOS;
        campo.lista = LISTA_CAIXAS;
        g_controleDasChances.tipo = CTL_BOTAO;
        g_controleDasChances.rotulo = "Chances das caixas";
        g_controleDasChances.campos.push_back(campo);
    }
    return g_controleDasChances.campos[0];
}

static bool PedirChancesAoServidor(DWORD agora) {
    g_chancesFalhaLocal = false;
    if (!Motor_ChatPronto()) {
        g_chancesFalhaLocal = true;
        Console_Linha(COR_ERRO, T("Não enviei: o dispatcher admin_cmd do cliente não está pronto."));
        Interface_NotificarToast(TOAST_FALHA_LOCAL, true);
        return false;
    }
    if (!Motor_PedirChances(g_caixaDasChances)) {
        g_chancesFalhaLocal = true;
        Console_Linha(COR_ERRO, T("O pedido de chances não entrou na fila do cliente."));
        Interface_NotificarToast(TOAST_FALHA_LOCAL, true);
        return false;
    }
#if defined(WARONE_DEV20)
    UNREFERENCED_PARAMETER(agora);
#else
    g_chancesPedidasEm = agora ? agora : 1;
    g_chancesToastTimeoutEnviado = false;
#endif
    Interface_NotificarToast(TOAST_NA_FILA, true);
    return true;
}

static void EditorDeChances() {
    float e = g_escala, margem = ImGui::GetCursorPosX();
    bool empilhado = ImGui::GetContentRegionAvail().x < 640.0f * e;
    float coluna = empilhado ? margem : margem + tema::LarguraDoRotulo * e;
    ImGui::PushID("chances");

    ImGui::Dummy(ImVec2(0.0f, 4.0f * e));
    ImGui::PushFont(g_fonteTitulo);
    ImGui::TextColored(tema::Destaque, "%s", ICON_FA_DICE);
    ImGui::SameLine();
    ImGui::TextUnformatted(T("Chances das caixas"));
    ImGui::PopFont();
    {
        const char* sobre = T("Vale para os próximos sorteios, sem reiniciar o servidor");
        ImVec2 comeco = ImGui::GetItemRectMin(), fimDoTitulo = ImGui::GetItemRectMax();
        float x = fimDoTitulo.x + 12.0f * e, y = comeco.y + (g_fonteTitulo->FontSize - g_fonteApoio->FontSize) * 0.78f;
        if (x + LarguraNaLetraDeApoio(sobre) < ImGui::GetWindowPos().x + ImGui::GetWindowWidth() - 24.0f * e) {
            ImGui::GetWindowDrawList()->AddText(g_fonteApoio, g_fonteApoio->FontSize, ImVec2(x, y), ImGui::GetColorU32(tema::TextoDeApoio), sobre);
        }
    }

    Campo& caixa = CaixaDasChances();
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(T("Caixa"));
    if (!empilhado) {
        ImGui::SameLine(coluna);
    }
    CampoDeEscolha(g_controleDasChances, caixa, LarguraQueCabe(380.0f * e, coluna));
    // a caixa costuma ter um prêmio só com garantia: o número dela fica aqui, ao lado da caixa
    int comGarantia = -1, quantasGarantias = 0;
    if (g_chancesChegaram && g_caixaDasChances == caixa.valor) {
        for (size_t i = 0; i < g_chancesDoServidor.premios.size(); i++) {
            if (g_chancesDoServidor.premios[i].garantiaOriginal > 0) {
                comGarantia = (int)i;
                quantasGarantias++;
            }
        }
    }
    if (quantasGarantias != 1) {
        comGarantia = -1;
    } else {
        MesmaLinhaSeCouber(ImGui::CalcTextSize(T("Garantia na caixa")).x + 140.0f * e, coluna);
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(T("Garantia na caixa"));
        ImGui::SameLine();
        ComBorda borda;
        ImGui::PushFont(g_fonteConsole);
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(8.0f * e, ImGui::GetStyle().FramePadding.y + (g_fonteInterface->FontSize - g_fonteConsole->FontSize) * 0.5f));
        ImGui::SetNextItemWidth(110.0f * e);
        int garantia = g_garantiaAgora[comGarantia];
        if (ImGui::InputInt("##garantiaDaCaixa", &garantia, 0, 0)) {
            g_garantiaAgora[comGarantia] = garantia < 1 ? 1 : (garantia > 100000 ? 100000 : garantia);
        }
        ImGui::PopStyleVar();
        ImGui::PopFont();
        const ChanceDaCaixa& garantido = g_chancesDoServidor.premios[comGarantia];
        Dica(Formatar("%s  (%s: %d)", garantido.rotulo.c_str(), T("Original"), garantido.garantiaOriginal));
    }

    DWORD agora = GetTickCount();
    if (caixa.valor.empty()) {
        g_caixaDasChances.clear();
        ImGui::PushStyleColor(ImGuiCol_Text, tema::TextoDeApoio);
        ImGui::TextWrapped("%s", T("Escolha uma caixa para ver e ajustar a chance de cada prêmio."));
        ImGui::PopStyleColor();
        ImGui::PopID();
        return;
    }
    if (caixa.valor != g_caixaDasChances) {
        g_caixaDasChances = caixa.valor;
        g_chancesChegaram = false;
        g_chancesFalhaLocal = false;
        g_repedirChancesEm = 0;
        PedirChancesAoServidor(agora);
    }
    if (g_repedirChancesEm && (int)(agora - g_repedirChancesEm) > 0) {
        g_repedirChancesEm = 0;
        PedirChancesAoServidor(agora);
    }
    if (Motor_VersaoDasChances() != g_versaoDasChancesVista) {
        ChancesDaCaixa novas;
        Motor_Chances(novas);
        g_versaoDasChancesVista = Motor_VersaoDasChances();
        if (novas.caixa == g_caixaDasChances) {
            g_chancesDoServidor = novas;
            ChancesDoServidorParaATela();
            g_chancesChegaram = true;
        }
    }
    if (!g_chancesChegaram) {
#if defined(WARONE_DEV20)
        ProgressoChances progresso{};
        Motor_ProgressoChances(progresso);
        if (g_chancesFalhaLocal) {
            ImGui::PushStyleColor(ImGuiCol_Text, tema::Erro);
            ImGui::TextWrapped("%s", T("O cliente não conseguiu enviar o pedido. Confira a aba Console e o registro."));
            ImGui::PopStyleColor();
        } else if (progresso.estado == CHANCES_RECEBENDO) {
            ImGui::TextColored(tema::TextoDeApoio, T("Recebendo chances: %d de %d"), static_cast<int>(progresso.recebidas), static_cast<int>(progresso.esperadas));
        } else if (progresso.estado == CHANCES_NA_FILA || progresso.estado == CHANCES_AGUARDANDO) {
            ImGui::TextColored(tema::TextoDeApoio, "%s", ComIcone(ICON_FA_CLOCK, T("Aguardando resposta do Masterserver...")).c_str());
        } else if (progresso.estado == CHANCES_FALHA || progresso.estado == CHANCES_EXPIRADA) {
            ImGui::PushStyleColor(ImGuiCol_Text, progresso.estado == CHANCES_EXPIRADA ? tema::Aviso : tema::Erro);
            ImGui::TextWrapped("%s", progresso.estado == CHANCES_EXPIRADA
                ? T("A consulta não recebeu todos os dados. Confira o Masterserver e tente novamente.")
                : T("O servidor não concluiu a consulta. Confira a aba Console e tente novamente."));
            ImGui::PopStyleColor();
            if (ImGui::Button(T("Tentar de novo"))) PedirChancesAoServidor(agora);
        } else {
            ImGui::PushStyleColor(ImGuiCol_Text, tema::Aviso);
            ImGui::TextWrapped("%s", T("Ainda não há uma resposta completa para esta caixa."));
            ImGui::PopStyleColor();
            if (ImGui::Button(T("Tentar de novo"))) PedirChancesAoServidor(agora);
        }
#else
        if (g_chancesFalhaLocal) {
            ImGui::PushStyleColor(ImGuiCol_Text, tema::Erro);
            ImGui::TextWrapped("%s", T("O cliente não conseguiu enviar o pedido. Confira a aba Console e o registro."));
            ImGui::PopStyleColor();
        } else if (agora - g_chancesPedidasEm < 4000) {
            ImGui::TextColored(tema::TextoDeApoio, "%s", ComIcone(ICON_FA_CLOCK, T("Pedindo as chances ao servidor...")).c_str());
        } else {
            if (!g_chancesToastTimeoutEnviado) {
                Interface_NotificarToast(TOAST_SEM_RESPOSTA, true);
                g_chancesToastTimeoutEnviado = true;
            }
            ImGui::PushStyleColor(ImGuiCol_Text, tema::Aviso);
            ImGui::TextWrapped("%s", T("Nenhuma resposta chegou em 4 segundos. Confira a conexão e o comando chances no Masterserver."));
            ImGui::PopStyleColor();
            if (ImGui::Button(T("Tentar de novo"))) PedirChancesAoServidor(agora);
        }
#endif
        ImGui::PopID();
        return;
    }

    ImGuiID id = ImGui::GetID("aplicar");
    // a caixa está diferente do jogo: uma faixa diz quem mudou e quando, e traz o botão de voltar ao original
    if (!g_chancesDoServidor.por.empty()) {
        std::string aviso = ComIcone(ICON_FA_TRIANGLE_EXCLAMATION, Formatar(T("Esta caixa está diferente do jogo original. Alterada por %s em %s."),
                                                                           g_chancesDoServidor.por.c_str(), QuandoFoi(g_chancesDoServidor.em).c_str()).c_str());
        std::string restaurar = ComIcone(ICON_FA_ROTATE, T("Restaurar o original"));
        float largura = ImGui::GetContentRegionAvail().x, doBotao = LarguraDoBotao(restaurar.c_str());
        bool emDuasLinhas = ImGui::CalcTextSize(aviso.c_str()).x + doBotao + 50.0f * e > largura;
        float altura = (emDuasLinhas ? ImGui::CalcTextSize(aviso.c_str(), nullptr, false, largura - 24.0f * e).y + ImGui::GetFrameHeightWithSpacing() : ImGui::GetFrameHeight()) + 14.0f * e;
        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(tema::Aviso.x, tema::Aviso.y, tema::Aviso.z, 0.07f));
        ImGui::PushStyleColor(ImGuiCol_Border, tema::Aviso);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(10.0f * e, 6.0f * e));
        ImGui::BeginChild("diferente", ImVec2(0.0f, altura), true, ImGuiWindowFlags_AlwaysUseWindowPadding | ImGuiWindowFlags_NoScrollbar);
        if (!emDuasLinhas) {
            ImGui::AlignTextToFramePadding();
        }
        ImGui::PushStyleColor(ImGuiCol_Text, tema::Aviso);
        ImGui::PushTextWrapPos(0.0f);
        ImGui::TextUnformatted(aviso.c_str());
        ImGui::PopTextWrapPos();
        ImGui::PopStyleColor();
        if (!emDuasLinhas) {
            ImGui::SameLine(ImGui::GetWindowWidth() - doBotao - 10.0f * e);
        }
        {
            ComBorda borda;
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
            if (ImGui::Button(restaurar.c_str())) {
                EnviarDoPainel(id, "/remote chances restaurar " + g_caixaDasChances, T("Restaurar chances"));
                g_repedirChancesEm = agora + 900;
            }
            ImGui::PopStyleColor();
        }
        ImGui::EndChild();
        ImGui::PopStyleVar();
        ImGui::PopStyleColor(2);
    }

    // uma tabela por grupo de prêmios: a caixa entrega um prêmio de cada grupo
    static std::map<ImGuiID, float> emEdicao;
    int grupos = 0;
    for (size_t i = 0; i < g_chancesDoServidor.premios.size(); i++) {
        if (g_chancesDoServidor.premios[i].grupo + 1 > grupos) {
            grupos = g_chancesDoServidor.premios[i].grupo + 1;
        }
    }
    bool algumMudou = false;
    for (int g = 0; g < grupos; g++) {
        algumMudou = algumMudou || GrupoMudou(g);
        double somaOriginal = SomaDoGrupo(g, true);
        ImGui::PushID(g);
        ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, ImVec2(10.0f * e, 2.0f * e));
        if (ImGui::BeginTable("premios", 5, ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerH | ImGuiTableFlags_SizingStretchProp)) {
            ImGui::TableSetupColumn(Formatar(T("Prêmio do grupo %d"), g + 1).c_str(), ImGuiTableColumnFlags_WidthStretch, 3.2f);
            ImGui::TableSetupColumn(T("Forma"), ImGuiTableColumnFlags_WidthStretch, 1.5f);
            ImGui::TableSetupColumn(T("Original"), ImGuiTableColumnFlags_WidthStretch, 1.1f);
            ImGui::TableSetupColumn(T("Agora"), ImGuiTableColumnFlags_WidthStretch, 1.4f);
            ImGui::TableSetupColumn(T("Em média"), ImGuiTableColumnFlags_WidthStretch, 1.3f);
            ImGui::PushFont(g_fonteApoio);
            ImGui::PushStyleColor(ImGuiCol_Text, tema::TextoDeApoio);
            ImGui::TableHeadersRow();
            ImGui::PopStyleColor();
            ImGui::PopFont();
            for (size_t i = 0; i < g_chancesDoServidor.premios.size(); i++) {
                const ChanceDaCaixa& p = g_chancesDoServidor.premios[i];
                if (p.grupo != g) {
                    continue;
                }
                ImGui::PushID((int)i);
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::TextUnformatted(p.rotulo.c_str());
                Dica(p.nome);
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::TextColored(tema::TextoDeApoio, "%s", FormaDoPremio(p.forma).c_str());
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::PushFont(g_fonteConsole);
                TextoADireita(tema::TextoDeApoio, NumeroDaChance(somaOriginal > 0.0 ? p.pesoOriginal * 100.0 / somaOriginal : 0.0, true));
                ImGui::PopFont();
                ImGui::TableNextColumn();
                {
                    // enquanto se digita vale o que está no campo; ao sair dele, a chance muda e as outras acompanham
                    double original = somaOriginal > 0.0 ? p.pesoOriginal * 100.0 / somaOriginal : 0.0;
                    bool diferente = g_chanceAgora[i] - original > 0.0005 || original - g_chanceAgora[i] > 0.0005;
                    ImGuiID campo = ImGui::GetID("##agora");
                    float valor = emEdicao.count(campo) ? emEdicao[campo] : (float)g_chanceAgora[i];
                    ComBorda borda;
                    float alturaDoCampo = ImGui::GetFrameHeight() - 4.0f * e;       // medida com a letra da interface, antes de trocar
                    ImGui::PushFont(g_fonteConsole);
                    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(8.0f * e, (alturaDoCampo - g_fonteConsole->FontSize) * 0.5f));
                    if (diferente) {
                        ImGui::PushStyleColor(ImGuiCol_Text, tema::Destaque);
                        ImGui::PushStyleColor(ImGuiCol_Border, tema::Destaque);
                    }
                    ImGui::SetNextItemWidth(-1.0f);
                    if (ImGui::InputFloat("##agora", &valor, 0.0f, 0.0f, valor > 0.0f && valor < 0.1f ? "%.3f" : "%.2f")) {
                        emEdicao[campo] = valor;
                    }
                    if (diferente) {
                        ImGui::PopStyleColor(2);
                    }
                    ImGui::PopStyleVar();
                    ImGui::PopFont();
                    if (ImGui::IsItemDeactivated()) {
                        if (emEdicao.count(campo)) {
                            MudarChance(i, emEdicao[campo]);
                        }
                        emEdicao.erase(campo);
                    }
                }
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::PushFont(g_fonteConsole);
                TextoADireita(tema::TextoDeApoio, g_chanceAgora[i] > 0.0 ? Formatar(T("1 em %s"), NumeroDaMedia(100.0 / g_chanceAgora[i]).c_str()) : std::string("0"));
                ImGui::PopFont();
                ImGui::PopID();
            }
            ImGui::EndTable();
        }
        ImGui::PopStyleVar();
        // a garantia do prêmio raro do grupo: na caixa de número tal ele sai, se não tiver saído antes
        for (size_t i = 0; i < g_chancesDoServidor.premios.size(); i++) {
            const ChanceDaCaixa& p = g_chancesDoServidor.premios[i];
            if (p.grupo != g || p.garantiaOriginal <= 0 || (int)i == comGarantia) {
                continue;
            }
            ImGui::PushID((int)i);
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted(T("Garantia na caixa"));
            ImGui::SameLine();
            {
                ComBorda borda;
                ImGui::SetNextItemWidth(120.0f * e);
                int garantia = g_garantiaAgora[i];
                if (ImGui::InputInt("##garantia", &garantia, 0, 0)) {
                    g_garantiaAgora[i] = garantia < 1 ? 1 : (garantia > 100000 ? 100000 : garantia);
                }
            }
            ImGui::SameLine();
            ImGui::AlignTextToFramePadding();
            ImGui::TextColored(tema::TextoDeApoio, "%s  (%s: %d)", p.rotulo.c_str(), T("Original"), p.garantiaOriginal);
            ImGui::PopID();
        }
        ImGui::PopID();
    }

    // o pé: o que vale para a soma, e os dois botões
    std::string aplicar = ComIcone(ICON_FA_CHECK, T("Aplicar no servidor"));
    float doisBotoes = LarguraDoBotao(aplicar.c_str()) + LarguraDoBotao(T("Descartar")) + ImGui::GetStyle().ItemSpacing.x;
    ImGui::PushFont(g_fonteApoio);
    ImGui::AlignTextToFramePadding();
    ImGui::PushStyleColor(ImGuiCol_Text, tema::TextoDeApoio);
    ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x - doisBotoes - 16.0f * e);
    ImGui::TextUnformatted(ComIcone(ICON_FA_CIRCLE_INFO, T("Soma do grupo: 100%. Os outros prêmios se ajustam na mesma proporção.")).c_str());
    ImGui::PopTextWrapPos();
    ImGui::PopStyleColor();
    ImGui::PopFont();
    ImGui::SameLine(ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x - doisBotoes);
    ImGui::BeginDisabled(!algumMudou);
    {
        ComBorda borda;
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
        if (ImGui::Button(T("Descartar"))) {
            ChancesDoServidorParaATela();
            emEdicao.clear();
        }
        ImGui::PopStyleColor();
    }
    ImGui::SameLine();
    bool clicou = algumMudou ? BotaoPrincipal(aplicar.c_str()) : ImGui::Button(aplicar.c_str());
    ImGui::EndDisabled();
    if (clicou) {
        // só os grupos que mudaram vão para o servidor, com os pesos somando cem mil (três casas de por cento)
        for (int g = 0; g < grupos; g++) {
            if (!GrupoMudou(g)) {
                continue;
            }
            std::string pesos;
            int garantia = -1;
            for (size_t i = 0; i < g_chancesDoServidor.premios.size(); i++) {
                const ChanceDaCaixa& p = g_chancesDoServidor.premios[i];
                if (p.grupo != g) {
                    continue;
                }
                pesos += Formatar("%s%d", pesos.empty() ? "" : ",", (int)(g_chanceAgora[i] * 1000.0 + 0.5));
                if (p.garantiaOriginal > 0) {
                    garantia = g_garantiaAgora[i];
                }
            }
            std::string linha = Formatar("/remote chances aplicar %s %d %s", g_caixaDasChances.c_str(), g, pesos.c_str());
            if (garantia >= 0) {
                linha += Formatar(" %d", garantia);
            }
            EnviarDoPainel(id, linha, T("Aplicar chances"));
        }
        g_repedirChancesEm = agora + 1200;
    }
    EstadoDoEnvio(id, margem);
    ImGui::PopID();
}

// O tipo de missão como a equipe chama. O servidor manda "Nome (fácil, easymission)": o que vem entre parênteses vira
// "Cooperativa fácil", "Sobrevivência", "Treino" ou "Cyber Horde fácil", no idioma da tela.
static std::string RotuloDaMissao(const std::string& bruto) {
    size_t abre = bruto.rfind(" ("), virgula = bruto.rfind(", ");
    if (abre == std::string::npos || virgula == std::string::npos || virgula < abre || bruto.empty() || bruto[bruto.size() - 1] != ')') {
        return bruto;
    }
    std::string nome = bruto.substr(0, abre), dificuldade = bruto.substr(abre + 2, virgula - abre - 2);
    std::string tipo = bruto.substr(virgula + 2, bruto.size() - virgula - 3);
    int grau = dificuldade.find("normal") != std::string::npos ? 1 : (dificuldade.find("dif") != std::string::npos ? 2 : 0);
    const char* classe;
    if (tipo.find("zombie") != std::string::npos) {
        classe = T(grau == 0 ? "Cyber Horde fácil" : (grau == 1 ? "Cyber Horde normal" : "Cyber Horde difícil"));
    } else if (tipo.find("training") != std::string::npos) {
        classe = T("Treino");
    } else if (tipo.find("survival") != std::string::npos || tipo.find("campaign") != std::string::npos) {
        classe = T("Sobrevivência");
    } else if (tipo.find("mission") != std::string::npos) {
        classe = T(grau == 0 ? "Cooperativa fácil" : (grau == 1 ? "Cooperativa normal" : "Cooperativa difícil"));
    } else {
        return bruto;
    }
    return nome + "  \xC2\xB7  " + classe;
}

static void DesenharEntrega(Controle& controle, float coluna) {
    Campo& apelido = controle.campos[0];
    Campo& item = controle.campos[1];
    Campo& forma = controle.campos[2];
    Campo& valor = controle.campos[3];
    float e = g_escala;

    ImGui::PushID(0);
    CampoDeTexto(apelido, LarguraQueCabe(138.0f * e, coluna));
    ImGui::PopID();
    float larguraDoItem = LarguraQueCabe(232.0f * e, coluna);
    MesmaLinhaSeCouber(larguraDoItem, coluna);
    ImGui::PushID(1);
    CampoDeEscolha(controle, item, larguraDoItem);
    ImGui::PopID();
    float larguraDaForma = LarguraQueCabe(252.0f * e, coluna);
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
    std::string entregarComIcone = ComIcone(ICON_FA_PAPER_PLANE, T("Enviar"));
    const char* rotuloDoBotao = entregarComIcone.c_str();
    MesmaLinhaSeCouber(LarguraDoBotao(rotuloDoBotao), coluna);
    ImGui::BeginDisabled(!completo);
    bool clicou = completo ? BotaoPrincipal(rotuloDoBotao) : ImGui::Button(rotuloDoBotao);
    ImGui::EndDisabled();
    if (clicou) {
        PedirEnvio(id, linha, Tr(controle.rotulo));
    }
    // a linha de apoio resume o destino e o item; a sintaxe técnica fica no Console, não no painel.
    if (completo) {
        const std::string itemExibido = Tr(item.mostrado.empty() ? item.valor : item.mostrado);
        LinhaDeApoio(coluna, tema::TextoDeApoio,
                     Formatar(T("Pronto para enviar: %s · %s"), quem.c_str(), itemExibido.c_str()));
    } else if (!quem.empty() || !item.valor.empty()) {
        std::string falta;
#if defined(WARONE_DEV20)
        if (quem.empty()) falta += T("o jogador");
#else
        if (quem.empty()) falta += T("o apelido (ou @online, ou @all)");
#endif
        if (item.valor.empty()) falta += std::string(falta.empty() ? "" : ", ") + T("o item");
        if (forma.valor.empty()) falta += std::string(falta.empty() ? "" : ", ") + T("a forma da entrega");
        if (precisaDeValor && quanto.empty()) falta += std::string(falta.empty() ? "" : ", ") + (forma.valor == "e" ? T("o prazo") : T("a quantidade"));
        LinhaDeApoio(coluna, tema::TextoDeApoio, Formatar(T("Falta preencher: %s."), falta.c_str()));
    }
    EstadoDoEnvio(id, coluna);
    FaixaDeConfirmacao(id, linha);
}

static bool ToggleDoPainel(const char* id, bool ligado, bool semLeitura = false, bool pedidoPendente = false) {
    const float e = g_escala;
    const ImVec2 tamanho(36.0f * e, 20.0f * e);
    const bool clicou = ImGui::InvisibleButton(id, tamanho);
    const bool sobre = ImGui::IsItemHovered();
    const bool focado = ImGui::IsItemFocused() && ImGui::GetIO().NavVisible;
    const ImVec2 canto = ImGui::GetItemRectMin(), fim = ImGui::GetItemRectMax();
    const float raio = tamanho.y * 0.5f;
    ImDrawList* desenho = ImGui::GetWindowDrawList();
    const bool pendente = semLeitura && pedidoPendente;
    const ImVec4 trilho = pendente
        ? (sobre ? tema::FundoBotaoVivo : tema::FundoCampo)
        : (semLeitura ? (sobre ? tema::FundoBotaoVivo : tema::FundoCampo)
                      : (ligado ? (sobre ? tema::DestaqueVivo : tema::Destaque)
                                : (sobre ? tema::FundoBotaoVivo : tema::FundoCampo)));
    const ImVec4 corBorda = pendente ? tema::Aviso : (focado ? tema::Foco : tema::BordaDoCampo);
    desenho->AddRectFilled(canto, fim, ImGui::GetColorU32(trilho), raio);
    desenho->AddRect(canto, fim, ImGui::GetColorU32(corBorda), raio, 0, focado ? 1.5f * e : 1.0f * e);
    const float margem = 2.0f * e;
    const float centroX = ligado ? fim.x - raio : canto.x + raio;
    const ImVec4 corPino = pedidoPendente || ligado ? tema::TextoNoDestaque : tema::TextoDeApoio;
    desenho->AddCircleFilled(ImVec2(centroX, canto.y + raio), raio - margem,
                             ImGui::GetColorU32(corPino));
    return clicou;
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
        PedirEnvio(id, linha, Tr(controle.rotulo));
    }
    const std::string dicaAcao = controle.dica.empty() ? std::string(T("Executa esta ação.")) : Tr(controle.dica);
    Dica(completo ? dicaAcao : std::string(T("Preencha os campos")));
    if (!apoio.empty()) {
        // o que importa da caixa escolhida: a chance da arma definitiva e da Gold
        LinhaDeApoio(coluna, tema::Aviso, apoio);
    }
    EstadoDoEnvio(id, coluna);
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
    const float margemBotao = 9.0f * g_escala;
    std::vector<float> alturas(static_cast<std::size_t>(linhas), ImGui::GetFrameHeight());
    for (size_t i = de; i < ate; ++i) {
        const std::size_t linha = (i - de) / static_cast<std::size_t>(colunas);
        const std::string icone = IconeDaAcao(secao.controles[i].alvo);
        const std::string rotulo = Tr(secao.controles[i].rotulo);
        const float larguraIcone = ImGui::CalcTextSize(icone.c_str()).x;
        const float larguraTexto = std::max(24.0f * g_escala, largura - margemBotao * 2.0f - larguraIcone - 8.0f * g_escala);
        const ImVec2 medida = ImGui::CalcTextSize(rotulo.c_str(), nullptr, false, larguraTexto);
        alturas[linha] = std::max(alturas[linha], medida.y + margemBotao * 2.0f);
    }
    ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(0.0f, 0.5f));
    ImGuiID pediuConfirmacao = 0, enviou = 0;
    std::string linhaDaConfirmacao;
    for (size_t i = de; i < ate; i++) {
        Controle& controle = secao.controles[i];
        ImGui::PushID(primeiroNumero + (int)(i - de));
        if ((int)(i - de) % colunas != 0) {
            ImGui::SameLine();
        }
        ImGuiID id = ImGui::GetID("acao");
        const bool emValidacao = controle.dica.compare(0, 14, "Em validação:") == 0;
        const std::string icone = emValidacao ? std::string(ICON_FA_TRIANGLE_EXCLAMATION) : IconeDaAcao(controle.alvo);
        const std::string rotulo = Tr(controle.rotulo);
        const float altura = alturas[(i - de) / static_cast<std::size_t>(colunas)];
        const bool clicou = ImGui::Button("##acao", ImVec2(largura, altura));
        const ImVec2 retanguloMinimo = ImGui::GetItemRectMin(), retanguloMaximo = ImGui::GetItemRectMax();
        const float larguraIcone = ImGui::CalcTextSize(icone.c_str()).x;
        const float larguraTexto = std::max(24.0f * g_escala, largura - margemBotao * 2.0f - larguraIcone - 8.0f * g_escala);
        const float yTexto = retanguloMinimo.y + std::max(4.0f * g_escala, (altura - ImGui::CalcTextSize(rotulo.c_str(), nullptr, false, larguraTexto).y) * 0.5f);
        ImDrawList* desenho = ImGui::GetWindowDrawList();
        const ImVec4 recorte(retanguloMinimo.x, retanguloMinimo.y, retanguloMaximo.x, retanguloMaximo.y);
        desenho->AddText(ImVec2(retanguloMinimo.x + margemBotao, retanguloMinimo.y + (altura - ImGui::GetFontSize()) * 0.5f),
                         ImGui::GetColorU32(emValidacao ? tema::Aviso : tema::Destaque), icone.c_str());
        desenho->AddText(g_fonteInterface, g_fonteInterface->FontSize,
                         ImVec2(retanguloMinimo.x + margemBotao + larguraIcone + 8.0f * g_escala, yTexto),
                         ImGui::GetColorU32(ImGuiCol_Text), rotulo.c_str(), nullptr, larguraTexto,
                         &recorte);
        if (clicou) {
            PedirEnvio(id, controle.alvo, Tr(controle.rotulo));
        }
        Dica(controle.dica.empty() ? Formatar(T("Vai enviar: %s"), controle.alvo.c_str()) : Tr(controle.dica));
        if (g_confirmando == id) {
            pediuConfirmacao = id;
            linhaDaConfirmacao = controle.alvo;
        }
        if (g_enviouControle == id) {
            enviou = id;
        }
        ImGui::PopID();
    }
    ImGui::PopStyleVar();
    if (enviou) {
        EstadoDoEnvio(enviou, ImGui::GetCursorPosX());
    }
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

static bool NomeDaCVarRemotaDoPainel(const std::string& estado, std::string& nome) {
    constexpr char prefixo[] = "remote:";
    if (estado.compare(0, sizeof(prefixo) - 1, prefixo) != 0) return false;
    nome = Minusculas(Aparar(estado.substr(sizeof(prefixo) - 1)));
    return !nome.empty();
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

    // controle de variável: o nome dela vai embaixo do rótulo, na letra do console
    const Variavel* variavel = (controle.tipo == CTL_BOTAO || controle.tipo == CTL_ENTREGA || controle.tipo == CTL_ALTERNAR_COMANDO)
        ? nullptr : AcharVariavel(controle.alvo);
    const bool emValidacao = controle.dica.compare(0, 14, "Em validação:") == 0;
    if (empilhado) {
        ImGui::PushTextWrapPos(0.0f);
        ImGui::TextUnformatted(Tr(controle.rotulo).c_str());
        ImGui::PopTextWrapPos();
        if (emValidacao) {
            ImGui::SameLine();
            ImGui::TextColored(tema::Aviso, "%s", ICON_FA_TRIANGLE_EXCLAMATION);
        }
        Dica(Tr(controle.dica));
        if (variavel) {
            ImGui::SameLine();
            ImGui::PushFont(g_fonteConsole);
            ImGui::TextColored(tema::TextoDeApoio, "%s", variavel->nome.c_str());
            ImGui::PopFont();
        }
    } else {
        // rótulo à esquerda; se não couber na coluna, quebra em duas linhas em vez de invadir os campos
        ImGui::BeginGroup();
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(ImGui::GetStyle().ItemSpacing.x, 0.0f));
        if (!variavel) {
            ImGui::AlignTextToFramePadding();
        }
        ImGui::PushTextWrapPos(coluna - 10.0f * e);
        ImGui::TextUnformatted(Tr(controle.rotulo).c_str());
        ImGui::PopTextWrapPos();
        if (emValidacao) {
            ImGui::SameLine();
            ImGui::TextColored(tema::Aviso, "%s", ICON_FA_TRIANGLE_EXCLAMATION);
        }
        if (variavel) {
            ImGui::PushFont(g_fonteConsole);
            ImGui::TextColored(tema::TextoDeApoio, "%s", variavel->nome.c_str());
            ImGui::PopFont();
        }
        ImGui::PopStyleVar();
        ImGui::EndGroup();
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
    if (controle.tipo == CTL_ALTERNAR_COMANDO) {
        const std::string chave = controle.rotulo + "|" + controle.alvo + "|" + controle.comandoDesligado;
        EstadoToggleComando& estado = g_togglesComando[chave];
        std::string nomeCVarRemota;
        bool leituraRemota = false;
        int motivoRemoto = 0;
#if defined(WARONE_DEV20)
        leituraRemota = NomeDaCVarRemotaDoPainel(controle.cvarEstado, nomeCVarRemota);
        if (leituraRemota) motivoRemoto = Motor_MotivoEstadoRemoto();
#endif
        bool leituraDisponivel = false, estadoAtual = false;
        DWORD iniciouConsultaRemotaEm = 0, atualizadoRemotoEm = 0;
#if defined(WARONE_DEV20)
        if (leituraRemota) {
            std::string valor;
            if (Motor_EstadoCVarRemota(nomeCVarRemota, valor, iniciouConsultaRemotaEm, atualizadoRemotoEm)) {
                const DWORD agora = GetTickCount();
                const bool recente = agora - atualizadoRemotoEm <= 8000;
                const bool depoisDoPedido = !estado.temPedido ||
                    (iniciouConsultaRemotaEm && static_cast<LONG>(iniciouConsultaRemotaEm - estado.enviadoEm) >= 0);
                if (recente && depoisDoPedido) {
                    if (MesmoValor(valor, controle.valorLigado)) {
                        leituraDisponivel = true;
                        estadoAtual = true;
                    } else if (MesmoValor(valor, controle.valorDesligado)) {
                        leituraDisponivel = true;
                        estadoAtual = false;
                    }
                }
            }
        } else
#endif
        if (!controle.cvarEstado.empty()) {
            Variavel cvar{};
            std::string valor;
            if (Motor_Achar(controle.cvarEstado, cvar) && Motor_Valor(cvar, valor, nullptr)) {
                if (MesmoValor(valor, controle.valorLigado)) {
                    leituraDisponivel = true;
                    estadoAtual = true;
                } else if (MesmoValor(valor, controle.valorDesligado)) {
                    leituraDisponivel = true;
                    estadoAtual = false;
                }
            }
        }
        const DWORD agora = GetTickCount();
        const DWORD prazoReadback = leituraRemota ? 10000u : 3000u;
        if (estado.temPedido && (motivoRemoto == 1 || motivoRemoto == 2)) {
            estado.temPedido = false;
            estado.esperandoReadback = false;
            Interface_NotificarToast(TOAST_RECUSADO, true, false,
                T(motivoRemoto == 1 ? "Sem sala no Masterserver" : "Dedicado da sala indisponível"));
        } else if (estado.temPedido && leituraDisponivel && estadoAtual == estado.pedidoLigado) {
                if (leituraRemota && nomeCVarRemota == "g_godmode") {
                    Interface_NotificarToast(TOAST_SUCESSO, true, false,
                        T(estadoAtual ? "CVar do servidor: 1" : "CVar do servidor: 0"));
                } else {
                    Interface_NotificarToast(TOAST_SUCESSO, true, false,
                        Formatar(T(estadoAtual ? "Ativado: %s" : "Desativado: %s"), Tr(controle.rotulo).c_str()));
                }
                estado.temPedido = false;
                estado.esperandoReadback = false;
        } else if (estado.temPedido && leituraRemota && leituraDisponivel &&
                   estadoAtual != estado.pedidoLigado && agora - estado.enviadoEm >= 8000) {
            Interface_NotificarToast(TOAST_RECUSADO, true, false,
                Formatar(T("Estado não mudou: %s"), Tr(controle.rotulo).c_str()));
            estado.temPedido = false;
            estado.esperandoReadback = false;
        } else if (estado.esperandoReadback && agora - estado.enviadoEm >= prazoReadback) {
            Interface_NotificarToast(TOAST_SEM_RESPOSTA, true, false,
                Formatar(T("Sem confirmação: %s"), Tr(controle.rotulo).c_str()));
            // Um pedido sem readback não pode continuar parecendo ligado ou desligado.
            // Limpa a direção pendente; a consulta automática volta a mostrar o estado real.
            estado.temPedido = false;
            estado.esperandoReadback = false;
        }

        const bool visualLigado = estado.temPedido ? estado.pedidoLigado : estadoAtual;
        ImGui::BeginDisabled(leituraRemota && (motivoRemoto != 0 || !leituraDisponivel));
        if (ToggleDoPainel("##toggleComando", visualLigado, !leituraDisponivel, estado.temPedido)) {
            const bool destinoLigado = estado.temPedido ? !estado.pedidoLigado : (leituraDisponivel ? !estadoAtual : true);
            const std::string& comando = destinoLigado ? controle.alvo : controle.comandoDesligado;
            Console_Linha(COR_COMANDO, "> %s", comando.c_str());
            if (Motor_Enfileirar(comando)) {
                estado.temPedido = true;
                estado.pedidoLigado = destinoLigado;
                estado.esperandoReadback = !controle.cvarEstado.empty();
                estado.enviadoEm = GetTickCount();
                const std::string detalhe = controle.cvarEstado.empty()
                    ? Formatar(T("Enviado; sem leitura de estado: %s"), Tr(controle.rotulo).c_str())
                    : Formatar(T(destinoLigado ? "Pedido para ativar: %s" : "Pedido para desativar: %s"), Tr(controle.rotulo).c_str());
                Interface_NotificarToast(TOAST_NA_FILA, true, true, detalhe);
            } else {
                Interface_NotificarToast(TOAST_FALHA_LOCAL, true, true, Formatar(T("Não enviado: %s"), Tr(controle.rotulo).c_str()));
            }
        }
        ImGui::EndDisabled();
        Dica(Tr(controle.dica));
        ImGui::SameLine();
        if (estado.temPedido) {
            ImGui::TextColored(tema::Aviso, "%s", T(estado.pedidoLigado ? "Ativando…" : "Desativando…"));
        } else if (leituraDisponivel && leituraRemota && nomeCVarRemota == "g_godmode") {
            ImGui::TextDisabled(T(estadoAtual ? "CVar do servidor: 1" : "CVar do servidor: 0"));
        } else if (leituraDisponivel) {
            ImGui::TextUnformatted(estadoAtual ? T("Ligado") : T("Desligado"));
        } else if (leituraRemota && motivoRemoto == 1) {
            ImGui::TextDisabled(T("Sem sala no Masterserver"));
            Dica(T("Treino local não cria uma sala no Masterserver. Inicie uma partida COOP local."));
        } else if (leituraRemota && motivoRemoto == 2) {
            ImGui::TextDisabled(T("Dedicado da sala indisponível"));
        } else if (leituraRemota && motivoRemoto == 3) {
            ImGui::TextDisabled(T("Dedicado não respondeu"));
        } else {
            ImGui::TextDisabled(T("Sem leitura"));
        }
        ImGui::PopID();
        return;
    }

    if (!variavel) {
        ImGui::AlignTextToFramePadding();
        ImGui::TextDisabled(Motor_Reconhecido() ? T("Variável %s não está no inventário atual") : T("%s  (jogo não reconhecido)"), controle.alvo.c_str());
        ImGui::PopID();
        return;
    }
    std::string atual;
    double numeroAtual = 0;
    Motor_Valor(*variavel, atual, &numeroAtual);
    ConfirmarAlteracaoCVar(controle.alvo, atual);
    // ao lado do controle vão o valor (na barra) e o nome da variável; na janela estreita o nome fica só na dica
    std::string aoLado = variavel->protegida ? ComIcone(ICON_FA_LOCK, T("Protegida pelo jogo")) : std::string();
    float reserva = (controle.tipo == CTL_BARRA ? 70.0f * e : 0.0f) + (aoLado.empty() ? 0.0f : ImGui::CalcTextSize(aoLado.c_str()).x + 24.0f * e);
    float larguraDoControle = LarguraQueCabe(320.0f * e, coluna);
    float cabe = ImGui::GetContentRegionMax().x - coluna - reserva;
    if (larguraDoControle > cabe) larguraDoControle = cabe;
    if (larguraDoControle < 120.0f * e) larguraDoControle = LarguraQueCabe(120.0f * e, coluna);
    ImGui::BeginDisabled(variavel->protegida);

    if (controle.tipo == CTL_CAIXA) {
        bool ligada = MesmoValor(atual, controle.valorLigado);
        if (ToggleDoPainel("##caixa", ligada)) {
            const bool vaiLigar = !ligada;
            const std::string valor = vaiLigar ? controle.valorLigado : controle.valorDesligado;
            const std::string detalhe = Formatar(T(vaiLigar ? "Ativação solicitada: %s" : "Desativação solicitada: %s"), Tr(controle.rotulo).c_str());
            const std::string sucesso = Formatar(T(vaiLigar ? "Ativado: %s" : "Desativado: %s"), Tr(controle.rotulo).c_str());
            g_alteracoesCVarPendentes[Minusculas(controle.alvo)] = { controle.rotulo, valor, GetTickCount(), sucesso };
            if (Motor_Enfileirar(controle.alvo + " " + valor)) {
                Interface_NotificarToast(TOAST_NA_FILA, false, true, detalhe);
            } else {
                g_alteracoesCVarPendentes.erase(Minusculas(controle.alvo));
                Interface_NotificarToast(TOAST_FALHA_LOCAL, false, true, Formatar(T("Não enviado: %s"), Tr(controle.rotulo).c_str()));
            }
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
            const std::string valor = FormatarNumero(emEdicao[id], controle.passo > 0.0 ? controle.passo : 0.001);
            EnfileirarAlteracaoCVar(controle.alvo, valor, controle.rotulo);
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
        if (AbrirLista("##lista", mostrado.c_str())) {
            for (size_t i = 0; i < controle.opcoes.size(); i++) {
                bool escolhida = MesmoValor(atual, controle.opcoes[i].valor);
                if (ImGui::Selectable(Tr(controle.opcoes[i].rotulo).c_str(), escolhida) && !escolhida) {
                    EnfileirarAlteracaoCVar(controle.alvo, controle.opcoes[i].valor, controle.rotulo);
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
            const std::string valor = Aparar(campo.valor);
            EnfileirarAlteracaoCVar(controle.alvo, valor, controle.rotulo);
            campo.valor.clear();
        }
    }
    ImGui::EndDisabled();

    // a protegida diz o motivo por escrito, ao lado do controle
    if (variavel->protegida) {
        ImGui::SameLine(0.0f, 14.0f * e);
        ImGui::AlignTextToFramePadding();
        ImGui::TextColored(variavel->protegida ? tema::TextoDesligado : tema::TextoDeApoio, "%s", aoLado.c_str());
    }
    Dica(variavel->protegida ? Formatar(T("CVar protegida pelo jogo: %s"), variavel->nome.c_str())
                             : (controle.dica.empty() ? Formatar(T("Variável do jogo: %s"), variavel->nome.c_str()) : Tr(controle.dica)));
    ImGui::PopID();
}

static int g_grupoPedido = -1;          // grupo clicado no trilho: o conteúdo rola até ele
static int g_grupoFixado = -1;          // fica destacado depois do clique, até a pessoa rolar o conteúdo
static int g_quadrosFixados = 0;
static float g_rolagemFixada = 0.0f;
static int g_grupoVisivel = 0;          // o grupo no alto do conteúdo

// Roteiro de teste: leva o conteúdo do painel até um grupo, pelo título que ele tem no painel.txt.
void Interface_IrParaGrupo(const char* titulo) {
    for (size_t s = 0; s < g_painel.secoes.size(); s++) {
        if (titulo && g_painel.secoes[s].titulo == titulo) {
            g_grupoPedido = (int)s;
            g_grupoFixado = (int)s;
            g_quadrosFixados = 4;
        }
    }
}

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
    ImGui::PushFont(g_fonteApoio);
    ImGui::TextColored(tema::TextoDeApoio, "%s", texto);
    ImGui::PopFont();
}

static void ItemDoTrilho(int indice, const Secao& secao, bool daEquipe, bool ativo, bool compacto) {
    float e = g_escala;
    ImGui::PushID(indice);
    ImVec2 canto = ImGui::GetCursorScreenPos();
    ImVec2 tamanho(ImGui::GetContentRegionAvail().x, tema::AlturaDoItemDoTrilho * e);
    if (ImGui::InvisibleButton("grupo", tamanho)) {
        g_filtroPainel[0] = '\0';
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

// A frase curta ao lado do título dos grupos que o painel padrão traz. Grupo criado por quem editou o arquivo não tem.
static const char* SubtituloDoGrupo(const Secao& secao) {
    if (secao.titulo == "Partida") return T("Vale para a sala em que você está");
    if (secao.titulo == "Itens") return T("O item chega em até 10 segundos");
    if (secao.titulo == "Jogadores") return T("Mexe na conta de outra pessoa");
    return "";
}

static void Recarregar() {
    Dados_Carregar();
    Imagens_Carregar();
    Painel_Carregar(g_painel);
    Motor_PedirLista();
    g_confirmando = 0;
}

static DWORD g_ultimaConsultaRemotaDoPainel = 0;
static DWORD g_ultimaTentativaConsultaRemotaDoPainel = 0;

static void AtualizarEstadoRemotoDoPainel() {
#if defined(WARONE_DEV20)
    const DWORD agora = GetTickCount();
    if (g_ultimaConsultaRemotaDoPainel && agora - g_ultimaConsultaRemotaDoPainel < 4500) return;
    if (g_ultimaTentativaConsultaRemotaDoPainel && agora - g_ultimaTentativaConsultaRemotaDoPainel < 750) return;
    std::vector<std::string> nomes;
    for (const Secao& secao : g_painel.secoes) {
        for (const Controle& controle : secao.controles) {
            if (controle.tipo != CTL_ALTERNAR_COMANDO) continue;
            std::string nome;
            if (!NomeDaCVarRemotaDoPainel(controle.cvarEstado, nome)) continue;
            if (std::find(nomes.begin(), nomes.end(), nome) == nomes.end()) nomes.push_back(std::move(nome));
        }
    }
    if (nomes.empty()) return;
    g_ultimaTentativaConsultaRemotaDoPainel = agora ? agora : 1;
    if (Motor_PedirEstadosCVarRemotas(nomes)) {
        g_ultimaConsultaRemotaDoPainel = agora ? agora : 1;
    }
#endif
}

static void AbaPainel() {
#if defined(WARONE_DEV20)
    Motor_PedirInventarioDaSessao();
#endif
    AtualizarEstadoRemotoDoPainel();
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
    Dica(Formatar(T("Recarrega painel e listas. Arquivo: %s"), g_painel.caminho.c_str()));
    ImGui::EndChild();
    ImGui::PopStyleVar(3);
    ImGui::PopStyleColor();

    // ---- o conteúdo: todos os grupos numa rolagem só, na ordem do arquivo
    ImGui::SameLine(0.0f, 0.0f);
    ImGui::BeginGroup();
    {
        ImGui::PushStyleColor(ImGuiCol_ChildBg, ComOpacidade(tema::FundoSuperficie, g_config.opacidade));
        const float recuoConteudo = (compacto ? 12.0f : 16.0f) * e;
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(recuoConteudo, 6.0f * e));
        ImGui::BeginChild("buscaPainel", ImVec2(0.0f, 44.0f * e), false,
                          ImGuiWindowFlags_AlwaysUseWindowPadding | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        const float alturaCampo = ImGui::GetFrameHeight();
        const float espacoLimpar = 6.0f * e;
        const float limpar = g_filtroPainel[0] ? alturaCampo + espacoLimpar : 0.0f;
        const float larguraDisponivel = ImGui::GetContentRegionAvail().x;
        const float larguraCampo = std::max(80.0f * e, larguraDisponivel - limpar);
        ImGui::SetNextItemWidth(larguraCampo);
        ImVec2 campoMin, campoMax;
        {
            ComBorda borda;
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding,
                                ImVec2(32.0f * e, ImGui::GetStyle().FramePadding.y));
            ImGui::InputTextWithHint("##buscarPainel", T("Buscar no painel"), g_filtroPainel, sizeof(g_filtroPainel));
            campoMin = ImGui::GetItemRectMin();
            campoMax = ImGui::GetItemRectMax();
            ImGui::PopStyleVar();
        }
        const float larguraIcone = ImGui::CalcTextSize(ICON_FA_MAGNIFYING_GLASS).x;
        const float alturaIcone = ImGui::CalcTextSize(ICON_FA_MAGNIFYING_GLASS).y;
        ImGui::GetWindowDrawList()->AddText(
            ImVec2(campoMin.x + 11.0f * e, campoMin.y + (campoMax.y - campoMin.y - alturaIcone) * 0.5f),
            ImGui::GetColorU32(tema::TextoDeApoio), ICON_FA_MAGNIFYING_GLASS);
        if (g_filtroPainel[0]) {
            ImGui::SameLine(0.0f, espacoLimpar);
            if (ImGui::Button(ICON_FA_XMARK, ImVec2(alturaCampo, alturaCampo))) g_filtroPainel[0] = 0;
            Dica(T("Limpar busca"));
        }
        ImGui::EndChild();
        ImGui::PopStyleVar();
        ImGui::PopStyleColor();
    }
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2((compacto ? 12.0f : 16.0f) * e, 12.0f * e));
    ImGui::BeginChild("conteudo", ImVec2(0.0f, 0.0f), false, ImGuiWindowFlags_AlwaysUseWindowPadding);
    for (size_t i = 0; i < g_painel.erros.size(); i++) {
        ImGui::PushStyleColor(ImGuiCol_Text, tema::Erro);
        ImGui::TextWrapped("%s", ComIcone(ICON_FA_TRIANGLE_EXCLAMATION, Formatar(T("Não entendi a %s do painel.txt"), g_painel.erros[i].c_str()).c_str()).c_str());
        ImGui::PopStyleColor();
    }
    const std::string buscaPainel = Minusculas(Aparar(g_filtroPainel));
    const bool filtrarPainel = !buscaPainel.empty();
    auto corresponde = [&](const Controle& controle) {
        if (Minusculas(controle.rotulo).find(buscaPainel) != std::string::npos ||
            Minusculas(controle.alvo).find(buscaPainel) != std::string::npos ||
            Minusculas(controle.dica).find(buscaPainel) != std::string::npos) return true;
        for (const Campo& campo : controle.campos) {
            if (Minusculas(campo.rotulo).find(buscaPainel) != std::string::npos) return true;
            for (const Opcao& opcao : campo.opcoes) {
                if (Minusculas(opcao.rotulo).find(buscaPainel) != std::string::npos ||
                    Minusculas(opcao.valor).find(buscaPainel) != std::string::npos) return true;
            }
        }
        return false;
    };
    float rolagem = ImGui::GetScrollY();
    int numero = 0, visivel = -1, secoesDesenhadas = 0;
    for (size_t s = 0; s < g_painel.secoes.size(); s++) {
        Secao& secao = g_painel.secoes[s];
        std::vector<size_t> controlesVisiveis;
        if (filtrarPainel) {
            const bool tituloCorresponde = Minusculas(secao.titulo).find(buscaPainel) != std::string::npos;
            for (size_t c = 0; c < secao.controles.size(); c++) {
                if (tituloCorresponde || corresponde(secao.controles[c])) controlesVisiveis.push_back(c);
            }
            if (controlesVisiveis.empty()) continue;
        }
        if (secoesDesenhadas++ > 0) {
            ImGui::Dummy(ImVec2(0.0f, 2.0f * e));
            ImGui::Separator();
            ImGui::Dummy(ImVec2(0.0f, 2.0f * e));
        }
        if (!filtrarPainel && g_grupoPedido == (int)s) {
            ImGui::SetScrollHereY(0.0f);
            g_grupoPedido = -1;
        }
        if (!filtrarPainel && ImGui::GetCursorPosY() <= rolagem + 40.0f * e) {
            visivel = (int)s;
        }
        if (filtrarPainel && visivel < 0) visivel = (int)s;
        ImGui::PushFont(g_fonteTitulo);
        ImGui::TextColored(tema::Destaque, "%s", IconeDoGrupo(secao, daEquipe[s]));
        ImGui::SameLine();
        ImGui::TextUnformatted(Tr(secao.titulo).c_str());
        ImGui::PopFont();
        const char* sobre = SubtituloDoGrupo(secao);
        if (sobre[0]) {
            // ao lado do título, na letra de apoio e assentado na mesma linha de base
            ImVec2 comeco = ImGui::GetItemRectMin(), fimDoTitulo = ImGui::GetItemRectMax();
            float x = fimDoTitulo.x + 12.0f * e, y = comeco.y + (g_fonteTitulo->FontSize - g_fonteApoio->FontSize) * 0.78f;
            float larguraDoSubtitulo = g_fonteApoio->CalcTextSizeA(g_fonteApoio->FontSize, 100000.0f, 0.0f, sobre).x;
            if (x + larguraDoSubtitulo < ImGui::GetWindowPos().x + ImGui::GetWindowWidth() - 24.0f * e) {
                ImGui::GetWindowDrawList()->AddText(g_fonteApoio, g_fonteApoio->FontSize, ImVec2(x, y), ImGui::GetColorU32(tema::TextoDeApoio), sobre);
            }
        }

        if (filtrarPainel) {
            for (size_t c : controlesVisiveis) DesenharControle(secao.controles[c], numero++);
        } else {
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
        // o grupo das caixas (o que tem o comando de prêmios) ganha a tela de chances
        for (size_t k = 0; k < secao.controles.size(); k++) {
            if (secao.controles[k].alvo.compare(0, 16, "/remote premios ") == 0) {
                EditorDeChances();
                break;
            }
        }
    }
    if (filtrarPainel && secoesDesenhadas == 0) {
        ImGui::TextDisabled(T("Nenhum controle corresponde à busca."));
    }
    if (visivel >= 0) g_grupoVisivel = visivel;
    // depois do clique no trilho, o grupo clicado fica destacado até a pessoa rolar o conteúdo
    if (g_quadrosFixados > 0) {
        g_quadrosFixados--;
        g_rolagemFixada = ImGui::GetScrollY();
    } else if (g_grupoFixado >= 0 && (ImGui::GetScrollY() - g_rolagemFixada > 2.0f || g_rolagemFixada - ImGui::GetScrollY() > 2.0f)) {
        g_grupoFixado = -1;
    }
    ImGui::EndChild();
    ImGui::PopStyleVar();
    ImGui::EndGroup();
}

// Roteiro de teste: preenche um campo de um controle do painel, como se alguém tivesse escolhido na lista.
void Interface_PreencherCampo(const char* rotuloDoControle, int indice, const char* valor) {
    // a caixa da tela de chances não está no painel.txt: é escolhida por este nome
    if (rotuloDoControle && strcmp(rotuloDoControle, "Chances das caixas") == 0) {
        Campo& caixa = CaixaDasChances();
        const std::vector<Dado>& caixas = Dados_Lista(LISTA_CAIXAS);
        for (size_t i = 0; i < caixas.size(); i++) {
            if (caixas[i].valor == valor) {
                EscolherDado(g_controleDasChances, caixa, caixas[i]);
            }
        }
        return;
    }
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

static void AbaComandosDoJogo() {
    float margem = ImGui::GetCursorPosX();
    {
        ComBorda borda;
        ImGui::SetNextItemWidth(LarguraQueCabe(300.0f * g_escala, margem));
        ImGui::InputTextWithHint("##filtroComandos", T("Procurar pelo nome"), g_filtroComandos, sizeof(g_filtroComandos));
    }
    MesmaLinhaSeCouber(LarguraDoBotao(T("Reler do jogo")), margem);
    if (ImGui::Button(T("Reler do jogo"))) Motor_PedirLista();

#if defined(WARONE_DEV20)
    const bool arvoreCompleta = Motor_ArvoreComandosCompleta();
    if (!arvoreCompleta && Motor_VersaoDasListas() != 0) {
        ImGui::PushStyleColor(ImGuiCol_Text, tema::Aviso);
        ImGui::TextWrapped("%s", T("Árvore incompleta ou não validada; não mostro nomes parciais como catálogo completo."));
        ImGui::PopStyleColor();
    }
#endif

    const std::string busca = Minusculas(Aparar(g_filtroComandos));
    if (g_filtroComandosAplicado != g_filtroComandos || g_versaoDosComandosFiltrados != g_versaoDaLista) {
        g_filtroComandosAplicado = g_filtroComandos;
        g_versaoDosComandosFiltrados = g_versaoDaLista;
        g_comandosFiltrados.clear();
        for (size_t i = 0; i < g_comandosDoJogo.size(); i++) {
            if (busca.empty() || Minusculas(g_comandosDoJogo[i]).find(busca) != std::string::npos) {
                g_comandosFiltrados.push_back((int)i);
            }
        }
    }
    ImGui::AlignTextToFramePadding();
    ImGui::TextDisabled(T("%d de %d nomes"), (int)g_comandosFiltrados.size(), (int)g_comandosDoJogo.size());
    ImGui::TextWrapped("%s", T("A lista mostra nomes da árvore do IConsole; pode incluir variáveis. Argumentos e efeitos dependem do jogo."));

    bool comandoDisponivel = false;
    for (const std::string& comando : g_comandosDoJogo) {
        if (comando == g_comandoSelecionado) { comandoDisponivel = true; break; }
    }
    if (!comandoDisponivel) {
        g_comandoSelecionado.clear();
        g_argumentosComando[0] = '\0';
    }

    const float alturaDoEditor = g_comandoSelecionado.empty() ? 0.0f : ImGui::GetFrameHeightWithSpacing() * 2.0f + 8.0f * g_escala;
    ImGui::PushFont(g_fonteConsole);
    if (ImGui::BeginTable("comandosDoJogo", 2, ImGuiTableFlags_ScrollY | ImGuiTableFlags_RowBg |
                                                 ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_Resizable |
                                                 ImGuiTableFlags_NoSavedSettings, ImVec2(0, -alturaDoEditor))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn(T("Nome"), ImGuiTableColumnFlags_WidthStretch, 0.78f);
        ImGui::TableSetupColumn(T("Ação"), ImGuiTableColumnFlags_WidthFixed, 110.0f * g_escala);
        ImGui::TableHeadersRow();
        ImGuiListClipper cortador;
        cortador.Begin((int)g_comandosFiltrados.size());
        while (cortador.Step()) {
            for (int linha = cortador.DisplayStart; linha < cortador.DisplayEnd; linha++) {
                const int indice = g_comandosFiltrados[linha];
                const std::string& comando = g_comandosDoJogo[indice];
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::TextUnformatted(comando.c_str());
                ImGui::TableSetColumnIndex(1);
                ImGui::PushID(indice);
                if (ImGui::SmallButton(T("Selecionar"))) {
                    g_comandoSelecionado = comando;
                    g_argumentosComando[0] = '\0';
                }
                ImGui::PopID();
            }
        }
        ImGui::EndTable();
    }
    if (g_comandosFiltrados.empty()) {
#if defined(WARONE_DEV20)
        if (!arvoreCompleta && Motor_VersaoDasListas() != 0) {
            ImGui::TextDisabled(T("A lista de comandos não está completa nesta sessão."));
        } else
#endif
        ImGui::TextDisabled(T(g_comandosDoJogo.empty() && Motor_VersaoDasListas() == 0
                                  ? "Aguardando a lista da árvore IConsole."
                                  : "Nenhum nome corresponde à busca."));
    }
    ImGui::PopFont();

    if (!g_comandoSelecionado.empty()) {
        ImGui::Separator();
        ImGui::TextColored(COR_DESTAQUE, "%s", g_comandoSelecionado.c_str());
        ImGui::SameLine();
        ImGui::TextDisabled("%s", T("Nome selecionado"));
        ImGui::SetNextItemWidth(LarguraQueCabe(300.0f * g_escala, margem));
        {
            ComBorda borda;
        ImGui::InputTextWithHint("##argumentosComando", T("Argumentos, se necessário"), g_argumentosComando, sizeof(g_argumentosComando));
        }
        ImGui::SameLine();
        if (ImGui::Button(T("Ajuda nativa"))) {
            std::string linha = g_comandoSelecionado + " ?";
            Console_Linha(COR_COMANDO, "> %s", linha.c_str());
            Motor_Enfileirar(linha);
        }
        ImGui::SameLine();
        if (ImGui::Button(T("Executar no WarOne"))) {
            std::string linha = g_comandoSelecionado;
            const std::string argumentos = Aparar(g_argumentosComando);
            if (!argumentos.empty()) linha += " " + argumentos;
            Console_Linha(COR_COMANDO, "> %s", linha.c_str());
            if (Motor_Enfileirar(linha)) NotificarEnvio(linha, false);
        }
    }
}

static void AbaVariaveis() {
#if defined(WARONE_DEV20)
    Motor_PedirInventarioDaSessao();
#endif
    {
        ComBorda borda;
        if (ImGui::Button(T("Variáveis"))) g_mostrarComandosDoJogo = false;
        ImGui::SameLine();
        if (ImGui::Button(T("Árvore do console"))) g_mostrarComandosDoJogo = true;
    }
    ImGui::Separator();
    if (g_mostrarComandosDoJogo) {
        AbaComandosDoJogo();
        return;
    }

    float margem = ImGui::GetCursorPosX();
    {
        ComBorda borda;
        ImGui::SetNextItemWidth(LarguraQueCabe(280.0f * g_escala, margem));
        ImGui::InputTextWithHint("##filtro", T("Procurar pelo nome"), g_filtro, sizeof(g_filtro));
    }
    MesmaLinhaSeCouber(LarguraDoBotao(T("Reler do jogo")), margem);
    if (ImGui::Button(T("Reler do jogo"))) {
        Motor_PedirLista();
    }
    if (g_filtroAplicado != g_filtro) {
        g_filtroAplicado = g_filtro;
        std::string busca = Minusculas(Aparar(g_filtro));
        g_filtradas.clear();
        for (size_t i = 0; i < g_variaveis.size(); i++) {
            if (busca.empty() || g_variaveis[i].busca.find(busca) != std::string::npos) {
                g_filtradas.push_back((int)i);
            }
        }
    }
    MesmaLinhaSeCouber(150.0f * g_escala, margem);
    ImGui::AlignTextToFramePadding();
    ImGui::TextDisabled(T("%d de %d variáveis"), (int)g_filtradas.size(), (int)g_variaveis.size());
#if defined(WARONE_DEV20)
    if (Motor_VersaoDasListas() != 0) {
        const bool completa = Motor_CVarsEnumCompleta();
        const char* estado = T(completa ? "Enumeração completa nesta sessão" : "Lista parcial: houve leitura inválida ou o limite foi atingido.");
        MesmaLinhaSeCouber(ImGui::CalcTextSize(estado).x, margem);
        ImGui::PushStyleColor(ImGuiCol_Text, completa ? tema::Feito : tema::Aviso);
        ImGui::TextWrapped("%s", estado);
        ImGui::PopStyleColor();
    }
#endif

    float alturaDoEditor = g_selecionada >= 0 ? ImGui::GetFrameHeightWithSpacing() * 2.0f + 6.0f * g_escala : 0.0f;
    ImGui::PushFont(g_fonteConsole);
    if (ImGui::BeginTable("variaveis", 4, ImGuiTableFlags_ScrollY | ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_Resizable |
                                          ImGuiTableFlags_NoSavedSettings, ImVec2(0, -alturaDoEditor))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn(T("Nome"), ImGuiTableColumnFlags_WidthStretch, 0.40f);
        ImGui::TableSetupColumn(T("Valor"), ImGuiTableColumnFlags_WidthStretch, 0.24f);
        ImGui::TableSetupColumn(T("Formato"), ImGuiTableColumnFlags_WidthStretch, 0.16f);
        ImGui::TableSetupColumn(T("Proteção"), ImGuiTableColumnFlags_WidthStretch, 0.20f);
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
                if (variavel.protegida) ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyle().Colors[ImGuiCol_TextDisabled]);
                if (ImGui::Selectable(variavel.nome.c_str(), g_selecionada == indice, ImGuiSelectableFlags_SpanAllColumns)) {
                    g_selecionada = indice;
                    strcpy_s(g_valorNovo, valor.size() < sizeof(g_valorNovo) ? valor.c_str() : "");
                }
                if (variavel.protegida) ImGui::PopStyleColor();
                ImGui::TableSetColumnIndex(1);
                ImGui::TextUnformatted(valor.c_str());
                ImGui::TableSetColumnIndex(2);
                ImGui::TextUnformatted(NomeDoTipo(variavel.tipo));
                ImGui::TableSetColumnIndex(3);
                if (variavel.protegida) {
                    ImGui::TextColored(tema::Aviso, "%s", T("CHEAT · Protegida"));
                    Dica(T("A flag CHEAT indica restrição do jogo."));
                } else {
                    ImGui::TextDisabled("%s", T("Sem flag CHEAT"));
                    Dica(T("Sem flag CHEAT não garante que o jogo aceite a mudança."));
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
        ImGui::TextDisabled(T("Formato observado: %s; valor atual: %s"), NomeDoTipo(variavel.tipo), valor.c_str());
        Dica(T("Tipo inferido do valor lido; não é o tipo oficial do motor."));
        ImGui::BeginDisabled(variavel.protegida);
        ImGui::SetNextItemWidth(260.0f * g_escala);
        bool enter;
        {
            ComBorda borda;
            enter = ImGui::InputTextWithHint("##valorNovo", T("Valor novo"), g_valorNovo, sizeof(g_valorNovo), ImGuiInputTextFlags_EnterReturnsTrue);
        }
        ImGui::SameLine();
        if ((ImGui::Button(T("Aplicar")) || enter) && g_valorNovo[0]) {
            const std::string valorNovo = Aparar(g_valorNovo);
            std::string linha = variavel.nome + " " + valorNovo;
            Console_Linha(COR_COMANDO, "> %s", linha.c_str());
            EnfileirarAlteracaoCVar(variavel.nome, valorNovo, variavel.nome);
        }
        ImGui::EndDisabled();
        if (variavel.protegida) {
            ImGui::SameLine();
            ImGui::TextDisabled(T("Variável protegida (CHEAT): o jogo só deixa mudar em modo de desenvolvimento."));
        } else {
            ImGui::SameLine();
            ImGui::TextDisabled(T("O resultado aparece na aba Console."));
        }
        ImGui::SameLine();
        if (ImGui::SmallButton(T("Ajuda nativa"))) {
            std::string linha = variavel.nome + " ?";
            Console_Linha(COR_COMANDO, "> %s", linha.c_str());
            Motor_Enfileirar(linha);
        }
    }
}

// ---- aba Cheats --------------------------------------------------------------------------------------------------
static void AbaCheats() {
#if defined(WARONE_DEV20)
    Motor_PedirInventarioDaSessao();
#endif
    AtualizarEstadoRemotoDoPainel();
    float margem = ImGui::GetCursorPosX();
    {
        ComBorda borda;
        ImGui::SetNextItemWidth(LarguraQueCabe(300.0f * g_escala, margem));
        ImGui::InputTextWithHint("##filtroCheats", T("Procurar pelo nome"), g_filtroCheats, sizeof(g_filtroCheats));
    }
    MesmaLinhaSeCouber(LarguraDoBotao(T("Reler do jogo")), margem);
    if (ImGui::Button(T("Reler do jogo"))) Motor_PedirLista();
    const std::string busca = Minusculas(Aparar(g_filtroCheats));
    ImGui::TextColored(COR_DESTAQUE, "%s", T("Funções de combate e bots"));
    ImGui::TextWrapped(T("Esta aba reúne ações de hack e diagnóstico. A flag CHEAT é uma restrição do motor, não uma categoria de função; CVars de áudio e gráficos também podem ter essa flag."));
    ImGui::TextDisabled(T("%d variáveis têm a flag CHEAT nesta sessão."), Motor_ContarProtegidas());
    if (ImGui::SmallButton(T("Ver flags na aba Variáveis"))) {
        g_filtro[0] = '\0';
        g_mostrarComandosDoJogo = false;
        g_selecionada = -1;
        g_abaPedida = 3;
        g_quadrosDaAbaPedida = 3;
    }

    struct NomeHackRuntime {
        std::string nome;
        int indiceVariavel;
    };
    static std::vector<NomeHackRuntime> nomesRuntime;
    static std::vector<int> nomesRuntimeVisiveis;
    static unsigned versaoNomesRuntime = 0xFFFFFFFF;
    static std::string buscaNomesRuntimeAplicada = "\x01";
    const auto relacionado = [](const std::string& nome) {
        const std::string n = Minusculas(nome);
        static const char* const termos[] = {
            "hack", "cheat", "godmode", "unlimitedammo", "unlimitedstamina", "wallshot", "spread", "recoil",
            "sway", "drop_shoots", "magnet", "hit_radius", "pos_dir", "physicalhack", "anti_cheat",
            "anticheat", "memscan", "process_protection", "vtable", "headshot", "cl_ds_command", nullptr
        };
        for (size_t i = 0; termos[i]; ++i) if (n.find(termos[i]) != std::string::npos) return true;
        return false;
    };
    if (versaoNomesRuntime != g_versaoDaLista) {
        std::map<std::string, int> porNome;
        for (size_t i = 0; i < g_variaveis.size(); ++i) {
            if (relacionado(g_variaveis[i].nome)) porNome[g_variaveis[i].busca] = static_cast<int>(i);
        }
        for (const std::string& comando : g_comandosDoJogo) {
            if (relacionado(comando)) porNome.emplace(Minusculas(comando), -1);
        }
        nomesRuntime.clear();
        nomesRuntime.reserve(porNome.size());
        for (const auto& item : porNome) {
            const std::string nome = item.second >= 0 ? g_variaveis[item.second].nome : item.first;
            nomesRuntime.push_back({ nome, item.second });
        }
        versaoNomesRuntime = g_versaoDaLista;
        buscaNomesRuntimeAplicada = "\x01";
    }
    if (buscaNomesRuntimeAplicada != busca) {
        buscaNomesRuntimeAplicada = busca;
        nomesRuntimeVisiveis.clear();
        for (size_t i = 0; i < nomesRuntime.size(); ++i) {
            if (busca.empty() || Minusculas(nomesRuntime[i].nome).find(busca) != std::string::npos) {
                nomesRuntimeVisiveis.push_back(static_cast<int>(i));
            }
        }
    }
    ImGui::Separator();
    ImGui::TextColored(COR_DESTAQUE, "%s", T("Nomes runtime relacionados a hack/cheat"));
    ImGui::TextWrapped("%s", T("Lista somente leitura, filtrada pelo nome registrado. A coluna CHEAT mostra uma flag do motor, não classifica a função."));
    ImGui::TextDisabled(T("%d de %d nomes nesta sessão"), static_cast<int>(nomesRuntimeVisiveis.size()), static_cast<int>(nomesRuntime.size()));
    ImGui::PushFont(g_fonteConsole);
    if (ImGui::BeginTable("nomesHackRuntime", 3, ImGuiTableFlags_ScrollY | ImGuiTableFlags_RowBg |
                                                    ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_Resizable |
                                                    ImGuiTableFlags_NoSavedSettings, ImVec2(0.0f, 170.0f * g_escala))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn(T("Nome"), ImGuiTableColumnFlags_WidthStretch, 0.48f);
        ImGui::TableSetupColumn(T("Valor atual"), ImGuiTableColumnFlags_WidthStretch, 0.30f);
        ImGui::TableSetupColumn(T("Flag CHEAT"), ImGuiTableColumnFlags_WidthStretch, 0.22f);
        ImGui::TableHeadersRow();
        ImGuiListClipper clipper;
        clipper.Begin(static_cast<int>(nomesRuntimeVisiveis.size()));
        while (clipper.Step()) {
            for (int linha = clipper.DisplayStart; linha < clipper.DisplayEnd; ++linha) {
                const NomeHackRuntime& entrada = nomesRuntime[static_cast<size_t>(nomesRuntimeVisiveis[linha])];
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::TextUnformatted(entrada.nome.c_str());
                ImGui::TableSetColumnIndex(1);
                if (entrada.indiceVariavel >= 0) {
                    const Variavel& variavel = g_variaveis[static_cast<size_t>(entrada.indiceVariavel)];
                    std::string valor;
                    if (Motor_Valor(variavel, valor, nullptr) && !valor.empty()) ImGui::TextUnformatted(valor.c_str());
                    else ImGui::TextDisabled("—");
                    ImGui::TableSetColumnIndex(2);
                    if (variavel.protegida) ImGui::TextColored(tema::Aviso, "%s", T("Sim · protegida"));
                    else ImGui::TextDisabled("%s", T("Não"));
                } else {
                    ImGui::TextDisabled("%s", T("Comando nativo"));
                    ImGui::TableSetColumnIndex(2);
                    ImGui::TextDisabled("%s", T("Não se aplica"));
                }
            }
        }
        ImGui::EndTable();
    }
    ImGui::PopFont();

    ImGui::Separator();
    ImGui::TextColored(COR_DESTAQUE, "%s", T("Ações do painel"));
    ImGui::BeginChild("acoesCheats", ImVec2(0.0f, 0.0f), false, ImGuiWindowFlags_AlwaysUseWindowPadding);
    int numero = 0;
    bool encontrou = false;
    auto casa = [&](const Controle& controle) {
        return Minusculas(controle.rotulo).find(busca) != std::string::npos ||
               Minusculas(controle.alvo).find(busca) != std::string::npos ||
               Minusculas(controle.dica).find(busca) != std::string::npos;
    };
    for (Secao& secao : g_painel.secoes) {
        if (secao.titulo != "Combate" && secao.titulo != "Bots" && secao.titulo != "Testes" && secao.titulo != "Em observação") continue;
        const bool tituloCasa = !busca.empty() && Minusculas(secao.titulo).find(busca) != std::string::npos;
        std::vector<size_t> controles;
        for (size_t i = 0; i < secao.controles.size(); i++) {
            if (tituloCasa || busca.empty() || casa(secao.controles[i])) controles.push_back(i);
        }
        if (controles.empty()) continue;
        encontrou = true;
        ImGui::PushFont(g_fonteTitulo);
        ImGui::TextColored(tema::Destaque, "%s", IconeDoGrupo(secao, GrupoDaEquipe(secao)));
        ImGui::SameLine();
        ImGui::TextUnformatted(Tr(secao.titulo).c_str());
        ImGui::PopFont();
        for (size_t indice : controles) DesenharControle(secao.controles[indice], numero++);
        ImGui::Dummy(ImVec2(0.0f, 4.0f * g_escala));
    }
    if (!encontrou) ImGui::TextDisabled(T("Nenhum atalho corresponde à busca."));
    ImGui::EndChild();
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
    ImGui::TextWrapped(T("Para abrir e fechar: %s (aspas é a tecla embaixo do Esc). Esc também fecha. Com o console aberto, Shift mais a tecla das aspas escreve as aspas em vez de fechar. O WarOne consome mensagens de janela e WM_INPUT; leituras diretas por GetAsyncKeyState ou DirectInput ainda podem chegar ao jogo."),
                       Entrada_NomeDaTecla());
    ImGui::TextWrapped("%s", T("A seta do mouse: no saguão é a do próprio Windows. Dentro da partida, onde o jogo esconde a seta para o mouse girar a câmera, o console desenha a dele. Para usar sempre a do console, escreva seta_do_mouse = console no arquivo config.txt da pasta ConsoleWarOne."));
    Topico(T("Idioma"));
    ImGui::TextWrapped("%s", T("O idioma da interface se troca no botão com a bandeira, no alto à direita. As respostas do servidor e os nomes dos itens continuam em português."));
    Topico(T("Aba Console"));
    Marcador(T("Nome de uma variável mostra o valor. Exemplo: cl_fov"));
    Marcador(T("Nome e valor muda a variável. Exemplo: cl_fov 80"));
    Marcador(T("Tab completa o nome. Seta para cima e para baixo repetem o que já foi digitado."));
    Marcador(T("Digite ?texto para pesquisar qualquer CVar ou comando nativo pelo nome. Exemplos: ?hack e ?help. A busca acontece dentro do WarOne."));
    Marcador(T("Digite warone help para esta ajuda. As linhas começadas por /remote continuam indo para o servidor."));
    Marcador(T("procurar texto lista as variáveis que têm o texto no nome. limpar apaga a tela. fechar fecha o console."));
    Marcador(T("Variável protegida o jogo não deixa mudar: o console avisa e o valor fica como estava."));
    Topico(T("Comandos de administrador"));
    ImGui::TextWrapped("%s", T("Os comandos vão ao Masterserver; a resposta aparece no WarOne e a linha não é repetida no chat nativo. Pode escrever só o nome (pausar) ou usar /remote pausar. O Masterserver valida a conta."));
    Marcador(T("ajuda lista todos; ajuda nome explica um e mostra exemplos."));
    Marcador(T("pausar e soltar: param e soltam os inimigos da partida da sua sala."));
    Marcador(T("item texto: busca no catálogo remoto. giveitem jogador item tipo valor: envia a entrega."));
    Marcador(T("premios caixa: os prêmios de uma caixa e a chance de cada um. caixas apelido: a contagem da garantia."));
    Marcador(T("online, kick, ban, king, observer, funmap, findachievements, giveachievement, screen, estado."));
    Topico(T("Aba Painel"));
    ImGui::TextWrapped("%s", T("O painel usa switches com readback para CVars, sliders e listas pesquisáveis. Classe, categoria, tipo XML, slot e compatibilidade filtram relações presentes no catálogo. SED não tem código explícito confirmado nesta build. A captura pede apenas o jogador e usa 800x600 por padrão. Depois de editar o arquivo abaixo, aperte Recarregar."));
    ImGui::PushStyleColor(ImGuiCol_Text, tema::TextoDeApoio);
    ImGui::TextWrapped("%s", g_painel.caminho.c_str());
    ImGui::PopStyleColor();
    ImGui::TextWrapped("%s", T("Com o arquivo imagens.bin na pasta ConsoleWarOne, a lista mostra a imagem do item, da caixa ou da conquista quando o mouse passa pela linha."));
    Topico(T("Aba Variáveis"));
    ImGui::TextWrapped("%s", T("A aba mostra as CVars e as flags do motor; CHEAT é uma restrição de alteração, não uma categoria de função. A Árvore do console mostra comandos registrados nesta sessão."));
    Topico(T("Aba Logs"));
    ImGui::TextWrapped("%s", T("Logs de Game.log e da saída nativa do IConsole ficam separados dos comandos do WarOne. A aba não oculta avisos do jogo; a saída do DedicatedServer pertence a outro processo."));
    Topico(T("Estado"));
    Marcador(Tr(Motor_Estado()).c_str());
    Marcador(Formatar(T("%d variáveis lidas do jogo, %d protegidas, %d comandos do jogo"), (int)g_variaveis.size(), Motor_ContarProtegidas(),
                      (int)g_comandosDoJogo.size()).c_str());
    Marcador(T("Mensagens de janela e WM_INPUT são consumidas; polling direto por GetAsyncKeyState ou DirectInput não é garantido como bloqueado."));
    Marcador(Formatar(T("%d imagens prontas para as listas do painel"), Imagens_Quantas()).c_str());
    Marcador(T("Configuração, painel, dados e registro ficam na pasta ConsoleWarOne, ao lado do executável do jogo"));
    ImGui::PushStyleColor(ImGuiCol_Text, tema::TextoDeApoio);
    ImGui::TextWrapped(T("Console WarOne %s. Ferramenta da equipe: este arquivo não vai para os jogadores."), CONSOLE_VERSAO);
    ImGui::PopStyleColor();
    ImGui::EndChild();
}

// ---- aba Logs: linhas novas de Game.log, separadas do console de comandos --------------------------------------
struct LinhaVisualLog {
    LogJogoNivel nivel;
    std::string texto;
};
static std::vector<LogJogoLinha> g_logsCapturados;
static std::vector<LinhaVisualLog> g_logsVisuais;
static std::uint64_t g_logsSequenciaVista = 0, g_logsLimparAte = 0, g_logsSequenciaVisual = ~0ull;
static float g_larguraLogsVisuais = -1.0f;
static int g_nivelLogs = 0, g_nivelLogsCopiado = -1, g_idiomaLogsVisual = -1;
static int g_fonteLogs = 0;
static DWORD g_ultimaCopiaLogsEm = 0;
static bool g_logsPausados = false;
static char g_buscaLogs[128] = "";
static std::string g_buscaLogsAplicada;

static ImVec4 CorDoNivelLog(LogJogoNivel nivel) {
    switch (nivel) {
        case LogJogoNivel::Erro: return tema::Erro;
        case LogJogoNivel::Aviso: return tema::Aviso;
        case LogJogoNivel::Depuracao: return tema::TextoDeApoio;
        default: return tema::Texto;
    }
}

static const char* NomeDoNivelLog(LogJogoNivel nivel) {
    switch (nivel) {
        case LogJogoNivel::Erro: return T("Erro");
        case LogJogoNivel::Aviso: return T("Aviso");
        case LogJogoNivel::Depuracao: return T("Depuração");
        default: return T("Informação");
    }
}

static const char* NomeDaOrigemLog(LogJogoOrigem origem) {
    return origem == LogJogoOrigem::ConsoleNativo ? T("Console nativo") : "Game.log";
}

static void ReconstruirLinhasVisuaisLog(float largura) {
    g_logsVisuais.clear();
    const std::string busca = SemAcento(Minusculas(Aparar(g_buscaLogs)));
    for (const LogJogoLinha& origem : g_logsCapturados) {
        if (origem.sequencia <= g_logsLimparAte) continue;
        if (g_fonteLogs == 1 && origem.origem != LogJogoOrigem::Arquivo) continue;
        if (g_fonteLogs == 2 && origem.origem != LogJogoOrigem::ConsoleNativo) continue;
        if (!busca.empty() && SemAcento(Minusculas(origem.texto)).find(busca) == std::string::npos) continue;
        const char* inicio = origem.texto;
        const char* fim = inicio + std::strlen(inicio);
        bool primeira = true;
        if (inicio == fim) continue;
        while (inicio < fim) {
            const float escalaFonte = EscalaFonteConsole();
            const std::string prefixo = primeira
                ? "[" + std::string(NomeDoNivelLog(origem.nivel)) + "] [" + NomeDaOrigemLog(origem.origem) + "] "
                : "  ";
            const float larguraPrefixo = ImGui::CalcTextSize(prefixo.c_str()).x;
            const float larguraTexto = std::max(32.0f, largura - larguraPrefixo);
            const char* corte = g_fonteConsole->CalcWordWrapPositionA(escalaFonte, inicio, fim, larguraTexto);
            if (corte <= inicio) {
                const unsigned char byte = static_cast<unsigned char>(*inicio);
                const std::size_t bytes = byte < 0x80 ? 1 : ((byte & 0xE0) == 0xC0 ? 2 : ((byte & 0xF0) == 0xE0 ? 3 : 4));
                corte = inicio + std::min<std::size_t>(bytes, static_cast<std::size_t>(fim - inicio));
            }
            LinhaVisualLog linha{ origem.nivel, prefixo };
            linha.texto.append(inicio, static_cast<std::size_t>(corte - inicio));
            g_logsVisuais.push_back(std::move(linha));
            primeira = false;
            inicio = corte;
            while (inicio < fim && (*inicio == ' ' || *inicio == '\t')) ++inicio;
        }
    }
    g_logsSequenciaVisual = g_logsSequenciaVista;
    g_larguraLogsVisuais = largura;
    g_buscaLogsAplicada = busca;
    g_idiomaLogsVisual = g_idioma;
}

static void AbaLogs() {
    static const char* const niveis[4] = { "Todos os níveis", "Informação e acima", "Avisos e erros", "Somente erros" };
    static const char* const fontes[3] = { "Todas as fontes", "Arquivo do jogo", "Console nativo" };
    const char* nomeNivel = T(niveis[g_nivelLogs]);
    ImGui::PushFont(g_fonteTitulo);
    ImGui::TextColored(tema::Destaque, "%s", ICON_FA_CLOCK);
    ImGui::SameLine();
    ImGui::TextUnformatted(T("Logs do jogo"));
    ImGui::PopFont();
    ImGui::SameLine();
    ImGui::TextDisabled(T("Game.log + Console nativo · novas linhas"));

    const float larguraBotao = ImGui::CalcTextSize(g_logsPausados ? T("Retomar") : T("Pausar")).x + ImGui::GetStyle().FramePadding.x * 2.0f;
    ImGui::SetNextItemWidth(std::min(210.0f * g_escala, std::max(130.0f * g_escala, ImGui::GetContentRegionAvail().x - larguraBotao - 100.0f * g_escala)));
    if (ImGui::BeginCombo("##nivelLogs", nomeNivel)) {
        for (int i = 0; i < 4; ++i) {
            if (ImGui::Selectable(T(niveis[i]), i == g_nivelLogs)) {
                g_nivelLogs = i;
                g_nivelLogsCopiado = -1;
            }
        }
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    const float larguraFonte = ImGui::GetContentRegionAvail().x - larguraBotao - 80.0f * g_escala;
    ImGui::SetNextItemWidth(std::max(110.0f * g_escala, std::min(190.0f * g_escala, larguraFonte)));
    if (ImGui::BeginCombo("##fonteLogs", T(fontes[g_fonteLogs]))) {
        for (int i = 0; i < 3; ++i) {
            if (ImGui::Selectable(T(fontes[i]), i == g_fonteLogs)) {
                g_fonteLogs = i;
                g_logsSequenciaVisual = ~0ull;
            }
        }
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    if (ImGui::Button(g_logsPausados ? T("Retomar") : T("Pausar"))) g_logsPausados = !g_logsPausados;
    ImGui::SameLine();
    if (ImGui::Button(T("Limpar"))) {
        g_logsLimparAte = LogsJogo_SequenciaAtual();
        g_logsVisuais.clear();
        g_logsSequenciaVisual = ~0ull;
    }

    ImGui::SetNextItemWidth(-1.0f);
    ImGui::InputTextWithHint("##buscarLogs", T("Filtrar mensagens do jogo e do console"), g_buscaLogs, sizeof(g_buscaLogs));

    if (!g_logsPausados) {
        const std::uint64_t sequencia = LogsJogo_SequenciaAtual();
        const DWORD agoraLogs = GetTickCount();
        const bool nivelMudou = g_nivelLogsCopiado != g_nivelLogs;
        if ((sequencia != g_logsSequenciaVista && (!g_ultimaCopiaLogsEm || agoraLogs - g_ultimaCopiaLogsEm >= 200)) || nivelMudou) {
            const LogJogoNivel minimo = static_cast<LogJogoNivel>(g_nivelLogs == 0 ? 0 : g_nivelLogs == 1 ? 1 : g_nivelLogs == 2 ? 2 : 3);
            g_logsSequenciaVista = LogsJogo_Copiar(minimo, g_logsCapturados);
            g_nivelLogsCopiado = g_nivelLogs;
            g_ultimaCopiaLogsEm = agoraLogs ? agoraLogs : 1;
            g_logsSequenciaVisual = ~0ull;
        }
    }

    ImGui::PushFont(g_fonteConsole);
    ImGui::PushStyleColor(ImGuiCol_ChildBg, tema::FundoAfundado);
    ImGui::PushStyleColor(ImGuiCol_Border, tema::Divisor);
    ImGui::BeginChild("linhasDeLog", ImVec2(0.0f, 0.0f), true);
    const float largura = ImGui::GetContentRegionAvail().x;
    const std::string busca = SemAcento(Minusculas(Aparar(g_buscaLogs)));
    if (g_logsSequenciaVisual != g_logsSequenciaVista || g_buscaLogsAplicada != busca ||
        g_idiomaLogsVisual != g_idioma || std::fabs(g_larguraLogsVisuais - largura) > 1.0f) {
        ReconstruirLinhasVisuaisLog(largura);
    }
    bool rolar = ImGui::GetScrollY() >= ImGui::GetScrollMaxY() - 2.0f;
    if (g_logsVisuais.empty()) {
        ImGui::TextDisabled(T("Aguardando novas mensagens do jogo ou do Console nativo."));
    } else {
        ImGuiListClipper cortador;
        cortador.Begin(static_cast<int>(g_logsVisuais.size()));
        while (cortador.Step()) {
            for (int i = cortador.DisplayStart; i < cortador.DisplayEnd; ++i) {
                const LinhaVisualLog& linha = g_logsVisuais[static_cast<std::size_t>(i)];
                ImGui::PushStyleColor(ImGuiCol_Text, CorDoNivelLog(linha.nivel));
                ImGui::TextUnformatted(linha.texto.c_str());
                ImGui::PopStyleColor();
            }
        }
        if (rolar && !g_logsPausados) ImGui::SetScrollHereY(1.0f);
    }
    ImGui::EndChild();
    ImGui::PopStyleColor(2);
    ImGui::PopFont();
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
    return ImVec2(22.0f * g_escala, 16.5f * g_escala);
}

static float AlturaDoSeletorDeIdioma() {
    return 27.0f * g_escala;
}

static float LarguraNaLetraDeApoio(const char* texto) {
    return g_fonteApoio->CalcTextSizeA(g_fonteApoio->FontSize, 100000.0f, 0.0f, texto).x;
}

static float LarguraDoSeletorDeIdioma(bool soBandeira) {
    float e = g_escala;
    float largura = TamanhoDaBandeira().x + 16.0f * e;
    if (!soBandeira) {
        largura += LarguraNaLetraDeApoio(Idioma_Nome(g_idioma)) + LarguraNaLetraDeApoio(ICON_FA_CHEVRON_DOWN) + 18.0f * e;
    }
    return largura;
}

// Fica no título da janela, antes do botão de fechar: a bandeira, o nome do idioma e a seta.
static void SeletorDeIdioma(bool soBandeira) {
    float e = g_escala, altura = AlturaDoSeletorDeIdioma(), largura = LarguraDoSeletorDeIdioma(soBandeira);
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
        float y = canto.y + (altura - g_fonteApoio->FontSize) * 0.5f, x = canto.x + 8.0f * e + bandeira.x + 8.0f * e;
        ImU32 cor = ImGui::GetColorU32(sobOMouse ? tema::Texto : tema::TextoDeApoio);
        desenho->AddText(g_fonteApoio, g_fonteApoio->FontSize, ImVec2(x, y), cor, Idioma_Nome(g_idioma));
        desenho->AddText(g_fonteApoio, g_fonteApoio->FontSize, ImVec2(fim.x - LarguraNaLetraDeApoio(ICON_FA_CHEVRON_DOWN) - 8.0f * e, y),
                         ImGui::GetColorU32(tema::TextoDeApoio), ICON_FA_CHEVRON_DOWN);
    }

    // a lista abre embaixo do botão, alinhada pela direita
    ImGui::SetNextWindowPos(ImVec2(fim.x, fim.y + 3.0f * e), ImGuiCond_Always, ImVec2(1.0f, 0.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(6.0f * e, 6.0f * e));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8.0f * e, 2.0f * e));
    if (ImGui::BeginPopup("idiomas")) {
        float larguraDaLinha = 210.0f * e, alturaDaLinha = ImGui::GetFrameHeight();
        ImVec2 naLista(26.0f * e, 19.5f * e);
        for (int i = 0; i < IDIOMAS; i++) {
            ImGui::PushID(i);
            ImVec2 linha = ImGui::GetCursorScreenPos();
            if (ImGui::Selectable("##idioma", i == g_idioma, 0, ImVec2(larguraDaLinha, alturaDaLinha))) {
                EscolherIdioma(i);
            }
            ImDrawList* lista = ImGui::GetWindowDrawList();
            DesenharBandeira(i, ImVec2(linha.x + 8.0f * e, linha.y + (alturaDaLinha - naLista.y) * 0.5f), naLista);
            float y = linha.y + (alturaDaLinha - ImGui::GetFontSize()) * 0.5f;
            lista->AddText(ImVec2(linha.x + 8.0f * e + naLista.x + 10.0f * e, y), ImGui::GetColorU32(tema::Texto), Idioma_Nome(i));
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
    int compromissoLivre = Vigia_CompromissoLivreMb();
    int ramFisicaLivre = Vigia_RamFisicaLivreMb();
    int estado = Vigia_Estado();
    char texto[160];

    std::vector<SegmentoDoRodape> esquerda, direita;
    SegmentoDoRodape jogo = { reconhecido ? ICON_FA_CIRCLE_CHECK : ICON_FA_CIRCLE_XMARK, reconhecido ? tema::Feito : tema::Erro,
                              reconhecido ? T("Jogo reconhecido") : T("Jogo não reconhecido"),
                              reconhecido ? T("O console reconheceu esta versão do jogo e lê as variáveis dele.")
#if defined(WARONE_DEV20)
                                          : T("Este console serve ao cliente DEV20 1.22400.5519.45100. Nada é enviado a uma versão que ele não reconhece.") };
#else
                                          : T("Este console serve ao cliente 1.11700.452.21500. Nada é enviado a um jogo que ele não reconhece.") };
#endif
    esquerda.push_back(jogo);
    SegmentoDoRodape administrador = { ICON_FA_USER_SHIELD, chat ? tema::Feito : tema::Aviso,
                                       chat ? T("Comandos de administrador prontos") : T("Comandos de administrador indisponíveis"),
                                       T("O cliente precisa montar o dispatcher admin_cmd; o Masterserver valida a autorização da conta.") };
    esquerda.push_back(administrador);

    _snprintf_s(texto, sizeof(texto), _TRUNCATE, T("RAM livre: %d,%d GB"), ramFisicaLivre / 1000, (ramFisicaLivre % 1000) / 100);
    SegmentoDoRodape memoria = { ICON_FA_MEMORY, tema::TextoDeApoio, texto,
                                 Formatar(T("RAM física: %d MB livre. Reserva do Windows: %d MB livre."),
                                          ramFisicaLivre, compromissoLivre) };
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

// O aviso de abertura: a marca, "abre com" e as teclas desenhadas como teclas.
static void AvisoDasTeclas() {
    float e = g_escala, altura = 30.0f * e, vao = 9.0f * e;
    char teclas[2][24];
    int quantas = 0, configuradas[2] = { g_config.teclaAbrir1, g_config.teclaAbrir2 };
    for (int i = 0; i < 2; i++) {
        int tecla = configuradas[i];
        if (tecla == 0) {
            strcpy_s(teclas[quantas++], "'");
        } else if (tecla >= VK_F1 && tecla <= VK_F12) {
            sprintf_s(teclas[quantas++], "F%d", tecla - VK_F1 + 1);
        } else if (tecla > 0) {
            sprintf_s(teclas[quantas++], "%d", tecla);
        }
    }
    struct Parte {
        ImFont* fonte;
        ImVec4 cor;
        std::string texto;
        bool tecla;
        float largura;
    };
    std::vector<Parte> partes;
    auto mais = [&](ImFont* fonte, const ImVec4& cor, const std::string& texto, bool tecla) {
        Parte parte = { fonte, cor, texto, tecla, fonte->CalcTextSizeA(fonte->FontSize, 100000.0f, 0.0f, texto.c_str()).x };
        if (tecla) {
            parte.largura += 16.0f * e;
            if (parte.largura < 28.0f * e) parte.largura = 28.0f * e;
        }
        partes.push_back(parte);
    };
    mais(g_fonteTitulo, tema::Destaque, ICON_FA_TERMINAL, false);
    mais(g_fonteTitulo, tema::Texto, "Console WarOne", false);
    if (quantas > 0) {
        mais(g_fonteInterface, tema::TextoDeApoio, T("abre com"), false);
        mais(g_fonteConsole, tema::Texto, teclas[0], true);
        if (quantas > 1) {
            mais(g_fonteInterface, tema::TextoDeApoio, Aparar(T(" ou ")), false);
            mais(g_fonteConsole, tema::Texto, teclas[1], true);
        }
    }
    float total = 0.0f;
    for (size_t i = 0; i < partes.size(); i++) {
        total += partes[i].largura + (i ? vao : 0.0f);
    }
    ImVec2 canto = ImGui::GetCursorScreenPos();
    ImGui::Dummy(ImVec2(total, altura));
    ImDrawList* desenho = ImGui::GetWindowDrawList();
    float x = canto.x;
    for (size_t i = 0; i < partes.size(); i++) {
        const Parte& parte = partes[i];
        float y = canto.y + (altura - parte.fonte->FontSize) * 0.5f;
        if (parte.tecla) {
            ImVec2 de(x, canto.y + 2.0f * e), ate(x + parte.largura, canto.y + altura - 2.0f * e);
            desenho->AddRectFilled(de, ate, ImGui::GetColorU32(tema::FundoCampo), 4.0f * e);
            desenho->AddRect(de, ate, ImGui::GetColorU32(tema::BordaDoCampo), 4.0f * e);
            float larguraDoTexto = parte.fonte->CalcTextSizeA(parte.fonte->FontSize, 100000.0f, 0.0f, parte.texto.c_str()).x;
            desenho->AddText(parte.fonte, parte.fonte->FontSize, ImVec2(x + (parte.largura - larguraDoTexto) * 0.5f, y), ImGui::GetColorU32(parte.cor), parte.texto.c_str());
        } else {
            desenho->AddText(parte.fonte, parte.fonte->FontSize, ImVec2(x, y), ImGui::GetColorU32(parte.cor), parte.texto.c_str());
        }
        x += parte.largura + vao;
    }
}

void Interface_Desenhar(float largura, float altura) {
    AtualizarListas();
    AtualizarConfirmacoesCVar();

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
            AvisoDasTeclas();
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
    ImGui::PushFont(g_fonteInterface);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
    ImGui::PushStyleColor(ImGuiCol_Border, tema::BordaDaJanela);
    bool visivel = ImGui::Begin("Console WarOne###ConsoleWarOne", nullptr,
                                ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollbar |
                                ImGuiWindowFlags_NoScrollWithMouse);
    ImGui::PopStyleColor();
    ImGui::PopStyleVar();
    if (visivel) {
        static int abaAtual = 0;
        ImVec4 superficie = ComOpacidade(tema::FundoSuperficie, g_config.opacidade);
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 0.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 0.0f);
        float larguraAgora = ImGui::GetWindowWidth();
        bool estreita = larguraAgora < 720.0f * e;

        // ---- o título e as abas ficam sobre a mesma superfície, com os cantos de cima arredondados como a janela
        {
            ImVec2 canto = ImGui::GetWindowPos();
            float alturaDoTopo = (tema::AlturaDoTitulo + tema::AlturaDaFaixaDeAbas) * e;
            ImDrawList* desenho = ImGui::GetWindowDrawList();
            desenho->AddRectFilled(canto, ImVec2(canto.x + larguraAgora, canto.y + alturaDoTopo), ImGui::GetColorU32(superficie), ImGui::GetStyle().WindowRounding,
                                   ImDrawFlags_RoundCornersTop);
            desenho->AddLine(ImVec2(canto.x, canto.y + alturaDoTopo - 1.0f), ImVec2(canto.x + larguraAgora, canto.y + alturaDoTopo - 1.0f),
                             ImGui::GetColorU32(tema::Divisor));
        }

        // ---- o título: a marca, a versão, o idioma e o botão de fechar. Arrastar por aqui move a janela.
        ImGui::BeginChild("titulo", ImVec2(0.0f, tema::AlturaDoTitulo * e), false, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        {
            float alturaDoTitulo = tema::AlturaDoTitulo * e;
            ImVec2 canto = ImGui::GetWindowPos();
            ImDrawList* desenho = ImGui::GetWindowDrawList();
            float x = canto.x + 12.0f * e, y = canto.y + (alturaDoTitulo - g_fonteTitulo->FontSize) * 0.5f;
            desenho->AddText(g_fonteTitulo, g_fonteTitulo->FontSize, ImVec2(x, y), ImGui::GetColorU32(tema::Destaque), ICON_FA_TERMINAL);
            x += g_fonteTitulo->CalcTextSizeA(g_fonteTitulo->FontSize, 100000.0f, 0.0f, ICON_FA_TERMINAL).x + 8.0f * e;
            desenho->AddText(g_fonteTitulo, g_fonteTitulo->FontSize, ImVec2(x, y), ImGui::GetColorU32(tema::Texto), "Console WarOne");
            x += g_fonteTitulo->CalcTextSizeA(g_fonteTitulo->FontSize, 100000.0f, 0.0f, "Console WarOne").x + 10.0f * e;
            float ladoDoFechar = 28.0f * e, larguraDoIdioma = LarguraDoSeletorDeIdioma(estreita);
            float xDoFechar = larguraAgora - 8.0f * e - ladoDoFechar, xDoIdioma = xDoFechar - 8.0f * e - larguraDoIdioma;
            // a versão só aparece se sobrar lugar antes do idioma
            if (x + LarguraNaLetraDeApoio(CONSOLE_VERSAO) + 12.0f * e < canto.x + xDoIdioma) {
                desenho->AddText(g_fonteApoio, g_fonteApoio->FontSize, ImVec2(x, y + (g_fonteTitulo->FontSize - g_fonteApoio->FontSize) * 0.78f),
                                 ImGui::GetColorU32(tema::TextoDeApoio), CONSOLE_VERSAO);
            }
            ImGui::SetCursorPos(ImVec2(xDoIdioma, (alturaDoTitulo - AlturaDoSeletorDeIdioma()) * 0.5f));
            SeletorDeIdioma(estreita);
            ImGui::SetCursorPos(ImVec2(xDoFechar, (alturaDoTitulo - ladoDoFechar) * 0.5f));
            if (ImGui::InvisibleButton("fechar", ImVec2(ladoDoFechar, ladoDoFechar))) {
                g_aberto = false;
            }
            bool sobOMouse = ImGui::IsItemHovered();
            ImVec2 de = ImGui::GetItemRectMin(), ate = ImGui::GetItemRectMax(), xis = ImGui::CalcTextSize(ICON_FA_XMARK);
            if (sobOMouse) {
                desenho->AddRectFilled(de, ate, ImGui::GetColorU32(tema::FundoBotaoVivo), 4.0f * e);
            }
            if (ImGui::IsItemFocused() && ImGui::GetIO().NavVisible) {
                desenho->AddRect(de, ate, ImGui::GetColorU32(tema::Foco), 4.0f * e);
            }
            desenho->AddText(ImVec2(de.x + (ladoDoFechar - xis.x) * 0.5f, de.y + (ladoDoFechar - xis.y) * 0.5f),
                             ImGui::GetColorU32(sobOMouse ? tema::Texto : tema::TextoDeApoio), ICON_FA_XMARK);
            Dica(T("Fechar o console"));
        }
        ImGui::EndChild();

        // ---- as abas: a aberta leva o ícone âmbar, o texto claro e um sublinhado; as outras ficam na cor de apoio
        ImGui::BeginChild("abas", ImVec2(0.0f, tema::AlturaDaFaixaDeAbas * e), false, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        {
            static const char* const icones[6] = { ICON_FA_TERMINAL, ICON_FA_SLIDERS, ICON_FA_BOLT, ICON_FA_TABLE_LIST, ICON_FA_CIRCLE_QUESTION, ICON_FA_CLOCK };
            static const char* const nomes[6] = { "Console", "Painel", "Cheats", "Variáveis", "Ajuda", "Logs" };
            // no uso normal nenhuma aba é forçada; o roteiro de teste pede uma por alguns quadros
            if (g_quadrosDaAbaPedida > 0) {
                g_quadrosDaAbaPedida--;
                if (g_abaPedida >= 0 && g_abaPedida < 6) {
                    abaAtual = g_abaPedida;
                }
            }
            float alturaDasAbas = tema::AlturaDaFaixaDeAbas * e, x = 8.0f * e, total = 16.0f * e;
            for (int i = 0; i < 6; i++) {
                total += ImGui::CalcTextSize(icones[i]).x + ImGui::CalcTextSize(T(nomes[i])).x + 38.0f * e;
            }
            bool soIcones = total > larguraAgora;       // janela estreita: as abas ficam só com o ícone
            ImVec2 canto = ImGui::GetWindowPos();
            ImDrawList* desenho = ImGui::GetWindowDrawList();
            for (int i = 0; i < 6; i++) {
                const char* nome = T(nomes[i]);
                float larguraDoIcone = ImGui::CalcTextSize(icones[i]).x;
                float larguraDaAba = larguraDoIcone + (soIcones ? 0.0f : ImGui::CalcTextSize(nome).x + 8.0f * e) + 28.0f * e;
                ImGui::SetCursorPos(ImVec2(x, 0.0f));
                ImGui::PushID(i);
                if (ImGui::InvisibleButton("aba", ImVec2(larguraDaAba, alturaDasAbas))) {
                    abaAtual = i;
                }
                bool sobOMouse = ImGui::IsItemHovered(), ativa = i == abaAtual, comFoco = ImGui::IsItemFocused() && ImGui::GetIO().NavVisible;
                if (soIcones) {
                    Dica(nome);
                }
                ImGui::PopID();
                ImVec2 de(canto.x + x, canto.y), ate(de.x + larguraDaAba, de.y + alturaDasAbas);
                if (sobOMouse && !ativa) {
                    desenho->AddRectFilled(ImVec2(de.x, de.y + 4.0f * e), ImVec2(ate.x, ate.y - 4.0f * e), ImGui::GetColorU32(tema::FundoElevado), 4.0f * e);
                }
                if (comFoco) {
                    desenho->AddRect(ImVec2(de.x, de.y + 3.0f * e), ImVec2(ate.x, ate.y - 3.0f * e), ImGui::GetColorU32(tema::Foco), 4.0f * e);
                }
                float y = de.y + (alturaDasAbas - ImGui::GetFontSize()) * 0.5f - 1.0f * e;
                desenho->AddText(ImVec2(de.x + 14.0f * e, y), ImGui::GetColorU32(ativa ? tema::Destaque : tema::TextoDeApoio), icones[i]);
                if (!soIcones) {
                    desenho->AddText(ImVec2(de.x + 14.0f * e + larguraDoIcone + 8.0f * e, y),
                                     ImGui::GetColorU32(ativa || sobOMouse ? tema::Texto : tema::TextoDeApoio), nome);
                }
                if (ativa) {
                    desenho->AddRectFilled(ImVec2(de.x, ate.y - 3.0f * e), ImVec2(ate.x, ate.y - 1.0f), ImGui::GetColorU32(tema::Destaque));
                }
                x += larguraDaAba + 2.0f * e;
            }
        }
        ImGui::EndChild();
        ImGui::PopStyleVar();       // os cantos retos das duas faixas de cima

        // ---- avisos que valem para as quatro abas
        char memoria[256];
        bool semJogo = !Motor_Reconhecido(), poucaMemoria = Vigia_Texto(memoria, sizeof(memoria));
        if (semJogo || poucaMemoria) {
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(12.0f * e, 6.0f * e));
            float linhas = (semJogo ? 1.0f : 0.0f) + (poucaMemoria ? 1.0f : 0.0f);
            ImGui::BeginChild("avisos", ImVec2(0.0f, ImGui::GetTextLineHeightWithSpacing() * linhas + 12.0f * e), false,
                              ImGuiWindowFlags_AlwaysUseWindowPadding | ImGuiWindowFlags_NoScrollbar);
            if (semJogo) {
#if defined(WARONE_DEV20)
                ImGui::TextColored(tema::Aviso, "%s", ComIcone(ICON_FA_TRIANGLE_EXCLAMATION, T("Não reconheci este jogo. O console serve ao cliente DEV20 1.22400.5519.45100.")).c_str());
#else
                ImGui::TextColored(tema::Aviso, "%s", ComIcone(ICON_FA_TRIANGLE_EXCLAMATION, T("Não reconheci este jogo. O console serve ao cliente 1.11700.452.21500.")).c_str());
#endif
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
            case 2: AbaCheats(); break;
            case 3: AbaVariaveis(); break;
            case 4: AbaAjuda(); break;
            default: AbaLogs(); break;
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
        ImGui::PushFont(g_fonteApoio);
        Rodape();
        ImGui::PopFont();
        ImGui::EndChild();
        ImGui::PopStyleVar();

        ImGui::PopStyleVar();       // o espaçamento zero entre as partes da janela
    }
    DesenharToast();
    ImGui::End();
    ImGui::PopFont();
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
    if (g_falhou || g_resetEmAndamento) {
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
    LogsJogo_Atualizar();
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
        g_resetEmAndamento = true;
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
        g_resetEmAndamento = false;
    }
}
