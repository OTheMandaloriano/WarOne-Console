# -*- coding: utf-8 -*-
"""Converte em PNG as imagens BMP de uma pasta (as fotos do roteiro de teste), sem depender de biblioteca de
imagem, e apaga os BMP convertidos. Uso: python bmp_para_png.py pasta"""
import glob, os, struct, sys, zlib


def converter(caminho):
    dados = open(caminho, "rb").read()
    inicio = struct.unpack_from("<I", dados, 10)[0]
    largura, altura = struct.unpack_from("<ii", dados, 18)
    de_baixo_para_cima = altura > 0
    altura = abs(altura)
    linhas = []
    for y in range(altura):
        origem = (altura - 1 - y) if de_baixo_para_cima else y
        linha = dados[inicio + origem * largura * 4: inicio + (origem + 1) * largura * 4]
        rgb = bytearray(largura * 3)
        rgb[0::3] = linha[2::4]
        rgb[1::3] = linha[1::4]
        rgb[2::3] = linha[0::4]
        linhas.append(b"\x00" + bytes(rgb))

    def bloco(tipo, conteudo):
        return struct.pack(">I", len(conteudo)) + tipo + conteudo + struct.pack(">I", zlib.crc32(tipo + conteudo) & 0xffffffff)

    png = (b"\x89PNG\r\n\x1a\n" + bloco(b"IHDR", struct.pack(">IIBBBBB", largura, altura, 8, 2, 0, 0, 0))
           + bloco(b"IDAT", zlib.compress(b"".join(linhas), 9)) + bloco(b"IEND", b""))
    saida = caminho[:-4] + ".png"
    open(saida, "wb").write(png)
    return saida, largura, altura


if __name__ == "__main__":
    pasta = sys.argv[1] if len(sys.argv) > 1 else "."
    for caminho in sorted(glob.glob(os.path.join(pasta, "*.bmp"))):
        saida, largura, altura = converter(caminho)
        os.remove(caminho)
        print("%s (%d x %d)" % (os.path.basename(saida), largura, altura))
