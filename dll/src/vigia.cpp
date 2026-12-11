// Vigia da memória do Windows e registro de falha.
//
// O vigia mede separadamente RAM física livre, margem de compromisso do Windows e espaço virtual do processo.
// A margem de compromisso pode acabar mesmo com RAM física disponível. O registro e o aviso mostram as duas
// métricas para não confundir o limite de commit com memória física. Nada aqui chama o Direct3D nem o motor.
#include "comum.h"

#define PSAPI_VERSION 2
#include <psapi.h>
#include <cstdio>
#include <cstring>

static const DWORD INTERVALO_DA_MEDIDA = 5000;          // de quanto em quanto tempo a memória é medida
static const DWORD DURACAO_DO_AVISO = 12000;            // quanto tempo o aviso fica na tela a cada vez
static const DWORD ESMAECER = 1200;
static const DWORD REPETIR_O_AVISO = 5 * 60 * 1000;     // com a memória ainda baixa, avisa de novo depois disso
static const DWORD REPETIR_NO_REGISTRO = 60 * 1000;
static const int ENDERECOS_BAIXO = 400, ENDERECOS_CRITICO = 150;    // MB livres no espaço de endereços do jogo
static const LONG FALHAS_ANOTADAS = 3;                  // linhas de falha por sessão, para o registro não inchar

static const char* const NOMES[] = { "boa", "BAIXA", "CRITICA" };

static bool g_ligado = false;
static LPTOP_LEVEL_EXCEPTION_FILTER g_filtroAnterior = nullptr;
static bool g_filtroPosto = false;
static volatile LONG g_dentroDoFiltro = 0;
static volatile LONG g_falhas = 0;
static DWORD g_ultimaMedida = 0, g_avisoDesde = 0, g_ultimoAviso = 0, g_ultimaLinha = 0;
static bool g_avisoNaTela = false;
static int g_estado = MEMORIA_BOA, g_motivo = 0;        // motivo: 0 = margem de commit, 1 = espaço virtual do Game
static int g_livresMb = 0, g_totalMb = 0, g_ramFisicaLivreMb = 0, g_ramFisicaTotalMb = 0;
static int g_doJogoMb = 0, g_enderecosMb = 0;
static int g_fingidaMb = -1;

static void Medir() {
    MEMORYSTATUSEX memoria;
    memoria.dwLength = sizeof(memoria);
    if (GlobalMemoryStatusEx(&memoria)) {
        g_ramFisicaLivreMb = (int)(memoria.ullAvailPhys >> 20);
        g_ramFisicaTotalMb = (int)(memoria.ullTotalPhys >> 20);
        g_livresMb = (int)(memoria.ullAvailPageFile >> 20);
        g_totalMb = (int)(memoria.ullTotalPageFile >> 20);
        g_enderecosMb = (int)(memoria.ullAvailVirtual >> 20);
    }
    PROCESS_MEMORY_COUNTERS contadores;
    contadores.cb = sizeof(contadores);
    if (GetProcessMemoryInfo(GetCurrentProcess(), &contadores, sizeof(contadores))) {
        g_doJogoMb = (int)(contadores.PagefileUsage >> 20);
    }
    if (g_fingidaMb >= 0) {
        g_livresMb = g_fingidaMb;
    }
}

static int Classificar(int* motivo) {
    *motivo = 0;
    int limite = g_config.avisoDeMemoria;
    if (limite <= 0) {
        return MEMORIA_BOA;
    }
    int estado = g_livresMb < limite / 3 ? MEMORIA_CRITICA : (g_livresMb < limite ? MEMORIA_BAIXA : MEMORIA_BOA);
    int doJogo = g_enderecosMb < ENDERECOS_CRITICO ? MEMORIA_CRITICA : (g_enderecosMb < ENDERECOS_BAIXO ? MEMORIA_BAIXA : MEMORIA_BOA);
    if (doJogo > estado) {
        estado = doJogo;
        *motivo = 1;
    }
    return estado;
}

static void Avaliar(DWORD agora) {
    Medir();
    int motivo = 0, estado = Classificar(&motivo);
    bool piorou = estado > g_estado;
    if (estado != g_estado || (estado != MEMORIA_BOA && agora - g_ultimaLinha >= REPETIR_NO_REGISTRO)) {
        Registrar("memoria: %s; compromisso livre %d/%d MB; RAM fisica livre %d/%d MB; Game commit %d MB; espaco virtual livre %d MB",
                  NOMES[estado], g_livresMb, g_totalMb, g_ramFisicaLivreMb, g_ramFisicaTotalMb, g_doJogoMb, g_enderecosMb);
        g_ultimaLinha = agora;
    }
    if (estado != MEMORIA_BOA && (piorou || agora - g_ultimoAviso >= REPETIR_O_AVISO)) {
        g_avisoDesde = agora;
        g_ultimoAviso = agora;
        g_avisoNaTela = true;
    }
    if (estado == MEMORIA_BOA) {
        g_avisoNaTela = false;
    }
    g_estado = estado;
    g_motivo = motivo;
}

// Só a exceção que ninguém tratou é anotada: é a que derruba o processo. O jogo levanta e trata várias exceções
// por conta própria ao abrir, e anotar todas gastaria a cota antes de uma queda de verdade.
static void Anotar(EXCEPTION_POINTERS* dados) {
    const EXCEPTION_RECORD* falha = dados ? dados->ExceptionRecord : nullptr;
    if (!falha || falha->ExceptionCode == EXCEPTION_STACK_OVERFLOW) {
        return;         // com a pilha estourada não há espaço seguro para montar a linha
    }
    if (InterlockedIncrement(&g_falhas) > FALHAS_ANOTADAS) {
        return;
    }
    DWORD codigo = falha->ExceptionCode;

    char modulo[MAX_PATH] = "?";
    const char* nome = modulo;
    DWORD_PTR deslocamento = (DWORD_PTR)falha->ExceptionAddress;
    HMODULE base = nullptr;
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCSTR)falha->ExceptionAddress, &base) && base) {
        if (GetModuleFileNameA(base, modulo, MAX_PATH)) {
            const char* barra = strrchr(modulo, '\\');
            nome = barra ? barra + 1 : modulo;          // só o nome do arquivo: o caminho traz a pasta do usuário
        }
        deslocamento -= (DWORD_PTR)base;
    }

    char acesso[64] = "";
    if (codigo == EXCEPTION_ACCESS_VIOLATION && falha->NumberParameters >= 2) {
        ULONG_PTR tipo = falha->ExceptionInformation[0];
        wsprintfA(acesso, " (%s de %08lX)", tipo == 0 ? "leitura" : (tipo == 1 ? "escrita" : "execucao"), (unsigned long)falha->ExceptionInformation[1]);
    }

    Medir();
    char linha[512];
    wsprintfA(linha, "falha: excecao %08lX%s em %s+%08lX; compromisso livre %d/%d MB; RAM fisica livre %d/%d MB; Game commit %d MB; espaco virtual livre %d MB",
              (unsigned long)codigo, acesso, nome, (unsigned long)deslocamento, g_livresMb, g_totalMb,
              g_ramFisicaLivreMb, g_ramFisicaTotalMb, g_doJogoMb, g_enderecosMb);
    Registro_Falha(linha);
}

// O filtro do processo para exceção não tratada. Anota e passa adiante para o filtro que estava antes (o do
// jogo), que decide o que acontece: o comportamento do jogo na queda continua o mesmo.
static LONG WINAPI AoCair(EXCEPTION_POINTERS* dados) {
    if (InterlockedExchange(&g_dentroDoFiltro, 1) != 0) {
        return EXCEPTION_CONTINUE_SEARCH;       // já estamos na cadeia: outro filtro nos chamou de volta
    }
    Anotar(dados);
    LPTOP_LEVEL_EXCEPTION_FILTER anterior = g_filtroAnterior;
    LONG resposta = anterior ? anterior(dados) : EXCEPTION_CONTINUE_SEARCH;
    InterlockedExchange(&g_dentroDoFiltro, 0);
    return resposta;
}

// O jogo põe o filtro dele depois; de tempos em tempos o nosso volta para a frente e guarda o que achou lá.
static void ArmarFiltro() {
    LPTOP_LEVEL_EXCEPTION_FILTER achado = SetUnhandledExceptionFilter(AoCair);
    if (achado != AoCair) {
        g_filtroAnterior = achado;
    }
    g_filtroPosto = true;
}

void Vigia_Iniciar() {
    if (g_ligado) {
        return;
    }
    g_ligado = true;
    Medir();
    Registrar("memoria: inicio; compromisso livre %d/%d MB; RAM fisica livre %d/%d MB; Game commit %d MB; espaco virtual livre %d MB; aviso de commit abaixo de %d MB",
              g_livresMb, g_totalMb, g_ramFisicaLivreMb, g_ramFisicaTotalMb, g_doJogoMb, g_enderecosMb, g_config.avisoDeMemoria);
    ArmarFiltro();
}

void Vigia_Encerrar() {
    if (g_filtroPosto) {
        // devolve o filtro que estava antes, se o nosso ainda é o da frente; se não é, deixa o que está lá
        LPTOP_LEVEL_EXCEPTION_FILTER achado = SetUnhandledExceptionFilter(g_filtroAnterior);
        if (achado != AoCair) {
            SetUnhandledExceptionFilter(achado);
        }
        g_filtroPosto = false;
    }
    g_ligado = false;
}

void Vigia_Quadro() {
    if (!g_ligado) {
        return;
    }
    DWORD agora = GetTickCount();
    if (g_ultimaMedida != 0 && agora - g_ultimaMedida < INTERVALO_DA_MEDIDA) {
        return;
    }
    g_ultimaMedida = agora ? agora : 1;
    Avaliar(agora);
    ArmarFiltro();
}

int Vigia_Estado() {
    return g_estado;
}

int Vigia_CompromissoLivreMb() {
    return g_livresMb;
}

int Vigia_RamFisicaLivreMb() {
    return g_ramFisicaLivreMb;
}

// O texto do aviso, para a tela. Devolve falso quando a memória está boa.
bool Vigia_Texto(char* texto, size_t tamanho) {
    if (g_estado == MEMORIA_BOA || tamanho == 0) {
        return false;
    }
    if (g_motivo == 1) {
        _snprintf_s(texto, tamanho, _TRUNCATE, T("O espaço virtual do Game está baixo (%d MB). RAM física livre: %d MB; Windows ainda pode reservar %d MB."),
                    g_enderecosMb, g_ramFisicaLivreMb, g_livresMb);
    } else if (g_livresMb >= 1000) {
        _snprintf_s(texto, tamanho, _TRUNCATE, T("O Windows está perto do limite de memória que pode reservar: %d,%d GB; RAM física livre: %d MB. Feche programas pesados."),
                    g_livresMb / 1000, (g_livresMb % 1000) / 100, g_ramFisicaLivreMb);
    } else {
        _snprintf_s(texto, tamanho, _TRUNCATE, T("O Windows está perto do limite de memória que pode reservar: %d MB; RAM física livre: %d MB. Feche programas pesados."),
                    g_livresMb, g_ramFisicaLivreMb);
    }
    return true;
}

// Há aviso para desenhar com o console fechado? A opacidade cai no fim, como a do aviso das teclas.
bool Vigia_AvisoNaTela(float* opacidade) {
    if (!g_avisoNaTela) {
        return false;
    }
    DWORD passado = GetTickCount() - g_avisoDesde;
    if (passado >= DURACAO_DO_AVISO) {
        g_avisoNaTela = false;
        return false;
    }
    if (opacidade) {
        *opacidade = DURACAO_DO_AVISO - passado < ESMAECER ? (DURACAO_DO_AVISO - passado) / (float)ESMAECER : 1.0f;
    }
    return true;
}

// Roteiro de teste: anota uma falha de mentira (leitura do endereço zero, dentro desta DLL), sem derrubar nada.
void Vigia_FingirFalha() {
    EXCEPTION_RECORD falha = {};
    falha.ExceptionCode = EXCEPTION_ACCESS_VIOLATION;
    falha.ExceptionAddress = (PVOID)&Vigia_FingirFalha;
    falha.NumberParameters = 2;
    EXCEPTION_POINTERS dados = { &falha, nullptr };
    Anotar(&dados);
}

// Roteiro de teste: finge a margem de compromisso livre do Windows (em MB); valor negativo desfaz.
void Vigia_Fingir(int compromissoLivreMb) {
    g_fingidaMb = compromissoLivreMb;
    if (g_ligado) {
        g_ultimaMedida = GetTickCount() ? GetTickCount() : 1;
        Avaliar(g_ultimaMedida);
    }
}
