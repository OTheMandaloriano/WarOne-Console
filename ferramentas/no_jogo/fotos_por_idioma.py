# -*- coding: utf-8 -*-
"""Tira dentro do jogo, em cada idioma, todas as telas do console para a documentação.

Para cada idioma: grava o idioma no config.txt do kit, abre o jogo com o roteiro, fotografa 16 telas e fecha. No
fim devolve o config.txt como estava. As imagens saem recortadas em docs/imagens/<idioma>/ (ou só aqui, com
--olhar). Uso: fotos_por_idioma.py [--olhar] [pt en es ru zh]"""
import io, os, re, sys, tempfile, time

AQUI = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, AQUI)
import roteiro_no_jogo as t

VAZIO = "mouse=316,470;esperar=0.2;clique;esperar=0.5;"          # um ponto vazio do trilho: fecha a lista aberta


def lista(controle, campo, busca):
    return ("sobre=%s|%d;esperar=0.4;clique;esperar=0.8;" % (controle, campo) + ("digitar=%s;esperar=0.9;" % busca if busca else "") +
            "sobre=linha;esperar=0.8;foto;" + VAZIO)


ROTEIRO = ("esperar=1.5;foto;"
           "esperarjogo;esperar=50;abrir;aba=0;linha=cl_fov;linha=cl_fov 80;linha=e_ViewDistRatio 200;esperar=1.5;foto;"
           "linha=online;linha=pausar;linha=findachievements dano;esperar=4;foto;"
           "aba=1;missoes;esperar=3;campo=Trocar a missão da sala|0|3;campo=Entregar arma|0|Fulano;campo=Entregar arma|1|ar01_shop;esperar=1.2;foto;"
           "seta=escondida;andar=1,1;esperar=0.3;" +
           lista("Entregar arma", 1, "tavor") + lista("Entregar arma", 1, "m249 para") +
           lista("Entregar equipamento", 1, "colete") + lista("Entregar equipamento", 1, "capacete") +
           "sobre=Trocar a missão da sala|0;esperar=0.4;clique;esperar=2.5;foto;" + VAZIO +
           "mouse=1290,29;esperar=0.3;clique;esperar=0.8;mouse=1290,150;esperar=0.4;foto;" + VAZIO +
           "grupo=Warbox;esperar=0.9;" + lista("Ver os prêmios e as chances", 0, "") +
           "campo=Chances das caixas|0|random_box_30;esperar=1.0;mouse=900,300;esperar=0.2;rolar=-2;esperar=3.5;foto;"
           "grupo=Conquistas;esperar=0.9;" + lista("Entregar conquista", 1, "") +
           "grupo=Imagem;esperar=0.9;mouse=1000,470;esperar=0.3;foto;"
           "seta=normal;aba=2;esperar=1.5;foto;aba=3;esperar=1.0;foto;fechar;esperar=1.0;foto")
ULTIMA = 17
JANELA = (208, 12, 1392, 588)
LISTA = (208, 12, 1500, 740)
RECORTES = {1: ("aviso-de-abertura", (420, 0, 1180, 150)), 2: ("console-variaveis", JANELA), 3: ("console-administrador", JANELA), 4: ("painel", JANELA),
            5: ("painel-arma-1", LISTA), 6: ("painel-arma-2", LISTA), 7: ("painel-equipamento-1", LISTA), 8: ("painel-equipamento-2", LISTA),
            9: ("painel-missoes", (208, 12, 1392, 740)), 10: ("idiomas", JANELA), 11: ("painel-caixa", LISTA), 12: ("painel-chances", JANELA),
            13: ("painel-conquista", LISTA), 14: ("painel-ajustes", JANELA), 15: ("variaveis", JANELA), 16: ("ajuda", JANELA)}
PASTA = os.path.join(t.BIN, "ConsoleWarOne")
CONFIG = os.path.join(PASTA, "config.txt")
DOCS = os.path.join(os.path.dirname(os.path.dirname(AQUI)), "docs", "imagens")


def por_idioma(codigo):
    with io.open(CONFIG, encoding="utf-8", newline="") as f:
        texto = f.read()
    novo, n = re.subn(r"(?m)^(\s*idioma\s*=\s*)\S+", lambda m: m.group(1) + codigo, texto)
    if not n:
        novo = texto.rstrip("\r\n") + "\r\nidioma = %s\r\n" % codigo
    with io.open(CONFIG, "w", encoding="utf-8", newline="") as f:
        f.write(novo)


def main():
    try:
        sys.stdout.reconfigure(encoding="utf-8")
    except Exception:
        pass
    from PIL import Image
    olhar = "--olhar" in sys.argv
    idiomas = [a for a in sys.argv[1:] if a in ("pt", "en", "es", "ru", "zh")] or ["pt", "en", "es", "ru", "zh"]
    with io.open(CONFIG, encoding="utf-8", newline="") as f:
        guardado = f.read()
    t.ROTEIRO = ROTEIRO
    t.ULTIMA_FOTO = ULTIMA
    falhas = 0
    try:
        for codigo in idiomas:
            print("=== %s" % codigo, flush=True)
            por_idioma(codigo)
            resultado = t.main()
            destino = os.path.join(tempfile.gettempdir(), "console-warone-fotos", codigo) if olhar else os.path.join(DOCS, codigo)
            os.makedirs(destino, exist_ok=True)
            feitas = 0
            for n in range(1, ULTIMA + 1):
                foto = os.path.join(PASTA, "foto_%d.bmp" % n)
                if not os.path.exists(foto):
                    continue
                if n in RECORTES and resultado == 0:
                    nome, caixa = RECORTES[n]
                    Image.open(foto).convert("RGB").crop(caixa).save(os.path.join(destino, nome + ".jpg"), "JPEG", quality=88, optimize=True)
                    feitas += 1
                os.remove(foto)
            print("%s: %d imagens em %s (resultado do roteiro: %d)" % (codigo, feitas, destino if olhar else "docs/imagens/" + codigo, resultado), flush=True)
            falhas += 0 if (resultado == 0 and feitas == len(RECORTES)) else 1
            time.sleep(4)
    finally:
        with io.open(CONFIG, "w", encoding="utf-8", newline="") as f:
            f.write(guardado)
        print("config.txt devolvido ao que era")
    return 1 if falhas else 0


if __name__ == "__main__":
    sys.exit(main())
