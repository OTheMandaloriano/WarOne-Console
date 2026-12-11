// Conversa com o jogo: console do motor (variáveis e comandos) e comandos de administrador do chat.
//
// Tudo aqui vale para UMA build: o cliente de 2015 do Level Up Local 3 (1.11700.452.21500, Game.exe de 32 bits,
// carregado sempre no mesmo endereço). Antes de usar qualquer endereço a DLL confere se o que está lá é o que
// ela espera; se não for, o console abre do mesmo jeito e avisa que não reconheceu o jogo.
//
// O console do motor é chamado pela mesma função que os scripts do jogo usam para executar uma linha, com as
// mesmas regras: variável protegida (CHEAT) continua protegida. Os comandos de administrador passam pela função
// que o chat do jogo usa para o /remote, então quem decide se a conta pode é o servidor, como sempre.
//
// As chamadas ao jogo acontecem na linha de execução principal dele, dentro da bomba de mensagens da janela.
#include "comum.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

// ---- endereços desta build -------------------------------------------------------------------------------
static const uintptr_t END_AMBIENTE = 0x1867D30;        // ponteiro para a estrutura global do motor
static const uintptr_t DESL_CONSOLE = 0x30;
static const uintptr_t TABELA_DO_CONSOLE = 0x15B5550;
static const uintptr_t DESL_COMANDOS = 0x78, DESL_VARIAVEIS = 0xA8;
static const int POS_EXECUTAR = 0x80 / 4, POS_ACHAR_VARIAVEL = 0xF0 / 4;

static const uintptr_t END_JOGO = 0x181F9D0;            // ponteiro global do jogo
static const uintptr_t DESL_EXECUTOR = 0x1C8;           // executor dos comandos do chat (/local e /remote)
static const uintptr_t FN_CHAT = 0x602E80;              // bool Executar(const char* texto)
static const uintptr_t FN_RESULTADO = 0x602E00;         // void Resultado(const char* comando, const char* resultado)
static const uintptr_t DESL_RESULTADO = 0x50;           // onde o executor guarda o endereço da função acima
static const unsigned char ASSINATURA_CHAT[] = { 0x51, 0x56, 0x8B, 0x74, 0x24, 0x0C, 0x57, 0x56, 0x8B, 0xF9, 0xE8 };
static const unsigned char ASSINATURA_RESULTADO[] = { 0x51, 0x8B, 0x44, 0x24, 0x0C, 0x56, 0x57, 0x50, 0x8B, 0xF1 };

// Tabelas de funções dos tipos de variável desta build.
static const uintptr_t TAB_INTEIRO = 0x15B4F90, TAB_REAL = 0x15B5048, TAB_TEXTO = 0x15B53E0;
static const uintptr_t TAB_INTEIRO_REF = 0x15B50A0, TAB_REAL_REF = 0x15B50F8, TAB_TEXTO_REF = 0x15B5438;
static const uintptr_t TAB_GRUPO = 0x15D2CF0;
static const unsigned MARCA_PROTEGIDA = 0x2;            // VF_CHEAT

// As funções do jogo recebem o objeto em ECX e limpam os próprios argumentos da pilha; em C++ isso se
// escreve como __fastcall com um segundo argumento sem uso (EDX).
typedef void (__fastcall* FnExecutar)(void* console, void* semUso, const char* linha, int silencioso, int adiar);
typedef void* (__fastcall* FnAcharVariavel)(void* console, void* semUso, const char* nome);
typedef bool (__fastcall* FnChat)(void* executor, void* semUso, const char* texto);
typedef void (__fastcall* FnResultado)(void* executor, void* semUso, const char* comando, const char* resultado);

struct Trava {
    CRITICAL_SECTION secao;
    Trava() { InitializeCriticalSection(&secao); }
    void Entrar() { EnterCriticalSection(&secao); }
    void Sair() { LeaveCriticalSection(&secao); }
};
static Trava g_trava;

static HWND g_janela = nullptr;
static void* g_console = nullptr;
static bool g_temConsole = false, g_temChat = false;
static DWORD g_ultimaConferencia = 0;
static char g_estado[200] = "o jogo ainda não foi conferido";

static std::vector<std::string> g_fila;
static bool g_listaPedida = false;
static std::vector<Variavel> g_variaveis;
static std::vector<std::string> g_comandos;
static unsigned g_versaoDaLista = 0;

static bool g_esperandoResposta = false;
static DWORD g_esperandoDesde = 0;
static bool g_respostaAcompanhada = false;

static std::vector<Opcao> g_missoes;
static unsigned g_versaoDasMissoes = 0;

// ---- leitura protegida da memória ------------------------------------------------------------------------
static bool Legivel(uintptr_t endereco, size_t tamanho) {
    MEMORY_BASIC_INFORMATION info;
    if (!endereco || !VirtualQuery((void*)endereco, &info, sizeof(info))) {
        return false;
    }
    if (info.State != MEM_COMMIT || (info.Protect & (PAGE_NOACCESS | PAGE_GUARD))) {
        return false;
    }
    return (uintptr_t)info.BaseAddress + info.RegionSize >= endereco + tamanho;
}

static bool CopiarTexto(const char* origem, char* destino, size_t tamanho) {
    destino[0] = 0;
    __try {
        if (!origem) {
            return false;
        }
        size_t i = 0;
        for (; i + 1 < tamanho && origem[i]; i++) {
            destino[i] = origem[i];
        }
        destino[i] = 0;
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        destino[0] = 0;
        return false;
    }
}

static int Conferir() {
    // 0 = nada reconhecido, 1 = só o console, 2 = console e chat
    __try {
        if (!Legivel(END_AMBIENTE, 4)) {
            return 0;
        }
        uintptr_t ambiente = *(uintptr_t*)END_AMBIENTE;
        if (!Legivel(ambiente + DESL_CONSOLE, 4)) {
            return 0;
        }
        uintptr_t console = *(uintptr_t*)(ambiente + DESL_CONSOLE);
        if (!Legivel(console, 0xC0) || *(uintptr_t*)console != TABELA_DO_CONSOLE) {
            return 0;
        }
        g_console = (void*)console;
        if (!Legivel(FN_CHAT, sizeof(ASSINATURA_CHAT)) || memcmp((void*)FN_CHAT, ASSINATURA_CHAT, sizeof(ASSINATURA_CHAT)) != 0) {
            return 1;
        }
        if (!Legivel(FN_RESULTADO, sizeof(ASSINATURA_RESULTADO)) || memcmp((void*)FN_RESULTADO, ASSINATURA_RESULTADO, sizeof(ASSINATURA_RESULTADO)) != 0) {
            return 1;
        }
        return 2;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0;
    }
}

bool Motor_Reconhecido() {
    if (g_temConsole) {
        return true;
    }
    DWORD agora = GetTickCount();
    if (g_ultimaConferencia && agora - g_ultimaConferencia < 700) {
        return false;
    }
    g_ultimaConferencia = agora ? agora : 1;
    int nivel = Conferir();
    if (nivel >= 1) {
        g_temConsole = true;
        g_temChat = nivel == 2;
        strcpy_s(g_estado, g_temChat ? "jogo reconhecido: console do motor e comandos de administrador"
                                     : T("jogo reconhecido em parte: só o console do motor"));
        Registrar("motor: %s (console em %p)", g_estado, g_console);
        Motor_PedirLista();
    } else {
        strcpy_s(g_estado, "jogo não reconhecido: esta DLL é para o cliente 1.11700.452.21500");
    }
    return g_temConsole;
}

const char* Motor_Estado() {
    return g_estado;
}

void Motor_DefinirJanela(HWND janela) {
    g_janela = janela;
}

// ---- chamadas ao jogo, cada uma protegida ------------------------------------------------------------------
static bool ChamarExecutar(const char* linha) {
    __try {
        void** tabela = *(void***)g_console;
        ((FnExecutar)tabela[POS_EXECUTAR])(g_console, nullptr, linha, 0, 0);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

static void* ChamarAcharVariavel(const char* nome) {
    __try {
        void** tabela = *(void***)g_console;
        return ((FnAcharVariavel)tabela[POS_ACHAR_VARIAVEL])(g_console, nullptr, nome);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return nullptr;
    }
}

static void __fastcall MinhaResposta(void* executor, void* semUso, const char* comando, const char* resultado);

// 1 = enviado, 0 = o jogo ainda não tem o executor do chat, -1 = erro dentro do jogo
static int ChamarChat(const char* texto) {
    __try {
        if (!Legivel(END_JOGO, 4)) {
            return 0;
        }
        uintptr_t jogo = *(uintptr_t*)END_JOGO;
        if (!Legivel(jogo + DESL_EXECUTOR, 4)) {
            return 0;
        }
        uintptr_t executor = *(uintptr_t*)(jogo + DESL_EXECUTOR);
        if (!Legivel(executor, 0x64)) {
            return 0;
        }
        // A resposta do servidor passa por uma função cujo endereço o executor guarda. Trocando esse endereço
        // (um dado do objeto, não código), a resposta aparece também aqui, e segue para o chat como sempre.
        uintptr_t* guardado = (uintptr_t*)(executor + DESL_RESULTADO);
        if (*guardado == FN_RESULTADO) {
            *guardado = (uintptr_t)&MinhaResposta;
            g_respostaAcompanhada = true;
        }
        ((FnChat)FN_CHAT)((void*)executor, nullptr, texto);
        return 1;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return -1;
    }
}

bool Motor_ChatPronto() {
    __try {
        if (!g_temChat || !Legivel(END_JOGO, 4)) {
            return false;
        }
        uintptr_t jogo = *(uintptr_t*)END_JOGO;
        if (!Legivel(jogo + DESL_EXECUTOR, 4)) {
            return false;
        }
        return *(uintptr_t*)(jogo + DESL_EXECUTOR) != 0;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

// A lista de missões do servidor chega como resposta do funmap sem número: uma linha de cabeçalho e depois
// uma linha por missão, no formato "número = nome (dificuldade, tipo)". O painel usa essas linhas na lista de
// escolha, para ninguém precisar decorar o número.
//
// A lista só passa a valer quando chega inteira (o cabeçalho diz quantas missões são): assim a lista de escolha
// nunca mostra um pedaço, e a missão que já estava escolhida não se perde enquanto a lista nova está chegando.
static std::vector<Opcao> g_missoesChegando;
static size_t g_missoesEsperadas = 0;

static void GuardarMissao(const char* resultado) {
    std::string linha = resultado;
    if (linha.find("[Executado]") == 0 && linha.find("funmap") != std::string::npos) {
        g_missoesChegando.clear();
        g_missoesEsperadas = (size_t)atoi(linha.c_str() + 11);      // "[Executado] 14 missões. ..."
        return;
    }
    size_t igual = linha.find(" = ");
    if (igual == std::string::npos || igual == 0 || igual > 4) {
        return;
    }
    for (size_t i = 0; i < igual; i++) {
        if (linha[i] < '0' || linha[i] > '9') {
            return;
        }
    }
    Opcao missao;
    missao.valor = linha.substr(0, igual);
    missao.rotulo = linha.substr(igual + 3);
    g_missoesChegando.push_back(missao);
    if (g_missoesEsperadas == 0 || g_missoesChegando.size() >= g_missoesEsperadas) {
        g_trava.Entrar();
        g_missoes = g_missoesChegando;
        g_versaoDasMissoes++;
        g_trava.Sair();
    }
}

unsigned Motor_Missoes(std::vector<Opcao>& missoes) {
    g_trava.Entrar();
    missoes = g_missoes;
    unsigned versao = g_versaoDasMissoes;
    g_trava.Sair();
    return versao;
}

unsigned Motor_VersaoDasMissoes() {
    return g_versaoDasMissoes;
}

// ---- a lista de missões pedida pelo painel, em silêncio ------------------------------------------------------
// O painel pede a lista sozinho, e a resposta enche a lista de escolha sem aparecer no console nem no chat.
// Só as linhas da própria lista ficam em silêncio, e só nos segundos seguintes ao pedido: qualquer outra
// resposta do servidor segue o caminho de sempre.
static const char* const PEDIDO_DE_MISSOES = "\x01missoes";
static DWORD g_missoesEmSilencioAte = 0;

static bool LinhaDaListaDeMissoes(const std::string& linha) {
    if (linha.find("[Executado]") == 0 && linha.find("funmap") != std::string::npos) {
        return true;        // o cabeçalho: quantas missões são
    }
    if (linha.find("[Não executado] Este canal") == 0) {
        return true;        // o canal não tem missão PvE: a lista fica vazia
    }
    size_t igual = linha.find(" = ");
    if (igual == std::string::npos || igual == 0 || igual > 4) {
        return false;
    }
    for (size_t i = 0; i < igual; i++) {
        if (linha[i] < '0' || linha[i] > '9') {
            return false;
        }
    }
    return true;
}

static void PedirMissoesEmSilencio() {
    if (g_temChat && ChamarChat("/remote funmap") == 1) {
        g_missoesEmSilencioAte = GetTickCount() + 3000;
    }
}

void Motor_PedirMissoes() {
    Motor_Enfileirar(PEDIDO_DE_MISSOES);
}

// ---- as chances de uma caixa, pedidas pelo painel em silêncio -----------------------------------------------
// O comando chances do servidor responde com uma linha de cabeçalho (info|caixa|quantas|quem|quando) e uma linha
// por prêmio (p|grupo|posição|nome|forma|peso original|peso de agora|garantia original|garantia de agora|rótulo).
// Como a lista de missões, só passa a valer quando chega inteira.
static ChancesDaCaixa g_chances, g_chancesChegando;
static size_t g_chancesEsperadas = 0;
static unsigned g_versaoDasChances = 0;
static DWORD g_chancesEmSilencioAte = 0;
static const char* const PEDIDO_DE_CHANCES = "\x01" "chances ";

static void PublicarChances() {
    g_trava.Entrar();
    g_chances = g_chancesChegando;
    g_versaoDasChances++;
    g_trava.Sair();
}

// Devolve verdadeiro se a linha é da lista de chances.
static bool GuardarChance(const char* resultado) {
    std::vector<std::string> partes;
    std::string linha = resultado;
    size_t inicio = 0;
    for (;;) {
        size_t barra = linha.find('|', inicio);
        partes.push_back(linha.substr(inicio, barra == std::string::npos ? std::string::npos : barra - inicio));
        if (barra == std::string::npos) {
            break;
        }
        inicio = barra + 1;
    }
    if (partes.size() >= 5 && partes[0] == "info") {
        g_chancesChegando = ChancesDaCaixa();
        g_chancesChegando.caixa = partes[1];
        g_chancesEsperadas = (size_t)atoi(partes[2].c_str());
        g_chancesChegando.por = partes[3];
        g_chancesChegando.em = partes[4];
        if (g_chancesEsperadas == 0) {
            PublicarChances();
        }
        return true;
    }
    if (partes.size() >= 10 && partes[0] == "p") {
        ChanceDaCaixa chance;
        chance.grupo = atoi(partes[1].c_str());
        chance.posicao = atoi(partes[2].c_str());
        chance.nome = partes[3];
        chance.forma = partes[4];
        chance.pesoOriginal = atoi(partes[5].c_str());
        chance.pesoAtual = atoi(partes[6].c_str());
        chance.garantiaOriginal = atoi(partes[7].c_str());
        chance.garantiaAtual = atoi(partes[8].c_str());
        chance.rotulo = partes[9];
        g_chancesChegando.premios.push_back(chance);
        if (g_chancesEsperadas && g_chancesChegando.premios.size() >= g_chancesEsperadas) {
            PublicarChances();
        }
        return true;
    }
    return false;
}

unsigned Motor_VersaoDasChances() {
    return g_versaoDasChances;
}

void Motor_Chances(ChancesDaCaixa& chances) {
    g_trava.Entrar();
    chances = g_chances;
    g_trava.Sair();
}

static void PedirChancesEmSilencio(const std::string& caixa) {
    if (g_temChat && ChamarChat(("/remote chances " + caixa).c_str()) == 1) {
        g_chancesEmSilencioAte = GetTickCount() + 3000;
    }
}

bool Motor_PedirChances(const std::string& caixa) {
    return Motor_Enfileirar(PEDIDO_DE_CHANCES + caixa);
}

static void AnotarResposta(const char* c, const char* r) {
    g_esperandoResposta = false;
    Console_Linha(COR_RESPOSTA, "%s : %s", c, r);
    if (strcmp(c, "funmap") == 0) {
        GuardarMissao(r);
    }
    if (strcmp(c, "chances") == 0) {
        GuardarChance(r);
    }
}

static void __fastcall MinhaResposta(void* executor, void* semUso, const char* comando, const char* resultado) {
    char c[96], r[600];
    CopiarTexto(comando, c, sizeof(c));
    CopiarTexto(resultado, r, sizeof(r));
    if (g_missoesEmSilencioAte) {
        if ((int)(GetTickCount() - g_missoesEmSilencioAte) > 0) {
            g_missoesEmSilencioAte = 0;
        } else if (strcmp(c, "funmap") == 0 && LinhaDaListaDeMissoes(r)) {
            GuardarMissao(r);
            return;         // pedida pelo painel: não vai para o console nem para o chat
        }
    }
    if (g_chancesEmSilencioAte && strcmp(c, "chances") == 0) {
        if ((int)(GetTickCount() - g_chancesEmSilencioAte) > 0) {
            g_chancesEmSilencioAte = 0;
        } else if (GuardarChance(r) || (strncmp(r, "[Executado] Chances de ", 23) == 0 && strstr(r, ": "))) {
            return;         // a lista pedida pelo painel: não vai para o console nem para o chat. Erro continua aparecendo.
        }
    }
    AnotarResposta(c, r);
    ((FnResultado)FN_RESULTADO)(executor, semUso, comando, resultado);
}

// ---- leitura do valor de uma variável ---------------------------------------------------------------------
static TipoDeVariavel TipoPelaTabela(uintptr_t tabela) {
    if (tabela == TAB_INTEIRO || tabela == TAB_INTEIRO_REF) return VAR_INTEIRO;
    if (tabela == TAB_REAL || tabela == TAB_REAL_REF) return VAR_REAL;
    if (tabela == TAB_TEXTO || tabela == TAB_TEXTO_REF) return VAR_TEXTO;
    if (tabela == TAB_GRUPO) return VAR_GRUPO;
    return VAR_DESCONHECIDA;
}

static bool LerBruto(void* objeto, char* texto, size_t tamanho, double* numero) {
    texto[0] = 0;
    *numero = 0;
    __try {
        uintptr_t o = (uintptr_t)objeto;
        uintptr_t tabela = *(uintptr_t*)o;
        uintptr_t campo = *(uintptr_t*)(o + 0x18);
        if (tabela == TAB_INTEIRO || tabela == TAB_GRUPO) {
            *numero = (double)(int)campo;
            sprintf_s(texto, tamanho, "%d", (int)campo);
        } else if (tabela == TAB_INTEIRO_REF) {
            int valor = *(int*)campo;
            *numero = valor;
            sprintf_s(texto, tamanho, "%d", valor);
        } else if (tabela == TAB_REAL) {
            float valor = *(float*)(o + 0x18);
            *numero = valor;
            sprintf_s(texto, tamanho, "%g", valor);
        } else if (tabela == TAB_REAL_REF) {
            float valor = *(float*)campo;
            *numero = valor;
            sprintf_s(texto, tamanho, "%g", valor);
        } else if (tabela == TAB_TEXTO || tabela == TAB_TEXTO_REF) {
            const char* origem = (const char*)campo;
            size_t i = 0;
            for (; origem && i + 1 < tamanho && origem[i]; i++) {
                texto[i] = origem[i];
            }
            texto[i] = 0;
            *numero = atof(texto);
        } else {
            return false;
        }
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        texto[0] = 0;
        return false;
    }
}

bool Motor_Valor(const Variavel& variavel, std::string& texto, double* numero) {
    char saida[512];
    double valor = 0;
    if (!variavel.objeto || !LerBruto(variavel.objeto, saida, sizeof(saida), &valor)) {
        return false;
    }
    texto = saida;
    if (numero) {
        *numero = valor;
    }
    return true;
}

// ---- lista de variáveis e comandos, lida das árvores do console ---------------------------------------------
struct Bruta {
    char nome[96];
    unsigned flags;
    void* objeto;
    uintptr_t tabela;
};

// Percorre em ordem a árvore que começa na cabeça dada. Nó: +8 esquerda, +0xC direita, +0x10 o valor.
static int ListarBruto(uintptr_t cabeca, bool variaveis, Bruta* saida, int maximo) {
    int total = 0;
    __try {
        uintptr_t atual = *(uintptr_t*)(cabeca + 4);
        uintptr_t pilha[64];
        int topo = 0, passos = 0;
        while ((atual || topo) && total < maximo && passos++ < 200000) {
            while (atual && topo < 64) {
                pilha[topo++] = atual;
                atual = *(uintptr_t*)(atual + 8);
            }
            if (!topo) {
                break;
            }
            atual = pilha[--topo];
            Bruta* item = &saida[total];
            memset(item, 0, sizeof(Bruta));
            const char* chave = *(const char**)(atual + 0x10);
            if (variaveis) {
                uintptr_t objeto = *(uintptr_t*)(atual + 0x14);
                if (objeto) {
                    const char* nome = *(const char**)(objeto + 4);
                    const char* origem = nome ? nome : chave;
                    size_t i = 0;
                    for (; origem && i + 1 < sizeof(item->nome) && origem[i]; i++) {
                        item->nome[i] = origem[i];
                    }
                    item->flags = *(unsigned*)(objeto + 0xC);
                    item->objeto = (void*)objeto;
                    item->tabela = *(uintptr_t*)objeto;
                }
            } else {
                const char* nome = *(const char**)(atual + 0x14);
                const char* origem = nome ? nome : chave;
                size_t i = 0;
                for (; origem && i + 1 < sizeof(item->nome) && origem[i]; i++) {
                    item->nome[i] = origem[i];
                }
                item->flags = *(unsigned*)(atual + 0x20);
            }
            if (item->nome[0]) {
                total++;
            }
            atual = *(uintptr_t*)(atual + 0xC);
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return -1;
    }
    return total;
}

static void Listar() {
    static Bruta* brutas = nullptr;
    const int MAXIMO = 6000;
    if (!brutas) {
        brutas = (Bruta*)VirtualAlloc(nullptr, sizeof(Bruta) * MAXIMO, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
        if (!brutas) {
            return;
        }
    }
    std::vector<Variavel> variaveis;
    std::vector<std::string> comandos;
    int n = ListarBruto((uintptr_t)g_console + DESL_VARIAVEIS, true, brutas, MAXIMO);
    if (n < 0) {
        Console_Linha(COR_ERRO, T("Não consegui ler a lista de variáveis do jogo."));
        Registrar("motor: excecao ao ler a arvore de variaveis");
        return;
    }
    variaveis.reserve(n);
    int protegidas = 0;
    for (int i = 0; i < n; i++) {
        Variavel v;
        v.nome = brutas[i].nome;
        v.busca = Minusculas(v.nome);
        v.tipo = TipoPelaTabela(brutas[i].tabela);
        v.flags = brutas[i].flags;
        v.objeto = brutas[i].objeto;
        v.protegida = (v.flags & MARCA_PROTEGIDA) != 0;
        protegidas += v.protegida ? 1 : 0;
        variaveis.push_back(v);
    }
    int c = ListarBruto((uintptr_t)g_console + DESL_COMANDOS, false, brutas, MAXIMO);
    for (int i = 0; i < c; i++) {
        comandos.push_back(brutas[i].nome);
    }
    g_trava.Entrar();
    g_variaveis.swap(variaveis);
    g_comandos.swap(comandos);
    g_versaoDaLista++;
    g_trava.Sair();
    Registrar("motor: %d variaveis (%d protegidas) e %d comandos lidos do jogo", n, protegidas, c < 0 ? 0 : c);
}

unsigned Motor_VersaoDasListas() {
    return g_versaoDaLista;
}

unsigned Motor_Listas(std::vector<Variavel>& variaveis, std::vector<std::string>& comandos) {
    g_trava.Entrar();
    variaveis = g_variaveis;
    comandos = g_comandos;
    unsigned versao = g_versaoDaLista;
    g_trava.Sair();
    return versao;
}

int Motor_ContarProtegidas() {
    int total = 0;
    g_trava.Entrar();
    for (size_t i = 0; i < g_variaveis.size(); i++) {
        total += g_variaveis[i].protegida ? 1 : 0;
    }
    g_trava.Sair();
    return total;
}

bool Motor_Achar(const std::string& nome, Variavel& variavel) {
    std::string busca = Minusculas(nome);
    bool achou = false;
    g_trava.Entrar();
    for (size_t i = 0; i < g_variaveis.size(); i++) {
        if (g_variaveis[i].busca == busca) {
            variavel = g_variaveis[i];
            achou = true;
            break;
        }
    }
    g_trava.Sair();
    return achou;
}

// ---- execução de uma linha ----------------------------------------------------------------------------------
static const char* const COMANDOS_DE_ADMINISTRADOR[] = {
    "ajuda", "help", "comandos", "pausar", "soltar", "item", "itens", "giveitem", "caixas", "caixa", "premios", "premio", "findachievements",
    "giveachievement", "online", "kick", "ban", "king", "observer", "funmap", "screen", nullptr };

static bool EhComandoDeAdministrador(const std::string& nome) {
    for (int i = 0; COMANDOS_DE_ADMINISTRADOR[i]; i++) {
        if (nome == COMANDOS_DE_ADMINISTRADOR[i]) {
            return true;
        }
    }
    return false;
}

static bool EhComandoDoJogo(const std::string& nome) {
    std::string busca = Minusculas(nome);
    bool achou = false;
    g_trava.Entrar();
    for (size_t i = 0; i < g_comandos.size(); i++) {
        if (Minusculas(g_comandos[i]) == busca) {
            achou = true;
            break;
        }
    }
    g_trava.Sair();
    return achou;
}

static void EnviarAoChat(const std::string& texto) {
    if (!g_temChat) {
        Console_Linha(COR_ERRO, T("Esta build não foi reconhecida para os comandos de administrador. Use o chat do jogo."));
        return;
    }
    int feito = ChamarChat(texto.c_str());
    if (feito == 1) {
        g_esperandoResposta = true;
        g_esperandoDesde = GetTickCount();
    } else if (feito == 0) {
        Console_Linha(COR_ERRO, T("O jogo ainda não montou o chat. Entre no jogo com a sua conta e tente de novo."));
    } else {
        Console_Linha(COR_ERRO, T("O jogo deu erro ao enviar o comando. Nada foi enviado."));
        Registrar("motor: excecao ao enviar '%s' pelo chat", texto.c_str());
    }
}

static bool LerCabecalho(void* objeto, char* nome, size_t tamanho, unsigned* flags, uintptr_t* tabela) {
    nome[0] = 0;
    __try {
        uintptr_t o = (uintptr_t)objeto;
        const char* origem = *(const char**)(o + 4);
        size_t i = 0;
        for (; origem && i + 1 < tamanho && origem[i]; i++) {
            nome[i] = origem[i];
        }
        nome[i] = 0;
        *flags = *(unsigned*)(o + 0xC);
        *tabela = *(uintptr_t*)o;
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        nome[0] = 0;
        return false;
    }
}

static void ExecutarLinha(const std::string& bruta) {
    if (bruta == PEDIDO_DE_MISSOES) {
        PedirMissoesEmSilencio();
        return;
    }
    if (bruta.compare(0, strlen(PEDIDO_DE_CHANCES), PEDIDO_DE_CHANCES) == 0) {
        PedirChancesEmSilencio(bruta.substr(strlen(PEDIDO_DE_CHANCES)));
        return;
    }
    std::string linha = Aparar(bruta);
    if (linha.empty()) {
        return;
    }
    if (linha[0] == '/') {
        EnviarAoChat(linha);
        return;
    }
    size_t espaco = linha.find(' ');
    std::string primeira = espaco == std::string::npos ? linha : linha.substr(0, espaco);
    std::string resto = espaco == std::string::npos ? "" : Aparar(linha.substr(espaco + 1));

    void* objeto = ChamarAcharVariavel(primeira.c_str());
    if (!objeto) {
        if (EhComandoDeAdministrador(Minusculas(primeira))) {
            EnviarAoChat("/remote " + linha);
            return;
        }
        if (EhComandoDoJogo(primeira)) {
            if (ChamarExecutar(linha.c_str())) {
                Console_Linha(COR_OK, T("Comando %s enviado ao jogo."), primeira.c_str());
            } else {
                Console_Linha(COR_ERRO, T("O jogo deu erro ao executar %s."), primeira.c_str());
            }
            return;
        }
        Console_Linha(COR_ERRO, T("O jogo não tem variável nem comando chamado %s. Procure na aba Variáveis."), primeira.c_str());
        return;
    }

    // nome, marcas e tipo direto do objeto que o jogo devolveu
    Variavel variavel;
    char nome[96];
    unsigned flags = 0;
    uintptr_t tabela = 0;
    LerCabecalho(objeto, nome, sizeof(nome), &flags, &tabela);
    variavel.objeto = objeto;
    variavel.flags = flags;
    variavel.tipo = TipoPelaTabela(tabela);
    variavel.nome = nome[0] ? nome : primeira;
    variavel.busca = Minusculas(variavel.nome);
    variavel.protegida = (variavel.flags & MARCA_PROTEGIDA) != 0;

    std::string antes, depois;
    double numeroAntes = 0, numeroDepois = 0;
    bool leu = Motor_Valor(variavel, antes, &numeroAntes);
    if (resto.empty()) {
        if (leu) {
            Console_Linha(COR_NORMAL, "%s = %s%s", variavel.nome.c_str(), antes.c_str(), variavel.protegida ? T("   (protegida)") : "");
        } else {
            Console_Linha(COR_AVISO, T("%s existe, mas não consegui ler o valor."), variavel.nome.c_str());
        }
        return;
    }
    if (!ChamarExecutar(linha.c_str())) {
        Console_Linha(COR_ERRO, T("O jogo deu erro ao executar a linha."));
        return;
    }
    if (!Motor_Valor(variavel, depois, &numeroDepois)) {
        Console_Linha(COR_OK, T("Linha enviada ao jogo."));
        return;
    }
    bool pediuOMesmo = variavel.tipo == VAR_TEXTO ? (resto == antes) : (atof(resto.c_str()) == numeroAntes);
    if (depois != antes) {
        Console_Linha(COR_OK, T("%s = %s   (era %s)"), variavel.nome.c_str(), depois.c_str(), antes.c_str());
    } else if (pediuOMesmo) {
        Console_Linha(COR_NORMAL, T("%s já estava em %s."), variavel.nome.c_str(), depois.c_str());
    } else if (variavel.protegida) {
        Console_Linha(COR_AVISO, T("%s continua em %s. É variável protegida: o jogo só deixa mudar em modo de desenvolvimento."),
                      variavel.nome.c_str(), depois.c_str());
    } else {
        Console_Linha(COR_AVISO, T("%s continua em %s. O jogo não aceitou o valor pedido."), variavel.nome.c_str(), depois.c_str());
    }
}

bool Motor_Enfileirar(const std::string& linha) {
    g_trava.Entrar();
    g_fila.push_back(linha);
    g_trava.Sair();
    if (g_janela) {
        Motor_AcordarJanela(g_janela);
    }
    return true;
}

void Motor_PedirLista() {
    g_trava.Entrar();
    g_listaPedida = true;
    g_trava.Sair();
    if (g_janela) {
        Motor_AcordarJanela(g_janela);
    }
}

void Motor_ProcessarFila() {
    std::vector<std::string> linhas;
    bool listar = false;
    g_trava.Entrar();
    linhas.swap(g_fila);
    listar = g_listaPedida;
    g_listaPedida = false;
    g_trava.Sair();

    if (!Motor_Reconhecido()) {
        if (!linhas.empty()) {
            Console_Linha(COR_ERRO, T("Não executei: %s."), Tr(Motor_Estado()).c_str());
        }
        return;
    }
    if (listar || g_versaoDaLista == 0) {
        Listar();
    }
    for (size_t i = 0; i < linhas.size(); i++) {
        ExecutarLinha(linhas[i]);
    }
}

void Motor_Quadro() {
    if (g_esperandoResposta && GetTickCount() - g_esperandoDesde > 4000) {
        g_esperandoResposta = false;
        Console_Linha(COR_AVISO, T("Sem resposta do servidor em 4 segundos. Confira se você está conectado e se a conta é de administrador."));
    }
}
