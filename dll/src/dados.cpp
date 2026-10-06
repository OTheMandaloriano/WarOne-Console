// Itens, caixas e conquistas para as listas de escolha do painel.
//
// Vêm de ConsoleWarOne\dados.txt, gerado a partir dos arquivos do emulador e dos textos do próprio jogo
// (servidor/ferramentas/gerar_lista_de_itens.py). Sem o arquivo o painel continua de pé: os campos que seriam
// lista viram campo de digitar.
#include "comum.h"

#include <cstring>

static std::vector<Dado> g_itens, g_armas, g_equipamentos, g_caixas, g_conquistas, g_vazia;

static const char* const GRUPOS_DE_ARMA[] = { "Fuzil de assalto", "Metralhadora", "Escopeta", "Submetralhadora", "Fuzil de precisão",
                                              "Pistola", "Corpo a corpo", nullptr };
static const char* const GRUPOS_DE_EQUIPAMENTO[] = { "Capacete", "Colete", "Luvas", "Calçados", "Traje", nullptr };

std::string Dados_Caminho() {
    return PastaDoConsole() + "dados.txt";
}

static bool EstaEm(const std::string& grupo, const char* const* lista) {
    for (int i = 0; lista[i]; i++) {
        if (grupo == lista[i]) {
            return true;
        }
    }
    return false;
}

static std::vector<std::string> Partes(const std::string& linha) {
    std::vector<std::string> partes;
    size_t inicio = 0;
    while (true) {
        size_t barra = linha.find('|', inicio);
        if (barra == std::string::npos) {
            partes.push_back(Aparar(linha.substr(inicio)));
            break;
        }
        partes.push_back(Aparar(linha.substr(inicio, barra - inicio)));
        inicio = barra + 1;
    }
    return partes;
}

void Dados_Carregar() {
    g_itens.clear();
    g_armas.clear();
    g_equipamentos.clear();
    g_caixas.clear();
    g_conquistas.clear();
    std::string conteudo;
    if (!LerArquivo(Dados_Caminho(), conteudo)) {
        Registrar("dados: sem o arquivo dados.txt; as listas de itens, caixas e conquistas ficam vazias");
        return;
    }
    std::string secao;
    size_t inicio = 0;
    while (inicio < conteudo.size()) {
        size_t fim = conteudo.find('\n', inicio);
        if (fim == std::string::npos) {
            fim = conteudo.size();
        }
        std::string linha = Aparar(conteudo.substr(inicio, fim - inicio));
        inicio = fim + 1;
        if (linha.empty() || linha[0] == '#') {
            continue;
        }
        if (linha[0] == '[' && linha[linha.size() - 1] == ']') {
            secao = Minusculas(linha.substr(1, linha.size() - 2));
            continue;
        }
        std::vector<std::string> p = Partes(linha);
        if (p.size() < 2 || p[0].empty()) {
            continue;
        }
        Dado dado;
        dado.valor = p[0];
        dado.rotulo = p[1].empty() ? p[0] : p[1];
        dado.busca = SemAcento(dado.rotulo + " " + dado.valor);
        if (secao == "itens") {
            dado.grupo = p.size() > 2 ? p[2] : "";
            dado.extra = p.size() > 3 ? p[3] : "";
            g_itens.push_back(dado);
            if (EstaEm(dado.grupo, GRUPOS_DE_ARMA)) {
                g_armas.push_back(dado);
            } else if (EstaEm(dado.grupo, GRUPOS_DE_EQUIPAMENTO)) {
                g_equipamentos.push_back(dado);
            }
        } else if (secao == "caixas") {
            dado.grupo = "Warbox";
            dado.extra = p.size() > 2 ? p[2] : "";
            g_caixas.push_back(dado);
        } else if (secao == "conquistas") {
            dado.grupo = "Conquista";
            g_conquistas.push_back(dado);
        }
    }
    Registrar("dados: %d itens (%d armas, %d equipamentos), %d caixas, %d conquistas", (int)g_itens.size(), (int)g_armas.size(),
              (int)g_equipamentos.size(), (int)g_caixas.size(), (int)g_conquistas.size());
}

const std::vector<Dado>& Dados_Lista(ListaDeDados lista) {
    switch (lista) {
        case LISTA_ITENS: return g_itens;
        case LISTA_ARMAS: return g_armas;
        case LISTA_EQUIPAMENTOS: return g_equipamentos;
        case LISTA_CAIXAS: return g_caixas;
        case LISTA_CONQUISTAS: return g_conquistas;
        default: return g_vazia;
    }
}

ListaDeDados Dados_PeloNome(const std::string& nome) {
    std::string n = SemAcento(Aparar(nome));
    if (n == "itens" || n == "item") return LISTA_ITENS;
    if (n == "armas" || n == "arma") return LISTA_ARMAS;
    if (n == "equipamentos" || n == "equipamento") return LISTA_EQUIPAMENTOS;
    if (n == "caixas" || n == "caixa" || n == "warbox") return LISTA_CAIXAS;
    if (n == "conquistas" || n == "conquista") return LISTA_CONQUISTAS;
    if (n == "missoes" || n == "missao") return LISTA_MISSOES;
    return LISTA_NENHUMA;
}
