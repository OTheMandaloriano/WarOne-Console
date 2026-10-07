// d3d9.dll do Console WarOne.
//
// O jogo carrega o Direct3D 9 pelo nome ("d3d9.dll") e a busca começa pela pasta do executável: é assim que
// esta DLL entra no processo. Ela repassa tudo para o d3d9.dll de verdade, da pasta do sistema, e só acompanha
// o dispositivo que o jogo cria, para desenhar o console por cima do quadro pronto.
//
// Nada do código do jogo é alterado. O acompanhamento é feito trocando, só nos objetos criados para o jogo, a
// tabela de funções por uma cópia com três entradas diferentes (criar dispositivo, reiniciar e apresentar).
#include "comum.h"

#include <cstdlib>
#include <cstring>

typedef IDirect3D9* (WINAPI* FnCreate9)(UINT);
typedef HRESULT (WINAPI* FnCreate9Ex)(UINT, void**);

static HMODULE g_real = nullptr;
static INIT_ONCE g_umaVez = INIT_ONCE_STATIC_INIT;
static bool g_soRepassa = false;        // servidor de partida: nenhuma tela, nada a fazer além de repassar

// Nomes exportados que são só repassados (os que o jogo procura pelo nome e os demais do d3d9 original).
enum { R_PERF_BEGIN, R_PERF_END, R_PERF_STATUS, R_PERF_REPEAT, R_PERF_MARKER, R_PERF_OPTIONS, R_PERF_REGION,
       R_DEBUG_LEVEL, R_DEBUG_MUTE, R_SHADER_VALIDATOR, R_PSGP_ERROR, R_PSGP_SAMPLE, R_SHIM, R_TOTAL };
static const char* const g_nomesRepasse[R_TOTAL] = {
    "D3DPERF_BeginEvent", "D3DPERF_EndEvent", "D3DPERF_GetStatus", "D3DPERF_QueryRepeatFrame", "D3DPERF_SetMarker",
    "D3DPERF_SetOptions", "D3DPERF_SetRegion", "DebugSetLevel", "DebugSetMute", "Direct3DShaderValidatorCreate9",
    "PSGPError", "PSGPSampleTexture", "Direct3D9EnableMaximizedWindowedModeShim" };
extern "C" { void* g_repasse[R_TOTAL] = { 0 }; }
static FnCreate9 g_create9 = nullptr;
static FnCreate9Ex g_create9Ex = nullptr;

// Função vazia para o caso de o d3d9 do sistema não ter algum dos nomes: devolve zero sem mexer na pilha de quem
// chamou só quando não há argumento; os nomes sem argumento são os únicos que podem faltar em sistemas antigos.
static int __stdcall RepasseVazio() { return 0; }

// O jogo recebe o login na linha de comando (-uid N), e o servidor só deixa entrar com a senha desse login.
// O console liga só quando esse login está na lista da equipe (comum.h), a mesma lista de administradores
// que o servidor usa. Sem -uid, ou com outro login, a DLL fica inerte.
static bool ContaDaEquipe(const char* linha) {
    const char* marca = strstr(linha, "-uid");
    if (!marca) {
        return false;
    }
    marca += 4;
    while (*marca == ' ' || *marca == '"' || *marca == '\t') {
        marca++;
    }
    if (*marca < '0' || *marca > '9') {
        return false;
    }
    long login = strtol(marca, nullptr, 10);
    for (size_t i = 0; i < sizeof(CONTAS_DA_EQUIPE) / sizeof(CONTAS_DA_EQUIPE[0]); i++) {
        if (login == CONTAS_DA_EQUIPE[i]) {
            return true;
        }
    }
    return false;
}

static BOOL CALLBACK CarregarReal(PINIT_ONCE, PVOID, PVOID*) {
    // No servidor de partida, e no jogo aberto com uma conta que não é da equipe, esta DLL só repassa:
    // não desenha nada, não acompanha teclado e não escreve arquivo.
    const char* linha = GetCommandLineA();
    g_soRepassa = !linha || strstr(linha, "-server") || strstr(linha, "+sv_port") || strstr(linha, "-dedicated") || !ContaDaEquipe(linha);

    char caminho[MAX_PATH] = { 0 };
    GetSystemDirectoryA(caminho, MAX_PATH);
    strcat_s(caminho, "\\d3d9.dll");
    g_real = LoadLibraryA(caminho);
    if (!g_real) {
        if (!g_soRepassa) {
            Registrar("ERRO: nao consegui carregar %s (erro %lu)", caminho, GetLastError());
        }
        return TRUE;
    }
    g_create9 = (FnCreate9)GetProcAddress(g_real, "Direct3DCreate9");
    g_create9Ex = (FnCreate9Ex)GetProcAddress(g_real, "Direct3DCreate9Ex");
    for (int i = 0; i < R_TOTAL; i++) {
        g_repasse[i] = (void*)GetProcAddress(g_real, g_nomesRepasse[i]);
        if (!g_repasse[i]) {
            g_repasse[i] = (void*)&RepasseVazio;
        }
    }
    if (!g_soRepassa) {
        Registrar("Console WarOne %s: d3d9 do sistema carregado de %s", CONSOLE_VERSAO, caminho);
    }
    return TRUE;
}

static void GarantirReal() {
    InitOnceExecuteOnce(&g_umaVez, CarregarReal, nullptr, nullptr);
}

// ---- repasses simples (um salto para a função de verdade, com os argumentos como vieram) -----------------
#define REPASSE(nome, indice) \
    extern "C" __declspec(naked) void Proxy_##nome() { \
        __asm { pushad } \
        __asm { call GarantirReal } \
        __asm { popad } \
        __asm { jmp dword ptr [g_repasse + indice * 4] } \
    }
REPASSE(D3DPERF_BeginEvent, 0)
REPASSE(D3DPERF_EndEvent, 1)
REPASSE(D3DPERF_GetStatus, 2)
REPASSE(D3DPERF_QueryRepeatFrame, 3)
REPASSE(D3DPERF_SetMarker, 4)
REPASSE(D3DPERF_SetOptions, 5)
REPASSE(D3DPERF_SetRegion, 6)
REPASSE(DebugSetLevel, 7)
REPASSE(DebugSetMute, 8)
REPASSE(Direct3DShaderValidatorCreate9, 9)
REPASSE(PSGPError, 10)
REPASSE(PSGPSampleTexture, 11)
REPASSE(Direct3D9EnableMaximizedWindowedModeShim, 12)

// ---- tabela de funções em cópia ---------------------------------------------------------------------------
// Antes da cópia ficam o ponteiro para a tabela original e uma marca, para achar o original a partir do objeto.
struct Copia {
    unsigned marca;
    void** original;
    void* tabela[1];        // tamanho de verdade definido na criação
};
static const unsigned MARCA = 0x57434F4E;   // "WCON"

static Copia* CopiaDe(void* objeto) {
    void** tabela = *(void***)objeto;
    Copia* copia = (Copia*)((char*)tabela - offsetof(Copia, tabela));
    return copia;
}

static bool JaTemCopia(void* objeto) {
    void** tabela = *(void***)objeto;
    MEMORY_BASIC_INFORMATION info;
    Copia* copia = (Copia*)((char*)tabela - offsetof(Copia, tabela));
    if (!VirtualQuery(copia, &info, sizeof(info)) || info.State != MEM_COMMIT || (info.Protect & (PAGE_NOACCESS | PAGE_GUARD))) {
        return false;
    }
    // A tabela original mora numa DLL (imagem); a cópia mora em memória alocada por esta DLL.
    return info.Type == MEM_PRIVATE && copia->marca == MARCA;
}

// O Direct3D chama, por dentro, funções que ficam na tabela DEPOIS das públicas (as da variante Ex e outras
// internas). Por isso a cópia leva bem mais entradas do que a interface pública tem: o que sobrar depois do
// fim da tabela de verdade é copiado junto e nunca é chamado.
static const int ENTRADAS_COPIADAS = 320;

static Copia* TrocarTabela(void* objeto, int entradasPublicas) {
    if (JaTemCopia(objeto)) {
        return CopiaDe(objeto);
    }
    void** original = *(void***)objeto;
    int entradas = ENTRADAS_COPIADAS;
    MEMORY_BASIC_INFORMATION info;
    if (VirtualQuery(original, &info, sizeof(info))) {
        // não lê além do fim da região de memória onde a tabela original mora
        size_t disponiveis = ((size_t)info.BaseAddress + info.RegionSize - (size_t)original) / sizeof(void*);
        if (disponiveis < (size_t)entradas) {
            entradas = (int)disponiveis;
        }
    }
    if (entradas < entradasPublicas) {
        return nullptr;
    }
    size_t tamanho = offsetof(Copia, tabela) + sizeof(void*) * entradas;
    Copia* copia = (Copia*)VirtualAlloc(nullptr, tamanho, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!copia) {
        return nullptr;
    }
    copia->marca = MARCA;
    copia->original = original;
    memcpy(copia->tabela, original, sizeof(void*) * entradas);
    return copia;       // quem chama ajusta as entradas e só então aponta o objeto para a cópia
}

// Posições nas tabelas do Direct3D 9 (ordem das funções em d3d9.h).
enum { D3D_CREATEDEVICE = 16, D3D_ENTRADAS = 17 };
enum { DEV_RESET = 16, DEV_PRESENT = 17, DEV_ENTRADAS = 119 };
enum { SC_PRESENT = 3, SC_ENTRADAS = 10 };

static volatile LONG g_dentroDoPresent = 0;

typedef HRESULT (STDMETHODCALLTYPE* FnPresent)(IDirect3DDevice9*, const RECT*, const RECT*, HWND, const RGNDATA*);
typedef HRESULT (STDMETHODCALLTYPE* FnReset)(IDirect3DDevice9*, D3DPRESENT_PARAMETERS*);
typedef HRESULT (STDMETHODCALLTYPE* FnScPresent)(IDirect3DSwapChain9*, const RECT*, const RECT*, HWND, const RGNDATA*, DWORD);
typedef HRESULT (STDMETHODCALLTYPE* FnCreateDevice)(IDirect3D9*, UINT, D3DDEVTYPE, HWND, DWORD, D3DPRESENT_PARAMETERS*, IDirect3DDevice9**);

static void QuadroProtegido(IDirect3DDevice9* dispositivo) {
    __try {
        Quadro(dispositivo);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        static int avisos = 0;
        if (avisos++ < 5) {
            Registrar("ERRO: excecao 0x%08lx dentro do desenho do console", GetExceptionCode());
        }
    }
}

static HRESULT STDMETHODCALLTYPE MeuPresent(IDirect3DDevice9* dispositivo, const RECT* origem, const RECT* destino, HWND janela, const RGNDATA* regiao) {
    QuadroProtegido(dispositivo);
    InterlockedIncrement(&g_dentroDoPresent);
    HRESULT resultado = ((FnPresent)CopiaDe(dispositivo)->original[DEV_PRESENT])(dispositivo, origem, destino, janela, regiao);
    InterlockedDecrement(&g_dentroDoPresent);
    return resultado;
}

static HRESULT STDMETHODCALLTYPE MeuScPresent(IDirect3DSwapChain9* cadeia, const RECT* origem, const RECT* destino, HWND janela, const RGNDATA* regiao, DWORD flags) {
    // Quando o jogo apresenta pelo dispositivo, o Direct3D pode passar por aqui por dentro: o quadro já foi desenhado.
    if (g_dentroDoPresent == 0) {
        IDirect3DDevice9* dispositivo = nullptr;
        if (SUCCEEDED(cadeia->GetDevice(&dispositivo)) && dispositivo) {
            QuadroProtegido(dispositivo);
            dispositivo->Release();
        }
    }
    return ((FnScPresent)CopiaDe(cadeia)->original[SC_PRESENT])(cadeia, origem, destino, janela, regiao, flags);
}

static void AcompanharCadeia(IDirect3DDevice9* dispositivo) {
    IDirect3DSwapChain9* cadeia = nullptr;
    if (FAILED(dispositivo->GetSwapChain(0, &cadeia)) || !cadeia) {
        return;
    }
    if (!JaTemCopia(cadeia)) {
        Copia* copia = TrocarTabela(cadeia, SC_ENTRADAS);
        if (copia) {
            copia->tabela[SC_PRESENT] = (void*)&MeuScPresent;
            *(void***)cadeia = copia->tabela;
        }
    }
    cadeia->Release();
}

static HRESULT STDMETHODCALLTYPE MeuReset(IDirect3DDevice9* dispositivo, D3DPRESENT_PARAMETERS* parametros) {
    AntesDoReset(dispositivo);
    HRESULT resultado = ((FnReset)CopiaDe(dispositivo)->original[DEV_RESET])(dispositivo, parametros);
    DepoisDoReset(dispositivo, resultado);
    if (SUCCEEDED(resultado)) {
        AcompanharCadeia(dispositivo);      // a cadeia de troca pode ser outra depois do reinício
    }
    return resultado;
}

static HRESULT STDMETHODCALLTYPE MeuCreateDevice(IDirect3D9* d3d, UINT adaptador, D3DDEVTYPE tipo, HWND janela, DWORD comportamento,
                                                 D3DPRESENT_PARAMETERS* parametros, IDirect3DDevice9** saida) {
    HRESULT resultado = ((FnCreateDevice)CopiaDe(d3d)->original[D3D_CREATEDEVICE])(d3d, adaptador, tipo, janela, comportamento, parametros, saida);
    if (SUCCEEDED(resultado) && saida && *saida) {
        IDirect3DDevice9* dispositivo = *saida;
        Copia* copia = TrocarTabela(dispositivo, DEV_ENTRADAS);
        if (copia && !JaTemCopia(dispositivo)) {
            copia->tabela[DEV_RESET] = (void*)&MeuReset;
            copia->tabela[DEV_PRESENT] = (void*)&MeuPresent;
            *(void***)dispositivo = copia->tabela;
        }
        AcompanharCadeia(dispositivo);
        Registrar("dispositivo criado: %p tipo=%d janela=%p %ux%u %s", dispositivo, (int)tipo, janela,
                  parametros ? parametros->BackBufferWidth : 0, parametros ? parametros->BackBufferHeight : 0,
                  (parametros && parametros->Windowed) ? "em janela" : "tela cheia");
    }
    return resultado;
}

static void AcompanharD3D(IDirect3D9* d3d) {
    if (!d3d || g_soRepassa || JaTemCopia(d3d)) {
        return;
    }
    Copia* copia = TrocarTabela(d3d, D3D_ENTRADAS);
    if (copia) {
        copia->tabela[D3D_CREATEDEVICE] = (void*)&MeuCreateDevice;
        *(void***)d3d = copia->tabela;
    }
}

extern "C" IDirect3D9* WINAPI Proxy_Direct3DCreate9(UINT versao) {
    GarantirReal();
    if (!g_create9) {
        return nullptr;
    }
    IDirect3D9* d3d = g_create9(versao);
    AcompanharD3D(d3d);
    return d3d;
}

extern "C" HRESULT WINAPI Proxy_Direct3DCreate9Ex(UINT versao, void** saida) {
    GarantirReal();
    if (!g_create9Ex) {
        return E_NOTIMPL;
    }
    // O jogo de 2015 não usa a variante Ex; quem usar recebe o objeto de verdade, sem acompanhamento.
    return g_create9Ex(versao, saida);
}

BOOL WINAPI DllMain(HINSTANCE modulo, DWORD motivo, LPVOID) {
    if (motivo == DLL_PROCESS_ATTACH) {
        g_modulo = modulo;
        DisableThreadLibraryCalls(modulo);
    } else if (motivo == DLL_PROCESS_DETACH) {
        Vigia_Encerrar();
    }
    return TRUE;
}
