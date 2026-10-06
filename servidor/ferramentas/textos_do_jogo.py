# -*- coding: utf-8 -*-
"""Lê as planilhas de texto do jogo (formato Excel 2003 XML, como saem do pacote de idioma) e devolve
chave -> texto em português. Só leitura."""
import os
import xml.etree.ElementTree as ET

NS = "{urn:schemas-microsoft-com:office:spreadsheet}"
COLUNAS_DA_CHAVE = ("KEY", "AUDIO_FILENAME")
COLUNAS_DO_ORIGINAL = ("ORIGINAL TEXT", "ENGLISH DIALOGUE")
COLUNAS_DA_TRADUCAO = ("TRANSLATED TEXT", "YOUR TRANSLATION", "TRANSLATION")


def ler_planilha(caminho):
    """Lista de linhas; cada linha é a lista dos textos das células, respeitando o índice da célula."""
    linhas = []
    for linha in ET.parse(caminho).iter(NS + "Row"):
        celulas, posicao = [], 0
        for celula in linha.findall(NS + "Cell"):
            indice = celula.get(NS + "Index")
            if indice:
                posicao = int(indice) - 1
            while len(celulas) < posicao:
                celulas.append("")
            dado = celula.find(NS + "Data")
            celulas.append("".join(dado.itertext()) if dado is not None else "")
            posicao += 1
        linhas.append(celulas)
    return linhas


def carregar(pasta):
    """chave (minúscula, sem @) -> (texto original, texto em português, arquivo)"""
    tabela = {}
    for nome in sorted(os.listdir(pasta)):
        if not nome.lower().endswith(".xml"):
            continue
        try:
            linhas = ler_planilha(os.path.join(pasta, nome))
        except ET.ParseError:
            continue
        if not linhas:
            continue
        cabecalho = [c.strip().upper() for c in linhas[0]]

        def coluna(nomes):
            for n in nomes:
                if n in cabecalho:
                    return cabecalho.index(n)
            return None

        i_chave, i_original, i_traducao = coluna(COLUNAS_DA_CHAVE), coluna(COLUNAS_DO_ORIGINAL), coluna(COLUNAS_DA_TRADUCAO)
        if i_chave is None:
            continue
        for linha in linhas[1:]:
            if len(linha) <= i_chave or not linha[i_chave].strip():
                continue
            chave = linha[i_chave].strip().lstrip("@").lower()
            original = linha[i_original].strip() if i_original is not None and len(linha) > i_original else ""
            traducao = linha[i_traducao].strip() if i_traducao is not None and len(linha) > i_traducao else ""
            tabela[chave] = (original, traducao, nome)
    return tabela


def texto(tabela, chave):
    """Texto em português da chave (com ou sem @); se a tradução estiver vazia, o original; senão vazio.
    A meia-risca e o travessão viram hífen: a fonte do painel e o chat do jogo não têm esses dois sinais."""
    registro = tabela.get((chave or "").lstrip("@").lower())
    if not registro:
        return ""
    return " ".join((registro[1] or registro[0]).split()).replace(chr(0x2013), "-").replace(chr(0x2014), "-")
