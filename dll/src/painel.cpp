// Painel: os controles (botão, caixa de marcar, barra, lista, entrega) vêm de um arquivo de texto na pasta
// do console, para a equipe montar o próprio painel sem recompilar nada.
#include "comum.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

static const char* const PAINEL_PADRAO =
    "# Painel do Console WarOne\r\n"
    "#\r\n"
    "# Cada linha vira um controle na aba Painel. Depois de mudar este arquivo, aperte Recarregar na aba Painel.\r\n"
    "# As partes de uma linha são separadas por uma barra vertical. A última parte, quando sobra, é a dica.\r\n"
    "#\r\n"
    "#   [Título]                                        começa um grupo de controles\r\n"
    "#   botao | Rótulo | linha de comando | dica        executa a linha ao clicar\r\n"
    "#   entrega | Rótulo | lista                        entrega um item a um jogador (lista: armas, equipamentos, itens)\r\n"
    "#   caixa | Rótulo | variável | desligado | ligado  caixa de marcar; os dois valores são o que vai para a variável\r\n"
    "#   barra | Rótulo | variável | mínimo | máximo | passo\r\n"
    "#   lista | Rótulo | variável | Nome=valor | Nome=valor | ...\r\n"
    "#   texto | Rótulo | variável                       campo para digitar o valor\r\n"
    "#   nota  | Um texto qualquer\r\n"
    "#\r\n"
    "# Na linha de comando do botão, o que estiver entre chaves vira um campo para preencher antes de enviar:\r\n"
    "#   {apelido}                 campo de digitar; o nome entre as chaves é a dica que aparece nele\r\n"
    "#   {caixa:caixas}            lista de escolha com busca. Listas prontas: armas, equipamentos, itens, caixas,\r\n"
    "#                             conquistas e missoes (a de missões vem do servidor quando a lista é aberta)\r\n"
    "#   {modo:a=Fácil,b=Difícil}  lista de escolha com as opções escritas aqui mesmo (valor=nome que aparece)\r\n"
    "#\r\n"
    "# Linha que começa com /remote vai para o servidor, como no chat. As outras vão para o console do jogo.\r\n"
    "# Variável protegida (CHEAT) o jogo não deixa mudar; o painel mostra o controle apagado.\r\n"
    "\r\n"
    "[Partida]\r\n"
    "botao | Pausar inimigos | /remote pausar | Para os inimigos da partida da sua sala\r\n"
    "botao | Soltar inimigos | /remote soltar | Solta os inimigos que foram pausados\r\n"
    "botao | Virar dono da sala | /remote king\r\n"
    "botao | Jogadores conectados | /remote online\r\n"
    "botao | Trocar a missão da sala | /remote funmap {missão:missoes} | Escolha a missão pelo nome. Use antes de iniciar a partida\r\n"
    "\r\n"
    "[Itens]\r\n"
    "entrega | Entregar arma | armas\r\n"
    "entrega | Entregar equipamento | equipamentos\r\n"
    "entrega | Entregar qualquer item | itens\r\n"
    "botao | Dar experiência | /remote giveitem {apelido} exp_item_01 q {quantidade}\r\n"
    "botao | Dar GP | /remote giveitem {apelido} game_money_item_01 q {quantidade}\r\n"
    "botao | Dar Crown | /remote giveitem {apelido} crown_money_item_01 q {quantidade}\r\n"
    "\r\n"
    "[Warbox]\r\n"
    "botao | Ver os prêmios e as chances | /remote premios {caixa:caixas} | Lista os prêmios da caixa, do mais raro ao mais comum\r\n"
    "botao | Abrir uma caixa para o jogador | /remote giveitem {apelido} {caixa:caixas} u 0 | A caixa é aberta na hora e o jogador recebe os prêmios sorteados\r\n"
    "botao | Contagem da garantia do jogador | /remote caixas {apelido} | Só as caixas com arma Gold têm garantia\r\n"
    "\r\n"
    "[Conquistas]\r\n"
    "botao | Entregar conquista | /remote giveachievement {apelido} {conquista:conquistas}\r\n"
    "\r\n"
    "[Jogadores]\r\n"
    "botao | Desconectar jogador | /remote kick {apelido}\r\n"
    "botao | Jogador para observador | /remote observer {apelido} | Repetir o comando desfaz a troca\r\n"
    "botao | Bloquear conta | /remote ban {apelido} | Dura cerca de 10 anos e não tem comando para desfazer\r\n"
    "\r\n"
    "[Imagem]\r\n"
    "lista | Qualidade geral | sys_spec | Baixa=1 | Média=2 | Alta=3 | Muito alta=4\r\n"
    "caixa | Sincronia vertical | r_VSync | 0 | 1\r\n"
    "barra | Limite de quadros por segundo (0 = sem limite) | sys_MaxFPS | 0 | 240 | 5\r\n"
    "barra | Campo de visão | cl_fov | 50 | 100 | 1\r\n"
    "barra | Gama | r_Gamma | 0.5 | 2 | 0.05\r\n"
    "barra | Brilho | r_Brightness | 0 | 1 | 0.05\r\n"
    "barra | Contraste | r_Contrast | 0 | 1 | 0.05\r\n"
    "lista | Filtro anisotrópico | r_TexMaxAnisotropy | Desligado=1 | 2x=2 | 4x=4 | 8x=8 | 16x=16\r\n"
    "caixa | Sombras | e_Shadows | 0 | 1\r\n"
    "barra | Distância de visão | e_ViewDistRatio | 20 | 100 | 5\r\n"
    "\r\n"
    "[Som]\r\n"
    "barra | Volume geral | s_GameMasterVolume | 0 | 1 | 0.05\r\n"
    "barra | Volume da música | s_MusicVolume | 0 | 1 | 0.05\r\n"
    "barra | Volume dos efeitos | s_SFXVolume | 0 | 1 | 0.05\r\n"
    "barra | Volume das falas | s_DialogVolume | 0 | 1 | 0.05\r\n"
    "\r\n"
    "[Mouse e controles]\r\n"
    "barra | Sensibilidade do mouse | cl_sensitivity | 1 | 100 | 1\r\n"
    "caixa | Inverter o eixo vertical | cl_invertMouse | 0 | 1\r\n"
    "caixa | Agachar alternando | cl_crouchToggle | 0 | 1\r\n"
    "caixa | Mira alternando | cl_zoomToggle | 0 | 1\r\n"
    "\r\n"
    "[Capturas]\r\n"
    "botao | Capturar a tela | r_GetScreenShot 1 | Grava uma imagem na pasta de capturas do jogo\r\n";

std::string Painel_Caminho() {
    return PastaDoConsole() + "painel.txt";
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

// Número com ponto ou vírgula. Devolve false se o texto não é número.
static bool Numero(const std::string& texto, double* valor) {
    std::string limpo = Aparar(texto);
    for (size_t i = 0; i < limpo.size(); i++) {
        if (limpo[i] == ',') {
            limpo[i] = '.';
        }
    }
    if (limpo.empty()) {
        return false;
    }
    char* fim = nullptr;
    double numero = strtod(limpo.c_str(), &fim);
    if (!fim || *fim != 0) {
        return false;
    }
    *valor = numero;
    return true;
}

static Campo NovoCampo(const std::string& marca, const std::string& rotulo, TipoDeCampo tipo, ListaDeDados lista) {
    Campo campo;
    campo.marca = marca;
    campo.rotulo = rotulo;
    campo.tipo = tipo;
    campo.lista = lista;
    campo.filtro[0] = 0;
    return campo;
}

// "valor=Nome,valor=Nome" -> opções. Devolve false se alguma parte não tem o sinal de igual.
static bool LerOpcoes(const std::string& texto, std::vector<Opcao>& opcoes) {
    size_t inicio = 0;
    while (inicio <= texto.size()) {
        size_t virgula = texto.find(',', inicio);
        if (virgula == std::string::npos) {
            virgula = texto.size();
        }
        std::string parte = Aparar(texto.substr(inicio, virgula - inicio));
        inicio = virgula + 1;
        if (parte.empty()) {
            continue;
        }
        size_t igual = parte.find('=');
        if (igual == std::string::npos) {
            return false;
        }
        Opcao opcao;
        opcao.valor = Aparar(parte.substr(0, igual));
        opcao.rotulo = Aparar(parte.substr(igual + 1));
        opcoes.push_back(opcao);
    }
    return opcoes.size() >= 2;
}

// Acha os campos entre chaves da linha de comando de um botão.
static bool AcharCampos(Controle& controle, std::string& erro) {
    size_t posicao = 0;
    while (true) {
        size_t abre = controle.alvo.find('{', posicao);
        if (abre == std::string::npos) {
            break;
        }
        size_t fecha = controle.alvo.find('}', abre);
        if (fecha == std::string::npos) {
            erro = T("falta fechar uma chave na linha de comando");
            return false;
        }
        std::string dentro = controle.alvo.substr(abre + 1, fecha - abre - 1);
        std::string marca = "{" + dentro + "}";
        size_t doisPontos = dentro.find(':');
        if (doisPontos == std::string::npos) {
            controle.campos.push_back(NovoCampo(marca, Aparar(dentro), CAMPO_TEXTO, LISTA_NENHUMA));
        } else {
            std::string rotulo = Aparar(dentro.substr(0, doisPontos));
            std::string tipo = Aparar(dentro.substr(doisPontos + 1));
            ListaDeDados lista = Dados_PeloNome(tipo);
            if (lista != LISTA_NENHUMA) {
                controle.campos.push_back(NovoCampo(marca, rotulo, CAMPO_DADOS, lista));
            } else {
                Campo campo = NovoCampo(marca, rotulo, CAMPO_OPCOES, LISTA_NENHUMA);
                if (!LerOpcoes(tipo, campo.opcoes)) {
                    char aviso[360];
                    _snprintf_s(aviso, sizeof(aviso), _TRUNCATE, T("não conheço a lista %s (as prontas são armas, equipamentos, itens, caixas, conquistas e missoes)"), tipo.c_str());
                    erro = aviso;
                    return false;
                }
                controle.campos.push_back(campo);
            }
        }
        posicao = fecha + 1;
    }
    return true;
}

static bool Interpretar(const std::vector<std::string>& p, Controle& c, std::string& erro) {
    std::string tipo = SemAcento(p[0]);
    c.minimo = 0;
    c.maximo = 1;
    c.passo = 0;
    c.valorDesligado = "0";
    c.valorLigado = "1";
    if (tipo == "nota") {
        c.tipo = CTL_NOTA;
        c.rotulo = p.size() > 1 ? p[1] : "";
        return true;
    }
    if (tipo == "entrega") {
        if (p.size() < 2 || p[1].empty()) {
            erro = T("a entrega precisa de um rótulo");
            return false;
        }
        ListaDeDados lista = p.size() > 2 && !p[2].empty() ? Dados_PeloNome(p[2]) : LISTA_ITENS;
        if (lista != LISTA_ITENS && lista != LISTA_ARMAS && lista != LISTA_EQUIPAMENTOS) {
            erro = T("a lista da entrega é armas, equipamentos ou itens");
            return false;
        }
        c.tipo = CTL_ENTREGA;
        c.rotulo = p[1];
        c.alvo = "/remote giveitem";
        c.dica = p.size() > 3 ? p[3] : "";
        c.campos.push_back(NovoCampo("", "apelido", CAMPO_TEXTO, LISTA_NENHUMA));
        c.campos.push_back(NovoCampo("", "item", CAMPO_DADOS, lista));
        Campo forma = NovoCampo("", "forma", CAMPO_OPCOES, LISTA_NENHUMA);
        LerOpcoes("d=Definitivo com desgaste,u=Definitivo sem desgaste,e=Por prazo,q=Quantidade", forma.opcoes);
        c.campos.push_back(forma);
        c.campos.push_back(NovoCampo("", "valor", CAMPO_TEXTO, LISTA_NENHUMA));
        return true;
    }
    if (p.size() < 3 || p[1].empty() || p[2].empty()) {
        erro = T("faltam partes (tipo | rótulo | variável ou comando)");
        return false;
    }
    c.rotulo = p[1];
    c.alvo = p[2];
    if (tipo == "botao") {
        c.tipo = CTL_BOTAO;
        c.dica = p.size() > 3 ? p[3] : "";
        return AcharCampos(c, erro);
    }
    if (c.alvo.find(' ') != std::string::npos) {
        erro = T("o nome da variável não pode ter espaço");
        return false;
    }
    if (tipo == "caixa") {
        c.tipo = CTL_CAIXA;
        if (p.size() > 3 && !p[3].empty()) c.valorDesligado = p[3];
        if (p.size() > 4 && !p[4].empty()) c.valorLigado = p[4];
        c.dica = p.size() > 5 ? p[5] : "";
        return true;
    }
    if (tipo == "barra") {
        c.tipo = CTL_BARRA;
        if (p.size() < 5 || !Numero(p[3], &c.minimo) || !Numero(p[4], &c.maximo) || c.maximo <= c.minimo) {
            erro = T("a barra precisa de mínimo e máximo em número, com o máximo maior");
            return false;
        }
        size_t proxima = 5;
        if (p.size() > proxima && Numero(p[proxima], &c.passo)) {
            proxima++;
        }
        if (c.passo < 0) {
            c.passo = 0;
        }
        c.dica = p.size() > proxima ? p[proxima] : "";
        return true;
    }
    if (tipo == "lista") {
        c.tipo = CTL_LISTA;
        for (size_t i = 3; i < p.size(); i++) {
            size_t igual = p[i].rfind('=');
            if (igual == std::string::npos) {
                if (i == p.size() - 1 && !c.opcoes.empty()) {
                    c.dica = p[i];
                    break;
                }
                erro = T("cada opção da lista é Nome=valor");
                return false;
            }
            Opcao opcao;
            opcao.rotulo = Aparar(p[i].substr(0, igual));
            opcao.valor = Aparar(p[i].substr(igual + 1));
            c.opcoes.push_back(opcao);
        }
        if (c.opcoes.size() < 2) {
            erro = T("a lista precisa de pelo menos duas opções");
            return false;
        }
        return true;
    }
    if (tipo == "texto") {
        c.tipo = CTL_TEXTO;
        c.dica = p.size() > 3 ? p[3] : "";
        c.campos.push_back(NovoCampo("", "valor novo", CAMPO_TEXTO, LISTA_NENHUMA));
        return true;
    }
    char aviso[200];
    _snprintf_s(aviso, sizeof(aviso), _TRUNCATE, T("tipo de controle desconhecido: %s"), p[0].c_str());
    erro = aviso;
    return false;
}

void Painel_Carregar(Painel& painel) {
    painel.secoes.clear();
    painel.erros.clear();
    painel.caminho = Painel_Caminho();

    if (!ArquivoExiste(painel.caminho)) {
        FILE* novo = nullptr;
        if (fopen_s(&novo, painel.caminho.c_str(), "wb") == 0 && novo) {
            fputs(PAINEL_PADRAO, novo);
            fclose(novo);
            Registrar("painel: arquivo criado com o painel padrao");
        }
    }

    std::string conteudo;
    if (!LerArquivo(painel.caminho, conteudo)) {
        conteudo = PAINEL_PADRAO;       // pasta sem permissão de escrita: o painel padrão vale mesmo assim
    }

    int numero = 0;
    size_t inicio = 0;
    while (inicio <= conteudo.size()) {
        size_t fim = conteudo.find('\n', inicio);
        if (fim == std::string::npos) {
            fim = conteudo.size();
        }
        std::string linha = Aparar(conteudo.substr(inicio, fim - inicio));
        inicio = fim + 1;
        numero++;
        if (linha.empty() || linha[0] == '#') {
            continue;
        }
        if (linha[0] == '[' && linha[linha.size() - 1] == ']') {
            Secao secao;
            secao.titulo = Aparar(linha.substr(1, linha.size() - 2));
            painel.secoes.push_back(secao);
            continue;
        }
        Controle controle;
        std::string erro;
        controle.linhaDoArquivo = numero;
        if (!Interpretar(Partes(linha), controle, erro)) {
            char aviso[500];
            sprintf_s(aviso, T("linha %d: %s"), numero, erro.c_str());
            painel.erros.push_back(aviso);
            continue;
        }
        if (painel.secoes.empty()) {
            Secao secao;
            secao.titulo = "Geral";
            painel.secoes.push_back(secao);
        }
        painel.secoes.back().controles.push_back(controle);
    }
    int total = 0;
    for (size_t i = 0; i < painel.secoes.size(); i++) {
        total += (int)painel.secoes[i].controles.size();
    }
    Registrar("painel: %d grupos, %d controles, %d linhas com erro", (int)painel.secoes.size(), total, (int)painel.erros.size());
}
