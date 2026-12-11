# -*- coding: utf-8 -*-
"""Gera o imagens.bin: a imagem de cada item, caixa e conquista das listas do painel.

Com esse arquivo na pasta ConsoleWarOne, o painel mostra a imagem ao lado da lista quando o mouse passa por uma
linha. Sem ele o painel funciona igual, só sem imagem.

As imagens são do jogo. Por isso o arquivo NÃO vai para o repositório nem para o pacote de instalação: cada um
gera o seu, a partir dos arquivos do próprio jogo.

    python ferramentas\\gerar_imagens.py GAMEDATA --saida "...\\Bin32Release\\ConsoleWarOne\\imagens.bin"

GAMEDATA é o GameData do jogo já aberto: um arquivo .zip comum ou uma pasta. O GameData.pak do DEV20
1.22400.5519.45100 é um ZIP comum e pode ser lido diretamente. Outros builds podem usar PAK customizado;
este script não descriptografa esses formatos.

    python ferramentas\\gerar_imagens.py --teste --saida ARQUIVO

Grava um arquivo de teste, com imagens de mentira (quadriculados coloridos), para o teste fora do jogo.

Como o jogo guarda as imagens: cada item diz o nome do seu ícone (<param name="icon" .../>), e os mapas de
Libs/Config/UI dizem em qual folha (uma textura com vários ícones) e em qual casa da folha o ícone está. As
conquistas ligam o número à imagem em Libs/Config/AchievementDesc.xml. Este script recorta cada ícone, reduz e
grava em DXT5, o formato que a placa de vídeo usa direto: a DLL só copia os bytes para uma textura, sem
decodificar nada. Precisa do pacote Pillow numa versão que grave DXT5 (conferido com a 12.2).

Formato do arquivo (números em little-endian):
    8 bytes   "WOIMAGEM"
    4 x u32   versão (1), número de chaves, número de imagens, tamanho do bloco de nomes
    por imagem, 16 bytes: u32 posição no arquivo, u32 tamanho, u16 largura, u16 altura, u8 formato (5 = DXT5), 3 de reserva
    por chave, 8 bytes:   u32 posição do nome no bloco de nomes, u32 número da imagem; em ordem de nome
    bloco de nomes:       cada nome terminado em zero
    os dados das imagens
A chave de um item ou de uma caixa é o nome interno em minúsculas; a de uma conquista é # e o número.
"""
import argparse, collections, hashlib, io, os, re, struct, sys, zipfile

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MARCA = b"WOIMAGEM"
VERSAO = 1
CAIXA_DOS_ITENS = (256, 128)        # a imagem reduzida cabe nesta caixa, sem deformar
CAIXA_DAS_CONQUISTAS = (96, 96)


class Fonte(object):
    """O GameData aberto: um .zip ou uma pasta. Os caminhos são tratados em minúsculas e com barra normal."""

    def __init__(self, caminho):
        self.zip = None
        self.arquivos = {}
        if os.path.isdir(caminho):
            for pasta, _, nomes in os.walk(caminho):
                for nome in nomes:
                    inteiro = os.path.join(pasta, nome)
                    self.arquivos[os.path.relpath(inteiro, caminho).replace("\\", "/").lower()] = inteiro
        else:
            self.zip = zipfile.ZipFile(caminho)
            for info in self.zip.infolist():
                self.arquivos[info.filename.replace("\\", "/").lower()] = info

    def tem(self, caminho):
        return caminho.lower() in self.arquivos

    def ler(self, caminho):
        alvo = self.arquivos[caminho.lower()]
        if self.zip:
            return self.zip.read(alvo)
        with open(alvo, "rb") as f:
            return f.read()

    def texto(self, caminho):
        return self.ler(caminho).decode("utf-8", "replace")

    def nomes(self):
        return self.arquivos.keys()


def atributos(trecho):
    return dict((k.lower(), v) for k, v in re.findall(r"(\w+)\s*=\s*[\"']([^\"']*)[\"']", trecho))


def par(texto):
    partes = [p.strip() for p in texto.split(",")]
    return int(partes[0]), int(partes[1])


# O mesmo nome de ícone pode estar em mais de um mapa: "ar01" é a arma colorida no mapa da loja e a silhueta
# branca no mapa do registro de abates. Vale o primeiro mapa desta lista que tiver o nome; os outros mapas vêm
# depois, em ordem alfabética.
MAPAS_PREFERIDOS = ("weaponsitemsicons", "assetsitemsicons", "attachmentsitemsicons", "randomboxesicons", "bundlesicons", "materialsicons",
                    "challengesicons", "images")


def ler_mapas(fonte):
    """Nome do ícone (minúsculas) -> as casas onde ele está, da preferida para a menos: [(arquivo .dds, x, y, largura, altura)]."""
    icones = {}
    mapas = [c for c in fonte.nomes() if c.startswith("libs/config/ui/") and c.endswith(".xml")]

    def ordem(caminho):
        nome = os.path.basename(caminho)[:-4]
        return (MAPAS_PREFERIDOS.index(nome) if nome in MAPAS_PREFERIDOS else len(MAPAS_PREFERIDOS), caminho)

    for caminho in sorted(mapas, key=ordem):
        conjunto = None
        for m in re.finditer(r"<image_set\b([^>]*)>|</image_set>|<image\b([^>]*?)/?>", fonte.texto(caminho)):
            if m.group(0).startswith("</"):
                conjunto = None
                continue
            atr = atributos(m.group(1) if m.group(1) is not None else m.group(2))
            if m.group(1) is not None:
                conjunto = atr
                continue
            nome = atr.get("name", "").lower()
            try:
                if "file" in atr:
                    x, y = par(atr.get("pos", "0,0"))
                    w, h = par(atr.get("size", "0,0"))
                    arquivo = atr["file"]
                elif conjunto:
                    coluna, linha = par(atr.get("pos", "0,0"))
                    w, h = int(conjunto["size_x"]), int(conjunto["size_y"])
                    x = int(conjunto.get("offset_x", 0)) + coluna * w
                    y = int(conjunto.get("offset_y", 0)) + linha * h
                    arquivo = conjunto["file"]
                else:
                    continue
            except (KeyError, ValueError, IndexError):
                continue
            if nome and w > 0 and h > 0:
                arquivo = re.sub(r"\.tif$", ".dds", arquivo.replace("\\", "/").lower())
                icones.setdefault(nome, []).append((arquivo, x, y, w, h))
    return icones


def ler_icones_dos_itens(fonte):
    """Nome interno do item (minúsculas) -> nome do ícone."""
    por_nome = collections.defaultdict(list)
    for caminho in fonte.nomes():
        if caminho.startswith("items/") and caminho.endswith(".xml"):
            por_nome[os.path.basename(caminho)[:-4]].append(caminho)

    def icone(codigo):
        # o arquivo da loja e o da arma vêm antes da peça de roupa, que tem o mesmo nome e outro tipo de ícone
        for caminho in sorted(por_nome.get(codigo, []), key=lambda c: ("characterparts" in c, c)):
            texto = fonte.texto(caminho)
            m = (re.search(r"<param\s+name\s*=\s*[\"']icon[\"']\s+value\s*=\s*[\"']([^\"']+)[\"']", texto)
                 or re.search(r"<ui_icon\s+name\s*=\s*[\"']([^\"']+)[\"']", texto))
            if m:
                return m.group(1).lower()
        return None

    return icone


def ler_conquistas(fonte):
    """Número da conquista -> nome da imagem."""
    imagens = {}
    if not fonte.tem("libs/config/achievementdesc.xml"):
        return imagens
    for m in re.finditer(r"<Achievement\b([^>]*)>(.*?)</Achievement>", fonte.texto("libs/config/achievementdesc.xml"), re.S):
        numero = atributos(m.group(1)).get("id")
        imagem = re.search(r"<BannerImage\b([^>]*)>", m.group(2))
        if numero and imagem and atributos(imagem.group(1)).get("image"):
            imagens[numero] = atributos(imagem.group(1))["image"].lower()
    return imagens


def ler_dados(caminho):
    secoes, secao = collections.defaultdict(list), None
    with io.open(caminho, encoding="utf-8") as f:
        for linha in f:
            linha = linha.strip()
            if linha.startswith("[") and linha.endswith("]"):
                secao = linha[1:-1]
            elif linha and not linha.startswith("#") and secao:
                secoes[secao].append(linha.split("|")[0].strip())
    return secoes


def tamanho_reduzido(largura, altura, caixa):
    fator = min(caixa[0] / float(largura), caixa[1] / float(altura), 1.0)
    return max(4, int(round(largura * fator / 4.0)) * 4), max(4, int(round(altura * fator / 4.0)) * 4)


def gravar(saida, chaves, imagens):
    """chaves: {nome: número da imagem}; imagens: [(largura, altura, formato, bytes)]."""
    nomes, posicoes = b"", {}
    for nome in sorted(chaves, key=lambda n: n.encode("utf-8")):
        posicoes[nome] = len(nomes)
        nomes += nome.encode("utf-8") + b"\0"
    inicio = len(MARCA) + 16 + 16 * len(imagens) + 8 * len(chaves) + len(nomes)
    tabela, posicao = b"", inicio
    for largura, altura, formato, dados in imagens:
        tabela += struct.pack("<IIHHB3x", posicao, len(dados), largura, altura, formato)
        posicao += len(dados)
    indice = b"".join(struct.pack("<II", posicoes[n], chaves[n]) for n in sorted(chaves, key=lambda n: n.encode("utf-8")))
    pasta = os.path.dirname(os.path.abspath(saida))
    if not os.path.isdir(pasta):
        raise SystemExit("FALHOU: a pasta de saída não existe: " + pasta)
    provisorio = saida + ".novo"
    with open(provisorio, "wb") as f:
        f.write(MARCA + struct.pack("<IIII", VERSAO, len(chaves), len(imagens), len(nomes)) + tabela + indice + nomes)
        for _, _, _, dados in imagens:
            f.write(dados)
    os.replace(provisorio, saida)       # troca de uma vez: o jogo nunca vê o arquivo pela metade
    return posicao


def bloco_liso(vermelho, verde, azul, opacidade=255):
    """Um bloco DXT5 (4 por 4 pontos) de uma cor só."""
    cor = ((vermelho >> 3) << 11) | ((verde >> 2) << 5) | (azul >> 3)
    return struct.pack("<BB6xHHI", opacidade, opacidade, cor, cor, 0)


def de_teste(saida):
    """Imagens de mentira, feitas só de blocos lisos: não usa nada do jogo nem o Pillow."""
    def quadriculado(largura, altura, a, b):
        dados = b""
        for y in range(altura // 4):
            for x in range(largura // 4):
                dados += bloco_liso(*(a if ((x // 4) + (y // 4)) % 2 == 0 else b))
        return (largura, altura, 5, dados)

    imagens = [quadriculado(256, 104, (245, 158, 36), (48, 56, 69)), quadriculado(256, 128, (140, 209, 250), (48, 56, 69)),
               quadriculado(96, 96, (133, 224, 143), (48, 56, 69))]
    chaves = {"ar01_shop": 0, "mg07_gold01_shop": 0, "random_box_30": 1, "#51": 2}
    tamanho = gravar(saida, chaves, imagens)
    print("arquivo de teste: %d chaves, %d imagens, %d bytes" % (len(chaves), len(imagens), tamanho))
    return 0


def main():
    try:
        sys.stdout.reconfigure(encoding="utf-8")
    except Exception:
        pass
    p = argparse.ArgumentParser(description="Gera o imagens.bin das listas do painel a partir do GameData do jogo.")
    p.add_argument("gamedata", nargs="?", help="o GameData do jogo já aberto: um .zip comum ou uma pasta")
    p.add_argument("--saida", required=True, help="onde gravar o imagens.bin (a pasta ConsoleWarOne do jogo)")
    p.add_argument("--dados", default=os.path.join(RAIZ, "dll", "dados", "dados.txt"), help="o dados.txt das listas do painel")
    p.add_argument("--teste", action="store_true", help="grava um arquivo de teste, com imagens de mentira")
    args = p.parse_args()
    if args.teste:
        return de_teste(args.saida)
    if not args.gamedata or not os.path.exists(args.gamedata):
        print("FALTA o caminho do GameData aberto (um .zip comum ou uma pasta)")
        return 1
    try:
        from PIL import Image
    except ImportError:
        print("FALTA o pacote Pillow: python -m pip install pillow")
        return 1
    try:
        fonte = Fonte(args.gamedata)
    except zipfile.BadZipFile:
        print("FALHOU: o arquivo não é um .zip comum. Este script não abre PAK customizado.")
        return 1

    mapas = ler_mapas(fonte)
    icone_do_item = ler_icones_dos_itens(fonte)
    conquistas = ler_conquistas(fonte)
    dados = ler_dados(args.dados)
    if not mapas:
        print("FALHOU: não achei os mapas de ícones (Libs/Config/UI). Este é mesmo o GameData do jogo?")
        return 1

    # o que cada chave quer: as casas onde o ícone pode estar, da preferida para a menos, e a caixa em que ele tem de caber
    pendentes, faltas = {}, collections.defaultdict(list)
    for secao, caixa in (("itens", CAIXA_DOS_ITENS), ("caixas", CAIXA_DOS_ITENS)):
        for codigo in dados.get(secao, []):
            icone = icone_do_item(codigo.lower())
            if icone and icone in mapas:
                pendentes[codigo.lower()] = (list(mapas[icone]), caixa)
            else:
                faltas[secao].append(codigo)
    for numero in dados.get("conquistas", []):
        icone = conquistas.get(numero)
        if icone and icone in mapas:
            pendentes["#" + numero] = (list(mapas[icone]), CAIXA_DAS_CONQUISTAS)
        else:
            faltas["conquistas"].append(numero)

    imagens, chaves, por_recorte, por_conteudo = [], {}, {}, {}
    while pendentes:
        # Uma rodada: cada chave tenta a sua primeira casa. A que não der certo volta na rodada seguinte com a
        # casa do próximo mapa, se houver.
        seguintes = {}

        def nao_deu(chave, motivo):
            casas, caixa = pendentes[chave]
            if len(casas) > 1:
                seguintes[chave] = (casas[1:], caixa)
            else:
                faltas[motivo].append(chave)

        por_arquivo = collections.defaultdict(list)
        for chave in pendentes:
            por_arquivo[pendentes[chave][0][0][0]].append(chave)
        for arquivo in sorted(por_arquivo):
            folha = None
            if fonte.tem(arquivo):
                try:
                    folha = Image.open(io.BytesIO(fonte.ler(arquivo)))
                    folha.load()
                    folha = folha.convert("RGBA")
                except Exception:
                    folha = None
            for chave in sorted(por_arquivo[arquivo]):
                if folha is None:
                    nao_deu(chave, "folha que não existe ou não abriu")
                    continue
                casas, caixa = pendentes[chave]
                _, x, y, w, h = casas[0]
                recorte = (arquivo, x, y, w, h, caixa)
                if recorte in por_recorte:
                    if por_recorte[recorte] is not None:
                        chaves[chave] = por_recorte[recorte]
                    else:
                        nao_deu(chave, "casa vazia na folha")
                    continue
                por_recorte[recorte] = None
                if x < 0 or y < 0 or x + w > folha.size[0] or y + h > folha.size[1]:
                    nao_deu(chave, "casa fora da folha")
                    continue
                pedaco = folha.crop((x, y, x + w, y + h))
                if pedaco.getchannel("A").getextrema()[1] < 8:
                    nao_deu(chave, "casa vazia na folha")
                    continue
                largura, altura = tamanho_reduzido(w, h, caixa)
                if (largura, altura) != (w, h):
                    pedaco = pedaco.resize((largura, altura), Image.LANCZOS)
                memoria = io.BytesIO()
                try:
                    pedaco.save(memoria, "DDS", pixel_format="DXT5")
                except Exception as erro:
                    print("FALHOU: este Pillow não grava DXT5 (%s). Atualize: python -m pip install -U pillow" % erro)
                    return 1
                blocos = memoria.getvalue()[128:128 + (largura // 4) * (altura // 4) * 16]
                if len(blocos) != (largura // 4) * (altura // 4) * 16:
                    nao_deu(chave, "imagem que não gravou")
                    continue
                marca = hashlib.sha1(struct.pack("<HH", largura, altura) + blocos).digest()
                if marca not in por_conteudo:
                    por_conteudo[marca] = len(imagens)
                    imagens.append((largura, altura, 5, blocos))
                por_recorte[recorte] = por_conteudo[marca]
                chaves[chave] = por_conteudo[marca]
        pendentes = seguintes

    if not imagens:
        print("FALHOU: nenhuma imagem saiu")
        return 1
    tamanho = gravar(args.saida, chaves, imagens)
    for secao, prefixo in (("itens", ""), ("caixas", ""), ("conquistas", "#")):
        linhas = dados.get(secao, [])
        com = sum(1 for c in linhas if (prefixo + c).lower() in chaves)
        print("%-11s %4d linhas, %4d com imagem" % (secao + ":", len(linhas), com))
    print("imagens diferentes: %d; arquivo: %.1f MB" % (len(imagens), tamanho / 1048576.0))
    for motivo in sorted(faltas):
        nomes = faltas[motivo]
        rotulo = {"itens": "itens sem ícone no jogo", "caixas": "caixas sem ícone no jogo", "conquistas": "conquistas sem imagem no jogo"}.get(motivo, motivo)
        print("  %s: %d (%s%s)" % (rotulo, len(nomes), ", ".join(nomes[:8]), ", ..." if len(nomes) > 8 else ""))
    print("gravado: " + os.path.basename(args.saida))
    return 0


if __name__ == "__main__":
    sys.exit(main())
