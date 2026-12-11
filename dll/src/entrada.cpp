// Janela, teclado e mouse.
//
// O overlay consome as mensagens normais da janela enquanto está aberto e reserva as teclas configuradas em
// WM_INPUT antes de o Present abrir o menu. A sonda DirectInput abaixo cria um dispositivo de consulta próprio;
// ela não prova que o dispositivo DirectInput usado pelo jogo foi interceptado. Nesta build DINPUT.dll não
// carregou, então o bloqueio de polling direto permanece indisponível. Nenhum código do jogo é alterado.
#include "comum.h"

#include "imgui.h"
#include "imgui_impl_win32.h"

#include <cstdio>
#include <cstring>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND janela, UINT mensagem, WPARAM wParam, LPARAM lParam);

bool g_aberto = false;

static HWND g_janela = nullptr;
static WNDPROC g_tratamentoOriginal = nullptr;
static bool g_janelaUnicode = false;
static DWORD g_ignorarLetraAte = 0;
static const UINT WM_CONSOLE_FILA = WM_APP + 0x3C1;
static const UINT WM_CONSOLE_SETA = WM_APP + 0x3C2;     // o quadro pede à janela que acerte a seta do Windows
static const UINT CODIGO_DA_TECLA_SOB_O_ESC = 0x29;

static void ZerarMouse();
static void PedirSetaDoSistema();

// O jogo fica sem teclado e sem mouse com o console aberto e, também, durante o roteiro de teste.
static bool Segurando() {
    return g_aberto || Roteiro_Ativo();
}

// ---- DirectInput ------------------------------------------------------------------------------------------
enum TipoDeDispositivo { DISP_OUTRO, DISP_TECLADO, DISP_MOUSE };
enum { DI_ADQUIRIR = 7, DI_ESTADO = 9, DI_DADOS = 10, DI_INFO = 15 };

typedef HRESULT (STDMETHODCALLTYPE* FnEstado)(void*, DWORD, void*);
typedef HRESULT (STDMETHODCALLTYPE* FnDados)(void*, DWORD, void*, DWORD*, DWORD);
typedef HRESULT (STDMETHODCALLTYPE* FnInfo)(void*, void*);
typedef ULONG (STDMETHODCALLTYPE* FnSoltar)(void*);
typedef HRESULT (STDMETHODCALLTYPE* FnCriarDispositivo)(void*, const GUID*, void**, void*);
typedef HRESULT (WINAPI* FnCriarDirectInput)(HINSTANCE, DWORD, void**, void*);

static const GUID GUID_MOUSE_DO_SISTEMA = { 0x6F1D2B60, 0xD5A0, 0x11CF, { 0xBF, 0xC7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } };
static const GUID GUID_TECLADO_DO_SISTEMA = { 0x6F1D2B61, 0xD5A0, 0x11CF, { 0xBF, 0xC7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } };

#pragma pack(push, 1)
struct InfoDoDispositivo {      // DIDEVICEINSTANCEA
    DWORD tamanho;
    GUID instancia;
    GUID produto;
    DWORD tipo;
    char nomeDaInstancia[260];
    char nomeDoProduto[260];
    GUID forca;
    WORD paginaDeUso;
    WORD uso;
};
struct DadoDoDispositivo {      // começo de DIDEVICEOBJECTDATA, igual em todas as versões
    DWORD posicao;
    DWORD valor;
    DWORD momento;
    DWORD sequencia;
};
#pragma pack(pop)

static FnEstado g_estadoOriginal = nullptr;
static FnDados g_dadosOriginal = nullptr;
static bool g_dinputAcompanhado = false;
static volatile LONG g_chamadasDeDados = 0;

struct DispositivoConhecido { void* ponteiro; TipoDeDispositivo tipo; };
static DispositivoConhecido g_conhecidos[8];
static int g_totalConhecidos = 0;

static bool g_apertada[2][256];         // [0] teclado, [1] botões do mouse: o que o jogo acredita estar apertado
static bool g_soltarPendente[2] = { false, false };
static volatile LONG g_mouseDx = 0, g_mouseDy = 0;
static volatile LONG g_fingidoDx = 0, g_fingidoDy = 0;      // roteiro de teste: movimento fingido

static TipoDeDispositivo TipoDe(void* dispositivo) {
    for (int i = 0; i < g_totalConhecidos; i++) {
        if (g_conhecidos[i].ponteiro == dispositivo) {
            return g_conhecidos[i].tipo;
        }
    }
    TipoDeDispositivo tipo = DISP_OUTRO;
    InfoDoDispositivo info;
    void** tabela = *(void***)dispositivo;
    const DWORD tamanhos[2] = { sizeof(InfoDoDispositivo), 544 };
    for (int t = 0; t < 2; t++) {
        memset(&info, 0, sizeof(info));
        info.tamanho = tamanhos[t];
        if (SUCCEEDED(((FnInfo)tabela[DI_INFO])(dispositivo, &info))) {
            if (IsEqualGUID(info.instancia, GUID_TECLADO_DO_SISTEMA) || (info.tipo & 0xFF) == 3 || (info.tipo & 0xFF) == 0x13) {
                tipo = DISP_TECLADO;
            } else if (IsEqualGUID(info.instancia, GUID_MOUSE_DO_SISTEMA) || (info.tipo & 0xFF) == 2 || (info.tipo & 0xFF) == 0x12) {
                tipo = DISP_MOUSE;
            }
            break;
        }
    }
    if (g_totalConhecidos < 8) {
        g_conhecidos[g_totalConhecidos].ponteiro = dispositivo;
        g_conhecidos[g_totalConhecidos].tipo = tipo;
        g_totalConhecidos++;
        Registrar("dinput: dispositivo %p reconhecido como %s", dispositivo, tipo == DISP_TECLADO ? "teclado" : (tipo == DISP_MOUSE ? "mouse" : "outro"));
    }
    return tipo;
}

static HRESULT STDMETHODCALLTYPE MeuEstado(void* dispositivo, DWORD tamanho, void* dados) {
    HRESULT resultado = g_estadoOriginal(dispositivo, tamanho, dados);
    if (Segurando() && SUCCEEDED(resultado) && dados && tamanho) {
        // O mouse lido pelo estado (16 ou 20 bytes: X, Y, roda e botões) traz o quanto andou desde a leitura
        // anterior. Isso é guardado antes de zerar: é o que move a seta do console quando a do Windows está
        // escondida ou presa, que é o que o jogo faz dentro da partida.
        if ((tamanho == 16 || tamanho == 20) && TipoDe(dispositivo) == DISP_MOUSE) {
            const LONG* eixos = (const LONG*)dados;
            InterlockedExchangeAdd(&g_mouseDx, eixos[0]);
            InterlockedExchangeAdd(&g_mouseDy, eixos[1]);
        }
        memset(dados, 0, tamanho);
    }
    return resultado;
}

static HRESULT STDMETHODCALLTYPE MeuDados(void* dispositivo, DWORD tamanhoDoItem, void* itens, DWORD* quantidade, DWORD flags) {
    DWORD capacidade = quantidade ? *quantidade : 0;
    HRESULT resultado = g_dadosOriginal(dispositivo, tamanhoDoItem, itens, quantidade, flags);
    InterlockedIncrement(&g_chamadasDeDados);
    if (FAILED(resultado) || !quantidade || tamanhoDoItem < sizeof(DadoDoDispositivo)) {
        return resultado;
    }
    TipoDeDispositivo tipo = TipoDe(dispositivo);
    if (tipo == DISP_OUTRO) {
        return resultado;
    }
    int qual = (tipo == DISP_TECLADO) ? 0 : 1;
    DWORD lidos = *quantidade;
    bool espiando = (flags & 1) != 0;       // DIGDD_PEEK

    if (itens && !espiando) {
        for (DWORD i = 0; i < lidos; i++) {
            DadoDoDispositivo* dado = (DadoDoDispositivo*)((char*)itens + i * tamanhoDoItem);
            if (tipo == DISP_MOUSE && dado->posicao < 12) {
                // eixos (X em 0, Y em 4, roda em 8): X e Y são guardados para quando o jogo prende o cursor do sistema
                if (g_aberto) {
                    if (dado->posicao == 0) InterlockedExchangeAdd(&g_mouseDx, (LONG)dado->valor);
                    if (dado->posicao == 4) InterlockedExchangeAdd(&g_mouseDy, (LONG)dado->valor);
                }
                continue;
            }
            if (!Segurando() && dado->posicao < 256) {
                g_apertada[qual][dado->posicao] = (dado->valor & 0x80) != 0;
            }
        }
    }

    if (!Segurando()) {
        return resultado;
    }

    // Console aberto: o jogo não recebe nada, a não ser a soltura do que ele acreditava estar apertado.
    DWORD entregues = 0;
    if (itens && !espiando && g_soltarPendente[qual]) {
        bool sobrou = false;
        for (int posicao = 0; posicao < 256; posicao++) {
            if (!g_apertada[qual][posicao]) {
                continue;
            }
            if (entregues >= capacidade) {
                sobrou = true;
                break;
            }
            DadoDoDispositivo* dado = (DadoDoDispositivo*)((char*)itens + entregues * tamanhoDoItem);
            memset(dado, 0, tamanhoDoItem);
            dado->posicao = (DWORD)posicao;
            dado->valor = 0;
            dado->momento = GetTickCount();
            g_apertada[qual][posicao] = false;
            entregues++;
        }
        g_soltarPendente[qual] = sobrou;
    }
    *quantidade = entregues;
    return S_OK;
}

static bool AcompanharDirectInput() {
    HMODULE biblioteca = GetModuleHandleA("DINPUT.dll");
    if (!biblioteca) {
        Registrar("dinput: DINPUT.dll nao esta carregada; o teclado do jogo nao sera segurado");
        return false;
    }
    FnCriarDirectInput criar = (FnCriarDirectInput)GetProcAddress(biblioteca, "DirectInputCreateA");
    if (!criar) {
        Registrar("dinput: sem DirectInputCreateA");
        return false;
    }
    void* directInput = nullptr;
    const DWORD versoes[3] = { 0x0700, 0x0500, 0x0300 };
    for (int i = 0; i < 3 && !directInput; i++) {
        if (FAILED(criar(GetModuleHandleA(nullptr), versoes[i], &directInput, nullptr))) {
            directInput = nullptr;
        }
    }
    if (!directInput) {
        Registrar("dinput: nao consegui criar o DirectInput de consulta");
        return false;
    }
    void** tabelaDi = *(void***)directInput;
    void* dispositivo = nullptr;
    HRESULT criado = ((FnCriarDispositivo)tabelaDi[3])(directInput, &GUID_TECLADO_DO_SISTEMA, &dispositivo, nullptr);
    bool feito = false;
    if (SUCCEEDED(criado) && dispositivo) {
        void** tabela = *(void***)dispositivo;
        DWORD protecao = 0;
        if (VirtualProtect(&tabela[DI_ESTADO], sizeof(void*) * 2, PAGE_READWRITE, &protecao)) {
            g_estadoOriginal = (FnEstado)tabela[DI_ESTADO];
            g_dadosOriginal = (FnDados)tabela[DI_DADOS];
            tabela[DI_ESTADO] = (void*)&MeuEstado;
            tabela[DI_DADOS] = (void*)&MeuDados;
            VirtualProtect(&tabela[DI_ESTADO], sizeof(void*) * 2, protecao, &protecao);
            feito = true;
            Registrar("dinput: sonda local no dispositivo de consulta %p instalada; dispositivo do jogo nao confirmado", tabela);
        } else {
            Registrar("dinput: nao consegui liberar a escrita na tabela (erro %lu)", GetLastError());
        }
        ((FnSoltar)tabela[2])(dispositivo);
    } else {
        Registrar("dinput: nao consegui criar o dispositivo de consulta (0x%08lx)", (unsigned long)criado);
    }
    ((FnSoltar)tabelaDi[2])(directInput);
    return feito;
}

bool Entrada_BloqueioDoJogoAtivo() {
    return g_dinputAcompanhado && g_chamadasDeDados > 0;
}

// ---- tecla de abrir e fechar -------------------------------------------------------------------------------
static int TeclaVirtual(int configurada) {
    if (configurada == 0) {
        return (int)MapVirtualKeyA(CODIGO_DA_TECLA_SOB_O_ESC, MAPVK_VSC_TO_VK);
    }
    return configurada > 0 ? configurada : 0;
}

static bool EhATeclaSobOEsc(WPARAM tecla, LPARAM dados) {
    bool configurada = (g_config.teclaAbrir1 == 0 || g_config.teclaAbrir2 == 0);
    return configurada && ((dados >> 16) & 0xFF) == CODIGO_DA_TECLA_SOB_O_ESC && !((dados >> 24) & 1) && tecla != VK_ESCAPE;
}

static bool EhTeclaDeAbrir(WPARAM tecla, LPARAM dados) {
    if (EhATeclaSobOEsc(tecla, dados)) {
        return true;
    }
    return (g_config.teclaAbrir1 > 0 && (int)tecla == g_config.teclaAbrir1) || (g_config.teclaAbrir2 > 0 && (int)tecla == g_config.teclaAbrir2);
}

// Reserva as teclas configuradas também na rota Raw Input. O jogo pode processar WM_INPUT antes do próximo
// Present, que é quando Entrada_Quadro abre o overlay; consumir só WM_KEYDOWN deixava a ação do jogo disparar.
static bool RawInputEhTeclaDeAbrir(LPARAM lParam) {
    RAWINPUT entrada{};
    UINT tamanho = sizeof(entrada);
    if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT, &entrada, &tamanho,
                        sizeof(RAWINPUTHEADER)) != sizeof(RAWINPUT) || entrada.header.dwType != RIM_TYPEKEYBOARD) {
        return false;
    }
    const RAWKEYBOARD& tecla = entrada.data.keyboard;
    const bool sobOEsc = !(tecla.Flags & (RI_KEY_E0 | RI_KEY_E1)) && tecla.MakeCode == CODIGO_DA_TECLA_SOB_O_ESC;
    return ((g_config.teclaAbrir1 == 0 || g_config.teclaAbrir2 == 0) && sobOEsc) ||
           (g_config.teclaAbrir1 > 0 && tecla.VKey == g_config.teclaAbrir1) ||
           (g_config.teclaAbrir2 > 0 && tecla.VKey == g_config.teclaAbrir2);
}

// A tecla sob o Esc, no teclado brasileiro, é tecla de acento: sem limpar, a próxima letra sairia acentuada.
static void LimparTeclaDeAcento() {
    BYTE estado[256] = { 0 };
    WCHAR saida[8];
    UINT codigo = MapVirtualKeyA(VK_SPACE, MAPVK_VK_TO_VSC);
    for (int i = 0; i < 4; i++) {
        if (ToUnicode(VK_SPACE, codigo, estado, saida, 8, 0) >= 0) {
            break;
        }
    }
}

static void Alternar(bool pelaTeclaSobOEsc) {
    g_aberto = !g_aberto;
    ZerarMouse();
    if (g_aberto) {
        g_soltarPendente[0] = g_soltarPendente[1] = true;
        Interface_AoAbrir();
    } else {
        if (ImGui::GetCurrentContext()) {
            ImGui::GetIO().ClearInputKeys();
        }
        PedirSetaDoSistema();       // devolve a seta ao jogo sem esperar o mouse andar
    }
    if (pelaTeclaSobOEsc) {
        LimparTeclaDeAcento();
    }
    g_ignorarLetraAte = GetTickCount() + 150;
}

void Entrada_Abrir(bool abrir) {
    if (g_aberto != abrir) {
        Alternar(false);
    }
}

bool Entrada_Quadro() {
    static bool apertadaAntes = false;
    bool apertada = false, sobOEsc = false;
    if (g_janela && GetForegroundWindow() == g_janela) {
        int teclas[2] = { TeclaVirtual(g_config.teclaAbrir1), TeclaVirtual(g_config.teclaAbrir2) };
        int configuradas[2] = { g_config.teclaAbrir1, g_config.teclaAbrir2 };
        for (int i = 0; i < 2; i++) {
            if (teclas[i] > 0 && (GetAsyncKeyState(teclas[i]) & 0x8000)) {
                apertada = true;
                sobOEsc = sobOEsc || configuradas[i] == 0;
            }
        }
    }
    if (apertada && !apertadaAntes && !Roteiro_Ativo()) {
        // Com o console aberto, Shift mais a tecla sob o Esc escreve as aspas em vez de fechar.
        bool escrevendoAspas = g_aberto && sobOEsc && (GetAsyncKeyState(VK_SHIFT) & 0x8000);
        if (!escrevendoAspas) {
            Alternar(sobOEsc);
        }
    }
    apertadaAntes = apertada;
    return g_aberto;
}

static bool CopiarEstadoAberto() {
    if (!Interface_TravarRender()) return false;
    const bool aberto = g_aberto;
    Interface_DestravarRender();
    return aberto;
}

static bool IgnorarLetraAgora() {
    if (!Interface_TravarRender()) return false;
    const bool ignorar = static_cast<LONG>(GetTickCount() - g_ignorarLetraAte) < 0;
    Interface_DestravarRender();
    return ignorar;
}

// ---- a seta do mouse -------------------------------------------------------------------------------------------
// De onde vem a posição e quem desenha a seta dependem do que o jogo está fazendo com a seta do Windows:
//
//   - à mostra e solta (o saguão): a posição é a dela e é ela que aparece; o console só escolhe a forma
//     (seta, texto, redimensionar). É a mais suave, porque não depende dos quadros do jogo.
//   - escondida (dentro da partida, onde o mouse gira a câmera): o console desenha a própria seta e a move
//     com o movimento que o jogo lê pelo DirectInput.
//   - à mostra, mas presa num ponto, ou à mostra sem imagem nenhuma: igual ao caso anterior.
//
// O arquivo de configuração pode forçar um dos dois jeitos (seta_do_mouse = console ou sistema).
//
// As chamadas que mexem na seta do Windows só valem na linha de execução dona da janela. Por isso o quadro
// (que pode rodar em outra linha) só decide e pede; quem mexe é o tratamento das mensagens da janela.
static bool g_setaDoConsole = false;        // quem desenha a seta é o console
static bool g_pelaDirectInput = false;      // a posição vem do movimento lido pelo DirectInput
static bool g_presaAMostra = false;         // a seta do Windows aparece, mas não sai do lugar
static bool g_semImagem = false;            // a seta do Windows está "à mostra" sem imagem nenhuma
static bool g_modoAvisado = false;
static int g_quadrosPresa = 0, g_quadrosSemImagem = 0, g_trocasRegistradas = 0;
static POINT g_ultimoDoSistema = { 0, 0 };
static float g_virtualX = 0, g_virtualY = 0;
static int g_formaPedida = ImGuiMouseCursor_Arrow;
static int g_fingirSeta = -1;               // roteiro de teste: -1 = a de verdade, 0 = escondida, 1 = à mostra

static void ZerarMouse() {
    InterlockedExchange(&g_mouseDx, 0);
    InterlockedExchange(&g_mouseDy, 0);
    g_setaDoConsole = g_pelaDirectInput = g_presaAMostra = g_semImagem = g_modoAvisado = false;
    g_quadrosPresa = g_quadrosSemImagem = 0;
    g_formaPedida = ImGuiMouseCursor_Arrow;
}

static void PedirSetaDoSistema() {
    if (g_janela) {
        PostMessageA(g_janela, WM_CONSOLE_SETA, 0, 0);
    }
}

static LPCSTR FormaDoWindows(int forma) {
    switch (forma) {
        case ImGuiMouseCursor_TextInput:  return IDC_IBEAM;
        case ImGuiMouseCursor_ResizeAll:  return IDC_SIZEALL;
        case ImGuiMouseCursor_ResizeEW:   return IDC_SIZEWE;
        case ImGuiMouseCursor_ResizeNS:   return IDC_SIZENS;
        case ImGuiMouseCursor_ResizeNESW: return IDC_SIZENESW;
        case ImGuiMouseCursor_ResizeNWSE: return IDC_SIZENWSE;
        case ImGuiMouseCursor_Hand:       return IDC_HAND;
        case ImGuiMouseCursor_NotAllowed: return IDC_NO;
        default:                          return IDC_ARROW;
    }
}

// Só na linha de execução da janela, e só com o console aberto.
static void AcertarSetaDoSistema() {
    if (g_setaDoConsole) {
        SetCursor(nullptr);         // a do console está sendo desenhada: duas setas confundem
    } else {
        SetCursor(LoadCursorA(nullptr, FormaDoWindows(g_formaPedida)));
    }
}

bool Entrada_Mouse(float escalaX, float escalaY) {
    POINT ponto = { 0, 0 };
    GetCursorPos(&ponto);
    ScreenToClient(g_janela, &ponto);
    RECT cliente = { 0, 0, 0, 0 };
    GetClientRect(g_janela, &cliente);
    bool dentro = ponto.x >= 0 && ponto.y >= 0 && ponto.x < cliente.right && ponto.y < cliente.bottom;
    LONG dx = InterlockedExchange(&g_mouseDx, 0), dy = InterlockedExchange(&g_mouseDy, 0);

    CURSORINFO info;
    memset(&info, 0, sizeof(info));
    info.cbSize = sizeof(info);
    bool aMostra = GetCursorInfo(&info) && (info.flags & CURSOR_SHOWING) != 0;
    bool semImagem = aMostra && info.hCursor == nullptr;
    if (g_fingirSeta >= 0) {
        // roteiro de teste: a situação da seta é a fingida, e só o movimento fingido conta (o mouse de verdade,
        // que alguém pode estar mexendo durante o teste, fica de fora)
        aMostra = g_fingirSeta == 1;
        semImagem = false;
        dx = InterlockedExchange(&g_fingidoDx, 0);
        dy = InterlockedExchange(&g_fingidoDy, 0);
    }

    // À mostra, o mouse anda e a seta do Windows não sai do lugar: o jogo a prendeu num ponto.
    if (aMostra && !g_presaAMostra) {
        bool moveu = ponto.x != g_ultimoDoSistema.x || ponto.y != g_ultimoDoSistema.y;
        bool naBorda = ponto.x <= 1 || ponto.y <= 1 || ponto.x >= cliente.right - 2 || ponto.y >= cliente.bottom - 2;
        if (moveu) {
            g_quadrosPresa = 0;
        } else if ((dx || dy) && !naBorda && ++g_quadrosPresa >= 12) {
            g_presaAMostra = true;
            Registrar("mouse: a seta do Windows esta presa num ponto; a do console passa a andar pelo DirectInput");
        }
    }
    g_ultimoDoSistema = ponto;

    // À mostra, em cima da janela e sem imagem por muitos quadros seguidos, apesar de o console pedir a seta:
    // alguém a apaga a cada quadro, e não dá para contar com ela.
    if (aMostra && semImagem && dentro && !g_setaDoConsole && !g_semImagem) {
        if (++g_quadrosSemImagem >= 30) {
            g_semImagem = true;
            Registrar("mouse: a seta do Windows fica sem imagem em cima do jogo; o console passa a desenhar a dele");
        }
    } else {
        g_quadrosSemImagem = 0;
    }

    // De onde vem a posição. Escondida, passa a valer o DirectInput assim que chega o primeiro movimento por ele.
    bool pelaDirectInput = aMostra ? g_presaAMostra : (g_pelaDirectInput || dx != 0 || dy != 0);
    ImGuiIO& io = ImGui::GetIO();
    if (pelaDirectInput && !g_pelaDirectInput) {
        // começa de onde a seta estava
        bool conhecida = io.MousePos.x > -100000.0f && io.MousePos.y > -100000.0f;
        g_virtualX = conhecida ? io.MousePos.x / escalaX : (float)ponto.x;
        g_virtualY = conhecida ? io.MousePos.y / escalaY : (float)ponto.y;
    }
    g_pelaDirectInput = pelaDirectInput;

    // Quem desenha.
    bool doConsole = g_config.seta == SETA_DO_CONSOLE
                     || (g_config.seta == SETA_AUTOMATICA && (!aMostra || pelaDirectInput || g_semImagem));
    if (doConsole != g_setaDoConsole || !g_modoAvisado) {
        g_setaDoConsole = doConsole;
        g_modoAvisado = true;
        if (g_trocasRegistradas < 12) {
            g_trocasRegistradas++;
            Registrar("mouse: seta %s (a do Windows esta %s%s)", doConsole ? "desenhada pelo console" : "do Windows",
                      aMostra ? "a mostra" : "escondida", pelaDirectInput ? "; posicao pelo DirectInput" : "");
        }
        PedirSetaDoSistema();
    }

    if (pelaDirectInput) {
        g_virtualX += (float)dx;
        g_virtualY += (float)dy;
        if (g_virtualX < 0) g_virtualX = 0;
        if (g_virtualY < 0) g_virtualY = 0;
        if (g_virtualX > (float)cliente.right - 1) g_virtualX = (float)cliente.right - 1;
        if (g_virtualY > (float)cliente.bottom - 1) g_virtualY = (float)cliente.bottom - 1;
        io.AddMousePosEvent(g_virtualX * escalaX, g_virtualY * escalaY);
    } else if (escalaX != 1.0f || escalaY != 1.0f) {
        io.AddMousePosEvent((float)ponto.x * escalaX, (float)ponto.y * escalaY);
    }
    return g_setaDoConsole;
}

void Entrada_FormaDaSeta(int forma) {
    if (forma != g_formaPedida) {
        g_formaPedida = forma;
        if (g_aberto && !g_setaDoConsole) {
            PedirSetaDoSistema();
        }
    }
}

void Entrada_FingirSeta(int setaDoWindows) {
    g_fingirSeta = setaDoWindows;
}

void Entrada_FingirMovimento(int dx, int dy) {
    InterlockedExchangeAdd(&g_fingidoDx, (LONG)dx);
    InterlockedExchangeAdd(&g_fingidoDy, (LONG)dy);
}

void Entrada_FingirPosicao(float x, float y) {
    g_virtualX = x;
    g_virtualY = y;
}

// ---- tratamento das mensagens da janela ----------------------------------------------------------------------
static LRESULT ChamarOriginal(HWND janela, UINT mensagem, WPARAM wParam, LPARAM lParam) {
    return g_janelaUnicode ? CallWindowProcW(g_tratamentoOriginal, janela, mensagem, wParam, lParam)
                           : CallWindowProcA(g_tratamentoOriginal, janela, mensagem, wParam, lParam);
}

static LONG FalhaHandlerImGui(EXCEPTION_POINTERS* excecao) {
    const DWORD codigo = excecao && excecao->ExceptionRecord ? excecao->ExceptionRecord->ExceptionCode : 0;
    const void* endereco = excecao && excecao->ExceptionRecord ? excecao->ExceptionRecord->ExceptionAddress : nullptr;
    Interface_DesativarAposExcecao();
    Registrar("entrada: excecao 0x%08lx em %p no WndProc ImGui; overlay desativado", codigo, endereco);
    return EXCEPTION_EXECUTE_HANDLER;
}

static void ChamarHandlerImGuiSeguro(HWND janela, UINT mensagem, WPARAM wParam, LPARAM lParam) {
    if (!Interface_TravarRender()) return;
    __try {
        if (Interface_RenderDisponivel()) {
            __try {
                ImGui_ImplWin32_WndProcHandler(janela, mensagem, wParam, lParam);
            } __except (FalhaHandlerImGui(GetExceptionInformation())) {
            }
        }
    } __finally {
        Interface_DestravarRender();
    }
}

static void AlternarSeguro(bool abrir) {
    if (!Interface_TravarRender()) return;
    __try {
        if (Interface_RenderDisponivel() && g_aberto != abrir) Alternar(false);
    } __finally {
        Interface_DestravarRender();
    }
}

static void ZerarMouseSeguro() {
    if (!Interface_TravarRender()) return;
    __try {
        ZerarMouse();
    } __finally {
        Interface_DestravarRender();
    }
}

static bool EhMensagemDeEntrada(UINT mensagem) {
    if (mensagem >= WM_KEYFIRST && mensagem <= WM_KEYLAST) {
        return true;
    }
    if (mensagem >= WM_MOUSEFIRST && mensagem <= WM_MOUSELAST) {
        return true;
    }
    return mensagem == WM_INPUT || mensagem == WM_UNICHAR;
}

static LRESULT CALLBACK MeuTratamento(HWND janela, UINT mensagem, WPARAM wParam, LPARAM lParam) {
    if (mensagem == WM_CONSOLE_FILA) {
        Motor_ProcessarFila();
        return 0;
    }
    if (mensagem == WM_CONSOLE_SETA) {
        // Pedido do quadro: acertar a seta do Windows agora, sem esperar o mouse andar. Com o console fechado,
        // quem acerta é o próprio jogo, pela mensagem que ele receberia no próximo movimento.
        POINT ponto = { 0, 0 };
        RECT cliente = { 0, 0, 0, 0 };
        GetCursorPos(&ponto);
        ScreenToClient(janela, &ponto);
        GetClientRect(janela, &cliente);
        if (PtInRect(&cliente, ponto) && GetForegroundWindow() == janela) {
            if (CopiarEstadoAberto()) {
                if (Interface_TravarRender()) {
                    AcertarSetaDoSistema();
                    Interface_DestravarRender();
                }
            } else {
                ChamarOriginal(janela, WM_SETCURSOR, (WPARAM)janela, MAKELPARAM(HTCLIENT, WM_MOUSEMOVE));
            }
        }
        return 0;
    }

    // F1 e a tecla sob Esc são reservadas ao WarOne mesmo quando o overlay está fechado. O DefWindowProc faz
    // a limpeza exigida para RIM_INPUT; o WndProc do jogo não recebe o evento que pode acionar uma ação nativa.
    if (mensagem == WM_INPUT && GetForegroundWindow() == janela && RawInputEhTeclaDeAbrir(lParam)) {
        if (GET_RAWINPUT_CODE_WPARAM(wParam) == RIM_INPUT) {
            return g_janelaUnicode ? DefWindowProcW(janela, mensagem, wParam, lParam)
                                   : DefWindowProcA(janela, mensagem, wParam, lParam);
        }
        return 0;
    }

    // A tecla de abrir nunca chega ao jogo nem ao campo de texto (a não ser as aspas com Shift, de console aberto).
    if (mensagem == WM_KEYDOWN || mensagem == WM_KEYUP || mensagem == WM_SYSKEYDOWN || mensagem == WM_SYSKEYUP) {
        if (EhTeclaDeAbrir(wParam, lParam)) {
            bool aspasComShift = CopiarEstadoAberto() && EhATeclaSobOEsc(wParam, lParam) &&
                                  (GetKeyState(VK_SHIFT) & 0x8000);
            if (!aspasComShift) {
                return 0;
            }
        }
    }
    if ((mensagem == WM_CHAR || mensagem == WM_DEADCHAR) && IgnorarLetraAgora()) {
        return 0;       // a letra da própria tecla de abrir
    }

    // Roteiro de teste: nem o jogo nem o console recebem o teclado e o mouse de verdade.
    if (Roteiro_Ativo() && EhMensagemDeEntrada(mensagem)) {
        return 0;
    }
    if (!CopiarEstadoAberto()) {
        return ChamarOriginal(janela, mensagem, wParam, lParam);
    }

    if (mensagem == WM_KEYDOWN && wParam == VK_ESCAPE) {
        AlternarSeguro(false);
        return 0;
    }
    // Alt+F4 e as outras combinações de sistema continuam com o jogo.
    if ((mensagem == WM_SYSKEYDOWN || mensagem == WM_SYSKEYUP) && wParam == VK_F4) {
        return ChamarOriginal(janela, mensagem, wParam, lParam);
    }

    // A seta do Windows em cima da área do jogo é escolhida aqui enquanto o console está aberto; nas bordas e
    // na barra de título continua valendo a do sistema.
    if (mensagem == WM_SETCURSOR && LOWORD(lParam) == HTCLIENT) {
        if (Interface_TravarRender()) {
            __try {
                AcertarSetaDoSistema();
            } __finally {
                Interface_DestravarRender();
            }
        }
        return TRUE;
    }
    // Com a posição vindo do DirectInput, o movimento que a janela informa (o da seta do Windows) não conta.
    bool ignorarMouseMove = false;
    if (Interface_TravarRender()) {
        ignorarMouseMove = g_pelaDirectInput && mensagem == WM_MOUSEMOVE;
        Interface_DestravarRender();
    }
    if (!ignorarMouseMove) {
        ChamarHandlerImGuiSeguro(janela, mensagem, wParam, lParam);
    }
    if (EhMensagemDeEntrada(mensagem)) {
        return 0;
    }
    if (mensagem == WM_KILLFOCUS || (mensagem == WM_ACTIVATE && LOWORD(wParam) == WA_INACTIVE)) {
        ZerarMouseSeguro(); // ao voltar para o jogo, a situação da seta é conferida de novo
    }
    return ChamarOriginal(janela, mensagem, wParam, lParam);
}

bool Entrada_Instalar(HWND janela) {
    if (!janela || !IsWindow(janela)) {
        return false;
    }
    g_janela = janela;
    g_janelaUnicode = IsWindowUnicode(janela) != FALSE;
    g_tratamentoOriginal = (WNDPROC)(g_janelaUnicode ? SetWindowLongPtrW(janela, GWLP_WNDPROC, (LONG_PTR)&MeuTratamento)
                                                     : SetWindowLongPtrA(janela, GWLP_WNDPROC, (LONG_PTR)&MeuTratamento));
    if (!g_tratamentoOriginal) {
        Registrar("ERRO: nao consegui entrar no tratamento de mensagens da janela (erro %lu)", GetLastError());
        return false;
    }
    Motor_DefinirJanela(janela);
    g_dinputAcompanhado = AcompanharDirectInput();
    // Interface_Iniciar roda no caminho do Present; GetWindowText pode enviar WM_GETTEXT sincrono a outra thread e travar o frame.
    Registrar("janela %p (%s) acompanhada; tecla de abrir: %s", janela, g_janelaUnicode ? "unicode" : "ansi", Entrada_NomeDaTecla());
    return true;
}

const char* Entrada_NomeDaTecla() {
    static char nome[200];
    const char* partes[2] = { "", "" };
    static char buffers[2][80];
    int configuradas[2] = { g_config.teclaAbrir1, g_config.teclaAbrir2 };
    for (int i = 0; i < 2; i++) {
        int tecla = configuradas[i];
        if (tecla == 0) {
            strcpy_s(buffers[i], T("aspas"));
        } else if (tecla >= VK_F1 && tecla <= VK_F12) {
            sprintf_s(buffers[i], "F%d", tecla - VK_F1 + 1);
        } else if (tecla > 0) {
            sprintf_s(buffers[i], T("tecla %d"), tecla);
        } else {
            buffers[i][0] = 0;
        }
        partes[i] = buffers[i];
    }
    if (partes[0][0] && partes[1][0]) {
        sprintf_s(nome, "%s%s%s", partes[0], T(" ou "), partes[1]);
    } else {
        sprintf_s(nome, "%s%s", partes[0], partes[1]);
    }
    return nome;
}

void Motor_AcordarJanela(HWND janela) {
    PostMessageA(janela, WM_CONSOLE_FILA, 0, 0);
}
