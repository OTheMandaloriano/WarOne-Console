# -*- coding: utf-8 -*-
"""Monta a lista de itens em português a partir dos dados exportados do kit (pasta dados) e dos textos do jogo.
Gera:
  servidor/emulador/scripts/admin_nomes.json   nomes para os comandos /remote item, caixas e findachievements
  docs/ITENS.md                                guia para a equipe: o que é cada item e como entregar
  docs/itens.csv                               a lista inteira, para abrir em planilha
  docs/WARBOX.md                               o que cada caixa entrega e com que chance
  dll/dados/dados.txt                          itens, caixas e conquistas para as listas do painel
Uso: python ferramentas/gerar_lista_de_itens.py [--textos pasta] [--conferir]
     --conferir não grava: só avisa se os arquivos gerados estão diferentes do que sairia agora."""
import argparse, collections, csv, io, json, os, sys

import caixas
import textos_do_jogo

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TEXTOS_PADRAO = os.environ.get("WARONE_LEGACY_TEXTS")

# Nome de cada categoria do jogo em português. As palavras que o jogo já usa foram mantidas (Warbox, Booster,
# Medkit, Traje); as outras são as de uso comum na comunidade.
CATEGORIAS = {
    "AssaultRifle": "Fuzil de assalto", "Machinegun": "Metralhadora", "Shotgun": "Escopeta",
    "SMG": "Submetralhadora", "SniperRifle": "Fuzil de precisão", "Pistol": "Pistola", "Melee": "Corpo a corpo",
    "Grenade": "Granada e explosivo", "explosive": "Granada e explosivo", "PveOnlyShared": "Arma especial de missão",
    "Helmet": "Capacete", "Vest": "Colete", "Gloves": "Luvas", "Boots": "Calçados", "skin": "Traje",
    "ammopack": "Pacote de munição", "medkit": "Medkit", "armorkit": "Kit de colete", "defibrillator": "Desfibrilador",
    "RandomBox": "Warbox", "Bundle": "Pacote", "booster": "Booster", "contract": "Contrato",
    "ResurrectionCoins": "Moeda de ressurreição", "MissionAccessToken": "Acesso a missão",
    "ClanCreation": "Criação de clã", "TopPrizeToken": "Ficha de Warbox",
    "attachment": "Acessório de arma", "Face": "Rosto do personagem", "decal": "Emblema",
    "primarySkin": "Visual de arma", "secondarySkin": "Visual de arma", "meleeSkin": "Visual de arma",
}
TIPOS_DE_LOJA = {
    "exp": "Experiência e moedas", "game_money": "Experiência e moedas", "crown_money": "Experiência e moedas",
    "cry_money": "Experiência e moedas", "meta_game": "Conquista liberada por item", "key": "Chave de caixa",
}
CLASSES = {"R": "Fuzileiro", "M": "Médico", "E": "Engenheiro", "S": "Sniper"}

# O que o emulador faz com cada tipo de item de loja (scripts/profile.js, giveGameItem).
SEM_TRATAMENTO = {
    "cry_money": "o emulador não tem tratamento para este tipo; o Cash não é entregue por item",
    "key": "o emulador não tem tratamento para este tipo",
    "top_prize_token": "o emulador não tem tratamento para este tipo; a garantia é contada por dentro",
}
FORMA_FIXA = {
    "exp": "q 1000", "game_money": "q 1000", "crown_money": "q 100", "random_box": "u 0", "bundle": "u 0",
    "meta_game": "u 0", "booster": "e 7d", "coin": "q 5", "mission_access": "q 5", "clan": "q 1",
}
OBSERVACAO = {
    "exp": "o número é a experiência entregue",
    "game_money": "o número é o valor em GP",
    "crown_money": "o número é o valor em Crown",
    "random_box": "a caixa é aberta na hora e o jogador recebe os prêmios sorteados",
    "bundle": "o pacote é aberto na hora e o jogador recebe tudo o que ele contém",
    "meta_game": "libera a conquista ligada ao item",
    "contract": "contrato se aceita pela tela de contratos; não entregue por comando",
}

SECOES = [
    ("Armas", ["Fuzil de assalto", "Metralhadora", "Escopeta", "Submetralhadora", "Fuzil de precisão", "Pistola",
               "Corpo a corpo", "Arma especial de missão"]),
    ("Equipamento", ["Capacete", "Colete", "Luvas", "Calçados", "Traje"]),
    ("Utilidades de classe e consumíveis", ["Granada e explosivo", "Pacote de munição", "Medkit", "Kit de colete",
                                            "Desfibrilador", "Moeda de ressurreição", "Acesso a missão"]),
    ("Loja", ["Experiência e moedas", "Booster", "Warbox", "Pacote", "Conquista liberada por item", "Criação de clã"]),
]
FORA_DO_GUIA = ["Acessório de arma", "Rosto do personagem", "Emblema", "Visual de arma", "Contrato", "Ficha de Warbox",
                "Chave de caixa", "Outros"]


def grupo_de(item):
    if item["tipoDeLoja"] in TIPOS_DE_LOJA:
        return TIPOS_DE_LOJA[item["tipoDeLoja"]]
    if item["tipoDeLoja"] == "coin":
        return "Moeda de ressurreição"
    if item["categoria"] in CATEGORIAS:
        return CATEGORIAS[item["categoria"]]
    if item["tipo"] == "attachment" or item["pasta"] == "Accessories":
        return "Acessório de arma"
    return "Outros"


def classes_de(item):
    letras = [l for l in "RMES" if l in (item["classes"] or "").upper()]
    if len(letras) == 4 or not letras:
        return "todas" if letras else ""
    return ", ".join(CLASSES[l] for l in letras)


def forma_de_venda(ofertas):
    """A forma mais comum com que a loja vende o item: (letra, valor)."""
    contagem = collections.Counter()
    for o in ofertas:
        if o["durabilidade"]:
            contagem[("d", "0")] += 1
        elif o["prazo"]:
            numero, unidade = o["prazo"].split(" ")
            contagem[("e", numero + {"hour": "h", "day": "d", "month": "m"}[unidade])] += 1
        elif o["quantidade"]:
            contagem[("q", str(o["quantidade"]))] += 1
        else:
            contagem[("u", "0")] += 1
    if not contagem:
        return None
    # durabilidade primeiro: quem pede um item por comando quase sempre quer o definitivo
    for letra in ("d", "u", "q", "e"):
        escolhas = [(n, forma) for forma, n in contagem.items() if forma[0] == letra]
        if escolhas:
            return max(escolhas)[1]
    return None


def forma_de(item, ofertas, grupo):
    """Devolve (forma sugerida ou vazio, observação)."""
    tipo = item["tipoDeLoja"]
    if tipo in SEM_TRATAMENTO:
        return "", SEM_TRATAMENTO[tipo]
    if tipo == "contract":
        return "", OBSERVACAO["contract"]
    if tipo in FORMA_FIXA:
        return FORMA_FIXA[tipo], OBSERVACAO.get(tipo, "")
    vendida = forma_de_venda(ofertas)
    if vendida:
        return " ".join(vendida), ""
    if grupo in ("Granada e explosivo",) and item["nome"].endswith("_c"):
        return "q 5", ""
    if grupo in ("Traje", "Acessório de arma", "Visual de arma"):
        return "u 0", ""
    if grupo in ("Rosto do personagem", "Emblema", "Outros"):
        return "", "uso interno do jogo"
    return "d 0", ""


def montar(pasta_textos):
    tabela = textos_do_jogo.carregar(pasta_textos)
    with io.open(os.path.join(RAIZ, "dados", "itens_do_emulador.json"), encoding="utf-8") as f:
        itens = json.load(f)
    with io.open(os.path.join(RAIZ, "dados", "ofertas_da_loja.json"), encoding="utf-8") as f:
        ofertas = json.load(f)
    with io.open(os.path.join(RAIZ, "dados", "conquistas_do_emulador.json"), encoding="utf-8") as f:
        conquistas = json.load(f)
    por_item = collections.defaultdict(list)
    for o in ofertas:
        por_item[o["nome"]].append(o)

    registros = []
    for item in itens:
        grupo = grupo_de(item)
        forma, observacao = forma_de(item, por_item.get(item["nome"], []), grupo)
        registros.append({
            "nome": item["nome"],
            "portugues": textos_do_jogo.texto(tabela, item["chaveDoNome"]),
            "grupo": grupo,
            "classes": classes_de(item),
            "forma": forma,
            "observacao": observacao,
            "na_loja": "sim" if item["nome"] in por_item else "não",
            "pasta": item["pasta"],
            "categoria": item["categoria"],
            "tipo_de_loja": item["tipoDeLoja"],
            "caixa": item.get("caixa"),
        })
    lista_conquistas = []
    for c in sorted(conquistas, key=lambda c: c["id"]):
        lista_conquistas.append((c["id"], textos_do_jogo.texto(tabela, c["chaveDoNome"]),
                                 textos_do_jogo.texto(tabela, c["chaveDaDescricao"])))
    # Nome de cada missão, pela chave que o cache de missões do emulador usa
    missoes = {}
    for chave, (original, traducao, arquivo) in sorted(tabela.items()):
        if "_mission_" in chave and arquivo.startswith("text_missions") and not chave.endswith("_desc"):
            nome = textos_do_jogo.texto(tabela, chave)
            if nome and len(nome) <= 60:
                missoes[chave] = nome
    return registros, lista_conquistas, missoes


def premios_de_ouro(registros):
    """Caixas com prêmio de garantia: [(caixa, nome da caixa, prêmio, nome do prêmio, limite, chance em %)]"""
    nomes = {r["nome"]: r["portugues"] for r in registros}
    saida = []
    for r in registros:
        for grupo in r["caixa"] or []:
            for premio in grupo["itens"]:
                if premio["limite"] and "gold" in premio["nome"]:
                    # o sorteio do emulador escolhe um número de 0 a total-1 e o prêmio leva de 0 até o peso dele
                    chance = 100.0 * (premio["peso"] + 1) / grupo["pesoTotal"]
                    saida.append((r["nome"], r["portugues"], premio["nome"], nomes.get(premio["nome"], ""),
                                  premio["limite"], chance))
    return sorted(saida)


def json_do_emulador(registros, conquistas, missoes):
    dados = {
        "itens": [[r["nome"], r["portugues"], r["grupo"], r["forma"]] for r in registros],
        "conquistas": [[c[0], c[1]] for c in conquistas],
        "garantias": [[p[2], p[3], p[0], p[1], p[4]] for p in premios_de_ouro(registros)],
        "missoes": missoes,
    }
    return json.dumps(dados, ensure_ascii=False, separators=(",", ":"), indent=None).replace("],[", "],\n[") + "\n"


def milhar(numero):
    return "{:,}".format(numero).replace(",", ".")


def celula(texto):
    return (texto or "").replace("|", "/")


def guia(registros, conquistas):
    por_grupo = collections.defaultdict(list)
    for r in registros:
        por_grupo[r["grupo"]].append(r)
    com_nome = sum(1 for r in registros if r["portugues"])
    L = []
    L.append("# Itens do Level Up Local 3")
    L.append("")
    L.append("O que é cada item do jogo e como entregar a um jogador pelo chat. São %s itens que o emulador conhece; %s têm"
             % (milhar(len(registros)), milhar(com_nome)))
    L.append("nome em português nos textos do jogo. A lista inteira, com todos os campos, está em `itens.csv`.")
    L.append("")
    L.append("Este arquivo é gerado por `servidor/ferramentas/gerar_lista_de_itens.py`. Não edite à mão.")
    L.append("")
    L.append("## Como entregar um item")
    L.append("")
    L.append("```")
    L.append("/remote giveitem apelido item tipo valor")
    L.append("```")
    L.append("")
    L.append("| Parte | O que escrever |")
    L.append("|---|---|")
    L.append("| `apelido` | O apelido do jogador, como aparece no jogo. `@online` entrega a todos os conectados e `@all` a todas as contas |")
    L.append("| `item` | O nome interno do item (a segunda coluna das tabelas abaixo) |")
    L.append("| `tipo` e `valor` | A forma da entrega, na tabela a seguir. São sempre quatro partes: quando o valor não conta, escreva `0` |")
    L.append("")
    L.append("| Tipo | O jogador recebe | Valor | Exemplo |")
    L.append("|---|---|---|---|")
    L.append("| `d` | O item definitivo, com desgaste: gasta com o uso e conserta na oficina | não conta, escreva `0` | `/remote giveitem Fulano ar01_shop d 0` |")
    L.append("| `e` | O item por um prazo | número e unidade: `12h` horas, `7d` dias, `1m` mês de 28 dias | `/remote giveitem Fulano ar01_shop e 7d` |")
    L.append("| `q` | Uma quantidade de um item que se gasta | a quantidade | `/remote giveitem Fulano coin_01 q 5` |")
    L.append("| `u` | O item definitivo, sem desgaste | não conta, escreva `0` | `/remote giveitem Fulano soldier_fbs_cf_01 u 0` |")
    L.append("")
    L.append("- O item chega em até 10 segundos se o jogador estiver conectado, com o aviso de item recebido. Se ele estiver fora,")
    L.append("  fica guardado e chega quando ele entrar.")
    L.append("- Repetir `d` para quem já tem o item soma mais durabilidade ao mesmo item. Repetir `e` soma prazo. Repetir `q`")
    L.append("  soma quantidade. Repetir `u` cria um item repetido no inventário: use uma vez só por jogador.")
    L.append("- O comando só confere se o item existe. Ele não confere se o tipo combina com o item: siga a coluna")
    L.append("  **Entrega sugerida**, que vem de como a loja do jogo vende cada um.")
    L.append("- Para achar um item sem sair do jogo: `/remote item texto` procura pelo nome em português ou pelo nome interno.")
    L.append("")
    L.append("## Os mais pedidos")
    L.append("")
    L.append("| O que você quer | Comando |")
    L.append("|---|---|")
    nomes = {r["nome"]: r for r in registros}

    def exemplo(nome, forma=None):
        r = nomes[nome]
        return "| %s | `/remote giveitem Fulano %s %s` |" % (celula(r["portugues"] or nome), nome, forma or r["forma"])

    for caixa, nome_caixa, premio, nome_premio, limite, chance in premios_de_ouro(registros):
        L.append("| %s, definitiva | `/remote giveitem Fulano %s d 0` |" % (celula(nome_premio or premio), premio))
    L.append("| 5.000 de experiência | `/remote giveitem Fulano exp_item_01 q 5000` |")
    L.append("| 10.000 GP | `/remote giveitem Fulano game_money_item_01 q 10000` |")
    L.append("| 500 Crown | `/remote giveitem Fulano crown_money_item_01 q 500` |")
    L.append(exemplo("coin_01", "q 10").replace("| Moeda de ressurreição |", "| 10 moedas de ressurreição |"))
    L.append(exemplo("booster_03", "e 7d").replace("| Booster de XP |", "| Booster de XP por 7 dias |"))
    L.append("| Abrir uma %s para o jogador | `/remote giveitem Fulano random_box_30 u 0` |" % celula(nomes["random_box_30"]["portugues"]))
    L.append("| A mesma arma para todos os conectados, por 1 dia | `/remote giveitem @online ar01_shop e 1d` |")
    L.append("")
    L.append("O emulador não entrega Cash por item (`cry_money_item_01` existe nos dados, mas não tem tratamento).")
    L.append("")
    L.append("## Warbox")
    L.append("")
    L.append("O que cada caixa entrega, a chance de cada prêmio e quais têm garantia está em [WARBOX.md](WARBOX.md).")
    L.append("Para abrir uma caixa para um jogador use o nome interno dela (grupo Warbox, mais abaixo) com `u 0`.")
    L.append("")

    def tabela(grupo):
        linhas = sorted(por_grupo.get(grupo, []), key=lambda r: ((r["portugues"] or "~").lower(), r["nome"]))
        if not linhas:
            return
        L.append("### %s (%d)" % (grupo, len(linhas)))
        L.append("")
        L.append("| Nome no jogo | Nome interno | Classe | Entrega sugerida | Na loja |")
        L.append("|---|---|---|---|---|")
        for r in linhas:
            entrega = "`%s`" % r["forma"] if r["forma"] else "não entregue"
            if r["observacao"]:
                entrega += " (" + r["observacao"] + ")"
            L.append("| %s | `%s` | %s | %s | %s |" % (celula(r["portugues"]) or "(sem nome nos textos)", r["nome"],
                                                     r["classes"], entrega, r["na_loja"]))
        L.append("")

    for titulo, grupos in SECOES:
        L.append("## " + titulo)
        L.append("")
        for grupo in grupos:
            tabela(grupo)
    L.append("## Fora deste guia")
    L.append("")
    L.append("Estes grupos existem nos dados do emulador, mas não são coisa de entregar por comando. Estão em `itens.csv`.")
    L.append("")
    L.append("| Grupo | Itens | Por quê |")
    L.append("|---|---|---|")
    motivos = {
        "Acessório de arma": "miras, cabos e silenciadores; o jogo libera pela progressão do arsenal",
        "Rosto do personagem": "escolhido na criação do personagem",
        "Emblema": "uso interno do jogo",
        "Visual de arma": "itens de teste, sem nome nos textos",
        "Contrato": "aceito pela tela de contratos",
        "Ficha de Warbox": "o emulador conta a garantia por dentro, sem ficha",
        "Chave de caixa": "o emulador não tem tratamento para chave",
        "Outros": "peças internas do jogo",
    }
    for grupo in FORA_DO_GUIA:
        if por_grupo.get(grupo):
            L.append("| %s | %d | %s |" % (grupo, len(por_grupo[grupo]), motivos[grupo]))
    L.append("")
    L.append("## Conquistas")
    L.append("")
    L.append("Para entregar: `/remote giveachievement apelido número`. Para achar o número sem sair do jogo:")
    L.append("`/remote findachievements texto`. São %d conquistas." % len(conquistas))
    L.append("")
    L.append("| Número | Nome | Como se ganha no jogo |")
    L.append("|---|---|---|")
    for numero, nome, descricao in conquistas:
        L.append("| %d | %s | %s |" % (numero, celula(nome) or "(sem nome nos textos)", celula(descricao)))
    L.append("")
    return "\n".join(L)


def dados_da_dll(registros, conquistas, lista_de_caixas):
    """Arquivo de texto que a DLL do console lê para montar as listas de escolha do painel.
    Uma seção por tipo de dado; as partes de cada linha são separadas por barra vertical."""
    def limpo(texto):
        return (texto or "").replace("|", "/").replace("\r", " ").replace("\n", " ").strip()

    L = ["# Dados do Console WarOne. Gerado por servidor/ferramentas/gerar_lista_de_itens.py; não edite à mão.",
         "# [itens] nome interno | nome no jogo | grupo | entrega sugerida",
         "# [caixas] nome interno | nome no jogo | o que importa da caixa",
         "# [conquistas] número | nome",
         "", "[itens]"]
    fora = ("Rosto do personagem", "Emblema", "Visual de arma", "Contrato", "Ficha de Warbox", "Chave de caixa", "Outros")
    for r in sorted(registros, key=lambda r: ((r["portugues"] or "~").lower(), r["nome"])):
        if r["forma"] and r["grupo"] not in fora and r["grupo"] != "Warbox":
            L.append("%s|%s|%s|%s" % (r["nome"], limpo(r["portugues"]), limpo(r["grupo"]), r["forma"]))
    L += ["", "[caixas]"]
    for c in lista_de_caixas:
        if c["a_venda"]:
            L.append("%s|%s|%s" % (c["nome"], limpo(c["portugues"]) or c["nome"], limpo(caixas.resumo(c))))
    L += ["", "[conquistas]"]
    for numero, nome, descricao in conquistas:
        if nome:
            L.append("%d|%s" % (numero, limpo(nome)))
    return "\r\n".join(L) + "\r\n"


def planilha(registros):
    saida = io.StringIO()
    escritor = csv.writer(saida, delimiter=";", lineterminator="\r\n")
    escritor.writerow(["nome_interno", "nome_no_jogo", "grupo", "classes", "entrega_sugerida", "observacao", "na_loja",
                       "pasta", "categoria", "tipo_de_loja"])
    for r in sorted(registros, key=lambda r: (r["grupo"], (r["portugues"] or "~").lower(), r["nome"])):
        escritor.writerow([r["nome"], r["portugues"], r["grupo"], r["classes"], r["forma"], r["observacao"], r["na_loja"],
                           r["pasta"], r["categoria"], r["tipo_de_loja"]])
    return saida.getvalue()


def main():
    sys.stdout.reconfigure(encoding="utf-8")
    ap = argparse.ArgumentParser()
    ap.add_argument("--textos", default=TEXTOS_PADRAO, help="pasta de textos XML (ou WARONE_LEGACY_TEXTS)")
    ap.add_argument("--conferir", action="store_true")
    args = ap.parse_args()
    if not args.textos:
        ap.error("informe --textos ou defina WARONE_LEGACY_TEXTS")
    registros, conquistas, missoes = montar(args.textos)
    with io.open(os.path.join(RAIZ, "dados", "ofertas_da_loja.json"), encoding="utf-8") as f:
        lista_de_caixas = caixas.analisar(registros, json.load(f))
    repositorio = os.path.dirname(RAIZ)
    saidas = [
        (os.path.join(RAIZ, "emulador", "scripts", "admin_nomes.json"), json_do_emulador(registros, conquistas, missoes), "utf-8"),
        (os.path.join(repositorio, "docs", "ITENS.md"), guia(registros, conquistas), "utf-8"),
        (os.path.join(repositorio, "docs", "itens.csv"), planilha(registros), "utf-8-sig"),
        (os.path.join(repositorio, "docs", "WARBOX.md"), caixas.documento(lista_de_caixas), "utf-8"),
        (os.path.join(repositorio, "dll", "dados", "dados.txt"), dados_da_dll(registros, conquistas, lista_de_caixas), "utf-8"),
    ]
    for caminho, conteudo, codificacao in saidas:
        os.makedirs(os.path.dirname(caminho), exist_ok=True)
    diferentes = 0
    for caminho, conteudo, codificacao in saidas:
        antigo = None
        if os.path.exists(caminho):
            with io.open(caminho, encoding=codificacao, newline="") as f:
                antigo = f.read()
        igual = antigo == conteudo
        if not igual:
            diferentes += 1
        if args.conferir:
            print("%-9s %s" % ("igual" if igual else "DIFERENTE", os.path.relpath(caminho, RAIZ)))
            continue
        with io.open(caminho, "w", encoding=codificacao, newline="") as f:
            f.write(conteudo)
        print("%-9s %s (%d bytes)" % ("igual" if igual else "gravado", os.path.relpath(caminho, RAIZ), len(conteudo.encode("utf-8"))))
    com_nome = sum(1 for r in registros if r["portugues"])
    entregaveis = sum(1 for r in registros if r["forma"])
    print("itens: %d | com nome em português: %d | com entrega sugerida: %d | conquistas: %d (com nome: %d)" % (
        len(registros), com_nome, entregaveis, len(conquistas), sum(1 for c in conquistas if c[1])))
    return 1 if (args.conferir and diferentes) else 0


if __name__ == "__main__":
    sys.exit(main())
