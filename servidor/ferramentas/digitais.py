# -*- coding: utf-8 -*-
"""Mostra linhas de um arquivo com o número e a impressão digital que o instalador usa nas TROCAS.
Uso: python ferramentas/digitais.py arquivo inicio fim   (ou: arquivo --russo, para só as linhas com russo)"""
import hashlib, io, re, sys

sys.stdout.reconfigure(encoding="utf-8")
caminho = sys.argv[1]
with io.open(caminho, encoding="utf-8", newline="") as f:
    bruto = f.read()
linhas = bruto.split("\n")
print("linhas: %d | CRLF: %d | LF sozinho: %d" % (len(linhas), bruto.count("\r\n"), bruto.count("\n") - bruto.count("\r\n")))
if sys.argv[2] == "--russo":
    escolhidas = [i for i, l in enumerate(linhas) if re.search("[Ѐ-ӿ]", l)]
else:
    escolhidas = range(int(sys.argv[2]) - 1, min(int(sys.argv[3]), len(linhas)))
for i in escolhidas:
    linha = linhas[i].rstrip("\r")
    print("%5d %s %s" % (i + 1, hashlib.sha1(linha.encode("utf-8")).hexdigest()[:12], linha[:230]))
