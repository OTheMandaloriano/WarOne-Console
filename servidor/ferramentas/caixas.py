# -*- coding: utf-8 -*-
"""Chances dos prêmios de cada Warbox, calculadas pela mesma regra do sorteio do emulador
(scripts/profile.js, openRandomBox), a partir dos dados exportados do kit.

A regra: cada grupo da caixa entrega UM prêmio. O emulador ordena o grupo do menor para o maior peso, sorteia
um número de 0 a total-1 e entrega o primeiro prêmio cuja soma dos pesos alcança o número. Por isso o primeiro
da lista leva um número a mais e o último um a menos; no meio, a chance é peso dividido pelo total."""

ARMAS = ("Fuzil de assalto", "Metralhadora", "Escopeta", "Submetralhadora", "Fuzil de precisão", "Pistola", "Corpo a corpo")
EQUIPAMENTO = ("Capacete", "Colete", "Luvas", "Calçados", "Traje")
MOEDAS = {"game_price": "GP", "cry_price": "Cash", "crown_price": "Crown"}


def milhar(numero):
    return "{:,}".format(int(round(numero))).replace(",", ".")


def porcento(chance):
    """Chance de 0 a 1 em texto, com vírgula e casas suficientes para não virar zero."""
    valor = chance * 100.0
    casas = 3 if valor < 0.1 else (2 if valor < 10 else 1)
    return ("%.*f" % (casas, valor)).replace(".", ",") + "%"


def chances_do_grupo(grupo):
    """[(prêmio, chance de 0 a 1)], na ordem em que o emulador percorre o grupo."""
    itens = grupo["itens"]
    total = float(grupo["pesoTotal"])
    saida = []
    for posicao, premio in enumerate(itens):
        numeros = premio["peso"]
        if posicao == 0:
            numeros += 1
        if posicao == len(itens) - 1:
            numeros -= 1
        saida.append((premio, max(0.0, min(1.0, numeros / total))))
    return saida


def definitivo(premio):
    return not premio["quantidade"] and not premio["prazo"]


def forma_do_premio(premio):
    if premio["quantidade"]:
        return "%s unidades" % milhar(premio["quantidade"]) if premio["quantidade"] > 1 else "1 unidade"
    if premio["prazo"]:
        numero, unidade = premio["prazo"].split(" ")
        nomes = {"hour": ("hora", "horas"), "day": ("dia", "dias"), "month": ("mês", "meses")}[unidade]
        return "por %s %s" % (numero, nomes[0] if numero == "1" else nomes[1])
    return "definitivo"


def analisar(registros, ofertas):
    """Uma entrada por caixa: nome, preço, grupos com a chance de cada prêmio e os destaques."""
    por_nome = {r["nome"]: r for r in registros}
    precos = {}
    for o in ofertas:
        precos.setdefault(o["nome"], []).append(o)
    caixas = []
    for r in registros:
        if not r.get("caixa"):
            continue
        grupos, definitivas, golds = [], {}, []
        for grupo in r["caixa"]:
            linhas = []
            for premio, chance in chances_do_grupo(grupo):
                dono = por_nome.get(premio["nome"], {})
                linha = dict(nome=premio["nome"], portugues=dono.get("portugues", ""), tipo=dono.get("grupo", ""),
                             forma=forma_do_premio(premio), chance=chance, limite=premio["limite"])
                linhas.append(linha)
                eh_gold = "gold" in premio["nome"]
                if definitivo(premio) and (linha["tipo"] in ARMAS or linha["tipo"] in EQUIPAMENTO):
                    if eh_gold:
                        golds.append(linha)
                    else:
                        definitivas[premio["nome"]] = definitivas.get(premio["nome"], 0.0) + chance
            grupos.append(linhas)
        venda = sorted(precos.get(r["nome"], []), key=lambda o: -(o["dinheiro"] + o["kredits"] + o["coroas"]))
        preco = ""
        if venda:
            maior, menor = venda[0], venda[-1]
            for campo, moeda in (("kredits", "Cash"), ("dinheiro", "GP"), ("coroas", "Crown")):
                if maior[campo]:
                    preco = "%s %s" % (milhar(maior[campo]), moeda)
                    if menor[campo] != maior[campo]:
                        preco += " (%s na compra de %d)" % (milhar(menor[campo]), len(venda))
                    break
        caixas.append(dict(nome=r["nome"], portugues=r["portugues"], a_venda=bool(venda), preco=preco, grupos=grupos,
                           definitivas=[(por_nome.get(n, {}).get("portugues", "") or n, n, c) for n, c in sorted(definitivas.items(), key=lambda p: -p[1])],
                           golds=golds))
    caixas.sort(key=lambda c: (not c["a_venda"], (c["portugues"] or "~").lower(), c["nome"]))
    return caixas


def resumo(caixa):
    """Uma frase com o que importa da caixa, para o painel e para a tabela."""
    partes = []
    for portugues, nome, chance in caixa["definitivas"][:2]:
        partes.append("%s definitivo: %s por caixa (1 em %s)" % (portugues, porcento(chance), milhar(1.0 / chance)))
    for gold in caixa["golds"]:
        texto = "%s: %s (1 em %s)" % (gold["portugues"] or gold["nome"], porcento(gold["chance"]), milhar(1.0 / gold["chance"]))
        if gold["limite"]:
            texto += ", garantida na caixa %d" % gold["limite"]
        partes.append(texto)
    if not partes:
        partes.append("Sem arma definitiva: só prêmios por prazo e consumíveis")
    return ". ".join(partes) + ". Cada caixa entrega %d %s." % (len(caixa["grupos"]), "prêmio" if len(caixa["grupos"]) == 1 else "prêmios")


def documento(caixas):
    a_venda = [c for c in caixas if c["a_venda"]]
    L = []
    L.append("# Warbox: o que cada caixa entrega e com que chance")
    L.append("")
    L.append("As chances abaixo saem dos arquivos de item do emulador e da regra do sorteio dele. São %d caixas nos dados;"
             % len(caixas))
    L.append("%d estão à venda na loja. Este arquivo é gerado por `servidor/ferramentas/gerar_lista_de_itens.py`." % len(a_venda))
    L.append("")
    L.append("## Como uma caixa funciona")
    L.append("")
    L.append("- Cada caixa tem um ou mais grupos de prêmios, e entrega **um prêmio de cada grupo**.")
    L.append("- A arma definitiva e a arma Gold ficam no primeiro grupo, junto com a mesma arma por prazo (1 hora, 3 horas,")
    L.append("  1 dia) e outros prêmios. Sair a arma por prazo é o resultado mais comum.")
    L.append("- Ganhar de novo uma arma definitiva que você já tem **não cria outra arma**: soma mais durabilidade à que")
    L.append("  já está no inventário. Por isso a segunda vez parece que não saiu nada.")
    L.append("- **Garantia** só existe nas caixas com arma Gold: depois de 1.000 caixas do mesmo tipo sem a Gold, a")
    L.append("  próxima entrega a Gold, e a contagem volta a zero. As outras caixas não têm garantia nenhuma.")
    L.append("- O jogo não mostra a contagem. `/remote caixas apelido` mostra; `/remote premios nome` lista os prêmios.")
    L.append("")
    L.append("## Caixas à venda")
    L.append("")
    L.append("| Caixa | Nome interno | Preço | Arma definitiva | Arma Gold |")
    L.append("|---|---|---|---|---|")
    for c in a_venda:
        definitiva = "<br>".join("%s: %s (1 em %s)" % (p, porcento(ch), milhar(1.0 / ch)) for p, n, ch in c["definitivas"][:2]) or "não tem"
        gold = "<br>".join("%s (1 em %s), garantida na caixa %d" % (porcento(g["chance"]), milhar(1.0 / g["chance"]), g["limite"])
                           if g["limite"] else "%s (1 em %s)" % (porcento(g["chance"]), milhar(1.0 / g["chance"])) for g in c["golds"]) or "não tem"
        L.append("| %s | `%s` | %s | %s | %s |" % ((c["portugues"] or "(sem nome)").replace("|", "/"), c["nome"], c["preco"], definitiva, gold))
    L.append("")
    L.append("## Todos os prêmios, caixa por caixa")
    L.append("")
    for c in caixas:
        L.append("<details>")
        L.append("<summary><b>%s</b> (<code>%s</code>)%s</summary>" % (c["portugues"] or "sem nome nos textos", c["nome"], "" if c["a_venda"] else ", fora da loja"))
        L.append("")
        L.append("<br>")
        L.append("")
        for numero, grupo in enumerate(c["grupos"], 1):
            L.append("**Grupo %d** (sai um destes)" % numero)
            L.append("")
            L.append("| Prêmio | Nome interno | Forma | Chance |")
            L.append("|---|---|---|---|")
            for p in sorted(grupo, key=lambda p: -p["chance"]):
                nota = ", garantido na caixa %d" % p["limite"] if p["limite"] else ""
                L.append("| %s | `%s` | %s | %s%s |" % ((p["portugues"] or "(sem nome)").replace("|", "/"), p["nome"], p["forma"], porcento(p["chance"]), nota))
            L.append("")
        L.append("</details>")
        L.append("")
    return "\n".join(L)
