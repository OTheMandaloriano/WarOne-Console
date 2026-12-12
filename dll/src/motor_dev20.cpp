// Integração DEV20: IConsole atual por vtable validada e comandos admin_cmd pelo dispatcher nativo do cliente.
#include "comum.h"
#include "dev20_build.h"
#include "logs_dev20.h"

#include <bcrypt.h>
#include <algorithm>
#include <atomic>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <filesystem>
#include <limits>
#include <map>
#include <memory>
#include <mutex>
#include <new>
#include <unordered_set>
#include <utility>

#pragma comment(lib, "bcrypt.lib")
#pragma comment(lib, "version.lib")

namespace {

constexpr std::size_t MAX_CVARS = 8192;
constexpr std::size_t MAX_LINHA = 4096;
constexpr DWORD INTERVALO_CONFERENCIA = 700;
constexpr DWORD INTERVALO_RESOLUCAO_ADMIN = 500;
constexpr DWORD PRAZO_RESPOSTA_ADMIN = 15000;
constexpr DWORD PRAZO_CHANCES = 20000;
constexpr char PREFIXO_PEDIDO_CHANCES[] = "\x01" "chances ";
static_assert(sizeof(PREFIXO_PEDIDO_CHANCES) == 10, "Prefixo reservado de chances deve ter 9 bytes");
constexpr unsigned char SIG_VISIT[] = { 0x48,0x89,0x5C,0x24,0x08,0x48,0x89,0x6C,0x24,0x10,0x48,0x89,0x74,0x24,0x18,0x57 };
constexpr unsigned char SIG_GET_CVAR[] = { 0x48,0x89,0x5C,0x24,0x08,0x48,0x89,0x6C,0x24,0x10,0x48,0x89,0x74,0x24,0x18,0x57 };
constexpr unsigned char SIG_EXECUTE[] = { 0x44,0x88,0x44,0x24,0x18,0x48,0x89,0x4C,0x24,0x08,0x53,0x57,0x41,0x55,0x41,0x56 };

struct Hash32 { BYTE bytes[32]; };
struct ModuleCache { HMODULE handle = nullptr; bool checked = false; bool valid = false; DWORD tentarDeNovoApos = 0; };
struct EngineState {
    HMODULE game = nullptr;
    HMODULE crysystem = nullptr;
    HMODULE crygame = nullptr;
    HMODULE cryonline = nullptr;
    void* console = nullptr;
    std::uintptr_t crysystemBase = 0;
    std::uintptr_t crygameBase = 0;
};

SRWLOCK g_lock = SRWLOCK_INIT;
EngineState g_engine;
ModuleCache g_gameCache, g_systemCache, g_crygameCache, g_onlineCache;
HWND g_janela = nullptr;
std::atomic<DWORD> g_ultimaConferencia{ 0 };
std::atomic<DWORD> g_ultimaResolucaoAdmin{ 0 };
std::atomic<DWORD> g_adminProntoEm{ 0 };
std::atomic<DWORD> g_ultimaSondagemAdmin{ 0 };
std::atomic_bool g_listaAposAdminPedida{ false };
std::atomic<int> g_falhaAdminLogada{ -1 };
std::string g_estado = "o jogo ainda não foi conferido";
std::deque<std::string> g_fila;
bool g_listaPedida = false;
std::vector<Variavel> g_variaveis;
std::vector<std::string> g_comandos;
bool g_arvoreDeComandosValida = false;
bool g_listaCVarsCompleta = false;
unsigned g_versaoDaLista = 0;
std::atomic_bool g_temConsole{ false };
std::atomic_bool g_temChat{ false };
struct PedidoAdminPendente {
    std::uint64_t id;
    std::string comando;
    DWORD enviadoEm;
    bool silencioso;
};
struct PedidoAdminExpirado {
    std::string comando;
    bool silencioso;
};
SRWLOCK g_lockPedidosAdmin = SRWLOCK_INIT;
std::deque<PedidoAdminPendente> g_pedidosAdmin;
std::atomic<std::uint64_t> g_proximoPedidoAdmin{ 1 };
struct EstadoCVarRemotaCache {
    std::string valor;
    DWORD iniciouEm = 0;
    DWORD consultadoEm = 0;
    bool conhecido = false;
};
SRWLOCK g_lockCVarRemota = SRWLOCK_INIT;
std::map<std::string, EstadoCVarRemotaCache> g_cvarsRemotas;
std::atomic<DWORD> g_inicioConsultaCVarRemota{ 0 };
std::atomic<DWORD> g_ultimaConsultaCVarRemota{ 0 };
std::atomic<int> g_motivoEstadoRemoto{ 0 };
std::atomic_bool g_listaAposSalaPedida{ false };
SRWLOCK g_lockRespostaAdmin = SRWLOCK_INIT;
unsigned long long g_versaoRespostaAdmin = 0;
std::string g_ultimoComandoRespostaAdmin;
std::string g_ultimoResultadoRespostaAdmin;
std::atomic<DWORD> g_missoesEmSilencioAte{ 0 };
std::vector<Opcao> g_missoes;
std::vector<Opcao> g_missoesChegando;
std::size_t g_missoesEsperadas = 0;
unsigned g_versaoDasMissoes = 0;
ChancesDaCaixa g_chances;
unsigned g_versaoDasChances = 0;
SRWLOCK g_lockChances = SRWLOCK_INIT;
struct PedidoChancesInterno {
    std::string token, caixa;
    ChancesDaCaixa recebendo;
    std::size_t esperadas = 0;
    DWORD iniciadoEm = 0;
    EstadoConsultaChances estado = CHANCES_SEM_PEDIDO;
};
PedidoChancesInterno g_pedidoChances;
std::atomic<std::uint64_t> g_proximoTokenChances{ 1 };

class EscritaLock {
public:
    EscritaLock() { AcquireSRWLockExclusive(&g_lock); }
    ~EscritaLock() { ReleaseSRWLockExclusive(&g_lock); }
    EscritaLock(const EscritaLock&) = delete;
    EscritaLock& operator=(const EscritaLock&) = delete;
};

class PedidoAdminLock {
public:
    PedidoAdminLock() { AcquireSRWLockExclusive(&g_lockPedidosAdmin); }
    ~PedidoAdminLock() { ReleaseSRWLockExclusive(&g_lockPedidosAdmin); }
    PedidoAdminLock(const PedidoAdminLock&) = delete;
    PedidoAdminLock& operator=(const PedidoAdminLock&) = delete;
};

std::uint64_t RegistrarPedidoAdmin(const std::string& comando, bool silencioso = false) {
    if (comando.empty()) return 0;
    PedidoAdminLock lock;
    for (const auto& pendente : g_pedidosAdmin) {
        if (pendente.comando == comando) return 0;
    }
    const std::uint64_t id = g_proximoPedidoAdmin.fetch_add(1);
    g_pedidosAdmin.push_back({ id, comando, GetTickCount(), silencioso });
    return id;
}

void RemoverPedidoAdmin(std::uint64_t id) {
    if (!id) return;
    PedidoAdminLock lock;
    for (auto it = g_pedidosAdmin.begin(); it != g_pedidosAdmin.end(); ++it) {
        if (it->id == id) {
            g_pedidosAdmin.erase(it);
            break;
        }
    }
}

void ConsumirPedidoAdmin(const std::string& comando) {
    if (comando.empty()) return;
    PedidoAdminLock lock;
    for (auto it = g_pedidosAdmin.begin(); it != g_pedidosAdmin.end(); ++it) {
        if (it->comando == comando) {
            g_pedidosAdmin.erase(it);
            break;
        }
    }
}

bool ExistePedidoAdmin(const std::string& comando) {
    if (comando.empty()) return false;
    PedidoAdminLock lock;
    return std::any_of(g_pedidosAdmin.begin(), g_pedidosAdmin.end(), [&](const PedidoAdminPendente& pendente) {
        return pendente.comando == comando;
    });
}

std::vector<PedidoAdminExpirado> ExpirarPedidosAdmin(DWORD agora) {
    std::vector<PedidoAdminExpirado> expirados;
    PedidoAdminLock lock;
    for (auto it = g_pedidosAdmin.begin(); it != g_pedidosAdmin.end();) {
        if (agora - it->enviadoEm >= PRAZO_RESPOSTA_ADMIN) {
            expirados.push_back({ it->comando, it->silencioso });
            it = g_pedidosAdmin.erase(it);
        } else {
            ++it;
        }
    }
    return expirados;
}

bool LerMemoria(const void* origem, void* destino, SIZE_T tamanho) {
    SIZE_T lidos = 0;
    return origem && destino && ReadProcessMemory(GetCurrentProcess(), origem, destino, tamanho, &lidos) && lidos == tamanho;
}

bool PaginaLegivel(std::uintptr_t endereco, std::size_t tamanho) {
    if (!endereco || !tamanho || endereco > (std::numeric_limits<std::uintptr_t>::max)() - tamanho) return false;
    MEMORY_BASIC_INFORMATION info{};
    if (!VirtualQuery(reinterpret_cast<void*>(endereco), &info, sizeof(info))) return false;
    if (info.State != MEM_COMMIT || (info.Protect & (PAGE_NOACCESS | PAGE_GUARD))) return false;
    const auto inicio = reinterpret_cast<std::uintptr_t>(info.BaseAddress);
    return endereco >= inicio && endereco + tamanho <= inicio + info.RegionSize;
}

bool CopiarTextoSeguro(const char* origem, char* destino, std::size_t capacidade) {
    if (!destino || capacidade == 0) return false;
    destino[0] = '\0';
    if (!origem) return false;
    __try {
        std::size_t i = 0;
        for (; i + 1 < capacidade && origem[i] != '\0'; ++i) destino[i] = origem[i];
        destino[i] = '\0';
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        destino[0] = '\0';
        return false;
    }
}

bool HashArquivoSha256(const std::wstring& caminho, Hash32& saida) {
    BCRYPT_ALG_HANDLE algoritmo = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    HANDLE arquivo = INVALID_HANDLE_VALUE;
    std::vector<BYTE> objetoHash;
    std::vector<BYTE> bloco(64 * 1024);
    bool sucesso = false;
    DWORD tamanhoObjeto = 0, lidos = 0, retornados = 0;
    NTSTATUS status = BCryptOpenAlgorithmProvider(&algoritmo, BCRYPT_SHA256_ALGORITHM, nullptr, 0);
    if (status < 0) goto fim;
    status = BCryptGetProperty(algoritmo, BCRYPT_OBJECT_LENGTH, reinterpret_cast<PUCHAR>(&tamanhoObjeto), sizeof(tamanhoObjeto), &retornados, 0);
    if (status < 0 || !tamanhoObjeto) goto fim;
    objetoHash.resize(tamanhoObjeto);
    status = BCryptCreateHash(algoritmo, &hash, objetoHash.data(), tamanhoObjeto, nullptr, 0, 0);
    if (status < 0) goto fim;
    arquivo = CreateFileW(caminho.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (arquivo == INVALID_HANDLE_VALUE) goto fim;
    for (;;) {
        if (!ReadFile(arquivo, bloco.data(), static_cast<DWORD>(bloco.size()), &lidos, nullptr)) goto fim;
        if (!lidos) break;
        status = BCryptHashData(hash, bloco.data(), lidos, 0);
        if (status < 0) goto fim;
    }
    status = BCryptFinishHash(hash, saida.bytes, sizeof(saida.bytes), 0);
    sucesso = status >= 0;
fim:
    if (arquivo != INVALID_HANDLE_VALUE) CloseHandle(arquivo);
    if (hash) BCryptDestroyHash(hash);
    if (algoritmo) BCryptCloseAlgorithmProvider(algoritmo, 0);
    return sucesso;
}

bool HashEsperado(const Hash32& hash, const char* hex) {
    if (!hex || std::strlen(hex) != 64) return false;
    for (std::size_t i = 0; i < sizeof(hash.bytes); ++i) {
        unsigned valor = 0;
        if (std::sscanf(hex + i * 2, "%2x", &valor) != 1 || hash.bytes[i] != static_cast<BYTE>(valor)) return false;
    }
    return true;
}

enum class EstadoImagem { Inacessivel, Diferente, Correta };

EstadoImagem VerificarImagem(HMODULE modulo, std::uint32_t esperado) {
    IMAGE_DOS_HEADER dos{};
    if (!LerMemoria(modulo, &dos, sizeof(dos))) return EstadoImagem::Inacessivel;
    if (dos.e_magic != IMAGE_DOS_SIGNATURE || dos.e_lfanew <= 0 || dos.e_lfanew > 0x100000) return EstadoImagem::Diferente;
    IMAGE_NT_HEADERS64 nt{};
    const auto endereco = reinterpret_cast<std::uintptr_t>(modulo) + static_cast<std::uintptr_t>(dos.e_lfanew);
    if (!LerMemoria(reinterpret_cast<void*>(endereco), &nt, sizeof(nt))) return EstadoImagem::Inacessivel;
    if (nt.Signature != IMAGE_NT_SIGNATURE || nt.FileHeader.Machine != IMAGE_FILE_MACHINE_AMD64 || nt.OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC ||
        nt.OptionalHeader.SizeOfImage != esperado) return EstadoImagem::Diferente;
    return EstadoImagem::Correta;
}

bool TamanhoDaImagem(HMODULE modulo, std::uint32_t esperado) {
    return VerificarImagem(modulo, esperado) == EstadoImagem::Correta;
}

bool CaminhoDoModulo(HMODULE modulo, std::wstring& caminho) {
    std::vector<wchar_t> buffer(512);
    for (unsigned tentativa = 0; tentativa < 5; ++tentativa) {
        DWORD tamanho = GetModuleFileNameW(modulo, buffer.data(), static_cast<DWORD>(buffer.size()));
        if (!tamanho) return false;
        if (tamanho < buffer.size() - 1) {
            caminho.assign(buffer.data(), tamanho);
            return true;
        }
        buffer.resize(buffer.size() * 2);
    }
    return false;
}

bool ConferirModulo(HMODULE modulo, ModuleCache& cache, std::uint32_t tamanhoImagem, const char* sha256) {
    if (!modulo) return false;
    EscritaLock lock;
    if (cache.handle != modulo) cache = ModuleCache{ modulo, false, false, 0 };
    if (cache.handle == modulo && cache.checked) return cache.valid;
    const DWORD agora = GetTickCount();
    if (cache.tentarDeNovoApos && static_cast<LONG>(agora - cache.tentarDeNovoApos) < 0) return false;
    const EstadoImagem imagem = VerificarImagem(modulo, tamanhoImagem);
    if (imagem == EstadoImagem::Inacessivel) {
        cache.tentarDeNovoApos = agora + 3000;
        return false;
    }
    if (imagem == EstadoImagem::Diferente) {
        cache.checked = true;
        cache.valid = false;
        return false;
    }
    std::wstring caminho;
    Hash32 hash{};
    if (!CaminhoDoModulo(modulo, caminho) || !HashArquivoSha256(caminho, hash)) {
        cache.tentarDeNovoApos = agora + 3000;
        return false;
    }
    cache.checked = true;
    cache.valid = HashEsperado(hash, sha256);
    return cache.valid;
}

bool BytesIguais(std::uintptr_t endereco, const unsigned char* esperados, std::size_t tamanho) {
    unsigned char atuais[32]{};
    return tamanho <= sizeof(atuais) && LerMemoria(reinterpret_cast<void*>(endereco), atuais, tamanho) && std::memcmp(atuais, esperados, tamanho) == 0;
}

std::uintptr_t LerPonteiro(std::uintptr_t endereco) {
    std::uintptr_t valor = 0;
    if (!LerMemoria(reinterpret_cast<void*>(endereco), &valor, sizeof(valor))) return 0;
    return valor;
}

bool DentroDaImagem(std::uintptr_t endereco, HMODULE modulo, std::uint32_t tamanho, std::size_t bytes = 1) {
    const auto base = reinterpret_cast<std::uintptr_t>(modulo);
    return modulo && endereco >= base && endereco <= base + tamanho && bytes <= base + tamanho - endereco;
}

bool Executavel(std::uintptr_t endereco) {
    MEMORY_BASIC_INFORMATION info{};
    if (!VirtualQuery(reinterpret_cast<void*>(endereco), &info, sizeof(info)) || info.State != MEM_COMMIT) return false;
    const DWORD prot = info.Protect & 0xFF;
    return prot == PAGE_EXECUTE || prot == PAGE_EXECUTE_READ || prot == PAGE_EXECUTE_READWRITE || prot == PAGE_EXECUTE_WRITECOPY;
}

bool ResolverConsole(void*& consoleSaida) {
    HMODULE jogo = GetModuleHandleW(nullptr);
    HMODULE sistema = GetModuleHandleW(L"CrySystem.dll");
    if (!ConferirModulo(jogo, g_gameCache, dev20::game_image_size, dev20::game_sha256) ||
        !ConferirModulo(sistema, g_systemCache, dev20::crysystem_image_size, dev20::crysystem_sha256)) {
        return false;
    }
    const auto base = reinterpret_cast<std::uintptr_t>(sistema);
    if (!BytesIguais(base + dev20::crysystem_rva::visit_variables, SIG_VISIT, sizeof(SIG_VISIT)) ||
        !BytesIguais(base + dev20::crysystem_rva::get_cvar, SIG_GET_CVAR, sizeof(SIG_GET_CVAR)) ||
        !BytesIguais(base + dev20::crysystem_rva::execute_string, SIG_EXECUTE, sizeof(SIG_EXECUTE))) return false;

    const std::uintptr_t ambiente = LerPonteiro(base + dev20::crysystem_rva::global_environment);
    if (!ambiente || !PaginaLegivel(ambiente + dev20::ssystem_environment_console, sizeof(std::uintptr_t))) return false;
    const std::uintptr_t console = LerPonteiro(ambiente + dev20::ssystem_environment_console);
    if (!console || !PaginaLegivel(console, sizeof(void*) * (dev20::iconsole_slot::execute_string + 1))) return false;
    const std::uintptr_t vtable = LerPonteiro(console);
    if (vtable != base + dev20::crysystem_rva::iconsole_vtable) return false;
    const std::uintptr_t visit = LerPonteiro(vtable + dev20::iconsole_slot::visit_variables * sizeof(void*));
    const std::uintptr_t get = LerPonteiro(vtable + dev20::iconsole_slot::get_cvar * sizeof(void*));
    const std::uintptr_t lookup = LerPonteiro(vtable + dev20::iconsole_slot::lookup_command * sizeof(void*));
    const std::uintptr_t execute = LerPonteiro(vtable + dev20::iconsole_slot::execute_string * sizeof(void*));
    const std::uintptr_t addSink = LerPonteiro(vtable + dev20::iconsole_slot::add_output_print_sink * sizeof(void*));
    const std::uintptr_t removeSink = LerPonteiro(vtable + dev20::iconsole_slot::remove_output_print_sink * sizeof(void*));
    if (visit != base + dev20::crysystem_rva::visit_variables || get != base + dev20::crysystem_rva::get_cvar ||
        lookup != base + dev20::crysystem_rva::lookup_command || execute != base + dev20::crysystem_rva::execute_string ||
        addSink != base + dev20::crysystem_rva::add_output_print_sink ||
        removeSink != base + dev20::crysystem_rva::remove_output_print_sink ||
        !Executavel(visit) || !Executavel(get) || !Executavel(lookup) || !Executavel(execute) ||
        !Executavel(addSink) || !Executavel(removeSink)) return false;

    EscritaLock lock;
    g_engine.game = jogo;
    g_engine.crysystem = sistema;
    g_engine.console = reinterpret_cast<void*>(console);
    g_engine.crysystemBase = base;
    consoleSaida = g_engine.console;
    return true;
}

bool ConferirIdentidadeAdmin(HMODULE& crygame, HMODULE& cryonline) {
    crygame = GetModuleHandleW(L"CryGame.dll");
    cryonline = GetModuleHandleW(L"CryOnline.dll");
    return ConferirModulo(crygame, g_crygameCache, dev20::crygame_image_size, dev20::crygame_sha256) &&
           ConferirModulo(cryonline, g_onlineCache, dev20::cryonline_image_size, dev20::cryonline_sha256);
}

bool LerCVarSeguro(void* cvar, char* nome, std::size_t nomeCapacidade, char* valor, std::size_t valorCapacidade, unsigned* flags) {
    if (!cvar || !nome || !valor || !flags) return false;
    nome[0] = valor[0] = '\0';
    __try {
        void** tabela = *reinterpret_cast<void***>(cvar);
        if (!tabela) return false;
        const auto getString = reinterpret_cast<const char* (__fastcall*)(void*)>(tabela[dev20::icvar_slot::get_string]);
        const auto getFlags = reinterpret_cast<unsigned (__fastcall*)(void*)>(tabela[dev20::icvar_slot::get_flags]);
        const auto getName = reinterpret_cast<const char* (__fastcall*)(void*)>(tabela[dev20::icvar_slot::get_name]);
        if (!getString || !getFlags || !getName || !Executavel(reinterpret_cast<std::uintptr_t>(getString)) ||
            !Executavel(reinterpret_cast<std::uintptr_t>(getFlags)) || !Executavel(reinterpret_cast<std::uintptr_t>(getName))) return false;
        const char* n = getName(cvar);
        const char* v = getString(cvar);
        if (!CopiarTextoSeguro(n, nome, nomeCapacidade) || !nome[0]) return false;
        if (!CopiarTextoSeguro(v, valor, valorCapacidade)) valor[0] = '\0';
        *flags = getFlags(cvar);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        nome[0] = valor[0] = '\0';
        *flags = 0;
        return false;
    }
}

TipoDeVariavel TipoPeloValor(const char* valor) {
    if (!valor || !*valor) return VAR_GRUPO;
    char* fim = nullptr;
    const double numero = std::strtod(valor, &fim);
    if (fim != valor && *fim == '\0' && std::isfinite(numero)) {
        return std::strpbrk(valor, ".eE") ? VAR_REAL : VAR_INTEIRO;
    }
    return VAR_TEXTO;
}

struct VisitContext { std::vector<Variavel>* variaveis; bool falhou; bool incompleta; };
struct VisitorObject { void** vtable; VisitContext* contexto; };
using FnVisitVariables = void (__fastcall*)(void*, void*, int);

bool ChamarVisitVariablesSeguro(FnVisitVariables fn, void* console, void* visitor) {
    __try {
        fn(console, visitor, 0);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

void __fastcall VisitarCVar(void* self, void* cvar) {
    auto* visitante = static_cast<VisitorObject*>(self);
    auto* contexto = visitante ? visitante->contexto : nullptr;
    if (!contexto || !contexto->variaveis) return;
    if (contexto->variaveis->size() >= MAX_CVARS) {
        contexto->incompleta = true;
        return;
    }
    char nome[160]{}, valor[512]{};
    unsigned flags = 0;
    if (!LerCVarSeguro(cvar, nome, sizeof(nome), valor, sizeof(valor), &flags)) {
        contexto->incompleta = true;
        return;
    }
    try {
        Variavel v{};
        v.nome = nome;
        v.busca = Minusculas(v.nome);
        v.tipo = TipoPeloValor(valor);
        v.flags = flags;
        v.objeto = nullptr; // resolve novamente por nome em cada leitura, sem ponteiro stale.
        v.protegida = (flags & dev20::cvar_flag_cheat) != 0;
        contexto->variaveis->push_back(std::move(v));
    } catch (...) {
        contexto->falhou = true;
    }
}

bool NodoNulo(std::uintptr_t head, std::uintptr_t node, bool& nulo) {
    nulo = node == 0 || node == head;
    if (nulo) return node == head || node == 0;
    BYTE marca = 0;
    if (!LerMemoria(reinterpret_cast<void*>(node + dev20::rbnode_nil), &marca, sizeof(marca))) return false;
    nulo = marca != 0;
    return true;
}

bool ListarComandos(void* console, std::vector<std::string>& comandos) {
    const auto head = LerPonteiro(reinterpret_cast<std::uintptr_t>(console) + dev20::iconsole_command_tree);
    if (!head || !PaginaLegivel(head, 0x20)) return false;
    BYTE marcaHead = 0;
    if (!LerMemoria(reinterpret_cast<void*>(head + dev20::rbnode_nil), &marcaHead, sizeof(marcaHead)) || marcaHead == 0) return false;

    std::uintptr_t atual = LerPonteiro(head + dev20::rbnode_root);
    std::vector<std::uintptr_t> pilha;
    pilha.reserve(64);
    std::size_t passos = 0;
    while (atual != head || !pilha.empty()) {
        bool nulo = false;
        while (atual != head && atual != 0) {
            if (!NodoNulo(head, atual, nulo)) return false;
            if (nulo) break;
            if (!PaginaLegivel(atual, dev20::rbnode_value + sizeof(void*)) || pilha.size() >= 128 || ++passos > 200000) return false;
            pilha.push_back(atual);
            atual = LerPonteiro(atual + dev20::rbnode_left);
        }
        if (pilha.empty()) break;
        const auto node = pilha.back();
        pilha.pop_back();
        const auto nomePtr = LerPonteiro(node + dev20::rbnode_name);
        char nome[160]{};
        if (!nomePtr || !CopiarTextoSeguro(reinterpret_cast<const char*>(nomePtr), nome, sizeof(nome)) || !nome[0]) return false;
        if (comandos.size() >= MAX_CVARS) return false;
        comandos.emplace_back(nome);
        atual = LerPonteiro(node + dev20::rbnode_right);
        if (++passos > 200000) return false;
    }
    return true;
}

void ConectarCapturaConsoleLog(void* console);

bool ListarVariaveis() {
    void* console = nullptr;
    if (!ResolverConsole(console)) return false;
    ConectarCapturaConsoleLog(console);
    std::vector<Variavel> novas;
    novas.reserve(2048);
    VisitContext contexto{ &novas, false, false };
    void* vtable[2] = { nullptr, reinterpret_cast<void*>(&VisitarCVar) };
    VisitorObject visitor{ vtable, &contexto };
    // A build atual chama visitor->vtable[1](visitor, ICVar*) e usa máscara zero para enumerar tudo.
    auto fn = reinterpret_cast<FnVisitVariables>(g_engine.crysystemBase + dev20::crysystem_rva::visit_variables);
    if (!ChamarVisitVariablesSeguro(fn, console, &visitor)) return false;
    if (contexto.falhou) return false;

    std::vector<std::string> comandos;
    comandos.reserve(128);
    const bool arvoreValida = ListarComandos(console, comandos);
    if (!arvoreValida) {
        comandos.clear();
        Registrar("motor-dev20: árvore de comandos incompleta/inválida; nenhuma lista parcial será apresentada");
    }
    if (contexto.incompleta) Registrar("motor-dev20: lista de CVars parcial; limite de %u entradas ou leitura inválida", (unsigned)MAX_CVARS);

    std::sort(novas.begin(), novas.end(), [](const Variavel& a, const Variavel& b) { return a.busca < b.busca; });
    int quantidadeCVars = 0, quantidadeNomes = 0;
    bool cvarsCompletas = !contexto.incompleta;
    {
        EscritaLock lock;
        g_variaveis.swap(novas);
        g_comandos.swap(comandos);
        g_arvoreDeComandosValida = arvoreValida;
        g_listaCVarsCompleta = cvarsCompletas;
        g_versaoDaLista++;
        quantidadeCVars = (int)g_variaveis.size();
        quantidadeNomes = (int)g_comandos.size();
    }
    Registrar("motor-dev20: inventário runtime CVars=%d completa=%d; nomes da árvore=%d completa=%d",
              quantidadeCVars, cvarsCompletas ? 1 : 0, quantidadeNomes, arvoreValida ? 1 : 0);
    return true;
}

void* AcharCVar(const char* nome) {
    void* console = nullptr;
    if (!nome || !*nome || !ResolverConsole(console)) return nullptr;
    using FnGetCVar = void* (__fastcall*)(void*, const char*);
    auto fn = reinterpret_cast<FnGetCVar>(g_engine.crysystemBase + dev20::crysystem_rva::get_cvar);
    __try { return fn(console, nome); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return nullptr; }
}

bool LerCVar(const char* nome, std::string& texto, unsigned* flags, TipoDeVariavel* tipo) {
    void* cvar = AcharCVar(nome);
    char nomeLido[160]{}, valor[512]{};
    unsigned marcas = 0;
    if (!cvar || !LerCVarSeguro(cvar, nomeLido, sizeof(nomeLido), valor, sizeof(valor), &marcas)) return false;
    texto.assign(valor);
    if (flags) *flags = marcas;
    if (tipo) *tipo = TipoPeloValor(valor);
    return true;
}

struct IOutputPrintSinkWarOne {
    virtual ~IOutputPrintSinkWarOne() = default;
    virtual void Print(const char* texto) = 0;
};

class CapturaSaidaNativa final : public IOutputPrintSinkWarOne {
public:
    void Print(const char* texto) override {
        if (!texto) return;
        std::size_t tamanho = 0;
        while (tamanho < 4096 && texto[tamanho]) ++tamanho;
        if (!tamanho) return;
        try {
            std::lock_guard<std::mutex> guarda(trava_);
            if (!ativa_ || linhas_.size() >= 256 || bytes_ + tamanho > 65536) return;
            linhas_.emplace_back(texto, tamanho);
            bytes_ += tamanho;
        } catch (...) {
            // Uma falha de alocação na captura não pode escapar para a linha do jogo.
        }
    }

    std::vector<std::string> Encerrar() {
        std::lock_guard<std::mutex> guarda(trava_);
        ativa_ = false;
        return std::move(linhas_);
    }

private:
    std::mutex trava_;
    std::vector<std::string> linhas_;
    std::size_t bytes_ = 0;
    bool ativa_ = true;
};

bool AdicionarCapturaSaidaSeguro(void* console, IOutputPrintSinkWarOne* sink) {
    if (!console || !sink) return false;
    using FnAddOutputSink = void (__fastcall*)(void*, IOutputPrintSinkWarOne*);
    auto fn = reinterpret_cast<FnAddOutputSink>(g_engine.crysystemBase + dev20::crysystem_rva::add_output_print_sink);
    __try {
        fn(console, sink);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

class CapturaLogsNativos final : public IOutputPrintSinkWarOne {
public:
    void Print(const char* texto) override {
        LogsJogo_AdicionarConsole(texto);
    }
};

CapturaLogsNativos g_capturaLogsNativos;
SRWLOCK g_lockCapturaLogsNativos = SRWLOCK_INIT;
void* g_consoleComCapturaLogs = nullptr;

void ConectarCapturaConsoleLog(void* console) {
    if (!console) return;
    AcquireSRWLockExclusive(&g_lockCapturaLogsNativos);
    if (g_consoleComCapturaLogs == console) {
        ReleaseSRWLockExclusive(&g_lockCapturaLogsNativos);
        return;
    }
    if (AdicionarCapturaSaidaSeguro(console, &g_capturaLogsNativos)) {
        g_consoleComCapturaLogs = console;
        Registrar("motor-dev20: captura da saída nativa do console pronta");
    } else {
        Registrar("motor-dev20: não consegui conectar a captura da saída nativa do console");
    }
    ReleaseSRWLockExclusive(&g_lockCapturaLogsNativos);
}

bool RemoverCapturaSaidaSeguro(void* console, IOutputPrintSinkWarOne* sink) {
    if (!console || !sink) return false;
    using FnRemoveOutputSink = void (__fastcall*)(void*, IOutputPrintSinkWarOne*);
    auto fn = reinterpret_cast<FnRemoveOutputSink>(g_engine.crysystemBase + dev20::crysystem_rva::remove_output_print_sink);
    __try {
        fn(console, sink);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        Registro_Falha("motor-dev20: excecao ao remover o sink de saida nativa");
        return false;
    }
}

bool ExecutarStringSegura(void* console, const char* linha) {
    if (!console || !linha || !*linha) return false;
    using FnExecuteString = std::uintptr_t (__fastcall*)(void*, const char*, unsigned char, char);
    auto fn = reinterpret_cast<FnExecuteString>(g_engine.crysystemBase + dev20::crysystem_rva::execute_string);
    __try {
        fn(console, linha, 1, 0); // modo silencioso evita eco no console nativo
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

bool ExecutarNoConsole(const char* linha, std::vector<std::string>& saidas) {
    saidas.clear();
    void* console = nullptr;
    if (!linha || !*linha || !ResolverConsole(console)) return false;

    std::unique_ptr<CapturaSaidaNativa> sink;
    try {
        sink.reset(new (std::nothrow) CapturaSaidaNativa());
    } catch (...) {
        Registrar("motor-dev20: nao consegui criar o coletor de saida nativa");
    }
    const bool capturando = sink && AdicionarCapturaSaidaSeguro(console, sink.get());
    const bool executou = ExecutarStringSegura(console, linha);
    bool removido = true;
    if (capturando) removido = RemoverCapturaSaidaSeguro(console, sink.get());
    if (sink) {
        saidas = sink->Encerrar();
        if (capturando && !removido) sink.release(); // mantém o callback vivo até o fim do processo
    }
    return executou;
}

using FnAdminResposta = std::int64_t (__fastcall*)(void*, const char*, const char*);
using FnAdminParse = char (__fastcall*)(void*, const char*);
using FnOnlineFactory = void* (__fastcall*)();

void* ChamarOnlineFactorySeguro(FnOnlineFactory factory) {
    __try { return factory(); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return nullptr; }
}

char ChamarAdminParseSeguro(FnAdminParse parser, void* handler, const char* linha) {
    if (!parser || !handler || !linha) return 0;
    __try { return parser(handler, linha); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
}

std::int64_t ChamarRespostaAdminOriginalSeguro(FnAdminResposta original, void* handler, const char* comando, const char* resultado) {
    if (!original) return 0;
    __try { return original(handler, comando, resultado); }
    __except (EXCEPTION_EXECUTE_HANDLER) {
        Registro_Falha("motor-dev20: callback original admin_cmd levantou excecao");
        return 0;
    }
}
std::int64_t __fastcall RespostaAdmin(void* handler, const char* comando, const char* resultado);

enum FalhaAdmin {
    ADMIN_OK,
    ADMIN_MODULOS,
    ADMIN_INSTANCIA,
    ADMIN_HANDLER,
    ADMIN_VTABLE,
    ADMIN_ERRO_CALLBACK,
    ADMIN_ERRO_BOUND_THIS,
    ADMIN_ERRO_INVOKER,
    ADMIN_RESPOSTA_BOUND_THIS,
    ADMIN_RESPOSTA_INVOKER,
    ADMIN_CALLBACK_OCUPADO,
    ADMIN_ONLINE_FACTORY,
    ADMIN_ONLINE
};

const char* NomeFalhaAdmin(int falha) {
    switch (falha) {
        case ADMIN_MODULOS: return "identidade de CryGame/CryOnline";
        case ADMIN_INSTANCIA: return "instância do jogo ainda não criada";
        case ADMIN_HANDLER: return "objeto admin_cmd inválido";
        case ADMIN_VTABLE: return "vtable do handler não corresponde à build";
        case ADMIN_ERRO_CALLBACK: return "callback de erro do handler não corresponde à build";
        case ADMIN_ERRO_BOUND_THIS: return "objeto capturado pelo callback de erro não corresponde à instância";
        case ADMIN_ERRO_INVOKER: return "invocador do callback de erro não corresponde à build";
        case ADMIN_RESPOSTA_BOUND_THIS: return "objeto capturado pelo callback de resposta não corresponde à instância";
        case ADMIN_RESPOSTA_INVOKER: return "invocador do callback de resposta não corresponde à build";
        case ADMIN_CALLBACK_OCUPADO: return "callback de resposta já pertence a outro componente";
        case ADMIN_ONLINE_FACTORY: return "export CryOnlineGetInstance inválido";
        case ADMIN_ONLINE: return "CryOnline ainda não iniciou a sessão";
        default: return "nenhuma";
    }
}

bool ResolverAdmin(void*& handler, HMODULE& crygame, int* falha = nullptr) {
    HMODULE cryonline = nullptr;
    handler = nullptr;
    if (falha) *falha = ADMIN_OK;
    auto retornarFalha = [falha](int codigo) { if (falha) *falha = codigo; return false; };
    if (!ConferirIdentidadeAdmin(crygame, cryonline)) return retornarFalha(ADMIN_MODULOS);
    const auto base = reinterpret_cast<std::uintptr_t>(crygame);
    const auto mainGame = LerPonteiro(base + dev20::crygame_rva::game_instance);
    if (!mainGame || !PaginaLegivel(mainGame + dev20::admin_handler_offset::in_game_object, sizeof(void*))) return retornarFalha(ADMIN_INSTANCIA);
    const auto ptr = LerPonteiro(mainGame + dev20::admin_handler_offset::in_game_object);
    if (!ptr || !PaginaLegivel(ptr, dev20::admin_handler_offset::required_size)) return retornarFalha(ADMIN_HANDLER);
    if (LerPonteiro(ptr) != base + dev20::crygame_rva::admin_handler_vtable ||
        LerPonteiro(ptr + dev20::admin_handler_offset::request_subobject) != base + dev20::crygame_rva::admin_request_vtable) return retornarFalha(ADMIN_VTABLE);
    if (LerPonteiro(ptr + dev20::admin_handler_offset::error_callback) != base + dev20::crygame_rva::admin_failure)
        return retornarFalha(ADMIN_ERRO_CALLBACK);
    if (LerPonteiro(ptr + dev20::admin_handler_offset::error_bound_this) != ptr)
        return retornarFalha(ADMIN_ERRO_BOUND_THIS);
    if (LerPonteiro(ptr + dev20::admin_handler_offset::error_invoker) != base + dev20::crygame_rva::admin_error_invoker)
        return retornarFalha(ADMIN_ERRO_INVOKER);
    if (LerPonteiro(ptr + dev20::admin_handler_offset::response_bound_this) != ptr)
        return retornarFalha(ADMIN_RESPOSTA_BOUND_THIS);
    if (LerPonteiro(ptr + dev20::admin_handler_offset::response_invoker) != base + dev20::crygame_rva::admin_response_invoker)
        return retornarFalha(ADMIN_RESPOSTA_INVOKER);

    auto callback = reinterpret_cast<void* volatile*>(ptr + dev20::admin_handler_offset::response_callback);
    void* atual = InterlockedCompareExchangePointer(callback, nullptr, nullptr);
    void* original = reinterpret_cast<void*>(base + dev20::crygame_rva::admin_response);
    if (atual == original) {
        atual = InterlockedCompareExchangePointer(callback, reinterpret_cast<void*>(&RespostaAdmin), original);
        if (atual != original && atual != reinterpret_cast<void*>(&RespostaAdmin)) return retornarFalha(ADMIN_CALLBACK_OCUPADO);
    } else if (atual != reinterpret_cast<void*>(&RespostaAdmin)) {
        return retornarFalha(ADMIN_CALLBACK_OCUPADO);
    }

    // admin_send (CryGame.dll + RVA 0x3A8130, confirmado no IDA da build 1.22400.5519.45100)
    // chama esta mesma factory e falha com 0xFFFFFFFF se ainda não houver singleton online.
    const auto onlineFactory = reinterpret_cast<FnOnlineFactory>(GetProcAddress(cryonline, "CryOnlineGetInstance"));
    if (!onlineFactory || !DentroDaImagem(reinterpret_cast<std::uintptr_t>(onlineFactory), cryonline, dev20::cryonline_image_size) ||
        !Executavel(reinterpret_cast<std::uintptr_t>(onlineFactory))) return retornarFalha(ADMIN_ONLINE_FACTORY);
    void* online = ChamarOnlineFactorySeguro(onlineFactory);
    if (!online || !PaginaLegivel(reinterpret_cast<std::uintptr_t>(online), sizeof(void*))) return retornarFalha(ADMIN_ONLINE);

    EscritaLock lock;
    g_engine.crygame = crygame;
    g_engine.crygameBase = base;
    handler = reinterpret_cast<void*>(ptr);
    return true;
}

bool EhAdmin(const std::string& nome) {
    static const char* const comandos[] = {
        "ajuda", "help", "comandos", "pausar", "soltar", "item", "itens", "giveitem", "caixas", "caixa",
        "premios", "premio", "chances", "findachievements", "giveachievement", "online", "kick", "ban",
        "king", "observer", "funmap", "screen", "test1", "tu", "estado", nullptr
    };
    for (std::size_t i = 0; comandos[i]; ++i) if (nome == comandos[i]) return true;
    return false;
}

std::string NormalizarComandoAdmin(const std::string& linha) {
    const std::size_t espaco = linha.find(' ');
    std::string nome = Minusculas(espaco == std::string::npos ? linha : linha.substr(0, espaco));
    const std::string resto = espaco == std::string::npos ? std::string() : Aparar(linha.substr(espaco + 1));
    if (nome == "ajuda" || nome == "comandos") nome = "help";
    if (nome == "itens") nome = "item";
    if (nome == "caixa") nome = "caixas";
    if (nome == "premio") nome = "premios";
    return nome + (resto.empty() ? std::string() : " " + resto);
}

bool LinhaDeNumero(const std::string& linha, std::size_t& separador) {
    separador = linha.find(" = ");
    if (separador == std::string::npos || separador == 0 || separador > 6) return false;
    for (std::size_t i = 0; i < separador; ++i) if (linha[i] < '0' || linha[i] > '9') return false;
    return true;
}

std::vector<std::string> SepararLinhas(const char* texto) {
    std::vector<std::string> linhas;
    std::string entrada = texto ? texto : "";
    std::size_t inicio = 0;
    while (inicio <= entrada.size()) {
        const std::size_t fim = entrada.find('\n', inicio);
        std::string linha = entrada.substr(inicio, fim == std::string::npos ? std::string::npos : fim - inicio);
        if (!linha.empty() && linha.back() == '\r') linha.pop_back();
        if (!linha.empty()) linhas.push_back(std::move(linha));
        if (fim == std::string::npos) break;
        inicio = fim + 1;
    }
    return linhas;
}

bool EhLinhaDaListaDeMissoes(const std::string& linha);

bool GuardarMissao(const std::string& linha) {
    if (linha.find("[Executado]") == 0 && EhLinhaDaListaDeMissoes(linha)) {
        const char* p = linha.c_str() + std::strlen("[Executado]");
        while (*p && (*p < '0' || *p > '9')) ++p;
        g_missoesChegando.clear();
        g_missoesEsperadas = *p ? static_cast<std::size_t>(std::strtoul(p, nullptr, 10)) : 0;
        if (g_missoesEsperadas == 0) {
            EscritaLock lock;
            g_missoes = g_missoesChegando;
            ++g_versaoDasMissoes;
        }
        return true;
    }
    std::size_t igual = 0;
    if (!LinhaDeNumero(linha, igual)) return false;
    Opcao missao;
    missao.valor = linha.substr(0, igual);
    missao.rotulo = linha.substr(igual + 3);
    g_missoesChegando.push_back(std::move(missao));
    if (!g_missoesEsperadas || g_missoesChegando.size() >= g_missoesEsperadas) {
        EscritaLock lock;
        g_missoes = g_missoesChegando;
        ++g_versaoDasMissoes;
    }
    return true;
}

bool TokenDeConsultaValido(const std::string& token) {
    if (token.empty() || token.size() > 64) return false;
    return std::all_of(token.begin(), token.end(), [](unsigned char c) {
        return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
               (c >= '0' && c <= '9') || c == '_' || c == '-';
    });
}

std::vector<std::string> SepararCamposPipe(const std::string& texto) {
    std::vector<std::string> campos;
    std::size_t inicio = 0;
    for (;;) {
        const std::size_t fim = texto.find('|', inicio);
        campos.push_back(texto.substr(inicio, fim == std::string::npos ? std::string::npos : fim - inicio));
        if (fim == std::string::npos) break;
        inicio = fim + 1;
    }
    return campos;
}

std::string SubstituirTexto(const char* formato, const std::string& valor) {
    std::string texto = formato ? formato : "";
    const std::size_t posicao = texto.find("%s");
    if (posicao != std::string::npos) texto.replace(posicao, 2, valor);
    return texto;
}

std::string SubstituirNumero(const char* formato, std::size_t valor) {
    std::string texto = formato ? formato : "";
    const std::size_t posicao = texto.find("%d");
    if (posicao != std::string::npos) texto.replace(posicao, 2, std::to_string(valor));
    return texto;
}

bool ExtrairMarcadorChances(const std::string& linha, std::string& token, std::string& conteudo) {
    constexpr char marcador[] = " [w1id=";
    const std::size_t inicio = linha.rfind(marcador);
    if (inicio != std::string::npos && !linha.empty() && linha.back() == ']') {
        token = linha.substr(inicio + sizeof(marcador) - 1, linha.size() - inicio - sizeof(marcador));
        if (!TokenDeConsultaValido(token)) return false;
        conteudo = linha.substr(0, inicio);
        return true;
    }
    const std::size_t pipe = linha.find('|');
    if (pipe == std::string::npos) return false;
    token = linha.substr(0, pipe);
    if (!TokenDeConsultaValido(token)) return false;
    conteudo = linha.substr(pipe + 1);
    return true;
}

bool EhRespostaPrincipalAdmin(const char* comando, const char* resultado, bool pedidoPendente) {
    if (!comando || !resultado) return false;
    const std::string nome = Minusculas(comando);
    const std::string texto = Aparar(resultado);
    const char* const prefixos[] = { "[Executado]", "[Parcial]", "[Estado]", "[Não executado]", "[Sem resposta]", "[Não confirmado]", "[Bloqueado]" };
    for (const char* prefixo : prefixos) {
        if (texto.compare(0, std::strlen(prefixo), prefixo) == 0) return true;
    }
    // Alguns dispatchers legados devolvem texto sem prefixo de status. Correlacione-o só quando há
    // pedido pendente desse mesmo comando e mantenha o toast como resposta, nunca como sucesso.
    if (pedidoPendente && !texto.empty()) return true;
    // /remote help com argumento devolve uma frase sem status; as linhas extras usam "comando: descrição".
    return nome == "help" && texto.find(':') == std::string::npos;
}

bool CVarRemotaPermitida(const std::string& nome) {
    static const char* const nomes[] = {
        "g_cheats", "g_godmode", "ai_draw_fire_pos", "ai_draw_goalpipe", "ai_draw_attention_target",
        "ai_ignoreplayer", "ai_ignorevisualstimulus", "ai_systemupdate", nullptr
    };
    for (std::size_t i = 0; nomes[i]; ++i) if (nome == nomes[i]) return true;
    return false;
}

void GuardarCVarRemota(const std::string& nome, const std::string& valor, DWORD iniciouEm, DWORD consultadoEm) {
    const std::string chave = Minusculas(Aparar(nome));
    if (!CVarRemotaPermitida(chave)) return;
    EstadoCVarRemotaCache estado;
    estado.valor = Aparar(valor);
    estado.iniciouEm = iniciouEm;
    estado.consultadoEm = consultadoEm ? consultadoEm : GetTickCount();
    estado.conhecido = !estado.valor.empty() && estado.valor != "?";
    AcquireSRWLockExclusive(&g_lockCVarRemota);
    g_cvarsRemotas[chave] = std::move(estado);
    ReleaseSRWLockExclusive(&g_lockCVarRemota);
}

bool ProcessarRespostaEstadoCVarRemota(const char* resultado) {
    if (!resultado) return false;
    std::string texto = Aparar(resultado);
    constexpr char prefixo[] = "[Estado]";
    if (texto.compare(0, sizeof(prefixo) - 1, prefixo) != 0) return false;
    texto = Aparar(texto.substr(sizeof(prefixo) - 1));
    const DWORD iniciouEm = g_inicioConsultaCVarRemota.exchange(0);
    const DWORD consultadoEm = GetTickCount();
    std::size_t inicio = 0, processados = 0;
    while (inicio < texto.size()) {
        const std::size_t fim = texto.find(';', inicio);
        const std::string par = Aparar(texto.substr(inicio, fim == std::string::npos ? std::string::npos : fim - inicio));
        const std::size_t igual = par.find('=');
        if (igual != std::string::npos) {
            const std::string nome = Minusculas(Aparar(par.substr(0, igual)));
            const std::string valor = Aparar(par.substr(igual + 1));
            if (CVarRemotaPermitida(nome) && !valor.empty()) {
                GuardarCVarRemota(nome, valor, iniciouEm, consultadoEm);
                ++processados;
            }
        }
        if (fim == std::string::npos) break;
        inicio = fim + 1;
    }
    return processados > 0;
}

std::string ComandoDaLinhaAdmin(const std::string& texto) {
    constexpr char prefixo[] = "/remote ";
    if (texto.compare(0, sizeof(prefixo) - 1, prefixo) != 0) return {};
    const std::string restante = Aparar(texto.substr(sizeof(prefixo) - 1));
    const std::size_t separador = restante.find(' ');
    std::string comando = Minusculas(restante.substr(0, separador));
    if (comando == "ajuda" || comando == "comandos") comando = "help";
    else if (comando == "itens") comando = "item";
    else if (comando == "caixa") comando = "caixas";
    else if (comando == "premio") comando = "premios";
    return comando;
}

void PublicarRespostaAdmin(const std::string& comando, const std::string& resultado) {
    if (comando.empty()) return;
    AcquireSRWLockExclusive(&g_lockRespostaAdmin);
    g_ultimoComandoRespostaAdmin = Minusculas(comando);
    g_ultimoResultadoRespostaAdmin = resultado;
    ++g_versaoRespostaAdmin;
    ReleaseSRWLockExclusive(&g_lockRespostaAdmin);
}

bool ProcessarChancesTokenizadas(const std::string& token, const std::string& conteudo, bool cabecalho) {
    bool concluida = false, falhou = false, recusada = false;
    std::size_t quantidade = 0;
    std::string caixa, motivo;
    AcquireSRWLockExclusive(&g_lockChances);
    if (token != g_pedidoChances.token || g_pedidoChances.estado == CHANCES_SEM_PEDIDO ||
        g_pedidoChances.estado == CHANCES_CONCLUIDA || g_pedidoChances.estado == CHANCES_FALHA ||
        g_pedidoChances.estado == CHANCES_EXPIRADA) {
        ReleaseSRWLockExclusive(&g_lockChances);
        return true; // resposta antiga ou já concluída: consumida, sem tocar no pedido atual
    }
    caixa = g_pedidoChances.caixa;
    if (cabecalho) {
        const auto inicia = [&conteudo](const char* prefixo) {
            return conteudo.compare(0, std::strlen(prefixo), prefixo) == 0;
        };
        if (inicia("[Não executado]") || inicia("[Bloqueado]") || inicia("[Sem resposta]")) {
            g_pedidoChances.estado = CHANCES_FALHA;
            falhou = true;
            recusada = inicia("[Não executado]") || inicia("[Bloqueado]");
            motivo = conteudo;
        }
        ReleaseSRWLockExclusive(&g_lockChances);
        if (falhou) {
            PublicarRespostaAdmin("chances", motivo);
            Console_Linha(recusada ? COR_AVISO : COR_ERRO, "%s", motivo.c_str());
            Interface_NotificarToast(recusada ? TOAST_RECUSADO : TOAST_SEM_RESPOSTA, true);
        }
        return true;
    }

    const std::vector<std::string> p = SepararCamposPipe(conteudo);
    if (p.size() >= 5 && p[0] == "info") {
        char* fim = nullptr;
        const unsigned long long esperadas = std::strtoull(p[2].c_str(), &fim, 10);
        if (Minusculas(p[1]) != Minusculas(g_pedidoChances.caixa) || fim == p[2].c_str() || !fim || *fim || esperadas > 20000) {
            g_pedidoChances.estado = CHANCES_FALHA;
            falhou = true;
            motivo = T("A resposta de chances não corresponde à caixa escolhida.");
        } else {
            g_pedidoChances.recebendo = ChancesDaCaixa{};
            g_pedidoChances.recebendo.caixa = p[1];
            g_pedidoChances.recebendo.por = p[3];
            g_pedidoChances.recebendo.em = p[4];
            g_pedidoChances.esperadas = static_cast<std::size_t>(esperadas);
            g_pedidoChances.estado = CHANCES_RECEBENDO;
            if (esperadas == 0) {
                g_chances = g_pedidoChances.recebendo;
                ++g_versaoDasChances;
                g_pedidoChances.estado = CHANCES_CONCLUIDA;
                concluida = true;
                quantidade = 0;
            }
        }
    } else if (p.size() >= 10 && p[0] == "p" && g_pedidoChances.estado == CHANCES_RECEBENDO) {
        char* fimGrupo = nullptr;
        char* fimPosicao = nullptr;
        const long grupo = std::strtol(p[1].c_str(), &fimGrupo, 10);
        const long posicao = std::strtol(p[2].c_str(), &fimPosicao, 10);
        if (fimGrupo == p[1].c_str() || !fimGrupo || *fimGrupo || fimPosicao == p[2].c_str() || !fimPosicao || *fimPosicao ||
            grupo < 0 || grupo > 10000 || posicao < 0 || posicao > 100000) {
            g_pedidoChances.estado = CHANCES_FALHA;
            falhou = true;
            motivo = T("O servidor enviou uma linha de chances inválida.");
        } else {
            auto existente = std::find_if(g_pedidoChances.recebendo.premios.begin(), g_pedidoChances.recebendo.premios.end(),
                [&](const ChanceDaCaixa& premio) { return premio.grupo == grupo && premio.posicao == posicao; });
            if (existente == g_pedidoChances.recebendo.premios.end()) {
                ChanceDaCaixa item{};
                item.grupo = static_cast<int>(grupo);
                item.posicao = static_cast<int>(posicao);
                item.nome = p[3]; item.forma = p[4];
                item.pesoOriginal = std::atoi(p[5].c_str());
                item.pesoAtual = std::atoi(p[6].c_str());
                item.garantiaOriginal = std::atoi(p[7].c_str());
                item.garantiaAtual = std::atoi(p[8].c_str());
                item.rotulo = p[9];
                g_pedidoChances.recebendo.premios.push_back(std::move(item));
            }
            quantidade = g_pedidoChances.recebendo.premios.size();
            if (quantidade > g_pedidoChances.esperadas) {
                g_pedidoChances.estado = CHANCES_FALHA;
                falhou = true;
                motivo = T("O servidor enviou mais prêmios do que informou.");
            } else if (quantidade == g_pedidoChances.esperadas) {
                g_chances = g_pedidoChances.recebendo;
                ++g_versaoDasChances;
                g_pedidoChances.estado = CHANCES_CONCLUIDA;
                concluida = true;
            }
        }
    } else {
        g_pedidoChances.estado = CHANCES_FALHA;
        falhou = true;
        motivo = T("O servidor enviou dados de chances incompletos.");
    }
    ReleaseSRWLockExclusive(&g_lockChances);

    if (concluida) {
        PublicarRespostaAdmin("chances", "[Executado] Chances de " + caixa + " carregadas: " + std::to_string(quantidade) + " prêmios");
        Interface_NotificarToast(TOAST_SUCESSO, true, false, SubstituirNumero(T("Chances carregadas: %d"), quantidade));
    } else if (falhou) {
        PublicarRespostaAdmin("chances", "[Falha] " + motivo);
        Console_Linha(COR_ERRO, "%s", motivo.c_str());
        Interface_NotificarToast(TOAST_FALHA_LOCAL, true);
    }
    return true;
}

bool PedidoChancesTokenAtivo() {
    AcquireSRWLockShared(&g_lockChances);
    const bool ativo = g_pedidoChances.estado == CHANCES_NA_FILA || g_pedidoChances.estado == CHANCES_AGUARDANDO ||
                       g_pedidoChances.estado == CHANCES_RECEBENDO;
    ReleaseSRWLockShared(&g_lockChances);
    return ativo;
}

bool DetectarMasterserverSemCorrelacao(const std::string& linha) {
    constexpr char inicioCabecalho[] = "[Executado] Chances de ";
    if (linha.compare(0, sizeof(inicioCabecalho) - 1, inicioCabecalho) != 0) return false;
    bool falhou = false;
    std::string caixa;
    AcquireSRWLockExclusive(&g_lockChances);
    const bool ativo = g_pedidoChances.estado == CHANCES_NA_FILA || g_pedidoChances.estado == CHANCES_AGUARDANDO ||
                       g_pedidoChances.estado == CHANCES_RECEBENDO;
    if (ativo && Minusculas(linha).find(Minusculas(g_pedidoChances.caixa)) != std::string::npos) {
        caixa = g_pedidoChances.caixa;
        g_pedidoChances.estado = CHANCES_FALHA;
        falhou = true;
    }
    ReleaseSRWLockExclusive(&g_lockChances);
    if (falhou) {
        const std::string motivo = SubstituirTexto(T("O Masterserver ainda não devolve o ID da consulta de chances para %s."), caixa);
        PublicarRespostaAdmin("chances", "[Falha] " + motivo);
        Console_Linha(COR_AVISO, "%s", motivo.c_str());
        Interface_NotificarToast(TOAST_FALHA_LOCAL, true);
        return true;
    }
    return false;
}

bool RegistrarResposta(const char* comando, const char* resultado) {
    char c[128]{}, r[4096]{};
    if (!CopiarTextoSeguro(comando, c, sizeof(c)) || !CopiarTextoSeguro(resultado, r, sizeof(r))) return false;
    const auto linhas = SepararLinhas(r);
    bool respostaTokenizada = false;
    if (std::strcmp(c, "chances") == 0) {
        for (const std::string& linhaOriginal : linhas) {
            std::string linha = linhaOriginal;
            constexpr char prefixo[] = "chances : ";
            if (linha.compare(0, sizeof(prefixo) - 1, prefixo) == 0) linha.erase(0, sizeof(prefixo) - 1);
            std::string token, conteudo;
            if (ExtrairMarcadorChances(linha, token, conteudo)) {
                const bool cabecalho = linha.find(" [w1id=") != std::string::npos;
                ProcessarChancesTokenizadas(token, conteudo, cabecalho);
                respostaTokenizada = true;
            } else if (DetectarMasterserverSemCorrelacao(linha)) {
                respostaTokenizada = true;
            }
        }
    }
    const bool pedidoPendente = ExistePedidoAdmin(Minusculas(c));
    std::string resultadoEstadoRemoto = Aparar(r);
    constexpr char prefixoEstadoRemoto[] = "estado : ";
    if (resultadoEstadoRemoto.compare(0, sizeof(prefixoEstadoRemoto) - 1, prefixoEstadoRemoto) == 0) {
        resultadoEstadoRemoto = Aparar(resultadoEstadoRemoto.substr(sizeof(prefixoEstadoRemoto) - 1));
    }
    const bool respostaEstadoRemota = std::strcmp(c, "estado") == 0 &&
        ProcessarRespostaEstadoCVarRemota(resultadoEstadoRemoto.c_str());
    if (std::strcmp(c, "estado") == 0) {
        if (respostaEstadoRemota) {
            g_motivoEstadoRemoto.store(0);
            if (!g_listaAposSalaPedida.exchange(true)) Motor_PedirLista();
        } else if (resultadoEstadoRemoto.find("Você não está em uma sala") != std::string::npos) {
            g_motivoEstadoRemoto.store(1);
            g_listaAposSalaPedida.store(false);
        } else if (resultadoEstadoRemoto.find("servidor dedicado") != std::string::npos) {
            g_motivoEstadoRemoto.store(2);
            g_listaAposSalaPedida.store(false);
        }
        else if (resultadoEstadoRemoto.find("[Sem resposta]") != std::string::npos) g_motivoEstadoRemoto.store(3);
    }
    const bool respostaPrincipal = !respostaTokenizada &&
        (respostaEstadoRemota || EhRespostaPrincipalAdmin(c, r, pedidoPendente));
    if (respostaPrincipal) {
        ConsumirPedidoAdmin(Minusculas(c));
        PublicarRespostaAdmin(c, r);

        if (std::strcmp(c, "estado") != 0) {
        EstadoToastWarOne estadoToast = TOAST_RESPOSTA;
        const std::string respostaTexto(r);
        const auto comecaCom = [&respostaTexto](const char* prefixo) {
            const std::size_t tamanho = std::strlen(prefixo);
            return respostaTexto.compare(0, tamanho, prefixo) == 0;
        };
        if (comecaCom("[Executado]")) estadoToast = TOAST_SUCESSO;
        else if (comecaCom("[Parcial]")) estadoToast = TOAST_PARCIAL;
        else if (comecaCom("[Não executado]") || comecaCom("[Bloqueado]")) estadoToast = TOAST_RECUSADO;
        else if (comecaCom("[Sem resposta]") || comecaCom("[Não confirmado]")) estadoToast = TOAST_SEM_RESPOSTA;
        std::string detalhe;
        if (estadoToast == TOAST_RESPOSTA) {
            detalhe = T("Dados recebidos, confira o Console");
        } else if (estadoToast == TOAST_SUCESSO || estadoToast == TOAST_PARCIAL) {
            if (std::strcmp(c, "help") == 0) detalhe = T("Comandos recebidos");
            else if (std::strcmp(c, "item") == 0) detalhe = T("Busca de itens concluída");
            else if (std::strcmp(c, "giveitem") == 0) detalhe = estadoToast == TOAST_PARCIAL ? T("Entrega parcial; confira o Console") : T("Entrega de item concluída");
            else if (std::strcmp(c, "caixas") == 0) detalhe = T("Contagem recebida");
            else if (std::strcmp(c, "premios") == 0) detalhe = T("Prêmios recebidos");
            else if (std::strcmp(c, "findachievements") == 0) detalhe = T("Busca de conquistas concluída");
            else if (std::strcmp(c, "giveachievement") == 0) detalhe = estadoToast == TOAST_PARCIAL ? T("Entrega parcial; confira o Console") : T("Conquista enviada");
            else if (std::strcmp(c, "online") == 0) detalhe = T("Lista de jogadores recebida");
            else if (std::strcmp(c, "kick") == 0) detalhe = T("Desconexão confirmada");
            else if (std::strcmp(c, "ban") == 0) detalhe = T("Bloqueio confirmado");
            else if (std::strcmp(c, "king") == 0) detalhe = T("Liderança alterada");
            else if (std::strcmp(c, "observer") == 0) detalhe = T("Estado de observador atualizado");
            else if (std::strcmp(c, "funmap") == 0) detalhe = T("Missão atualizada");
            else if (std::strcmp(c, "screen") == 0) detalhe = T("Captura solicitada; a imagem não é devolvida ao WarOne");
            else if (std::strcmp(c, "test1") == 0) {
                detalhe = T("Teste enviado; a gravação do perfil não foi confirmada");
                if (estadoToast == TOAST_SUCESSO) estadoToast = TOAST_PARCIAL;
            } else if (std::strcmp(c, "tu") == 0) detalhe = T("Estado do perfil atualizado");
            else if (std::strcmp(c, "pausar") == 0) detalhe = T("Inimigos pausados");
            else if (std::strcmp(c, "soltar") == 0) detalhe = T("Inimigos liberados");
            if (estadoToast == TOAST_PARCIAL && detalhe.empty()) detalhe = T("Conclusão parcial; confira o Console");
        }
        Interface_NotificarToast(estadoToast, true, false, detalhe);
        }
    }
    bool silenciar = respostaTokenizada || std::strcmp(c, "estado") == 0;
    if (std::strcmp(c, "funmap") == 0) {
        bool respostaDaLista = false;
        for (const auto& linha : linhas) {
            if (EhLinhaDaListaDeMissoes(linha)) {
                respostaDaLista = true;
                GuardarMissao(linha);
            }
        }
        const DWORD missaoAte = g_missoesEmSilencioAte.load();
        if (missaoAte && static_cast<LONG>(GetTickCount() - missaoAte) <= 0 && respostaDaLista) silenciar = true;
        else if (missaoAte && static_cast<LONG>(GetTickCount() - missaoAte) > 0) g_missoesEmSilencioAte.store(0);
    } else if (!respostaTokenizada && std::strcmp(c, "chances") == 0) {
        // Respostas legadas continuam visíveis no Console, mas não abastecem o editor:
        // sem ID, blocos atrasados poderiam misturar caixas diferentes.
        if (PedidoChancesTokenAtivo()) silenciar = true;
    }
    if (!silenciar) {
        if (linhas.empty()) Console_Linha(COR_RESPOSTA, "%s : %s", c, r);
        else for (const auto& linha : linhas) Console_Linha(COR_RESPOSTA, "%s : %s", c, linha.c_str());
    }
    // Todo resultado válido desta extensão já foi mostrado/processado pelo WarOne.
    // Não o encaminhe ao callback original da CryGame, que ecoa a linha no chat nativo.
    return true;
}

std::int64_t __fastcall RespostaAdmin(void* handler, const char* comando, const char* resultado) {
    bool tratada = false;
    try {
        tratada = RegistrarResposta(comando, resultado);
    } catch (...) {
        Registro_Falha("motor-dev20: falha ao registrar resposta admin_cmd");
    }
    if (tratada) return 0;
    HMODULE crygame = GetModuleHandleW(L"CryGame.dll");
    if (crygame && TamanhoDaImagem(crygame, dev20::crygame_image_size)) {
        auto original = reinterpret_cast<FnAdminResposta>(reinterpret_cast<std::uintptr_t>(crygame) + dev20::crygame_rva::admin_response);
        return ChamarRespostaAdminOriginalSeguro(original, handler, comando, resultado);
    }
    return 0;
}

bool EnviarChat(const std::string& texto, bool silencioso = false) {
    const bool consultaEstadoRemota = texto.compare(0, 14, "/remote estado") == 0 &&
        (texto.size() == 14 || std::isspace(static_cast<unsigned char>(texto[14])));
    void* handler = nullptr;
    HMODULE crygame = nullptr;
    int falha = ADMIN_OK;
    if (!ResolverAdmin(handler, crygame, &falha) || !handler) {
        const std::string comando = ComandoDaLinhaAdmin(texto);
        PublicarRespostaAdmin(comando, "[Falha local] O dispatcher do cliente não está pronto");
        g_temChat.store(false);
        g_ultimaResolucaoAdmin.store(GetTickCount() ? GetTickCount() : 1);
        const int estado = falha;
        if (g_falhaAdminLogada.exchange(estado) != estado) {
            Registrar("motor-dev20: admin_cmd indisponivel, %s", NomeFalhaAdmin(falha));
        }
        if (!silencioso) {
            Console_Linha(COR_ERRO, T("O dispatcher de comandos ainda não está pronto. Veja Registro.txt para o motivo."));
            Interface_NotificarToast(TOAST_FALHA_LOCAL, true);
        }
        return false;
    }
    g_temChat.store(true);
    g_ultimaResolucaoAdmin.store(GetTickCount() ? GetTickCount() : 1);
    if (g_falhaAdminLogada.exchange(ADMIN_OK) != ADMIN_OK) Registrar("motor-dev20: admin_cmd pronto");
    auto parse = reinterpret_cast<FnAdminParse>(reinterpret_cast<std::uintptr_t>(crygame) + dev20::crygame_rva::admin_parse);
    char copia[MAX_LINHA + 16]{};
    if (texto.size() >= sizeof(copia)) {
        PublicarRespostaAdmin(ComandoDaLinhaAdmin(texto), "[Falha local] Linha excede o limite do cliente");
        if (!silencioso) {
            Console_Linha(COR_ERRO, T("A linha passou do limite de 4096 caracteres."));
            Interface_NotificarToast(TOAST_FALHA_LOCAL, true);
        }
        return false;
    }
    std::memcpy(copia, texto.data(), texto.size());
    std::uint64_t pedidoId = 0;
    const std::size_t marcadorToken = texto.rfind(" w1id=");
    constexpr char prefixoChancesTokenizada[] = "/remote chances ";
    const bool consultaChancesTokenizada = texto.compare(0, sizeof(prefixoChancesTokenizada) - 1, prefixoChancesTokenizada) == 0 && marcadorToken != std::string::npos &&
        TokenDeConsultaValido(texto.substr(marcadorToken + 6));
    constexpr char prefixoRemote[] = "/remote ";
    if (texto.compare(0, sizeof(prefixoRemote) - 1, prefixoRemote) == 0) {
        const std::string restante = Aparar(texto.substr(sizeof(prefixoRemote) - 1));
        const std::size_t separador = restante.find(' ');
        const std::string comando = Minusculas(separador == std::string::npos ? restante : restante.substr(0, separador));
        if (EhAdmin(comando) && !consultaChancesTokenizada) {
            pedidoId = RegistrarPedidoAdmin(comando, silencioso);
            if (!pedidoId) {
                PublicarRespostaAdmin(comando, "[Falha local] Já existe uma resposta pendente para este comando");
                if (!silencioso) {
                    Console_Linha(COR_AVISO, T("Já existe uma resposta pendente para este comando."));
                    Interface_NotificarToast(TOAST_FALHA_LOCAL, true);
                }
                return false;
            }
        }
    }
    const char resultado = ChamarAdminParseSeguro(parse, handler, copia);
    if (!resultado) {
        RemoverPedidoAdmin(pedidoId);
        PublicarRespostaAdmin(ComandoDaLinhaAdmin(texto), "[Falha local] O jogo recusou o envio");
        if (!silencioso) {
            Console_Linha(COR_ERRO, T("O jogo deu erro ao enviar o comando. Nada foi enviado."));
            Interface_NotificarToast(TOAST_FALHA_LOCAL, true);
        }
        return false;
    }
    if (!silencioso && !consultaChancesTokenizada && !consultaEstadoRemota) Interface_NotificarToast(TOAST_ENVIADO, true);
    return true;
}

void EnviarLinhaAdmin(const std::string& linha) {
    std::string normalizada = NormalizarComandoAdmin(linha);
    EnviarChat("/remote " + normalizada);
}

bool EhLinhaDaListaDeMissoes(const std::string& linha) {
    constexpr char prefixo[] = "[Executado]";
    if (linha.compare(0, sizeof(prefixo) - 1, prefixo) == 0) {
        const char* numero = linha.c_str() + sizeof(prefixo) - 1;
        while (*numero == ' ') ++numero;
        if (*numero >= '0' && *numero <= '9') {
            char* fim = nullptr;
            std::strtoul(numero, &fim, 10);
            if (fim != numero && std::strncmp(fim, " missoes.", 9) == 0) return true;
        }
    }
    std::size_t igual = 0;
    return LinhaDeNumero(linha, igual);
}

bool NomeRelacionadoAHack(const std::string& nome) {
    const std::string busca = Minusculas(nome);
    static const char* const marcas[] = {
        "hack", "cheat", "godmode", "unlimitedstamina", "wallshot", "spread", "recoil", "sway",
        "drop_shoots", "magnet", "hit_radius", "pos_dir", "physicalhack", "g_coins_usage_limit_enabled",
        "cl_ds_command", nullptr
    };
    for (std::size_t i = 0; marcas[i]; ++i) if (busca.find(marcas[i]) != std::string::npos) return true;
    return false;
}

bool NomeRegistradoNoConsole(const std::string& nome, bool& arvoreValida) {
    const std::string busca = Minusculas(nome);
    EscritaLock lock;
    arvoreValida = g_arvoreDeComandosValida;
    for (const std::string& comando : g_comandos) {
        if (Minusculas(comando) == busca) return true;
    }
    return false;
}

void MostrarAjudaWarOne() {
    Console_Linha(COR_COMANDO, "warone help");
    Console_Linha(COR_NORMAL, T("Ajuda local do Console WarOne"));
    Console_Linha(COR_NORMAL, T("Digite ?texto para pesquisar nomes de CVars e comandos nativos do IConsole."));
    Console_Linha(COR_NORMAL, T("Digite nome ? para pedir a ajuda nativa desse CVar ou comando."));
    Console_Linha(COR_NORMAL, T("A aba Variáveis lista todas as CVars; Árvore do console lista os nomes registrados."));
    Console_Linha(COR_NORMAL, T("A aba Cheats reúne as ações descritas e as CVars marcadas CHEAT."));
    Console_Linha(COR_NORMAL, T("Comandos administrativos do servidor: /remote help."));
}

void MostrarPesquisaNativa(const std::string& consultaBruta) {
    const std::string consulta = Minusculas(Aparar(consultaBruta));
    std::vector<Variavel> variaveis;
    std::vector<std::string> comandos;
    Motor_Listas(variaveis, comandos);
    Console_Linha(COR_COMANDO, "?%s", consulta.c_str());
    if (consulta.empty()) {
        Console_Linha(COR_NORMAL, T("Pesquisa nativa do WarOne"));
        Console_Linha(COR_NORMAL, T("Uso: ?texto. Exemplo: ?hack, ?help ou ?camera."));
        Console_Linha(COR_NORMAL, T("A aba Variáveis e a Árvore do console contêm a lista completa desta sessão."));
        Console_Linha(COR_NORMAL, T("Para a ajuda do WarOne, digite warone help."));
        return;
    }
    if (variaveis.empty() && comandos.empty()) {
        Console_Linha(COR_AVISO, T("A lista do IConsole ainda não foi carregada."));
        Motor_PedirLista();
        return;
    }

    Console_Linha(COR_NORMAL, T("Resultados nativos do IConsole; os nomes sem dica não têm efeito presumido:"));
    constexpr std::size_t LIMITE_RESULTADOS = 160;
    std::size_t total = 0, mostrados = 0;
    std::unordered_set<std::string> nomesCVar;
    nomesCVar.reserve(variaveis.size());
    for (const Variavel& variavel : variaveis) {
        nomesCVar.insert(variavel.busca);
        if (variavel.busca.find(consulta) == std::string::npos) continue;
        ++total;
        if (mostrados >= LIMITE_RESULTADOS) continue;
        std::string valor;
        Motor_Valor(variavel, valor, nullptr);
        Console_Linha(variavel.protegida ? COR_AVISO : COR_NORMAL, "CVar %s = %s%s", variavel.nome.c_str(), valor.c_str(),
                      variavel.protegida ? T("   (protegida pelo jogo)") : "");
        ++mostrados;
    }
    for (const std::string& comando : comandos) {
        if (Minusculas(comando).find(consulta) == std::string::npos) continue;
        if (nomesCVar.find(Minusculas(comando)) != nomesCVar.end()) continue;
        ++total;
        if (mostrados >= LIMITE_RESULTADOS) continue;
        Console_Linha(COR_NORMAL, "Comando %s", comando.c_str());
        ++mostrados;
    }
    if (!total) {
        Console_Linha(COR_AVISO, T("Nenhum CVar ou comando contém esse texto nesta sessão."));
    } else if (total > mostrados) {
        Console_Linha(COR_AVISO, T("Mostrei %d de %d resultados; a Árvore do console mantém a lista completa."), (int)mostrados, (int)total);
    } else {
        Console_Linha(COR_NORMAL, T("%d resultado(s). Use a Árvore do console para selecionar e executar comandos nativos."), (int)total);
    }
}

void MostrarSaidaNativa(const std::vector<std::string>& saidas) {
    std::size_t total = 0;
    for (const std::string& texto : saidas) {
        for (const std::string& linha : SepararLinhas(texto.c_str())) {
            if (linha.empty()) continue;
            Console_Linha(COR_RESPOSTA, "%s", linha.c_str());
            ++total;
        }
    }
    if (!total) Console_Linha(COR_AVISO, T("A IConsole não retornou texto para este comando."));
}

void ProcessarLinha(const std::string& entrada) {
    if (entrada == "\x01missoes") {
        const DWORD limite = GetTickCount() + 3000;
        g_missoesEmSilencioAte.store(limite);
        if (!EnviarChat("/remote funmap")) g_missoesEmSilencioAte.store(0);
        return;
    }
    if (entrada.compare(0, sizeof(PREFIXO_PEDIDO_CHANCES) - 1, PREFIXO_PEDIDO_CHANCES) == 0) {
        const std::string pedido = Aparar(entrada.substr(sizeof(PREFIXO_PEDIDO_CHANCES) - 1));
        const std::size_t separador = pedido.find('|');
        const std::string caixa = separador == std::string::npos ? std::string() : pedido.substr(0, separador);
        const std::string token = separador == std::string::npos ? std::string() : pedido.substr(separador + 1);
        if (caixa.empty() || !TokenDeConsultaValido(token)) return;
        AcquireSRWLockExclusive(&g_lockChances);
        const bool atual = token == g_pedidoChances.token && caixa == g_pedidoChances.caixa && g_pedidoChances.estado == CHANCES_NA_FILA;
        if (atual) {
            g_pedidoChances.estado = CHANCES_AGUARDANDO;
            g_pedidoChances.iniciadoEm = GetTickCount();
        }
        ReleaseSRWLockExclusive(&g_lockChances);
        if (!atual) return;
        if (!EnviarChat("/remote chances " + caixa + " w1id=" + token)) {
            AcquireSRWLockExclusive(&g_lockChances);
            if (token == g_pedidoChances.token) g_pedidoChances.estado = CHANCES_FALHA;
            ReleaseSRWLockExclusive(&g_lockChances);
        }
        return;
    }
    const std::string linha = Aparar(entrada);
    if (linha.empty()) return;
    const std::string minuscula = Minusculas(linha);
    if (linha[0] == '?') {
        MostrarPesquisaNativa(linha.substr(1));
        return;
    }
    if (minuscula == "warone" || minuscula == "warone help" || minuscula == "ajuda-warone" || minuscula == "ajuda-console") {
        MostrarAjudaWarOne();
        return;
    }
    if (linha[0] == '/') {
        constexpr char prefixoRemote[] = "/remote ";
        if (linha.compare(0, sizeof(prefixoRemote) - 1, prefixoRemote) == 0) {
            const std::string restante = Aparar(linha.substr(sizeof(prefixoRemote) - 1));
            const std::size_t separador = restante.find(' ');
            const std::string nome = Minusculas(separador == std::string::npos ? restante : restante.substr(0, separador));
            if (nome == "chances" && PedidoChancesTokenAtivo()) {
                Console_Linha(COR_AVISO, T("Aguarde a consulta atual de chances terminar antes de pedir outra pelo Console."));
                Interface_NotificarToast(TOAST_FALHA_LOCAL, true);
                return;
            }
            if (EhAdmin(nome)) {
                EnviarChat("/remote " + NormalizarComandoAdmin(restante));
                return;
            }
        }
        EnviarChat(linha);
        return;
    }
    const std::size_t espaco = linha.find(' ');
    const std::string primeira = espaco == std::string::npos ? linha : linha.substr(0, espaco);
    const std::string resto = espaco == std::string::npos ? std::string() : Aparar(linha.substr(espaco + 1));
    if (Minusculas(primeira) == "cl_ds_command" && !resto.empty()) {
        const std::size_t separadorCVar = resto.find(' ');
        const std::string nomeCVarRemota = Minusculas(resto.substr(0, separadorCVar));
        const std::string argumentosCVar = separadorCVar == std::string::npos ? std::string() : Aparar(resto.substr(separadorCVar + 1));
        if (CVarRemotaPermitida(nomeCVarRemota) && !argumentosCVar.empty() && argumentosCVar != "?") {
            std::string valorRemoto;
            DWORD iniciouEm = 0, atualizadoEm = 0;
            const bool lido = Motor_EstadoCVarRemota(nomeCVarRemota, valorRemoto, iniciouEm, atualizadoEm);
            const bool leituraRecente = lido && iniciouEm && atualizadoEm && GetTickCount() - atualizadoEm <= 8000;
            if (Motor_MotivoEstadoRemoto() != 0 || !leituraRecente) {
                const char* mensagem = T("Não enviei: confirme uma sala e uma leitura recente do dedicado.");
                Console_Linha(COR_ERRO, "%s", mensagem);
                Interface_NotificarToast(TOAST_FALHA_LOCAL, true, false, mensagem);
                return;
            }
        }
    }
    if (Minusculas(primeira) == "cl_hack_recoil" && !resto.empty() && resto != "?") {
        char* fim = nullptr;
        const double valor = std::strtod(resto.c_str(), &fim);
        const bool somenteZero = fim != resto.c_str() && *fim == '\0' && std::isfinite(valor) && valor == 0.0;
        if (!somenteZero) {
            const char* mensagem = T("Recuo suspenso após o fechamento do jogo; somente o valor 0 é permitido.");
            Console_Linha(COR_ERRO, "%s", mensagem);
            Interface_NotificarToast(TOAST_RECUSADO, false, true, mensagem);
            return;
        }
    }
    std::string antes;
    unsigned flags = 0;
    TipoDeVariavel tipo = VAR_DESCONHECIDA;
    const bool existe = LerCVar(primeira.c_str(), antes, &flags, &tipo);
    bool arvoreValida = false;
    const bool comandoNativo = !existe && NomeRegistradoNoConsole(primeira, arvoreValida);
    if (!existe && !comandoNativo) {
        if (EhAdmin(Minusculas(primeira))) {
            EnviarLinhaAdmin(linha);
            return;
        }
        if (!arvoreValida) Console_Linha(COR_ERRO, T("A árvore de comandos do IConsole não está pronta; não enviei a linha."));
        else Console_Linha(COR_ERRO, T("O IConsole não registrou %s; não enviei a linha."), primeira.c_str());
        return;
    }
    if (existe && resto.empty()) {
        Console_Linha(COR_NORMAL, "%s = %s%s", primeira.c_str(), antes.c_str(), (flags & dev20::cvar_flag_cheat) ? T("   (protegida)") : "");
        return;
    }
    std::vector<std::string> saidasNativas;
    if (!ExecutarNoConsole(linha.c_str(), saidasNativas)) {
        Console_Linha(COR_ERRO, T("O jogo deu erro ao executar a linha."));
        Interface_NotificarToast(TOAST_FALHA_LOCAL, false);
        return;
    }
    if (!existe || resto == "?") {
        MostrarSaidaNativa(saidasNativas);
        return;
    }
    std::string depois;
    unsigned novasFlags = 0;
    TipoDeVariavel novoTipo = VAR_DESCONHECIDA;
    if (!LerCVar(primeira.c_str(), depois, &novasFlags, &novoTipo)) {
        Console_Linha(COR_OK, T("CVar processada pela IConsole do WarOne; não consegui reler o valor."));
        Interface_NotificarToast(TOAST_ENVIADO, false);
        return;
    }
    if (depois != antes) {
        Console_Linha(COR_OK, T("%s = %s   (era %s)"), primeira.c_str(), depois.c_str(), antes.c_str());
        Interface_NotificarToast(TOAST_SUCESSO, false, true, SubstituirTexto(T("CVar atualizada: %s"), primeira));
    } else if (resto == antes || (tipo != VAR_TEXTO && std::strtod(resto.c_str(), nullptr) == std::strtod(antes.c_str(), nullptr))) {
        Console_Linha(COR_NORMAL, T("%s já estava em %s."), primeira.c_str(), depois.c_str());
        Interface_NotificarToast(TOAST_SUCESSO, false, true, SubstituirTexto(T("CVar já estava no valor pedido: %s"), primeira));
    } else if (novasFlags & dev20::cvar_flag_cheat) {
        Console_Linha(COR_AVISO, T("%s continua em %s. É variável protegida: o jogo só deixa mudar em modo de desenvolvimento."), primeira.c_str(), depois.c_str());
        Interface_NotificarToast(TOAST_RECUSADO, false, true, SubstituirTexto(T("Protegida pelo jogo: %s"), primeira));
    } else {
        Console_Linha(COR_AVISO, T("%s continua em %s. O jogo não aceitou o valor pedido."), primeira.c_str(), depois.c_str());
        Interface_NotificarToast(TOAST_RECUSADO, false, true, SubstituirTexto(T("O jogo não aceitou: %s"), primeira));
    }
}

} // namespace

bool Motor_Reconhecido() {
    if (g_temConsole.load()) {
        void* consoleAtual = nullptr;
        if (!ResolverConsole(consoleAtual)) {
            g_temConsole.store(false);
            g_temChat.store(false);
            g_ultimaResolucaoAdmin.store(0);
            EscritaLock lock;
            g_estado = "jogo não reconhecido: esta DLL é para o cliente DEV20 1.22400.5519.45100";
            return false;
        }
        return true;
    }
    const DWORD agora = GetTickCount();
    const DWORD anterior = g_ultimaConferencia.load();
    if (anterior && agora - anterior < INTERVALO_CONFERENCIA) return false;
    g_ultimaConferencia.store(agora ? agora : 1);
    void* console = nullptr;
    if (!ResolverConsole(console)) {
        EscritaLock lock;
        g_estado = "jogo não reconhecido: esta DLL é para o cliente DEV20 1.22400.5519.45100";
        return false;
    }
    {
        EscritaLock lock;
        g_temChat.store(false);
        g_ultimaResolucaoAdmin.store(0);
        g_estado = "jogo reconhecido: console do motor";
        g_temConsole.store(true);
    }
    Registrar("motor-dev20: %s", g_estado.c_str());
    Motor_PedirLista();
    return true;
}

bool Motor_GameBuildValido() {
    HMODULE jogo = GetModuleHandleW(nullptr);
    return ConferirModulo(jogo, g_gameCache, dev20::game_image_size, dev20::game_sha256);
}

const char* Motor_Estado() { return g_estado.c_str(); }

void Motor_DefinirJanela(HWND janela) { g_janela = janela; }

bool Motor_Enfileirar(const std::string& linha) {
    if (linha.size() > MAX_LINHA) {
        Console_Linha(COR_ERRO, T("A linha passou do limite de 4096 caracteres."));
        return false;
    }
    HWND janela = nullptr;
    bool cheia = false;
    {
        EscritaLock lock;
        if (g_fila.size() >= 256) {
            cheia = true;
        } else {
            g_fila.push_back(linha);
            janela = g_janela;
        }
    }
    if (cheia) { Console_Linha(COR_ERRO, T("A fila do console está cheia.")); return false; }
    if (janela) Motor_AcordarJanela(janela);
    return true;
}

void Motor_PedirLista() {
    HWND janela = nullptr;
    {
        EscritaLock lock;
        g_listaPedida = true;
        janela = g_janela;
    }
    if (janela) Motor_AcordarJanela(janela);
}

void Motor_ProcessarFila() {
    std::deque<std::string> linhas;
    bool listar = false;
    {
        EscritaLock lock;
        linhas.swap(g_fila);
        listar = g_listaPedida;
        g_listaPedida = false;
    }
    if (!Motor_Reconhecido()) {
        if (!linhas.empty()) Console_Linha(COR_ERRO, T("Não executei: %s."), Tr(Motor_Estado()).c_str());
        return;
    }
    if (listar || Motor_VersaoDasListas() == 0) {
        if (!ListarVariaveis()) Console_Linha(COR_ERRO, T("Não consegui ler a lista de variáveis do jogo."));
    }
    for (const auto& linha : linhas) ProcessarLinha(linha);
}

void Motor_Quadro() {
    // Detecta a IConsole sem enumerar; Motor_Reconhecido agenda a leitura inicial na janela do jogo.
    if (!g_temConsole.load()) Motor_Reconhecido();
    const DWORD agora = GetTickCount();
    const DWORD ultimaSondagem = g_ultimaSondagemAdmin.load();
    if (g_temConsole.load() && (!ultimaSondagem || agora - ultimaSondagem >= 2000)) {
        g_ultimaSondagemAdmin.store(agora ? agora : 1);
        Motor_ChatPronto();
    }
    const DWORD prontoEm = g_adminProntoEm.load();
    if (prontoEm && agora - prontoEm >= 3000 && !g_listaAposAdminPedida.exchange(true)) {
        Motor_PedirLista();
    }
    for (const PedidoAdminExpirado& pedido : ExpirarPedidosAdmin(GetTickCount())) {
        if (pedido.silencioso) continue;
        Console_Linha(COR_AVISO, T("Sem resposta do servidor em 15 segundos. Confira a conexão e o registro do Masterserver."));
        Registrar("motor-dev20: timeout admin_cmd %s", pedido.comando.c_str());
        Interface_NotificarToast(TOAST_SEM_RESPOSTA, true);
    }
    std::string caixaExpirada;
    AcquireSRWLockExclusive(&g_lockChances);
    if ((g_pedidoChances.estado == CHANCES_AGUARDANDO || g_pedidoChances.estado == CHANCES_RECEBENDO) &&
        GetTickCount() - g_pedidoChances.iniciadoEm >= PRAZO_CHANCES) {
        g_pedidoChances.estado = CHANCES_EXPIRADA;
        caixaExpirada = g_pedidoChances.caixa;
    }
    ReleaseSRWLockExclusive(&g_lockChances);
    if (!caixaExpirada.empty()) {
        Console_Linha(COR_AVISO, T("A consulta de chances de %s expirou antes de receber todos os dados."), caixaExpirada.c_str());
        Interface_NotificarToast(TOAST_SEM_RESPOSTA, true);
    }
}

int Motor_ContarProtegidas() {
    int total = 0;
    EscritaLock lock;
    for (const auto& v : g_variaveis) if (v.protegida) ++total;
    return total;
}

bool Motor_ChatPronto() {
    const DWORD agora = GetTickCount();
    const DWORD ultima = g_ultimaResolucaoAdmin.load();
    if (ultima && agora - ultima < INTERVALO_RESOLUCAO_ADMIN) return g_temChat.load();
    g_ultimaResolucaoAdmin.store(agora ? agora : 1);
    void* handler = nullptr;
    HMODULE crygame = nullptr;
    int falha = ADMIN_OK;
    const bool pronto = ResolverAdmin(handler, crygame, &falha) && handler != nullptr;
    const bool antes = g_temChat.exchange(pronto);
    if (pronto && (!antes || !g_adminProntoEm.load())) {
        g_adminProntoEm.store(agora ? agora : 1);
        g_listaAposAdminPedida.store(false);
    } else if (!pronto) {
        g_adminProntoEm.store(0);
        g_listaAposAdminPedida.store(false);
    }
    const int estado = pronto ? ADMIN_OK : falha;
    if (g_falhaAdminLogada.exchange(estado) != estado) {
        Registrar("motor-dev20: admin_cmd %s%s", pronto ? "pronto" : "indisponivel, ", pronto ? "" : NomeFalhaAdmin(falha));
    }
    return pronto;
}

bool Motor_PedirInventarioDaSessao() {
    if (!Motor_ChatPronto() || g_listaAposAdminPedida.exchange(true)) return false;
    Motor_PedirLista();
    return true;
}

bool Motor_PedirEstadosCVarRemotas(const std::vector<std::string>& nomes) {
    if (nomes.empty() || !Motor_ChatPronto() || ExistePedidoAdmin("estado")) return false;
    const DWORD agora = GetTickCount();
    const DWORD ultima = g_ultimaConsultaCVarRemota.load();
    if (ultima && agora - ultima < 4000) return false;

    std::vector<std::string> unicos;
    unicos.reserve(nomes.size());
    for (const std::string& entrada : nomes) {
        const std::string nome = Minusculas(Aparar(entrada));
        if (CVarRemotaPermitida(nome) && std::find(unicos.begin(), unicos.end(), nome) == unicos.end()) {
            unicos.push_back(nome);
            if (unicos.size() >= 16) break;
        }
    }
    if (unicos.empty()) return false;

    std::string comando = "/remote estado ";
    for (std::size_t i = 0; i < unicos.size(); ++i) {
        if (i) comando += ",";
        comando += unicos[i];
    }
    const DWORD inicio = agora ? agora : 1;
    g_inicioConsultaCVarRemota.store(inicio);
    if (!EnviarChat(comando, true)) {
        g_inicioConsultaCVarRemota.store(0);
        return false;
    }
    g_ultimaConsultaCVarRemota.store(inicio);
    return true;
}

bool Motor_EstadoCVarRemota(const std::string& nome, std::string& valor, DWORD& iniciouEm, DWORD& atualizadoEm) {
    valor.clear();
    iniciouEm = 0;
    atualizadoEm = 0;
    const std::string chave = Minusculas(Aparar(nome));
    if (!CVarRemotaPermitida(chave)) return false;
    AcquireSRWLockShared(&g_lockCVarRemota);
    const auto achado = g_cvarsRemotas.find(chave);
    if (achado != g_cvarsRemotas.end()) {
        valor = achado->second.valor;
        iniciouEm = achado->second.iniciouEm;
        atualizadoEm = achado->second.consultadoEm;
        const bool conhecido = achado->second.conhecido;
        ReleaseSRWLockShared(&g_lockCVarRemota);
        return conhecido;
    }
    ReleaseSRWLockShared(&g_lockCVarRemota);
    return false;
}

int Motor_MotivoEstadoRemoto() { return g_motivoEstadoRemoto.load(); }

unsigned Motor_Listas(std::vector<Variavel>& variaveis, std::vector<std::string>& comandos) {
    EscritaLock lock;
    variaveis = g_variaveis;
    comandos = g_comandos;
    return g_versaoDaLista;
}

unsigned Motor_VersaoDasListas() {
    EscritaLock lock;
    return g_versaoDaLista;
}

bool Motor_CVarsEnumCompleta() {
    EscritaLock lock;
    return g_listaCVarsCompleta;
}

bool Motor_ArvoreComandosCompleta() {
    EscritaLock lock;
    return g_arvoreDeComandosValida;
}

bool Motor_Valor(const Variavel& variavel, std::string& texto, double* numero) {
    unsigned flags = 0;
    TipoDeVariavel tipo = VAR_DESCONHECIDA;
    if (!LerCVar(variavel.nome.c_str(), texto, &flags, &tipo)) return false;
    if (numero) {
        char* fim = nullptr;
        const double valor = std::strtod(texto.c_str(), &fim);
        *numero = fim != texto.c_str() && *fim == '\0' && std::isfinite(valor) ? valor : 0.0;
    }
    return true;
}

bool Motor_Achar(const std::string& nome, Variavel& variavel) {
    const std::string busca = Minusculas(nome);
    EscritaLock lock;
    for (const auto& item : g_variaveis) {
        if (item.busca == busca) { variavel = item; return true; }
    }
    return false;
}

unsigned Motor_Missoes(std::vector<Opcao>& missoes) {
    EscritaLock lock;
    missoes = g_missoes;
    return g_versaoDasMissoes;
}

unsigned Motor_VersaoDasMissoes() {
    EscritaLock lock;
    return g_versaoDasMissoes;
}

void Motor_PedirMissoes() { Motor_Enfileirar("\x01missoes"); }

bool Motor_PedirChances(const std::string& caixa) {
    const std::string nome = Aparar(caixa);
    if (nome.empty() || nome.size() > 128 || !std::all_of(nome.begin(), nome.end(), [](unsigned char c) {
            return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '.';
        })) return false;
    const std::uint64_t sequencia = g_proximoTokenChances.fetch_add(1);
    const std::string token = "w1-" + std::to_string(GetTickCount64()) + "-" + std::to_string(sequencia);
    AcquireSRWLockExclusive(&g_lockChances);
    g_pedidoChances = PedidoChancesInterno{};
    g_pedidoChances.token = token;
    g_pedidoChances.caixa = nome;
    g_pedidoChances.estado = CHANCES_NA_FILA;
    ReleaseSRWLockExclusive(&g_lockChances);
    if (Motor_Enfileirar(std::string(PREFIXO_PEDIDO_CHANCES) + nome + "|" + token)) return true;
    AcquireSRWLockExclusive(&g_lockChances);
    if (g_pedidoChances.token == token) g_pedidoChances.estado = CHANCES_FALHA;
    ReleaseSRWLockExclusive(&g_lockChances);
    return false;
}

void Motor_ProgressoChances(ProgressoChances& progresso) {
    AcquireSRWLockShared(&g_lockChances);
    progresso.estado = g_pedidoChances.estado;
    progresso.caixa = g_pedidoChances.caixa;
    progresso.recebidas = g_pedidoChances.recebendo.premios.size();
    progresso.esperadas = g_pedidoChances.esperadas;
    ReleaseSRWLockShared(&g_lockChances);
}

unsigned Motor_VersaoDasChances() {
    AcquireSRWLockShared(&g_lockChances);
    const unsigned versao = g_versaoDasChances;
    ReleaseSRWLockShared(&g_lockChances);
    return versao;
}

void Motor_Chances(ChancesDaCaixa& chances) {
    AcquireSRWLockShared(&g_lockChances);
    chances = g_chances;
    ReleaseSRWLockShared(&g_lockChances);
}

unsigned long long Motor_RespostaAdmin(std::string& comando, std::string& resultado) {
    AcquireSRWLockShared(&g_lockRespostaAdmin);
    comando = g_ultimoComandoRespostaAdmin;
    resultado = g_ultimoResultadoRespostaAdmin;
    const unsigned long long versao = g_versaoRespostaAdmin;
    ReleaseSRWLockShared(&g_lockRespostaAdmin);
    return versao;
}
