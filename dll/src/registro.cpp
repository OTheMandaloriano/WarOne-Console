// Registro em arquivo, utilidades de texto e leitura da configuração.
#include "comum.h"

#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>

HMODULE g_modulo = nullptr;
Configuracao g_config = { 0, VK_F1, 0.0f, 0.94f, 5.0f, SETA_AUTOMATICA, 1500, 1 };

static CRITICAL_SECTION g_travaRegistro;
static bool g_registroPronto = false;
static std::string g_caminhoRegistro;
static char g_caminhoCru[MAX_PATH] = "";            // o mesmo caminho, para a hora de uma falha
static const long TETO_DO_REGISTRO = 256 * 1024;    // bytes por sessão
static const long FOLGA_DO_TETO = 32 * 1024;        // o que ainda cabe depois do teto, para memória, erro e falha
static long g_gravados = 0;
static bool g_avisouDoTeto = false;

std::string PastaDoModulo() {
    char caminho[MAX_PATH] = { 0 };
    GetModuleFileNameA(g_modulo, caminho, MAX_PATH);
    char* barra = strrchr(caminho, '\\');
    if (barra) {
        *(barra + 1) = 0;
    }
    return caminho;
}

// Tudo o que o console lê e escreve fica numa pasta só, ao lado da DLL: a pasta do jogo ganha um arquivo
// (d3d9.dll) e uma pasta (ConsoleWarOne), e remover o console é apagar os dois.
std::string PastaDoConsole() {
    std::string pasta = PastaDoModulo() + "ConsoleWarOne\\";
    CreateDirectoryA(pasta.c_str(), nullptr);
    return pasta;
}

bool ArquivoExiste(const std::string& caminho) {
    DWORD atributos = GetFileAttributesA(caminho.c_str());
    return atributos != INVALID_FILE_ATTRIBUTES && !(atributos & FILE_ATTRIBUTE_DIRECTORY);
}

bool LerArquivo(const std::string& caminho, std::string& conteudo) {
    conteudo.clear();
    FILE* arquivo = nullptr;
    if (fopen_s(&arquivo, caminho.c_str(), "rb") != 0 || !arquivo) {
        return false;
    }
    char bloco[8192];
    size_t lidos;
    while ((lidos = fread(bloco, 1, sizeof(bloco), arquivo)) > 0) {
        conteudo.append(bloco, lidos);
    }
    fclose(arquivo);
    // marca de ordem de bytes do UTF-8, que o Bloco de Notas pode pôr no começo
    if (conteudo.size() >= 3 && (unsigned char)conteudo[0] == 0xEF && (unsigned char)conteudo[1] == 0xBB && (unsigned char)conteudo[2] == 0xBF) {
        conteudo.erase(0, 3);
    }
    return true;
}

std::string Minusculas(const std::string& texto) {
    std::string saida = texto;
    for (size_t i = 0; i < saida.size(); i++) {
        if (saida[i] >= 'A' && saida[i] <= 'Z') {
            saida[i] = (char)(saida[i] + 32);
        }
    }
    return saida;
}

std::string Aparar(const std::string& texto) {
    size_t inicio = 0, fim = texto.size();
    while (inicio < fim && (unsigned char)texto[inicio] <= ' ') {
        inicio++;
    }
    while (fim > inicio && (unsigned char)texto[fim - 1] <= ' ') {
        fim--;
    }
    return texto.substr(inicio, fim - inicio);
}

std::string SemAcento(const std::string& texto) {
    // Letras acentuadas do português em UTF-8 são dois bytes: 0xC3 seguido do código abaixo.
    static const char* const de = "\xA1\xA0\xA2\xA3\xA4\xA9\xA8\xAA\xAB\xAD\xAC\xAE\xAF\xB3\xB2\xB4\xB5\xB6\xBA\xB9\xBB\xBC\xA7"
                                  "\x81\x80\x82\x83\x84\x89\x88\x8A\x8B\x8D\x8C\x8E\x8F\x93\x92\x94\x95\x96\x9A\x99\x9B\x9C\x87";
    static const char* const para = "aaaaaeeeeiiiiooooouuuuc" "aaaaaeeeeiiiiooooouuuuc";
    std::string saida;
    saida.reserve(texto.size());
    for (size_t i = 0; i < texto.size(); i++) {
        unsigned char c = (unsigned char)texto[i];
        if (c == 0xC3 && i + 1 < texto.size()) {
            const char* achado = strchr(de, texto[i + 1]);
            if (achado && *achado) {
                saida += para[achado - de];
                i++;
                continue;
            }
        }
        saida += (c >= 'A' && c <= 'Z') ? (char)(c + 32) : (char)c;
    }
    return saida;
}

void Registrar(const char* formato, ...) {
    if (!g_registroPronto) {
        InitializeCriticalSection(&g_travaRegistro);
        g_caminhoRegistro = PastaDoConsole() + "registro.log";
        g_registroPronto = true;
        strncpy_s(g_caminhoCru, g_caminhoRegistro.c_str(), _TRUNCATE);
        // Um registro novo a cada vez que o jogo abre, e o da vez anterior fica guardado ao lado. São no máximo
        // dois arquivos, cada um com teto de tamanho: depois de uma queda, o registro dela ainda está lá.
        std::string anterior = PastaDoConsole() + "registro.anterior.log";
        if (ArquivoExiste(g_caminhoRegistro)) {
            MoveFileExA(g_caminhoRegistro.c_str(), anterior.c_str(), MOVEFILE_REPLACE_EXISTING);
        }
        FILE* novo = nullptr;
        if (fopen_s(&novo, g_caminhoRegistro.c_str(), "w") == 0 && novo) {
            fclose(novo);
        }
    }
    char linha[1024];
    va_list argumentos;
    va_start(argumentos, formato);
    _vsnprintf_s(linha, sizeof(linha), _TRUNCATE, formato, argumentos);
    va_end(argumentos);

    // Teto por sessão. Passou dele, só entram as linhas que explicam um problema: memória, erro e falha.
    bool essencial = strncmp(linha, "memoria:", 8) == 0 || strncmp(linha, "ERRO", 4) == 0;
    SYSTEMTIME agora;
    GetLocalTime(&agora);
    EnterCriticalSection(&g_travaRegistro);
    bool cabe = g_gravados < TETO_DO_REGISTRO || (essencial && g_gravados < TETO_DO_REGISTRO + FOLGA_DO_TETO);
    if (cabe || !g_avisouDoTeto) {
        FILE* arquivo = nullptr;
        if (fopen_s(&arquivo, g_caminhoRegistro.c_str(), "a") == 0 && arquivo) {
            if (cabe) {
                g_gravados += fprintf(arquivo, "%02d:%02d:%02d.%03d %s\n", agora.wHour, agora.wMinute, agora.wSecond, agora.wMilliseconds, linha);
            } else {
                g_avisouDoTeto = true;
                g_gravados += fprintf(arquivo, "%02d:%02d:%02d.%03d registro: teto de %ld KB nesta sessao; daqui em diante so memoria, erro e falha\n",
                                      agora.wHour, agora.wMinute, agora.wSecond, agora.wMilliseconds, TETO_DO_REGISTRO / 1024);
            }
            fclose(arquivo);
        }
    }
    LeaveCriticalSection(&g_travaRegistro);
}

// Para a hora de uma falha: acrescenta a linha sem pedir memória e sem a trava do registro, que a própria
// linha de execução em falha pode estar segurando.
void Registro_Falha(const char* linha) {
    if (!g_caminhoCru[0] || g_gravados >= TETO_DO_REGISTRO + FOLGA_DO_TETO) {
        return;
    }
    HANDLE arquivo = CreateFileA(g_caminhoCru, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_ALWAYS,
                                 FILE_ATTRIBUTE_NORMAL, nullptr);
    if (arquivo == INVALID_HANDLE_VALUE) {
        return;
    }
    SYSTEMTIME agora;
    GetLocalTime(&agora);
    char texto[640];
    int tamanho = wsprintfA(texto, "%02d:%02d:%02d.%03d %s\r\n", agora.wHour, agora.wMinute, agora.wSecond, agora.wMilliseconds, linha);
    DWORD escritos = 0;
    WriteFile(arquivo, texto, (DWORD)tamanho, &escritos, nullptr);
    CloseHandle(arquivo);
    g_gravados += (long)escritos;
}

// Nome de tecla escrito no arquivo de configuração -> código de tecla virtual. 0 = a tecla embaixo do Esc.
static int TeclaPeloNome(const std::string& nome, int padrao) {
    std::string n = Minusculas(Aparar(nome));
    if (n.empty()) {
        return padrao;
    }
    if (n == "aspas" || n == "apostrofo" || n == "console") {
        return 0;
    }
    if (n == "nenhuma") {
        return -1;
    }
    if (n[0] == 'f' && n.size() <= 3 && n.size() >= 2) {
        int numero = atoi(n.c_str() + 1);
        if (numero >= 1 && numero <= 12) {
            return VK_F1 + numero - 1;
        }
    }
    if (n == "insert") return VK_INSERT;
    if (n == "home") return VK_HOME;
    if (n == "end") return VK_END;
    if (n == "pause") return VK_PAUSE;
    if (n == "delete") return VK_DELETE;
    int codigo = atoi(n.c_str());
    return (codigo > 0 && codigo < 256) ? codigo : padrao;
}

static const char* const CONFIG_PADRAO =
    "# Configuração do Console WarOne. Vale na próxima vez que o jogo abrir.\r\n"
    "#\r\n"
    "# Teclas que abrem e fecham o console. Nomes aceitos: aspas (a tecla embaixo do Esc), F1 a F12,\r\n"
    "# insert, home, end, pause, delete, nenhuma, ou o número da tecla.\r\n"
    "tecla_abrir = aspas\r\n"
    "tecla_abrir_2 = F1\r\n"
    "#\r\n"
    "# Por quantos segundos o aviso das teclas aparece no alto da tela quando o jogo abre.\r\n"
    "# Depois ele some sozinho. Com 0 ele nem aparece.\r\n"
    "aviso_segundos = 5\r\n"
    "#\r\n"
    "# Tamanho das letras: auto (pela altura da tela) ou um número de 0.8 a 2.0.\r\n"
    "escala = auto\r\n"
    "#\r\n"
    "# Opacidade da janela do console, de 0.3 (bem transparente) a 1 (sem transparência).\r\n"
    "opacidade = 0.94\r\n"
    "#\r\n"
    "# A seta do mouse com o console aberto. auto: usa a seta do Windows quando o jogo a deixa à mostra (no\r\n"
    "# saguão) e desenha a do console quando o jogo a esconde (dentro da partida). console: sempre a seta\r\n"
    "# desenhada pelo console. sistema: sempre a do Windows.\r\n"
    "seta_do_mouse = auto\r\n"
    "#\r\n"
    "# Aviso de memória. Quando o Windows tem menos megabytes livres do que este número, o console avisa na\r\n"
    "# tela: abaixo disso o jogo pode fechar sozinho. Com 0 ele não avisa.\r\n"
    "aviso_de_memoria = 1500\r\n"
    "#\r\n"
    "# Imagem do item, da caixa ou da conquista ao lado da lista do painel, quando o mouse passa por uma\r\n"
    "# linha: sim ou nao. As imagens vêm do arquivo imagens.bin desta pasta; sem ele não há imagem.\r\n"
    "imagens = sim\r\n"
    "#\r\n"
    "# Idioma da interface: pt, en, es, ru ou zh. Também se troca pelo botão com a bandeira, no alto da janela.\r\n"
    "idioma = pt\r\n";

// O idioma escolhido na tela vai para o config.txt: troca a linha da chave, ou acrescenta uma no fim.
void Config_GravarIdioma() {
    std::string caminho = PastaDoConsole() + "config.txt", conteudo, saida;
    LerArquivo(caminho, conteudo);
    std::string nova = std::string("idioma = ") + Idioma_Codigo(g_idioma);
    bool trocou = false;
    size_t inicio = 0;
    while (inicio < conteudo.size()) {
        size_t fim = conteudo.find('\n', inicio);
        if (fim == std::string::npos) {
            fim = conteudo.size();
        }
        std::string linha = conteudo.substr(inicio, fim - inicio);
        if (!linha.empty() && linha[linha.size() - 1] == '\r') {
            linha.erase(linha.size() - 1);
        }
        std::string aparada = Minusculas(Aparar(linha));
        size_t igual = aparada.find('=');
        if (!trocou && igual != std::string::npos && Aparar(aparada.substr(0, igual)) == "idioma") {
            linha = nova;
            trocou = true;
        }
        saida += linha + "\r\n";
        inicio = fim + 1;
    }
    if (!trocou) {
        saida += nova + "\r\n";
    }
    FILE* arquivo = nullptr;
    if (fopen_s(&arquivo, caminho.c_str(), "wb") == 0 && arquivo) {
        fwrite(saida.data(), 1, saida.size(), arquivo);
        fclose(arquivo);
    }
}

void Config_Carregar() {
    std::string caminho = PastaDoConsole() + "config.txt";
    if (!ArquivoExiste(caminho)) {
        FILE* novo = nullptr;
        if (fopen_s(&novo, caminho.c_str(), "wb") == 0 && novo) {
            fputs(CONFIG_PADRAO, novo);
            fclose(novo);
        }
    }
    std::string conteudo;
    if (!LerArquivo(caminho, conteudo)) {
        Registrar("config: sem arquivo, valem os valores de fabrica");
        return;
    }
    size_t inicio = 0;
    while (inicio < conteudo.size()) {
        size_t fim = conteudo.find('\n', inicio);
        if (fim == std::string::npos) {
            fim = conteudo.size();
        }
        std::string texto = Aparar(conteudo.substr(inicio, fim - inicio));
        inicio = fim + 1;
        if (texto.empty() || texto[0] == '#') {
            continue;
        }
        size_t igual = texto.find('=');
        if (igual == std::string::npos) {
            continue;
        }
        std::string chave = Minusculas(Aparar(texto.substr(0, igual)));
        std::string valor = Aparar(texto.substr(igual + 1));
        for (size_t i = 0; i < valor.size(); i++) {
            if (valor[i] == ',') {
                valor[i] = '.';         // número com vírgula também vale
            }
        }
        if (chave == "tecla_abrir") {
            g_config.teclaAbrir1 = TeclaPeloNome(valor, 0);
        } else if (chave == "tecla_abrir_2") {
            g_config.teclaAbrir2 = TeclaPeloNome(valor, VK_F1);
        } else if (chave == "escala") {
            float numero = (float)atof(valor.c_str());
            g_config.escala = (numero >= 0.8f && numero <= 2.0f) ? numero : 0.0f;
        } else if (chave == "opacidade") {
            float numero = (float)atof(valor.c_str());
            if (numero >= 0.3f && numero <= 1.0f) {
                g_config.opacidade = numero;
            }
        } else if (chave == "aviso_segundos") {
            float numero = (float)atof(valor.c_str());
            if (numero >= 0.0f && numero <= 60.0f) {
                g_config.avisoSegundos = numero;
            }
        } else if (chave == "seta_do_mouse") {
            std::string escolha = Minusculas(valor);
            g_config.seta = escolha == "console" ? SETA_DO_CONSOLE : (escolha == "sistema" || escolha == "windows") ? SETA_DO_WINDOWS : SETA_AUTOMATICA;
        } else if (chave == "idioma") {
            int escolhido = Idioma_PeloCodigo(Minusculas(valor));
            if (escolhido >= 0) {
                g_idioma = escolhido;
            }
        } else if (chave == "aviso_de_memoria") {
            int numero = atoi(valor.c_str());
            if (numero >= 0 && numero <= 65536) {
                g_config.avisoDeMemoria = numero;
            }
        } else if (chave == "imagens") {
            std::string escolha = SemAcento(valor);
            g_config.imagens = (escolha == "nao" || escolha == "0" || escolha == "no" || escolha == "off") ? 0 : 1;
        }
    }
    Registrar("config: tecla1=%d tecla2=%d escala=%.2f opacidade=%.2f aviso=%.1fs seta=%s memoria=%dMB imagens=%s", g_config.teclaAbrir1,
              g_config.teclaAbrir2, g_config.escala, g_config.opacidade, g_config.avisoSegundos,
              g_config.seta == SETA_DO_CONSOLE ? "console" : (g_config.seta == SETA_DO_WINDOWS ? "sistema" : "auto"), g_config.avisoDeMemoria,
              g_config.imagens ? "sim" : "nao");
}
