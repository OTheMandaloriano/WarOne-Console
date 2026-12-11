// Proxy x64 de D3D9 para o cliente DEV20. Intercepta somente as interfaces COM devolvidas pelo d3d9 do sistema.
#include "comum.h"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>
#include <string>

extern "C" void* g_repasse[13] = {};
extern "C" void GarantirReal();
extern "C" std::uintptr_t WINAPI RepasseVazio();

namespace {

using FnCreate9 = IDirect3D9* (WINAPI*)(UINT);
using FnCreate9Ex = HRESULT (WINAPI*)(UINT, IDirect3D9Ex**);
using FnCreateDevice = HRESULT (STDMETHODCALLTYPE*)(IDirect3D9*, UINT, D3DDEVTYPE, HWND, DWORD, D3DPRESENT_PARAMETERS*, IDirect3DDevice9**);
using FnCreateDeviceEx = HRESULT (STDMETHODCALLTYPE*)(IDirect3D9Ex*, UINT, D3DDEVTYPE, HWND, DWORD, D3DPRESENT_PARAMETERS*, D3DDISPLAYMODEEX*, IDirect3DDevice9Ex**);
using FnPresent = HRESULT (STDMETHODCALLTYPE*)(IDirect3DDevice9*, const RECT*, const RECT*, HWND, const RGNDATA*);
using FnPresentEx = HRESULT (STDMETHODCALLTYPE*)(IDirect3DDevice9Ex*, const RECT*, const RECT*, HWND, const RGNDATA*, DWORD);
using FnReset = HRESULT (STDMETHODCALLTYPE*)(IDirect3DDevice9*, D3DPRESENT_PARAMETERS*);
using FnResetEx = HRESULT (STDMETHODCALLTYPE*)(IDirect3DDevice9Ex*, D3DPRESENT_PARAMETERS*, D3DDISPLAYMODEEX*);
using FnSwapPresent = HRESULT (STDMETHODCALLTYPE*)(IDirect3DSwapChain9*, const RECT*, const RECT*, HWND, const RGNDATA*, DWORD);

constexpr std::uint32_t MARCA_COPIA = 0x57434F4E; // WCON
constexpr std::size_t LIMITE_VTABLE_ENTRADAS = 2048;
struct VtableCopy {
    std::uint32_t mark;
    std::uint32_t count;
    void** original;
    void* entries[1];
};

constexpr std::size_t D3D_CREATE_DEVICE = 16;
constexpr std::size_t D3D9_COUNT = 17;
constexpr std::size_t D3D_CREATE_DEVICE_EX = 20;
constexpr std::size_t D3D9EX_COUNT = 22;
constexpr std::size_t DEVICE_RESET = 16;
constexpr std::size_t DEVICE_PRESENT = 17;
constexpr std::size_t DEVICE9_COUNT = 119;
constexpr std::size_t DEVICE_PRESENT_EX = 121;
constexpr std::size_t DEVICE_RESET_EX = 132;
constexpr std::size_t DEVICE9EX_COUNT = 134;
constexpr std::size_t SWAPCHAIN_PRESENT = 3;
constexpr std::size_t SWAPCHAIN9_COUNT = 10;
constexpr std::size_t SWAPCHAIN9EX_COUNT = 13;

HMODULE g_realD3D9 = nullptr;
FnCreate9 g_create9 = nullptr;
FnCreate9Ex g_create9Ex = nullptr;
INIT_ONCE g_once = INIT_ONCE_STATIC_INIT;
bool g_soRepassa = true;
SRWLOCK g_hookLock = SRWLOCK_INIT;
thread_local unsigned g_dentroPresent = 0;

bool FixarModuloNoProcesso() {
    HMODULE fixado = nullptr;
    const DWORD flags = GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN;
    return GetModuleHandleExW(flags, reinterpret_cast<LPCWSTR>(&GarantirReal), &fixado) != FALSE;
}

std::size_t TamanhoCopia() { return offsetof(VtableCopy, entries); }
std::size_t TamanhoCopia(std::size_t count) { return TamanhoCopia() + count * sizeof(void*); }
void** Entradas(VtableCopy* copy) { return reinterpret_cast<void**>(reinterpret_cast<BYTE*>(copy) + TamanhoCopia()); }

VtableCopy* CopiaDaTabela(void** tabela) {
    if (!tabela) return nullptr;
    auto* candidato = reinterpret_cast<VtableCopy*>(reinterpret_cast<BYTE*>(tabela) - TamanhoCopia());
    MEMORY_BASIC_INFORMATION info{};
    if (!VirtualQuery(candidato, &info, sizeof(info)) || info.State != MEM_COMMIT || info.Type != MEM_PRIVATE ||
        (info.Protect & (PAGE_NOACCESS | PAGE_GUARD))) return nullptr;
    if (candidato->mark != MARCA_COPIA || Entradas(candidato) != tabela) return nullptr;
    return candidato;
}

bool MetodoExecutavel(void* metodo) {
    if (!metodo) return false;
    MEMORY_BASIC_INFORMATION info{};
    if (!VirtualQuery(metodo, &info, sizeof(info)) || info.State != MEM_COMMIT || (info.Protect & (PAGE_NOACCESS | PAGE_GUARD))) return false;
    const DWORD protecao = info.Protect & 0xFF;
    return protecao == PAGE_EXECUTE || protecao == PAGE_EXECUTE_READ || protecao == PAGE_EXECUTE_READWRITE || protecao == PAGE_EXECUTE_WRITECOPY;
}

std::size_t DescobrirTamanhoVtable(void** tabela, std::size_t minimo) {
    if (!tabela || !minimo || minimo > LIMITE_VTABLE_ENTRADAS) return 0;
    const auto inicio = reinterpret_cast<std::uintptr_t>(tabela);
    MEMORY_BASIC_INFORMATION primeira{};
    if (!VirtualQuery(tabela, &primeira, sizeof(primeira)) || primeira.State != MEM_COMMIT ||
        (primeira.Protect & (PAGE_NOACCESS | PAGE_GUARD))) return 0;
    const auto alocacao = primeira.AllocationBase;
    std::size_t quantidade = 0;
    for (; quantidade < LIMITE_VTABLE_ENTRADAS; ++quantidade) {
        const auto endereco = inicio + quantidade * sizeof(void*);
        MEMORY_BASIC_INFORMATION regiao{};
        if (!VirtualQuery(reinterpret_cast<const void*>(endereco), &regiao, sizeof(regiao)) || regiao.State != MEM_COMMIT ||
            regiao.AllocationBase != alocacao || (regiao.Protect & (PAGE_NOACCESS | PAGE_GUARD))) break;
        const auto base = reinterpret_cast<std::uintptr_t>(regiao.BaseAddress);
        if (regiao.RegionSize > (std::numeric_limits<std::uintptr_t>::max)() - base) break;
        const auto fim = base + regiao.RegionSize;
        if (endereco < base || endereco > fim || fim - endereco < sizeof(void*)) break;
        void* metodo = nullptr;
        SIZE_T lidos = 0;
        if (!ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(endereco), &metodo, sizeof(metodo), &lidos) ||
            lidos != sizeof(metodo) || !MetodoExecutavel(metodo)) break;
    }
    return quantidade;
}

VtableCopy* CriarCopia(void** original, std::size_t count) {
    const std::size_t bytes = TamanhoCopia(count);
    auto* copy = static_cast<VtableCopy*>(VirtualAlloc(nullptr, bytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!copy) return nullptr;
    copy->mark = MARCA_COPIA;
    copy->count = static_cast<std::uint32_t>(count);
    copy->original = original;
    std::memcpy(Entradas(copy), original, count * sizeof(void*));
    return copy;
}

template <typename Configure>
bool HookVtable(void* objeto, std::size_t count, Configure configurar) {
    if (!objeto || count == 0) return false;
    AcquireSRWLockExclusive(&g_hookLock);
    bool sucesso = false;
    void** atual = *reinterpret_cast<void***>(objeto);
    VtableCopy* existente = CopiaDaTabela(atual);
    void** original = existente ? existente->original : atual;
    const std::size_t tamanhoOriginal = existente && existente->count >= count ? existente->count : DescobrirTamanhoVtable(original, count);
    if (tamanhoOriginal < count) {
        Registrar("proxy-dev20: vtable sem slots legiveis; minimo=%zu contiguos=%zu", count, tamanhoOriginal);
        goto fim;
    }

    if (existente && existente->count >= tamanhoOriginal) {
        DWORD antigo = 0;
        if (!VirtualProtect(Entradas(existente), tamanhoOriginal * sizeof(void*), PAGE_READWRITE, &antigo)) {
            Registrar("proxy-dev20: falha ao abrir clone de vtable para escrita (%lu)", GetLastError());
            goto fim;
        }
        configurar(Entradas(existente), original);
        DWORD ignorado = 0;
        if (!VirtualProtect(existente, TamanhoCopia(existente->count), PAGE_READONLY, &ignorado)) {
            Registrar("proxy-dev20: falha ao restaurar protecao do clone de vtable (%lu)", GetLastError());
        }
        sucesso = true;
        goto fim;
    }

    {
        VtableCopy* nova = CriarCopia(original, tamanhoOriginal);
        if (!nova) goto fim;
        configurar(Entradas(nova), original);
        DWORD antigo = 0;
        if (!VirtualProtect(nova, TamanhoCopia(tamanhoOriginal), PAGE_READONLY, &antigo)) {
            Registrar("proxy-dev20: falha ao proteger clone de vtable (%lu)", GetLastError());
            VirtualFree(nova, 0, MEM_RELEASE);
            goto fim;
        }
        DWORD protecaoObjeto = 0;
        if (!VirtualProtect(objeto, sizeof(void*), PAGE_READWRITE, &protecaoObjeto)) {
            Registrar("proxy-dev20: falha ao abrir objeto para instalar vtable (%lu)", GetLastError());
            VirtualFree(nova, 0, MEM_RELEASE);
            goto fim;
        }
        InterlockedExchangePointer(reinterpret_cast<void* volatile*>(objeto), Entradas(nova));
        DWORD ignorado = 0;
        if (!VirtualProtect(objeto, sizeof(void*), protecaoObjeto, &ignorado)) {
            Registrar("proxy-dev20: falha ao restaurar protecao do objeto (%lu)", GetLastError());
        }
        sucesso = true;
    }
fim:
    ReleaseSRWLockExclusive(&g_hookLock);
    return sucesso;
}

void* MetodoOriginal(void* objeto, std::size_t indice) {
    if (!objeto) return nullptr;
    void** tabela = *reinterpret_cast<void***>(objeto);
    VtableCopy* copy = CopiaDaTabela(tabela);
    if (copy) return indice < copy->count ? copy->original[indice] : nullptr;
    return tabela ? tabela[indice] : nullptr;
}

bool SomenteRepasse(const char* linha) {
    return !linha || std::strstr(linha, "-server") || std::strstr(linha, "-dedicated") ||
           std::strstr(linha, "+sv_port");
}

BOOL CALLBACK CarregarD3D9(PINIT_ONCE, PVOID, PVOID*) {
    for (std::size_t i = 0; i < 13; ++i) g_repasse[i] = reinterpret_cast<void*>(&RepasseVazio);
    // O launcher normal não informa -uid. O proxy valida somente o build; o Masterserver autoriza admin_cmd.
    const bool elegivel = !SomenteRepasse(GetCommandLineA()) && Motor_GameBuildValido();
    const bool fixado = !elegivel || FixarModuloNoProcesso();
    g_soRepassa = !elegivel || !fixado;
    if (elegivel && !fixado) Registrar("proxy-dev20: não consegui fixar o módulo; hooks ficam desligados");
    wchar_t caminho[MAX_PATH]{};
    const UINT tamanho = GetSystemDirectoryW(caminho, MAX_PATH);
    if (!tamanho || tamanho + 10 >= MAX_PATH) return TRUE;
    std::wstring completo(caminho, tamanho);
    completo += L"\\d3d9.dll";
    g_realD3D9 = LoadLibraryW(completo.c_str());
    if (!g_realD3D9) {
        if (!g_soRepassa) Registrar("proxy-dev20: falha ao carregar o D3D9 do sistema, erro %lu", GetLastError());
        return TRUE;
    }
    g_create9 = reinterpret_cast<FnCreate9>(GetProcAddress(g_realD3D9, "Direct3DCreate9"));
    g_create9Ex = reinterpret_cast<FnCreate9Ex>(GetProcAddress(g_realD3D9, "Direct3DCreate9Ex"));
    const char* const nomes[] = {
        "D3DPERF_BeginEvent", "D3DPERF_EndEvent", "D3DPERF_GetStatus", "D3DPERF_QueryRepeatFrame", "D3DPERF_SetMarker",
        "D3DPERF_SetOptions", "D3DPERF_SetRegion", "DebugSetLevel", "DebugSetMute", "Direct3DShaderValidatorCreate9",
        "PSGPError", "PSGPSampleTexture", "Direct3D9EnableMaximizedWindowedModeShim"
    };
    for (std::size_t i = 0; i < 13; ++i) {
        g_repasse[i] = GetProcAddress(g_realD3D9, nomes[i]);
        if (!g_repasse[i]) g_repasse[i] = reinterpret_cast<void*>(&RepasseVazio);
    }
    if (!g_soRepassa) Registrar("Console WarOne DEV20 %s: d3d9 do sistema carregado", CONSOLE_VERSAO);
    return TRUE;
}

static LONG FalhaNoQuadro(EXCEPTION_POINTERS* excecao, IDirect3DDevice9* dispositivo) {
    const DWORD codigo = excecao && excecao->ExceptionRecord ? excecao->ExceptionRecord->ExceptionCode : 0;
    const void* endereco = excecao && excecao->ExceptionRecord ? excecao->ExceptionRecord->ExceptionAddress : nullptr;
    Interface_DesativarAposExcecao();
    Registrar("proxy-dev20: excecao do overlay 0x%08lx em %p, device=%p thread=%lu; overlay desativado",
              codigo, endereco, dispositivo, GetCurrentThreadId());
    return EXCEPTION_EXECUTE_HANDLER;
}

void QuadroProtegido(IDirect3DDevice9* dispositivo) {
    if (!Interface_TravarRender()) {
        static volatile LONG avisosTrava = 0;
        if (InterlockedIncrement(&avisosTrava) <= 5) Registrar("proxy-dev20: nao consegui inicializar a trava de render; overlay ignorado");
        return;
    }
    __try {
        __try {
            Quadro(dispositivo);
        } __except (FalhaNoQuadro(GetExceptionInformation(), dispositivo)) {
            // O filtro registra endereço e thread e desativa novos frames do overlay.
        }
    } __finally {
        Interface_DestravarRender();
    }
}

void Renderizar(IDirect3DDevice9* dispositivo) {
    if (!g_soRepassa && dispositivo) QuadroProtegido(dispositivo);
}

bool HookDeviceBase(IDirect3DDevice9* dispositivo);
bool HookDeviceEx(IDirect3DDevice9Ex* dispositivo);
HRESULT STDMETHODCALLTYPE MeuSwapPresent(IDirect3DSwapChain9*, const RECT*, const RECT*, HWND, const RGNDATA*, DWORD);

bool HookSwapChain(IDirect3DDevice9* dispositivo) {
    IDirect3DSwapChain9* cadeia = nullptr;
    if (!dispositivo || FAILED(dispositivo->GetSwapChain(0, &cadeia)) || !cadeia) return false;
    bool hookEx = false;
    IDirect3DSwapChain9Ex* cadeiaEx = nullptr;
    if (SUCCEEDED(cadeia->QueryInterface(IID_IDirect3DSwapChain9Ex, reinterpret_cast<void**>(&cadeiaEx))) && cadeiaEx) {
        hookEx = HookVtable(cadeiaEx, SWAPCHAIN9EX_COUNT, [](void** tabela, void** original) {
            UNREFERENCED_PARAMETER(original);
            tabela[SWAPCHAIN_PRESENT] = reinterpret_cast<void*>(&MeuSwapPresent);
        });
        cadeiaEx->Release();
    }
    const bool hookBase = HookVtable(cadeia, SWAPCHAIN9_COUNT, [](void** tabela, void** original) {
        UNREFERENCED_PARAMETER(original);
        tabela[SWAPCHAIN_PRESENT] = reinterpret_cast<void*>(&MeuSwapPresent);
    });
    cadeia->Release();
    if (!hookEx && !hookBase) Registrar("proxy-dev20: não consegui interceptar a vtable do swapchain");
    return hookEx || hookBase;
}

HRESULT STDMETHODCALLTYPE MeuPresent(IDirect3DDevice9* dispositivo, const RECT* origem, const RECT* destino, HWND janela, const RGNDATA* regiao) {
    Renderizar(dispositivo);
    ++g_dentroPresent;
    auto original = reinterpret_cast<FnPresent>(MetodoOriginal(dispositivo, DEVICE_PRESENT));
    const HRESULT resultado = original ? original(dispositivo, origem, destino, janela, regiao) : D3DERR_INVALIDCALL;
    --g_dentroPresent;
    return resultado;
}

HRESULT STDMETHODCALLTYPE MeuPresentEx(IDirect3DDevice9Ex* dispositivo, const RECT* origem, const RECT* destino, HWND janela,
                                        const RGNDATA* regiao, DWORD flags) {
    Renderizar(dispositivo);
    ++g_dentroPresent;
    auto original = reinterpret_cast<FnPresentEx>(MetodoOriginal(dispositivo, DEVICE_PRESENT_EX));
    const HRESULT resultado = original ? original(dispositivo, origem, destino, janela, regiao, flags) : D3DERR_INVALIDCALL;
    --g_dentroPresent;
    return resultado;
}

HRESULT STDMETHODCALLTYPE MeuSwapPresent(IDirect3DSwapChain9* cadeia, const RECT* origem, const RECT* destino, HWND janela,
                                           const RGNDATA* regiao, DWORD flags) {
    if (g_dentroPresent == 0 && !g_soRepassa && cadeia) {
        IDirect3DDevice9* dispositivo = nullptr;
        if (SUCCEEDED(cadeia->GetDevice(&dispositivo)) && dispositivo) {
            Renderizar(dispositivo);
            dispositivo->Release();
        }
    }
    auto original = reinterpret_cast<FnSwapPresent>(MetodoOriginal(cadeia, SWAPCHAIN_PRESENT));
    return original ? original(cadeia, origem, destino, janela, regiao, flags) : D3DERR_INVALIDCALL;
}

HRESULT STDMETHODCALLTYPE MeuReset(IDirect3DDevice9* dispositivo, D3DPRESENT_PARAMETERS* parametros) {
    auto original = reinterpret_cast<FnReset>(MetodoOriginal(dispositivo, DEVICE_RESET));
    if (!original) return D3DERR_INVALIDCALL;
    if (!Interface_TravarRender()) {
        Interface_DesativarAposExcecao();
        return original(dispositivo, parametros);
    }
    HRESULT resultado = D3DERR_INVALIDCALL;
    __try {
        __try {
            AntesDoReset(dispositivo);
            resultado = original(dispositivo, parametros);
        } __finally {
            DepoisDoReset(dispositivo, resultado);
        }
        if (SUCCEEDED(resultado)) HookSwapChain(dispositivo);
    } __finally {
        Interface_DestravarRender();
    }
    return resultado;
}

HRESULT STDMETHODCALLTYPE MeuResetEx(IDirect3DDevice9Ex* dispositivo, D3DPRESENT_PARAMETERS* parametros, D3DDISPLAYMODEEX* modo) {
    auto original = reinterpret_cast<FnResetEx>(MetodoOriginal(dispositivo, DEVICE_RESET_EX));
    if (!original) return D3DERR_INVALIDCALL;
    if (!Interface_TravarRender()) {
        Interface_DesativarAposExcecao();
        return original(dispositivo, parametros, modo);
    }
    HRESULT resultado = D3DERR_INVALIDCALL;
    __try {
        __try {
            AntesDoReset(dispositivo);
            resultado = original(dispositivo, parametros, modo);
        } __finally {
            DepoisDoReset(dispositivo, resultado);
        }
        if (SUCCEEDED(resultado)) HookSwapChain(dispositivo);
    } __finally {
        Interface_DestravarRender();
    }
    return resultado;
}

bool HookDeviceBase(IDirect3DDevice9* dispositivo) {
    if (!dispositivo || g_soRepassa) return false;
    const bool hook = HookVtable(dispositivo, DEVICE9_COUNT, [](void** tabela, void** original) {
        UNREFERENCED_PARAMETER(original);
        tabela[DEVICE_RESET] = reinterpret_cast<void*>(&MeuReset);
        tabela[DEVICE_PRESENT] = reinterpret_cast<void*>(&MeuPresent);
    });
    if (!hook) Registrar("proxy-dev20: não consegui interceptar a vtable pública do dispositivo D3D9");
    HookSwapChain(dispositivo);
    return hook;
}

bool HookDeviceEx(IDirect3DDevice9Ex* dispositivo) {
    if (!dispositivo || g_soRepassa) return false;
    const bool hook = HookVtable(dispositivo, DEVICE9EX_COUNT, [](void** tabela, void** original) {
        UNREFERENCED_PARAMETER(original);
        tabela[DEVICE_RESET] = reinterpret_cast<void*>(&MeuReset);
        tabela[DEVICE_PRESENT] = reinterpret_cast<void*>(&MeuPresent);
        tabela[DEVICE_PRESENT_EX] = reinterpret_cast<void*>(&MeuPresentEx);
        tabela[DEVICE_RESET_EX] = reinterpret_cast<void*>(&MeuResetEx);
    });
    if (!hook) Registrar("proxy-dev20: não consegui interceptar a vtable pública do dispositivo D3D9Ex");
    HookSwapChain(dispositivo);
    return hook;
}

bool AcompanharDispositivo(IDirect3DDevice9* dispositivo) {
    if (!dispositivo || g_soRepassa) return false;
    bool hookEx = false;
    IDirect3DDevice9Ex* ex = nullptr;
    if (SUCCEEDED(dispositivo->QueryInterface(IID_IDirect3DDevice9Ex, reinterpret_cast<void**>(&ex))) && ex) {
        hookEx = HookDeviceEx(ex);
        ex->Release();
    }
    const bool hookBase = HookDeviceBase(dispositivo);
    return hookEx || hookBase;
}

HRESULT STDMETHODCALLTYPE MeuCreateDevice(IDirect3D9* d3d, UINT adaptador, D3DDEVTYPE tipo, HWND janela, DWORD comportamento,
                                            D3DPRESENT_PARAMETERS* parametros, IDirect3DDevice9** saida) {
    auto original = reinterpret_cast<FnCreateDevice>(MetodoOriginal(d3d, D3D_CREATE_DEVICE));
    const HRESULT resultado = original ? original(d3d, adaptador, tipo, janela, comportamento, parametros, saida) : D3DERR_INVALIDCALL;
    if (SUCCEEDED(resultado) && saida && *saida) {
        const bool hook = AcompanharDispositivo(*saida);
        Registrar("proxy-dev20: dispositivo D3D9 criado %ux%u hook_device=%s", parametros ? parametros->BackBufferWidth : 0,
                  parametros ? parametros->BackBufferHeight : 0, hook ? "ok" : "falha");
    }
    return resultado;
}

HRESULT STDMETHODCALLTYPE MeuCreateDeviceEx(IDirect3D9Ex* d3d, UINT adaptador, D3DDEVTYPE tipo, HWND janela, DWORD comportamento,
                                              D3DPRESENT_PARAMETERS* parametros, D3DDISPLAYMODEEX* modo,
                                              IDirect3DDevice9Ex** saida) {
    auto original = reinterpret_cast<FnCreateDeviceEx>(MetodoOriginal(d3d, D3D_CREATE_DEVICE_EX));
    const HRESULT resultado = original ? original(d3d, adaptador, tipo, janela, comportamento, parametros, modo, saida) : D3DERR_INVALIDCALL;
    if (SUCCEEDED(resultado) && saida && *saida) {
        const bool hookEx = HookDeviceEx(*saida);
        const bool hookBase = HookDeviceBase(*saida);
        Registrar("proxy-dev20: dispositivo D3D9Ex criado %ux%u hook_device=%s", parametros ? parametros->BackBufferWidth : 0,
                  parametros ? parametros->BackBufferHeight : 0, hookEx || hookBase ? "ok" : "falha");
    }
    return resultado;
}

bool HookD3D9(IDirect3D9* d3d) {
    if (!d3d || g_soRepassa) return false;
    bool hookEx = false;
    IDirect3D9Ex* ex = nullptr;
    if (SUCCEEDED(d3d->QueryInterface(IID_IDirect3D9Ex, reinterpret_cast<void**>(&ex))) && ex) {
        hookEx = HookVtable(ex, D3D9EX_COUNT, [](void** tabela, void** original) {
            UNREFERENCED_PARAMETER(original);
            tabela[D3D_CREATE_DEVICE] = reinterpret_cast<void*>(&MeuCreateDevice);
            tabela[D3D_CREATE_DEVICE_EX] = reinterpret_cast<void*>(&MeuCreateDeviceEx);
        });
        ex->Release();
    }
    const bool hookBase = HookVtable(d3d, D3D9_COUNT, [](void** tabela, void** original) {
        UNREFERENCED_PARAMETER(original);
        tabela[D3D_CREATE_DEVICE] = reinterpret_cast<void*>(&MeuCreateDevice);
    });
    if (!hookEx && !hookBase) Registrar("proxy-dev20: não consegui interceptar a vtable pública de IDirect3D9");
    return hookEx || hookBase;
}

bool HookD3D9Ex(IDirect3D9Ex* d3d) {
    if (!d3d || g_soRepassa) return false;
    bool hookEx = HookVtable(d3d, D3D9EX_COUNT, [](void** tabela, void** original) {
        UNREFERENCED_PARAMETER(original);
        tabela[D3D_CREATE_DEVICE] = reinterpret_cast<void*>(&MeuCreateDevice);
        tabela[D3D_CREATE_DEVICE_EX] = reinterpret_cast<void*>(&MeuCreateDeviceEx);
    });
    bool hookBase = false;
    IDirect3D9* base = nullptr;
    if (SUCCEEDED(d3d->QueryInterface(IID_IDirect3D9, reinterpret_cast<void**>(&base))) && base) {
        hookBase = HookVtable(base, D3D9_COUNT, [](void** tabela, void** original) {
            UNREFERENCED_PARAMETER(original);
            tabela[D3D_CREATE_DEVICE] = reinterpret_cast<void*>(&MeuCreateDevice);
        });
        base->Release();
    }
    if (!hookEx && !hookBase) Registrar("proxy-dev20: não consegui interceptar a vtable de IDirect3D9Ex");
    return hookEx || hookBase;
}

} // namespace

extern "C" std::uintptr_t WINAPI RepasseVazio() { return 0; }

extern "C" void GarantirReal() { InitOnceExecuteOnce(&g_once, CarregarD3D9, nullptr, nullptr); }

extern "C" IDirect3D9* WINAPI Proxy_Direct3DCreate9(UINT versao) {
    GarantirReal();
    if (!g_create9) return nullptr;
    IDirect3D9* d3d = g_create9(versao);
    if (!g_soRepassa && d3d && !HookD3D9(d3d)) Registrar("proxy-dev20: factory Direct3DCreate9 criada sem hook de CreateDevice");
    return d3d;
}

extern "C" HRESULT WINAPI Proxy_Direct3DCreate9Ex(UINT versao, IDirect3D9Ex** saida) {
    GarantirReal();
    if (!g_create9Ex) return E_NOTIMPL;
    const HRESULT resultado = g_create9Ex(versao, saida);
    if (SUCCEEDED(resultado) && saida && *saida && !g_soRepassa && !HookD3D9Ex(*saida)) Registrar("proxy-dev20: factory Direct3DCreate9Ex criada sem hook de CreateDevice");
    return resultado;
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
