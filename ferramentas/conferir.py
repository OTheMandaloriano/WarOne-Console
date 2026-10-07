# -*- coding: utf-8 -*-
"""Confere a higiene do repositório antes de um commit ou de uma publicação.

    python ferramentas\\conferir.py              mostra o que achou; não grava nada
    python ferramentas\\conferir.py --corrigir   conserta sozinho o que é mecânico (marca de UTF-8 e fim de linha)

O que confere, nos arquivos que entram no repositório (o que o .gitignore deixa de fora não conta):

  1. dado pessoal: o usuário e o nome desta máquina, caminho dentro da pasta de usuário do sistema e e-mail
     que não seja o de noreply do GitHub
  2. segredo: senha, token ou chave escritos com valor
  3. travessão e meia-risca, que este projeto não usa
  4. .ps1 com acento sem a marca de UTF-8 (o Windows PowerShell 5.1 lê sem ela como ANSI e estraga o acento)
  5. .bat e .cmd fora do ASCII ou sem CRLF; .ps1 sem CRLF
  6. arquivo grande ou binário que não deveria ser versionado

O usuário e o nome da máquina são lidos do ambiente na hora de conferir: não ficam escritos aqui. Para
conferir outros termos (um nome de pessoa, por exemplo), escreva um por linha em ferramentas\\conferir.local.txt,
que o .gitignore deixa de fora.

Código de saída: 0 se está tudo certo, 1 se achou alguma coisa.
"""
import argparse, os, re, subprocess, sys

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TERCEIROS = ("dll/terceiros/",)     # código de terceiros: só dado pessoal, segredo e tamanho
IMAGENS = (".png", ".jpg", ".jpeg", ".gif", ".ico", ".svg")
FONTES = (".ttf",)                 # fonte de terceiros: só em dll/terceiros, com a licença ao lado
BINARIOS = (".dll", ".exe", ".obj", ".pdb", ".lib", ".exp", ".res", ".zip", ".7z", ".rar", ".pak", ".bin", ".pyc", ".bmp")
TAMANHO_MAXIMO = 1024 * 1024
MARCA_UTF8 = b"\xef\xbb\xbf"
PULAR_SEM_GIT = {".git", "__pycache__", "saida", "pacotes", "node_modules"}

EMAIL = re.compile(r"[A-Za-z0-9._%+-]+@[A-Za-z0-9-]+(?:\.[A-Za-z0-9-]+)+")
EMAIL_ACEITO = ("users.noreply.github.com", "example.com", "exemplo.com")
PASTA_DE_USUARIO = re.compile(r"(?i)(?:[a-z]:[\\/]+users[\\/]+[^\\/\s\"'<>|*?]+|/home/[a-z_][a-z0-9_-]*/)")
SEGREDO = re.compile(r"(?i)\b(senha|password|passwd|pwd|token|secret|segredo|api[_-]?key|chave[_-]?secreta)\b"
                     r"""["']?\s*[:=]\s*["']([^"'\s]{6,})["']""")
RISCAS = {"\u2014": "travessão", "\u2013": "meia-risca"}


def arquivos():
    """Caminhos (relativos, com barra normal) do que entra no repositório."""
    try:
        saida = subprocess.run(["git", "-C", RAIZ, "ls-files", "-co", "--exclude-standard", "-z"],
                               capture_output=True, check=True).stdout
        return sorted(p for p in saida.decode("utf-8").split("\0") if p)
    except Exception:
        achados = []
        for pasta, subpastas, nomes in os.walk(RAIZ):
            subpastas[:] = [s for s in subpastas if s not in PULAR_SEM_GIT]
            for nome in nomes:
                achados.append(os.path.relpath(os.path.join(pasta, nome), RAIZ).replace("\\", "/"))
        return sorted(achados)


def termos_pessoais():
    """Termos que identificam esta máquina e quem a usa, em minúsculas."""
    termos = set()
    usuario = os.environ.get("USERNAME", "") or os.path.basename(os.environ.get("USERPROFILE", "").rstrip("\\/"))
    if len(usuario) >= 4:
        termos.add(usuario.lower())
        if len(usuario) > 8:
            termos.add(usuario[:6].lower() + "~")       # nome curto de pasta, como aparece em caminhos temporários
        for pedaco in re.findall(r"[A-Z]?[a-z]+|[A-Z]+(?![a-z])|\d+", usuario):
            if len(pedaco) >= 5:
                termos.add(pedaco.lower())
    maquina = os.environ.get("COMPUTERNAME", "")
    if len(maquina) >= 4:
        termos.add(maquina.lower())
    local = os.path.join(RAIZ, "ferramentas", "conferir.local.txt")
    if os.path.isfile(local):
        with open(local, encoding="utf-8-sig") as f:
            termos.update(l.strip().lower() for l in f if len(l.strip()) >= 3 and not l.startswith("#"))
    return termos


def conferir(corrigir):
    achados = []        # (caminho, linha, o que é)
    consertados = []
    termos = termos_pessoais()

    for rel in arquivos():
        caminho = os.path.join(RAIZ, rel)
        if not os.path.isfile(caminho):
            continue
        extensao = os.path.splitext(rel)[1].lower()
        de_terceiros = rel.startswith(TERCEIROS)
        tamanho = os.path.getsize(caminho)

        for termo in termos:
            if termo in rel.lower():
                achados.append((rel, 0, "nome de arquivo com dado pessoal"))
        if extensao in BINARIOS:
            achados.append((rel, 0, "binário que não deveria ser versionado"))
            continue
        if tamanho > TAMANHO_MAXIMO:
            achados.append((rel, 0, "arquivo com mais de 1 MB (%d KB)" % (tamanho // 1024)))
        if extensao in IMAGENS:
            continue
        if extensao in FONTES:
            if not de_terceiros:
                achados.append((rel, 0, "fonte fora de dll/terceiros"))
            continue

        with open(caminho, "rb") as f:
            bruto = f.read()
        if b"\x00" in bruto[:4096]:
            achados.append((rel, 0, "binário sem extensão conhecida"))
            continue

        # ---- 4 e 5: codificação e fim de linha, que dá para consertar sozinho
        novo = bruto
        if extensao == ".ps1" and any(b > 127 for b in novo) and not novo.startswith(MARCA_UTF8):
            if corrigir:
                novo = MARCA_UTF8 + novo
            else:
                achados.append((rel, 0, ".ps1 com acento e sem a marca de UTF-8"))
        if extensao in (".ps1", ".bat", ".cmd") and novo.count(b"\r\n") != novo.count(b"\n"):
            if corrigir:
                novo = novo.replace(b"\r\n", b"\n").replace(b"\n", b"\r\n")
            else:
                achados.append((rel, 0, "fim de linha que não é CRLF"))
        if extensao in (".bat", ".cmd") and any(b > 127 for b in novo):
            achados.append((rel, 0, ".bat fora do ASCII (o cmd estraga o acento)"))
        if novo != bruto:
            with open(caminho, "wb") as f:
                f.write(novo)
            consertados.append(rel)

        texto = novo.decode("utf-8", errors="replace")
        for numero, linha in enumerate(texto.split("\n"), 1):
            minuscula = linha.lower()
            # ---- 1: dado pessoal
            for termo in termos:
                if termo in minuscula:
                    achados.append((rel, numero, "dado pessoal desta máquina"))
                    break
            if PASTA_DE_USUARIO.search(linha):
                achados.append((rel, numero, "caminho de pasta de usuário"))
            if not de_terceiros:
                for email in EMAIL.findall(linha):
                    if not email.lower().endswith(EMAIL_ACEITO):
                        achados.append((rel, numero, "e-mail"))
            # ---- 2: segredo (o valor não é mostrado)
            segredo = SEGREDO.search(linha)
            if segredo and not de_terceiros:
                achados.append((rel, numero, "parece um segredo com valor (%s)" % segredo.group(1).lower()))
            # ---- 3: travessão e meia-risca
            if not de_terceiros:
                for sinal, nome in RISCAS.items():
                    if sinal in linha:
                        achados.append((rel, numero, nome))

    return achados, consertados


if __name__ == "__main__":
    for saida in (sys.stdout, sys.stderr):
        try:
            saida.reconfigure(encoding="utf-8")
        except Exception:
            pass
    ap = argparse.ArgumentParser(description="Confere a higiene do repositório (não grava nada sem --corrigir).")
    ap.add_argument("--corrigir", action="store_true", help="conserta a marca de UTF-8 e o fim de linha")
    a = ap.parse_args()

    achados, consertados = conferir(a.corrigir)
    for rel in consertados:
        print("consertado: %s" % rel)
    for rel, numero, o_que in achados:
        print("%s%s: %s" % (rel, (":%d" % numero) if numero else "", o_que))
    print("")
    print("%d arquivos conferidos." % len(arquivos()))
    if achados:
        print("RESULTADO: %d ponto(s) para ver." % len(achados))
        sys.exit(1)
    print("RESULTADO: tudo certo.")
