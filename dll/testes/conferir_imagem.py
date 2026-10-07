# -*- coding: utf-8 -*-
"""Confere nas fotos do teste se a imagem da opção sob o mouse foi desenhada.

O arquivo de imagens do teste é feito de quadriculados de uma cor conhecida (ferramentas/gerar_imagens.py
--teste). Este script conta os pontos dessa cor numa foto sem imagem e nas fotos que devem trazê-la: a diferença
tem de ser do tamanho do quadriculado.

    python conferir_imagem.py PASTA FOTO_SEM FOTO_COM [FOTO_COM ...]
"""
import os, sys
from PIL import Image

COR = (247, 158, 33)        # o âmbar do quadriculado, depois de passar pelos 16 bits de cor do DXT5
TOLERANCIA = 6
MINIMO = 8000               # a imagem do teste tem 256 por 104 pontos, metade deles nessa cor


def pontos(caminho):
    d = Image.open(caminho).convert("RGB").tobytes()
    return sum(1 for i in range(0, len(d), 3)
               if abs(d[i] - COR[0]) <= TOLERANCIA and abs(d[i + 1] - COR[1]) <= TOLERANCIA and abs(d[i + 2] - COR[2]) <= TOLERANCIA)


def main():
    try:
        sys.stdout.reconfigure(encoding="utf-8")
    except Exception:
        pass
    pasta, sem, com = sys.argv[1], sys.argv[2], sys.argv[3:]
    caminho = lambda n: os.path.join(pasta, "foto_%s.png" % n)
    if not os.path.isfile(caminho(sem)):
        print("  [FALHOU] falta a foto %s, a que não tem imagem" % sem)
        return 1
    base, falhas = pontos(caminho(sem)), 0
    for numero in com:
        if not os.path.isfile(caminho(numero)):
            print("  [FALHOU] falta a foto %s" % numero)
            falhas += 1
            continue
        a_mais = pontos(caminho(numero)) - base
        if a_mais >= MINIMO:
            print("  [ok] foto %s: a imagem foi desenhada (%d pontos da cor do quadriculado a mais que na foto %s)" % (numero, a_mais, sem))
        else:
            print("  [FALHOU] foto %s: a imagem não apareceu (%d pontos a mais que na foto %s; o esperado é pelo menos %d)" % (numero, a_mais, sem, MINIMO))
            falhas += 1
    return 1 if falhas else 0


if __name__ == "__main__":
    sys.exit(main())
