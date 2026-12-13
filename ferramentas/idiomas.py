# -*- coding: utf-8 -*-
"""Mantém a documentação em cinco idiomas navegável e confere se as traduções acompanham os originais.

    python ferramentas\\idiomas.py               confere; não grava nada
    python ferramentas\\idiomas.py --atualizar   regrava a fileira de bandeiras de cada documento e a tabela
                                                  de documentos dos cinco README

O original de cada documento é em português e fica onde sempre ficou (raiz, .github, docs, dll, servidor).
As traduções ficam em docs/idiomas/<idioma>/, com o mesmo nome de arquivo nos quatro idiomas. Os README
traduzidos ficam em docs/idiomas/README.<idioma>.md.

Os catálogos completos ITENS/WARBOX preservam os nomes de jogo em português; as guias por idioma traduzem as instruções e são verificadas quanto a existência e links.

O que a conferência olha, para cada tradução:
  1. o arquivo existe;
  2. a estrutura é a do original: mesma quantidade de títulos em cada nível, de blocos de código, de linhas
     de tabela, de itens de lista e de avisos. Tradução com estrutura diferente é tradução que ficou para trás;
  3. os links e as imagens locais levam a arquivos que existem;
  4. a fileira de bandeiras e a tabela de documentos estão em dia.

Código de saída: 0 se está tudo certo, 1 se achou alguma coisa.
"""
import argparse, io, os, re, sys

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# código do idioma, bandeira (coleção flag do Iconify) e o nome do idioma escrito nele mesmo
IDIOMAS = [("pt", "br", "Português"), ("en", "us", "English"), ("es", "es", "Español"), ("ru", "ru", "Русский"), ("zh", "cn", "中文")]

README = {"pt": "README.md", "en": "docs/idiomas/README.en.md", "es": "docs/idiomas/README.es.md",
          "ru": "docs/idiomas/README.ru.md", "zh": "docs/idiomas/README.zh.md"}

# nome do arquivo nas pastas de idioma, caminho do original em português e o título em cada idioma
DOCUMENTOS = [
    ("INSTALACAO.md", "docs/INSTALACAO.md",
     {"pt": "Instalação", "en": "Installation", "es": "Instalación", "ru": "Установка", "zh": "安装"}),
    ("PAINEL.md", "docs/PAINEL.md",
     {"pt": "O painel", "en": "The panel", "es": "El panel", "ru": "Панель", "zh": "面板"}),
    ("COMANDOS.md", "docs/COMANDOS.md",
     {"pt": "Comandos de administrador", "en": "Admin commands", "es": "Comandos de administrador",
      "ru": "Команды администратора", "zh": "管理员命令"}),
    ("ARQUITETURA.md", "docs/ARQUITETURA.md",
     {"pt": "Arquitetura", "en": "Architecture", "es": "Arquitectura", "ru": "Архитектура", "zh": "架构"}),
    ("TESTES.md", "docs/TESTES.md",
     {"pt": "Testes", "en": "Tests", "es": "Pruebas", "ru": "Тесты", "zh": "测试"}),
    ("ESTADO.md", "docs/ESTADO.md",
     {"pt": "Estado e próximos passos", "en": "Status and next steps", "es": "Estado y próximos pasos",
      "ru": "Состояние и следующие шаги", "zh": "现状与后续计划"}),
    ("SECURITY.md", ".github/SECURITY.md",
     {"pt": "Segurança", "en": "Security", "es": "Seguridad", "ru": "Безопасность", "zh": "安全"}),
    ("CONTRIBUTING.md", ".github/CONTRIBUTING.md",
     {"pt": "Como contribuir", "en": "Contributing", "es": "Cómo contribuir", "ru": "Как внести вклад", "zh": "如何贡献"}),
    ("CODE_OF_CONDUCT.md", ".github/CODE_OF_CONDUCT.md",
     {"pt": "Código de conduta", "en": "Code of conduct", "es": "Código de conducta", "ru": "Правила поведения", "zh": "行为准则"}),
    ("LICENCA.md", "docs/LICENCA.md",
     {"pt": "Licença MIT", "en": "MIT license", "es": "Licencia MIT", "ru": "Лицензия MIT", "zh": "MIT 许可证"}),
    ("CHANGELOG.md", "CHANGELOG.md",
     {"pt": "Histórico de mudanças", "en": "Changelog", "es": "Historial de cambios", "ru": "История изменений", "zh": "更新日志"}),
    ("NOTICE.md", "NOTICE.md",
     {"pt": "Avisos de terceiros", "en": "Third-party notices", "es": "Avisos de terceros",
      "ru": "Сведения о сторонних компонентах", "zh": "第三方声明"}),
    ("AGENTS.md", "AGENTS.md",
     {"pt": "Guia para agentes de IA", "en": "Guide for AI agents", "es": "Guía para agentes de IA",
      "ru": "Руководство для ИИ-агентов", "zh": "AI 代理指南"}),
    ("DLL.md", "dll/README.md",
     {"pt": "A pasta dll", "en": "The dll folder", "es": "La carpeta dll", "ru": "Папка dll", "zh": "dll 文件夹"}),
    ("SERVIDOR.md", "servidor/README.md",
     {"pt": "A pasta servidor", "en": "The servidor folder", "es": "La carpeta servidor", "ru": "Папка servidor", "zh": "servidor 文件夹"}),
]

# Os nomes e dados do jogo ficam no catálogo original em português; as guias de uso têm tradução própria.
CATALOGOS_DO_JOGO = [
    ("ITENS.md", "docs/ITENS.md",
     {"pt": "Lista de itens", "en": "Item catalog", "es": "Catálogo de objetos", "ru": "Каталог предметов", "zh": "物品目录"}),
    ("WARBOX.md", "docs/WARBOX.md",
     {"pt": "Caixas e chances", "en": "Boxes and odds", "es": "Cajas y probabilidades",
      "ru": "Коробки и шансы", "zh": "箱子与概率"}),
]
TEXTOS = {
    "documento": {"pt": "Documento", "en": "Document", "es": "Documento", "ru": "Документ", "zh": "文档"},
    "nota": {"pt": "guia traduzido; catálogo com nomes do jogo em português", "en": "translated guide; game catalog names remain in Portuguese",
             "es": "guía traducida; el catálogo conserva los nombres del juego en portugués",
             "ru": "переведённое руководство; названия игры в каталоге остаются на португальском",
             "zh": "指南已翻译，目录中的游戏名称保留葡萄牙语"},
}

MARCA_IDIOMAS = ("<!-- idiomas -->", "<!-- /idiomas -->")
MARCA_DOCUMENTOS = ("<!-- documentos -->", "<!-- /documentos -->")


def caminho(nome, original, idioma):
    return original if idioma == "pt" else "docs/idiomas/%s/%s" % (idioma, nome)


def relativo(de, para):
    return os.path.relpath(os.path.join(RAIZ, para), os.path.dirname(os.path.join(RAIZ, de))).replace("\\", "/")


def ler(rel):
    with io.open(os.path.join(RAIZ, rel), encoding="utf-8", newline="") as f:
        return f.read()


def gravar(rel, texto):
    with io.open(os.path.join(RAIZ, rel), "w", encoding="utf-8", newline="") as f:
        f.write(texto)


def fim_de_linha(texto):
    return "\r\n" if "\r\n" in texto else "\n"


def bandeira(codigo, nome, largura):
    return '<img src="https://api.iconify.design/flag/%s-4x3.svg?width=%d" alt="%s" title="%s" />' % (codigo, largura, nome, nome)


def fileira(nome, original, idioma):
    """A fileira de bandeiras de um documento: leva ao mesmo documento em cada idioma."""
    aqui = caminho(nome, original, idioma)
    linhas = [MARCA_IDIOMAS[0], '<p align="right">']
    for codigo, pais, nome_do_idioma in IDIOMAS:
        linhas.append('<a href="%s">%s</a>' % (relativo(aqui, caminho(nome, original, codigo)), bandeira(pais, nome_do_idioma, 22)))
    linhas += ["</p>", MARCA_IDIOMAS[1]]
    return linhas


def tabela(idioma):
    """A tabela de documentos de um README: cada documento, em cada idioma."""
    aqui = README[idioma]
    linhas = [MARCA_DOCUMENTOS[0],
              "| %s | %s |" % (TEXTOS["documento"][idioma], " | ".join(bandeira(pais, n, 20) for c, pais, n in IDIOMAS)),
              "|---|" + ":-:|" * len(IDIOMAS)]
    for nome, original, titulos in DOCUMENTOS:
        celulas = ["[%s](%s)" % (c, relativo(aqui, caminho(nome, original, c))) for c, pais, n in IDIOMAS]
        linhas.append("| %s | %s |" % (titulos[idioma], " | ".join(celulas)))
    for nome, original, titulos in CATALOGOS_DO_JOGO:
        celulas = []
        for codigo, _, _ in IDIOMAS:
            destino = original if codigo == "pt" else "docs/idiomas/%s/%s" % (codigo, nome)
            celulas.append("[%s](%s)" % (codigo, relativo(aqui, destino)))
        nota = ("%s（%s）" if idioma == "zh" else "%s (%s)") % (titulos[idioma], TEXTOS["nota"][idioma])
        linhas.append("| %s | %s |" % (nota, " | ".join(celulas)))
    linhas.append(MARCA_DOCUMENTOS[1])
    return linhas


def com_bloco(texto, marcas, linhas, no_alto):
    """Troca o bloco entre as marcas; se não existe e é o do alto, põe no começo do arquivo."""
    nl = fim_de_linha(texto)
    bloco = nl.join(linhas)
    inicio, fim = texto.find(marcas[0]), texto.find(marcas[1])
    if inicio >= 0 and fim > inicio:
        return texto[:inicio] + bloco + texto[fim + len(marcas[1]):]
    if no_alto:
        return bloco + nl + nl + texto
    return None


def sem_bloco(texto, marcas):
    inicio, fim = texto.find(marcas[0]), texto.find(marcas[1])
    if inicio >= 0 and fim > inicio:
        return texto[:inicio] + texto[fim + len(marcas[1]):]
    return texto


def estrutura(texto):
    """O que tem de bater entre o original e a tradução."""
    texto = sem_bloco(texto, MARCA_IDIOMAS).replace("\r\n", "\n")
    medidas = {"blocos de código": len(re.findall(r"^```", texto, re.M)) // 2}
    fora = re.sub(r"^```.*?^```", "", texto, flags=re.M | re.S)        # o resto é medido fora dos blocos de código
    for nivel in range(1, 5):
        medidas["títulos de nível %d" % nivel] = len(re.findall(r"^#{%d} " % nivel, fora, re.M))
    medidas["linhas de tabela"] = len(re.findall(r"^\|", fora, re.M))
    medidas["itens de lista"] = len(re.findall(r"^\s*(?:[-*] |\d+\. )", fora, re.M))
    medidas["avisos"] = len(re.findall(r"^> \[!", fora, re.M))
    medidas["imagens"] = len(re.findall(r"<img |!\[", fora))
    return medidas


def links_quebrados(rel, texto):
    quebrados = []
    for m in re.finditer(r'\]\(([^)#\s]+)(?:#[^)]*)?\)|(?:src|href)="([^"#]+)"', texto):
        alvo = m.group(1) or m.group(2)
        if not alvo or alvo.startswith(("http", "mailto:")):
            continue
        if not os.path.exists(os.path.normpath(os.path.join(os.path.dirname(os.path.join(RAIZ, rel)), alvo))):
            quebrados.append(alvo)
    return quebrados


def main(atualizar):
    achados, regravados = [], []

    def acertar(rel, marcas, linhas, no_alto, o_que):
        texto = ler(rel)
        novo = com_bloco(texto, marcas, linhas, no_alto)
        if novo is None:
            achados.append("%s: falta o lugar da %s (as marcas %s e %s)" % (rel, o_que, marcas[0], marcas[1]))
        elif novo != texto:
            if atualizar:
                gravar(rel, novo)
                regravados.append(rel)
            else:
                achados.append("%s: a %s está desatualizada (rode com --atualizar)" % (rel, o_que))

    for nome, original, titulos in DOCUMENTOS:
        if not os.path.isfile(os.path.join(RAIZ, original)):
            achados.append("%s: falta o original" % original)
            continue
        modelo = estrutura(ler(original))
        for idioma, pais, nome_do_idioma in IDIOMAS:
            rel = caminho(nome, original, idioma)
            if not os.path.isfile(os.path.join(RAIZ, rel)):
                achados.append("%s: falta a tradução (%s)" % (rel, nome_do_idioma))
                continue
            acertar(rel, MARCA_IDIOMAS, fileira(nome, original, idioma), True, "fileira de bandeiras")
            texto = ler(rel)
            if idioma != "pt":
                medidas = estrutura(texto)
                for chave, valor in modelo.items():
                    if medidas[chave] != valor:
                        achados.append("%s: %s: %d no original, %d na tradução" % (rel, chave, valor, medidas[chave]))
            for alvo in links_quebrados(rel, texto):
                achados.append("%s: link para arquivo que não existe: %s" % (rel, alvo))

    for nome, original, titulos in CATALOGOS_DO_JOGO:
        for idioma, pais, nome_do_idioma in IDIOMAS:
            rel = caminho(nome, original, idioma)
            if not os.path.isfile(os.path.join(RAIZ, rel)):
                achados.append("%s: falta o guia localizado (%s)" % (rel, nome_do_idioma))
                continue
            if idioma != "pt":
                acertar(rel, MARCA_IDIOMAS, fileira(nome, original, idioma), True, "fileira de bandeiras")
            for alvo in links_quebrados(rel, ler(rel)):
                achados.append("%s: link para arquivo que não existe: %s" % (rel, alvo))

    modelo = None
    for idioma, pais, nome_do_idioma in IDIOMAS:
        rel = README[idioma]
        if not os.path.isfile(os.path.join(RAIZ, rel)):
            achados.append("%s: falta o README" % rel)
            continue
        acertar(rel, MARCA_DOCUMENTOS, tabela(idioma), False, "tabela de documentos")
        texto = ler(rel)
        medidas = estrutura(texto)
        if modelo is None:
            modelo = medidas
        else:
            for chave, valor in modelo.items():
                if medidas[chave] != valor and chave != "avisos":        # os traduzidos têm avisos a mais, de propósito
                    achados.append("%s: %s: %d no README em português, %d aqui" % (rel, chave, valor, medidas[chave]))
        for alvo in links_quebrados(rel, texto):
            achados.append("%s: link para arquivo que não existe: %s" % (rel, alvo))

    for rel in regravados:
        print("regravado: %s" % rel)
    for achado in achados:
        print(achado)
    print("")
    print("%d documentos em %d idiomas, %d guias de catálogo e %d README." %
          (len(DOCUMENTOS), len(IDIOMAS), len(CATALOGOS_DO_JOGO), len(README)))
    if achados:
        print("RESULTADO: %d ponto(s) para ver." % len(achados))
        return 1
    print("RESULTADO: tudo certo.")
    return 0


if __name__ == "__main__":
    for saida in (sys.stdout, sys.stderr):
        try:
            saida.reconfigure(encoding="utf-8")
        except Exception:
            pass
    ap = argparse.ArgumentParser(description="Confere a documentação em cinco idiomas (não grava nada sem --atualizar).")
    ap.add_argument("--atualizar", action="store_true", help="regrava as fileiras de bandeiras e as tabelas de documentos")
    sys.exit(main(ap.parse_args().atualizar))
