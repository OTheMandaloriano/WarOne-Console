# -*- coding: utf-8 -*-
"""Conta o que ainda existe em russo nos arquivos .js do emulador do kit, separando texto que pode chegar
ao jogador de comentário de programador. Só leitura.
Uso: python levantar_russo_no_emulador.py --emulador "<kit>\\IgEmulator" resumo por arquivo
     python levantar_russo_no_emulador.py --emulador "<kit>\\IgEmulator" --linhas"""
import argparse, io, os, re, sys

FORA = ("node_modules", "NodeJs", "MongoDb", "gamedata", "_diagnostico")
RUSSO = re.compile("[\u0400-\u04FF]")
TEXTO = re.compile(r'"((?:[^"\\]|\\.)*)"' + "|" + r"'((?:[^'\\]|\\.)*)'" + "|" + r"/((?:[^/\\\n]|\\.)+)/[gimuy]*")


def levantar(emulador):
    """Devolve [(caminho relativo, [(número da linha, linha, [trechos com russo])], linhas só em comentário)]"""
    achados = []
    for raiz, pastas, arquivos in os.walk(emulador):
        pastas[:] = [p for p in pastas if p not in FORA]
        for nome in arquivos:
            if not nome.endswith(".js"):
                continue
            caminho = os.path.join(raiz, nome)
            try:
                conteudo = io.open(caminho, encoding="utf-8").read()
            except (OSError, UnicodeDecodeError):
                continue
            em_texto, em_comentario = [], 0
            for numero, linha in enumerate(conteudo.splitlines(), 1):
                if not RUSSO.search(linha):
                    continue
                codigo = linha.split("//")[0] if linha.lstrip().startswith("//") else linha
                textos = [m.group(1) or m.group(2) or m.group(3) or "" for m in TEXTO.finditer(codigo)]
                textos = [t for t in textos if RUSSO.search(t)]
                if textos:
                    em_texto.append((numero, linha, textos))
                else:
                    em_comentario += 1
            if em_texto or em_comentario:
                achados.append((os.path.relpath(caminho, emulador).replace("\\", "/"), em_texto, em_comentario))
    achados.sort(key=lambda a: (-len(a[1]), a[0]))
    return achados


def main():
    kit = os.environ.get("WARONE_LEGACY_KIT")
    padrao = os.environ.get("WARONE_LEGACY_EMULATOR") or (os.path.join(kit, "IgEmulator") if kit else None)
    parser = argparse.ArgumentParser(description="Conta texto russo nos arquivos JavaScript do emulador legado.")
    parser.add_argument("--emulador", default=padrao, help="pasta IgEmulator (ou WARONE_LEGACY_EMULATOR)")
    parser.add_argument("--linhas", action="store_true", help="mostra cada linha encontrada")
    args = parser.parse_args()
    if not args.emulador:
        parser.error("informe --emulador ou defina WARONE_LEGACY_KIT/WARONE_LEGACY_EMULATOR")
    achados = levantar(args.emulador)
    print("arquivos .js com russo: %d | linhas com russo dentro de texto: %d | linhas só em comentário: %d" % (
        len(achados), sum(len(a[1]) for a in achados), sum(a[2] for a in achados)))
    for caminho, em_texto, em_comentario in achados:
        if not em_texto:
            continue
        print("   %3d linhas com texto  %-52s %s" % (len(em_texto), caminho, [t[2][0][:60] for t in em_texto[:2]]))
        if args.linhas:
            for numero, linha, textos in em_texto:
                print("         %5d: %s" % (numero, linha.strip()[:300]))


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    main()
