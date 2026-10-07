# -*- coding: utf-8 -*-
"""Gera dll/src/bandeiras.h: as cinco bandeiras do seletor de idioma, já desenhadas em pontos.

A DLL não tem como ler SVG. Este script desenha cada bandeira de dll/terceiros/flag-icons (flag-icons 7.5.0, MIT)
num navegador sem janela, no tamanho certo, e grava os pontos num cabeçalho de C. A ordem das bandeiras é a dos
idiomas em dll/src/comum.h: pt, en, es, ru, zh.

    python ferramentas\\gerar_bandeiras.py

Precisa do Google Chrome ou do Microsoft Edge e do pacote Pillow. Só é preciso rodar de novo se as bandeiras ou
o tamanho mudarem: o cabeçalho gerado fica no repositório.
"""
import io, os, subprocess, sys, tempfile

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ORIGEM = os.path.join(RAIZ, "dll", "terceiros", "flag-icons")
SAIDA = os.path.join(RAIZ, "dll", "src", "bandeiras.h")
BANDEIRAS = ("br", "us", "es", "ru", "cn")      # pt, en, es, ru, zh
LARGURA, ALTURA = 36, 27                         # proporção 4 por 3; desenhada na tela com cerca de 26 por 20


def navegador():
    candidatos = [os.path.join(os.environ.get(v, ""), p) for v in ("ProgramFiles", "ProgramFiles(x86)", "LocalAppData")
                  for p in (r"Google\Chrome\Application\chrome.exe", r"Microsoft\Edge\Application\msedge.exe")]
    for c in candidatos:
        if os.path.isfile(c):
            return c
    return None


def main():
    try:
        from PIL import Image
    except ImportError:
        print("FALTA o pacote Pillow: python -m pip install pillow")
        return 1
    programa = navegador()
    if not programa:
        print("FALTA o Google Chrome ou o Microsoft Edge para desenhar as bandeiras")
        return 1
    with tempfile.TemporaryDirectory() as pasta:
        imagens = "".join('<img src="file:///%s" width="%d" height="%d">' % (os.path.join(ORIGEM, b + ".svg").replace("\\", "/"), LARGURA, ALTURA)
                          for b in BANDEIRAS)
        pagina = os.path.join(pasta, "bandeiras.html")
        with io.open(pagina, "w", encoding="utf-8") as f:
            f.write("<!doctype html><html><body style='margin:0;background:#000;font-size:0;white-space:nowrap'>" + imagens + "</body></html>")
        foto = os.path.join(pasta, "bandeiras.png")
        subprocess.run([programa, "--headless=new", "--disable-gpu", "--hide-scrollbars", "--allow-file-access-from-files", "--no-first-run",
                        "--user-data-dir=" + os.path.join(pasta, "perfil"), "--force-device-scale-factor=1",
                        "--window-size=%d,%d" % (LARGURA * len(BANDEIRAS), ALTURA), "--screenshot=" + foto, "file:///" + pagina.replace("\\", "/")],
                       stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=120)
        if not os.path.isfile(foto):
            print("FALHOU: o navegador não gravou a imagem")
            return 1
        imagem = Image.open(foto).convert("RGBA")
        if imagem.size[0] < LARGURA * len(BANDEIRAS) or imagem.size[1] < ALTURA:
            print("FALHOU: imagem de %d por %d, menor que o esperado" % imagem.size)
            return 1
        linhas = ["// GERADO por ferramentas/gerar_bandeiras.py a partir de dll/terceiros/flag-icons (flag-icons 7.5.0, MIT).",
                  "// Não edite à mão. Cada bandeira tem BANDEIRA_LARGURA por BANDEIRA_ALTURA pontos, 4 bytes por ponto (azul,",
                  "// verde, vermelho, opacidade), na ordem dos idiomas: pt, en, es, ru, zh.",
                  "#pragma once", "",
                  "static const int BANDEIRA_LARGURA = %d;" % LARGURA,
                  "static const int BANDEIRA_ALTURA = %d;" % ALTURA, "",
                  "static const unsigned char BANDEIRAS[%d][%d] = {" % (len(BANDEIRAS), LARGURA * ALTURA * 4)]
        for n, nome in enumerate(BANDEIRAS):
            recorte = imagem.crop((n * LARGURA, 0, (n + 1) * LARGURA, ALTURA))
            pontos = bytearray()
            for r, g, b, a in recorte.getdata():
                pontos += bytes((b, g, r, 255))
            linhas.append("    {   // %s" % nome)
            for i in range(0, len(pontos), 32):
                linhas.append("        " + ",".join("%d" % v for v in pontos[i:i + 32]) + ",")
            linhas.append("    },")
        linhas.append("};")
        with io.open(SAIDA, "w", encoding="utf-8", newline="\n") as f:
            f.write("\n".join(linhas) + "\n")
    print("gravado %s (%d KB)" % (os.path.relpath(SAIDA, RAIZ), os.path.getsize(SAIDA) // 1024))
    return 0


if __name__ == "__main__":
    sys.exit(main())
