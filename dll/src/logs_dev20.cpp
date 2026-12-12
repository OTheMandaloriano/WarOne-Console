#include "logs_dev20.h"

#include "comum.h"

#include <array>
#include <chrono>
#include <cstring>
#include <string>

namespace {

constexpr std::size_t kCapacidade = 2048;
constexpr std::size_t kMaxLinha = TAMANHO_LINHA_LOG_JOGO;
constexpr DWORD kMaxBytesPorAtualizacao = 64 * 1024;
constexpr std::uint64_t kHistoricoInicialBytes = 256ull * 1024ull;
constexpr auto kIntervaloAtualizacao = std::chrono::milliseconds(250);

std::array<LogJogoLinha, kCapacidade> g_linhas{};
SRWLOCK g_travaLinhas = SRWLOCK_INIT;
std::size_t g_inicio = 0;
std::size_t g_quantidade = 0;
std::uint64_t g_sequencia = 0;

std::string g_caminho;
bool g_iniciado = false;
bool g_temIdentidade = false;
BY_HANDLE_FILE_INFORMATION g_identidade{};
std::uint64_t g_deslocamento = 0;
std::chrono::steady_clock::time_point g_ultimaAtualizacao{};
char g_linha[kMaxLinha]{};
std::size_t g_tamanhoLinha = 0;
bool g_descartandoLinhaInicial = false;
bool g_linhaLonga = false;
SRWLOCK g_travaLeitor = SRWLOCK_INIT;

bool MesmaIdentidade(const BY_HANDLE_FILE_INFORMATION& a, const BY_HANDLE_FILE_INFORMATION& b) {
    return a.dwVolumeSerialNumber == b.dwVolumeSerialNumber &&
        a.nFileIndexHigh == b.nFileIndexHigh && a.nFileIndexLow == b.nFileIndexLow;
}

HANDLE AbrirLog(const std::string& caminho, BY_HANDLE_FILE_INFORMATION* identidade) {
    HANDLE arquivo = CreateFileA(caminho.c_str(), GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (arquivo == INVALID_HANDLE_VALUE) {
        return INVALID_HANDLE_VALUE;
    }
    if (!GetFileInformationByHandle(arquivo, identidade)) {
        CloseHandle(arquivo);
        return INVALID_HANDLE_VALUE;
    }
    return arquivo;
}

bool Posicionar(HANDLE arquivo, std::uint64_t deslocamento) {
    LARGE_INTEGER posicao{};
    posicao.QuadPart = static_cast<LONGLONG>(deslocamento);
    return SetFilePointerEx(arquivo, posicao, nullptr, FILE_BEGIN) != FALSE;
}

std::string CaminhoDoLog() {
    const std::string relativo = PastaDoModulo() + "..\\Game.log";
    char absoluto[MAX_PATH]{};
    const DWORD tamanho = GetFullPathNameA(relativo.c_str(), MAX_PATH, absoluto, nullptr);
    if (tamanho == 0 || tamanho >= MAX_PATH) {
        return {};
    }
    return absoluto;
}

bool Contem(const char* texto, const char* trecho) {
    return std::strstr(texto, trecho) != nullptr;
}

LogJogoNivel NivelDaLinha(const char* texto) {
    char minuscula[kMaxLinha]{};
    std::size_t i = 0;
    for (; i + 1 < sizeof(minuscula) && texto[i]; ++i) {
        const unsigned char c = static_cast<unsigned char>(texto[i]);
        minuscula[i] = (c >= 'A' && c <= 'Z') ? static_cast<char>(c + ('a' - 'A')) : static_cast<char>(c);
    }
    minuscula[i] = '\0';

    if (Contem(minuscula, "fatal") || Contem(minuscula, "critical") ||
        Contem(minuscula, "[error]") || Contem(minuscula, "<error>") ||
        Contem(minuscula, "error:") || Contem(minuscula, "error ")) {
        return LogJogoNivel::Erro;
    }
    if (Contem(minuscula, "[warning]") || Contem(minuscula, "warning:") ||
        Contem(minuscula, "cheat:") ||
        Contem(minuscula, "[warn]") || Contem(minuscula, "warn:")) {
        return LogJogoNivel::Aviso;
    }
    if (Contem(minuscula, "[debug]") || Contem(minuscula, "[trace]") ||
        Contem(minuscula, "debug:") || Contem(minuscula, "trace:")) {
        return LogJogoNivel::Depuracao;
    }
    return LogJogoNivel::Informacao;
}

void OcultarConteudoSensivel(char* texto) {
    char minuscula[kMaxLinha]{};
    std::size_t tamanho = 0;
    for (; tamanho + 1 < sizeof(minuscula) && texto[tamanho]; ++tamanho) {
        const unsigned char c = static_cast<unsigned char>(texto[tamanho]);
        minuscula[tamanho] = (c >= 'A' && c <= 'Z') ? static_cast<char>(c + ('a' - 'A')) : static_cast<char>(c);
    }
    minuscula[tamanho] = '\0';

    static const char* const chaves[] = {
        "refresh_token", "access_token", "session_token", "authorization",
        "client_secret", "private_key", "password", "passwd", "credential",
        "api_key", "apikey", "cookie", "secret", "bearer ", "token",
        "session_id", "sessionid"
    };
    std::size_t primeiro = tamanho;
    for (const char* chave : chaves) {
        const char* achado = std::strstr(minuscula, chave);
        if (achado) {
            const std::size_t posicao = static_cast<std::size_t>(achado - minuscula);
            if (posicao < primeiro) {
                primeiro = posicao;
            }
        }
    }
    if (primeiro < tamanho) {
        static const char substituto[] = "[conteudo sensivel ocultado]";
        constexpr std::size_t n = sizeof(substituto) - 1;
        const std::size_t prefixo = primeiro;
        const std::size_t copia = (prefixo + n < kMaxLinha) ? n : kMaxLinha - prefixo - 1;
        std::memcpy(texto + prefixo, substituto, copia);
        texto[prefixo + copia] = '\0';
    }
}

void InserirLinha(char* texto, bool longa, LogJogoOrigem origem) {
    if (!texto[0]) {
        return;
    }
    if (longa) {
        static const char marcador[] = " [linha longa truncada]";
        constexpr std::size_t marcadorTamanho = sizeof(marcador) - 1;
        const std::size_t tamanho = std::strlen(texto);
        const std::size_t inicio = (tamanho + marcadorTamanho < kMaxLinha) ? tamanho : kMaxLinha - marcadorTamanho - 1;
        std::memcpy(texto + inicio, marcador, marcadorTamanho + 1);
    }

    OcultarConteudoSensivel(texto);
    const LogJogoNivel nivel = NivelDaLinha(texto);
    AcquireSRWLockExclusive(&g_travaLinhas);
    const std::size_t posicao = (g_inicio + g_quantidade) % kCapacidade;
    LogJogoLinha& destino = g_linhas[posicao];
    destino.sequencia = ++g_sequencia;
    destino.nivel = nivel;
    destino.origem = origem;
    const std::size_t tamanho = std::strlen(texto);
    std::memcpy(destino.texto, texto, tamanho + 1);
    if (tamanho + 1 < kMaxLinha) {
        std::memset(destino.texto + tamanho + 1, 0, kMaxLinha - tamanho - 1);
    }
    if (g_quantidade < kCapacidade) {
        ++g_quantidade;
    } else {
        g_inicio = (g_inicio + 1) % kCapacidade;
    }
    ReleaseSRWLockExclusive(&g_travaLinhas);
}

void LimparLinhaParcial(bool descartarAteProximaQuebra) {
    g_tamanhoLinha = 0;
    g_linhaLonga = false;
    g_descartandoLinhaInicial = descartarAteProximaQuebra;
    std::memset(g_linha, 0, sizeof(g_linha));
}

void FinalizarLinha() {
    if (g_descartandoLinhaInicial) {
        LimparLinhaParcial(false);
        return;
    }
    g_linha[g_tamanhoLinha] = '\0';
    InserirLinha(g_linha, g_linhaLonga, LogJogoOrigem::Arquivo);
    LimparLinhaParcial(false);
}

void ConsumirBytes(const char* bytes, DWORD quantidade) {
    for (DWORD i = 0; i < quantidade; ++i) {
        const char c = bytes[i];
        if (g_descartandoLinhaInicial) {
            if (c == '\n') {
                LimparLinhaParcial(false);
            }
            continue;
        }
        if (c == '\n') {
            FinalizarLinha();
        } else if (c != '\r' && c != '\0') {
            if (g_tamanhoLinha + 1 < kMaxLinha) {
                g_linha[g_tamanhoLinha++] = c;
            } else {
                g_linhaLonga = true;
            }
        }
    }
}

void PrepararNaPosicaoAtual(HANDLE arquivo, std::uint64_t tamanho) {
    g_deslocamento = tamanho;
    LimparLinhaParcial(tamanho != 0);
    if (tamanho == 0 || !Posicionar(arquivo, tamanho - 1)) {
        return;
    }

    char ultimoByte = 0;
    DWORD lidos = 0;
    if (ReadFile(arquivo, &ultimoByte, 1, &lidos, nullptr) && lidos == 1 && ultimoByte == '\n') {
        g_descartandoLinhaInicial = false;
    }
    // Se a última linha já estava aberta (ou a leitura do byte falhou), descarta só esse fragmento.
}

void PrepararCaudaInicial(HANDLE arquivo, std::uint64_t tamanho) {
    g_deslocamento = tamanho > kHistoricoInicialBytes ? tamanho - kHistoricoInicialBytes : 0;
    LimparLinhaParcial(false);
    if (g_deslocamento == 0 || !Posicionar(arquivo, g_deslocamento - 1)) {
        return;
    }

    // Se o limite caiu no meio de uma linha, descarta só esse fragmento inicial.
    g_descartandoLinhaInicial = true;
    char byteAnterior = 0;
    DWORD lidos = 0;
    if (ReadFile(arquivo, &byteAnterior, 1, &lidos, nullptr) && lidos == 1 && byteAnterior == '\n') {
        g_descartandoLinhaInicial = false;
    }
}

} // namespace

void LogsJogo_Iniciar() {
    AcquireSRWLockExclusive(&g_travaLeitor);
    if (g_iniciado) {
        ReleaseSRWLockExclusive(&g_travaLeitor);
        return;
    }
    g_caminho = CaminhoDoLog();
    g_iniciado = true;
    const auto agora = std::chrono::steady_clock::now();
    g_ultimaAtualizacao = agora - kIntervaloAtualizacao;

    if (!g_caminho.empty()) {
        BY_HANDLE_FILE_INFORMATION identidade{};
        HANDLE arquivo = AbrirLog(g_caminho, &identidade);
        if (arquivo != INVALID_HANDLE_VALUE) {
            LARGE_INTEGER tamanho{};
            if (GetFileSizeEx(arquivo, &tamanho) && tamanho.QuadPart >= 0) {
                g_identidade = identidade;
                g_temIdentidade = true;
                PrepararCaudaInicial(arquivo, static_cast<std::uint64_t>(tamanho.QuadPart));
            }
            CloseHandle(arquivo);
        }
    }
    ReleaseSRWLockExclusive(&g_travaLeitor);
}

void LogsJogo_Atualizar() {
    AcquireSRWLockExclusive(&g_travaLeitor);
    if (!g_iniciado) {
        ReleaseSRWLockExclusive(&g_travaLeitor);
        return;
    }

    const auto agora = std::chrono::steady_clock::now();
    if (agora - g_ultimaAtualizacao < kIntervaloAtualizacao) {
        ReleaseSRWLockExclusive(&g_travaLeitor);
        return;
    }
    g_ultimaAtualizacao = agora;
    if (g_caminho.empty()) {
        ReleaseSRWLockExclusive(&g_travaLeitor);
        return;
    }

    BY_HANDLE_FILE_INFORMATION identidade{};
    HANDLE arquivo = AbrirLog(g_caminho, &identidade);
    if (arquivo == INVALID_HANDLE_VALUE) {
        ReleaseSRWLockExclusive(&g_travaLeitor);
        return;
    }

    LARGE_INTEGER tamanho{};
    if (!GetFileSizeEx(arquivo, &tamanho) || tamanho.QuadPart < 0) {
        CloseHandle(arquivo);
        ReleaseSRWLockExclusive(&g_travaLeitor);
        return;
    }
    const std::uint64_t tamanhoAtual = static_cast<std::uint64_t>(tamanho.QuadPart);

    if (!g_temIdentidade || !MesmaIdentidade(g_identidade, identidade)) {
        g_identidade = identidade;
        g_temIdentidade = true;
        PrepararNaPosicaoAtual(arquivo, tamanhoAtual);
        CloseHandle(arquivo);
        ReleaseSRWLockExclusive(&g_travaLeitor);
        return;
    }

    if (tamanhoAtual < g_deslocamento) {
        // Truncamento: retoma no EOF atual para não despejar conteúdo já existente.
        PrepararNaPosicaoAtual(arquivo, tamanhoAtual);
        CloseHandle(arquivo);
        ReleaseSRWLockExclusive(&g_travaLeitor);
        return;
    }
    if (tamanhoAtual == g_deslocamento || !Posicionar(arquivo, g_deslocamento)) {
        CloseHandle(arquivo);
        ReleaseSRWLockExclusive(&g_travaLeitor);
        return;
    }

    char bloco[4096];
    DWORD totalLido = 0;
    while (totalLido < kMaxBytesPorAtualizacao) {
        const DWORD pedido = (kMaxBytesPorAtualizacao - totalLido < sizeof(bloco))
            ? (kMaxBytesPorAtualizacao - totalLido) : static_cast<DWORD>(sizeof(bloco));
        DWORD lidos = 0;
        if (!ReadFile(arquivo, bloco, pedido, &lidos, nullptr) || lidos == 0) {
            break;
        }
        totalLido += lidos;
        g_deslocamento += lidos;
        ConsumirBytes(bloco, lidos);
    }
    CloseHandle(arquivo);
    ReleaseSRWLockExclusive(&g_travaLeitor);
}

std::uint64_t LogsJogo_Copiar(LogJogoNivel nivelMinimo, std::vector<LogJogoLinha>& destino) {
    destino.clear();
    try {
        if (destino.capacity() < kCapacidade) {
            destino.reserve(kCapacidade);
        }
    } catch (...) {
        return 0;
    }

    AcquireSRWLockShared(&g_travaLinhas);
    const int minimo = static_cast<int>(nivelMinimo);
    const std::uint64_t maisRecente = g_sequencia;
    for (std::size_t i = 0; i < g_quantidade; ++i) {
        const LogJogoLinha& linha = g_linhas[(g_inicio + i) % kCapacidade];
        if (static_cast<int>(linha.nivel) >= minimo) {
            destino.push_back(linha);
        }
    }
    ReleaseSRWLockShared(&g_travaLinhas);
    return maisRecente;
}

std::uint64_t LogsJogo_SequenciaAtual() {
    AcquireSRWLockShared(&g_travaLinhas);
    const std::uint64_t sequencia = g_sequencia;
    ReleaseSRWLockShared(&g_travaLinhas);
    return sequencia;
}

void LogsJogo_AdicionarConsole(const char* texto) {
    if (!texto) return;
    char linha[kMaxLinha]{};
    std::size_t tamanho = 0;
    bool longa = false;
    for (std::size_t i = 0; i < 4096 && texto[i]; ++i) {
        const char c = texto[i];
        if (c == '\n') {
            linha[tamanho] = '\0';
            InserirLinha(linha, longa, LogJogoOrigem::ConsoleNativo);
            tamanho = 0;
            longa = false;
            linha[0] = '\0';
        } else if (c != '\r' && c != '\0') {
            if (tamanho + 1 < sizeof(linha)) {
                linha[tamanho++] = c;
            } else {
                longa = true;
            }
        }
    }
    if (tamanho || longa) {
        linha[tamanho] = '\0';
        InserirLinha(linha, longa, LogJogoOrigem::ConsoleNativo);
    }
}
