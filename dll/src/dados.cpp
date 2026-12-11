// Itens, caixas e conquistas para as listas de escolha do painel.
//
// Vêm de ConsoleWarOne\dados.txt, gerado a partir dos arquivos do emulador e dos textos do próprio jogo
// (servidor/ferramentas/gerar_lista_de_itens.py). Sem o arquivo o painel continua de pé: os campos que seriam
// lista viram campo de digitar.
#include "comum.h"

#include <algorithm>
#include <cstring>
#include <unordered_map>
#include <utility>

static std::vector<Dado> g_itens, g_armas, g_equipamentos, g_caixas, g_conquistas, g_vazia;
struct RelacaoPendente {
    std::string base, socket, item;
};
struct VinculoVisualPendente {
    std::string oferta, skin;
};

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

static std::vector<std::string> SepararLista(const std::string& texto, char delimitador) {
    std::vector<std::string> saida;
    std::size_t inicio = 0;
    while (inicio < texto.size()) {
        std::size_t fim = texto.find(delimitador, inicio);
        if (fim == std::string::npos) fim = texto.size();
        std::string valor = Aparar(texto.substr(inicio, fim - inicio));
        if (!valor.empty() && std::find(saida.begin(), saida.end(), valor) == saida.end()) saida.push_back(std::move(valor));
        inicio = fim + 1;
    }
    return saida;
}

static std::string ItemSemShop(const std::string& nome) {
    std::string resultado = Minusculas(Aparar(nome));
    constexpr char sufixo[] = "_shop";
    if (resultado.size() >= sizeof(sufixo) - 1 &&
        resultado.compare(resultado.size() - (sizeof(sufixo) - 1), sizeof(sufixo) - 1, sufixo) == 0) {
        resultado.resize(resultado.size() - (sizeof(sufixo) - 1));
    }
    return resultado;
}

void Dados_Carregar() {
    g_itens.clear();
    g_armas.clear();
    g_equipamentos.clear();
    g_caixas.clear();
    g_conquistas.clear();
    std::vector<RelacaoPendente> relacoes;
    std::vector<VinculoVisualPendente> visuais;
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
            dado.classesXml = p.size() > 4 ? p[4] : "";
            dado.categoriaXml = p.size() > 5 ? p[5] : "";
            dado.tipoRaizXml = p.size() > 7 ? p[7] : "";
            if (p.size() > 6) dado.slotsXml = SepararLista(p[6], ',');
            const std::string slotsRaw = p.size() > 6 ? p[6] : "";
            dado.busca = SemAcento(dado.rotulo + " " + dado.valor + " " + dado.grupo + " " +
                                   dado.classesXml + " " + dado.categoriaXml + " " + dado.tipoRaizXml + " " + slotsRaw);
            g_itens.push_back(dado);
        } else if (secao == "caixas") {
            dado.grupo = "Warbox";
            dado.extra = p.size() > 2 ? p[2] : "";
            g_caixas.push_back(dado);
        } else if (secao == "conquistas") {
            dado.grupo = "Conquista";
            g_conquistas.push_back(dado);
        } else if (secao == "compatibilidade" && p.size() >= 3) {
            relacoes.push_back({p[0], p[1], p[2]});
        } else if (secao == "visuais" && p.size() >= 2) {
            visuais.push_back({p[0], p[1]});
        }
    }

    std::unordered_map<std::string, std::size_t> porNome;
    porNome.reserve(g_itens.size() * 2);
    for (std::size_t i = 0; i < g_itens.size(); i++) {
        const std::string nome = Minusculas(g_itens[i].valor);
        const std::string base = ItemSemShop(g_itens[i].valor);
        porNome.emplace(nome, i);
        porNome.emplace(base, i);
        porNome.emplace(base + "_shop", i);
    }
    auto acharItem = [&](const std::string& nome) -> Dado* {
        auto it = porNome.find(Minusculas(Aparar(nome)));
        if (it == porNome.end()) it = porNome.find(ItemSemShop(nome));
        return it == porNome.end() ? nullptr : &g_itens[it->second];
    };
    std::size_t relacoesAplicadas = 0, visuaisAplicados = 0;
    for (const RelacaoPendente& relacao : relacoes) {
        Dado* item = acharItem(relacao.item);
        if (!item) continue;
        auto existe = std::find_if(item->compatibilidades.begin(), item->compatibilidades.end(), [&](const CompatibilidadeDeDado& atual) {
            return Minusculas(atual.armaBase) == Minusculas(relacao.base) && Minusculas(atual.socket) == Minusculas(relacao.socket);
        });
        if (existe == item->compatibilidades.end()) item->compatibilidades.push_back({relacao.base, relacao.socket});
        item->busca = SemAcento(item->busca + " " + relacao.base + " " + relacao.socket);
        ++relacoesAplicadas;
    }
    for (const VinculoVisualPendente& vinculo : visuais) {
        Dado* skin = acharItem(vinculo.skin);
        if (!skin) continue;
        if (std::find(skin->ofertasVisuaisArma.begin(), skin->ofertasVisuaisArma.end(), vinculo.oferta) == skin->ofertasVisuaisArma.end()) {
            skin->ofertasVisuaisArma.push_back(vinculo.oferta);
        }
        skin->busca = SemAcento(skin->busca + " " + vinculo.oferta);
        ++visuaisAplicados;
    }
    g_armas.clear();
    g_equipamentos.clear();
    for (const Dado& item : g_itens) {
        if (EstaEm(item.grupo, GRUPOS_DE_ARMA)) g_armas.push_back(item);
        else if (EstaEm(item.grupo, GRUPOS_DE_EQUIPAMENTO)) g_equipamentos.push_back(item);
    }
    Registrar("dados: %d itens (%d armas, %d equipamentos), %d caixas, %d conquistas", (int)g_itens.size(), (int)g_armas.size(),
              (int)g_equipamentos.size(), (int)g_caixas.size(), (int)g_conquistas.size());
    Registrar("dados XML: classes/categoria/tipo/slots preservados; compatibilidades=%d, vínculos de skins=%d",
              (int)relacoesAplicadas, (int)visuaisAplicados);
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

bool Dados_CompatibilidadeEncontrada(const Dado& item, const std::string& armaBase) {
    const std::string busca = Minusculas(Aparar(armaBase));
    if (busca.empty()) return !item.compatibilidades.empty();
    for (const CompatibilidadeDeDado& relacao : item.compatibilidades) {
        if (Minusculas(relacao.armaBase).find(busca) != std::string::npos) return true;
    }
    return false;
}

bool Dados_VinculoVisualEncontrado(const Dado& item, const std::string& ofertaArma) {
    const std::string busca = Minusculas(Aparar(ofertaArma));
    if (busca.empty()) return !item.ofertasVisuaisArma.empty();
    for (const std::string& oferta : item.ofertasVisuaisArma) {
        if (Minusculas(oferta).find(busca) != std::string::npos) return true;
    }
    return false;
}
