# -*- coding: utf-8 -*-
"""Confere, nas fotos do roteiro de teste, se a seta do mouse desenhada pelo console está onde deveria.

    python conferir_seta.py pasta "6:450,320:sim" "7:450,320:nao"

Cada pedido é foto:x,y:sim ou foto:x,y:nao, com x,y em pontos da janela. O registro do console diz onde o mouse
estava em cada foto: no quadro desenhado e no ponto correspondente da janela (os dois só diferem quando a janela
não cabe na tela). O pedido confere que o ponto da janela é o esperado e, no quadro, se a seta está lá ou não.

A seta do console é branca, com contorno preto, e a ponta fica no ponto dado. As fotos são os PNG gravados por
bmp_para_png.py (sem filtro de linha), lidos sem depender de biblioteca de imagem.
Código de saída 1 se algum pedido não confere."""
import io, os, re, struct, sys, zlib


def ler_png(caminho):
    dados = open(caminho, "rb").read()
    if dados[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError("não é PNG")
    posicao, imagem, largura, altura = 8, b"", 0, 0
    while posicao < len(dados):
        tamanho, tipo = struct.unpack_from(">I4s", dados, posicao)
        corpo = dados[posicao + 8: posicao + 8 + tamanho]
        if tipo == b"IHDR":
            largura, altura = struct.unpack_from(">II", corpo)
        elif tipo == b"IDAT":
            imagem += corpo
        posicao += 12 + tamanho
    bruto = zlib.decompress(imagem)
    passo = largura * 3 + 1
    return largura, altura, [bruto[y * passo + 1: (y + 1) * passo] for y in range(altura)]


def contar(linhas, largura, altura, x, y):
    """Pontos brancos e pretos na caixa onde a seta caberia, com a ponta em (x, y)."""
    brancos = pretos = 0
    for yy in range(max(0, y - 2), min(altura, y + 26)):
        linha = linhas[yy]
        for xx in range(max(0, x - 2), min(largura, x + 18)):
            r, g, b = linha[xx * 3], linha[xx * 3 + 1], linha[xx * 3 + 2]
            if r > 245 and g > 245 and b > 245:
                brancos += 1
            elif r < 12 and g < 12 and b < 12:
                pretos += 1
    return brancos, pretos


def mouse_nas_fotos(pasta):
    """foto -> ((x, y) no quadro, (x, y) na janela), como o console registrou."""
    achados = {}
    caminho = os.path.join(pasta, "registro.log")
    if os.path.isfile(caminho):
        for linha in io.open(caminho, encoding="utf-8", errors="replace"):
            m = re.search(r"foto (\d+) gravada .*mouse em (-?\d+),(-?\d+); ponto da janela (-?\d+),(-?\d+)", linha)
            if m:
                n = [int(v) for v in m.groups()]
                achados[n[0]] = ((n[1], n[2]), (n[3], n[4]))
    return achados


if __name__ == "__main__":
    try:
        sys.stdout.reconfigure(encoding="utf-8")
    except Exception:
        pass
    pasta = sys.argv[1]
    registrado = mouse_nas_fotos(pasta)
    falhas = 0
    for pedido in sys.argv[2:]:
        foto, ponto, esperado = pedido.split(":")
        x, y = [int(n) for n in ponto.split(",")]
        caminho = os.path.join(pasta, "foto_%s.png" % foto)
        if not os.path.isfile(caminho) or int(foto) not in registrado:
            print("  [FALHOU] falta a foto %s ou a linha dela no registro" % foto)
            falhas += 1
            continue
        no_quadro, na_janela = registrado[int(foto)]
        largura, altura, linhas = ler_png(caminho)
        brancos, pretos = contar(linhas, largura, altura, no_quadro[0], no_quadro[1])
        if esperado == "sim":
            no_lugar = abs(na_janela[0] - x) <= 1 and abs(na_janela[1] - y) <= 1
            certo = no_lugar and brancos >= 30 and pretos >= 20
            rotulo = "foto %s: a seta desenhada pelo console está no ponto %d,%d da janela" % (foto, x, y)
            detalhe = "registrado %d,%d; %d pontos brancos e %d pretos no lugar" % (na_janela[0], na_janela[1], brancos, pretos)
        else:
            certo = brancos < 10
            rotulo = "foto %s: o console não desenha seta (quem aparece é a do Windows)" % foto
            detalhe = "%d pontos brancos no lugar" % brancos
        print("  [%s] %s (%s)" % ("ok" if certo else "FALHOU", rotulo, detalhe))
        falhas += 0 if certo else 1
    sys.exit(1 if falhas else 0)
