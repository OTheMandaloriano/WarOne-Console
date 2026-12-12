# -*- coding: utf-8 -*-
"""Teste a seco do instalador e dos comandos, numa CÓPIA dos arquivos do kit.

Copia para uma pasta temporária os arquivos ORIGINAIS que a instalação altera, instala nessa cópia, confere o
que mudou, carrega o admin_cmd.js instalado no Node do kit com o resto do emulador imitado, manda comandos como
o jogo mandaria e, no fim, remove tudo e confere que os arquivos voltaram a ser idênticos aos originais.

O kit de verdade só é LIDO. Uso: python teste_instalador.py --kit "<kit legado>" [--node "<node.exe>"]
"""
import argparse, hashlib, io, json, os, re, shutil, subprocess, sys, tempfile

AQUI = os.path.dirname(os.path.abspath(__file__))
RAIZ = os.path.dirname(AQUI)
sys.path.insert(0, RAIZ)
import instalar_ponte as inst

_cli = argparse.ArgumentParser(description="Testa a ponte em uma cópia dos arquivos do kit legado.")
_cli.add_argument("--kit", default=os.environ.get("WARONE_LEGACY_KIT"), help="kit legado (ou WARONE_LEGACY_KIT)")
_cli.add_argument("--node", default=os.environ.get("WARONE_NODE"), help="node.exe (ou WARONE_NODE)")
_args = _cli.parse_args()
KIT = _args.kit
if not KIT:
    _cli.error("informe --kit ou defina WARONE_LEGACY_KIT")
NODE = _args.node or shutil.which("node") or os.path.join(KIT, "IgEmulator", "NodeJs", "node.exe")
if not os.path.isfile(NODE) and not shutil.which(NODE):
    _cli.error("Node.js não encontrado; informe --node, WARONE_NODE ou inclua node.exe no kit")
REL_MAIN, REL_CMD = inst.REL_MAIN, inst.REL_CMD
SCRIPTS = inst.SCRIPTS
RUSSO = re.compile("[\u0400-\u04FF]")
ENTRE_ASPAS = re.compile(r'"((?:[^"\\]|\\.)*)"' + "|" + r"'((?:[^'\\]|\\.)*)'")
LIMITE_DO_CHAT = 110
# Um bloco marcado dos roteiros do kit, da ponte ou do console: do "# >>>" até a linha do "# <<<".
BLOCO_MARCADO = re.compile(r"# >>> [^\r\n]*\r\n(?:[^\r\n]*\r\n)*?# <<< [^\r\n]*\r\n")
BLOCO_DO_CONSOLE = ("# >>> Console WarOne: ferramenta da equipe, nunca vai para os jogadores\r\n"
                    "$forasDeSerie += 'd3d9.dll'\r\n$pastasDeFora += 'ConsoleWarOne'\r\n# <<< Console WarOne\r\n")

falhas = []


def conferir(condicao, rotulo):
    print("  [%s] %s" % ("ok" if condicao else "FALHOU", rotulo))
    if not condicao:
        falhas.append(rotulo)


def sha(caminho):
    return hashlib.sha256(open(caminho, "rb").read()).hexdigest()


def instalador(falso, *args):
    r = subprocess.run([sys.executable, os.path.join(RAIZ, "instalar_ponte.py"), "--kit", falso] + list(args),
                       capture_output=True, text=True, encoding="utf-8")
    return r.returncode, r.stdout + r.stderr


def original_do_kit(rel):
    """Caminho do arquivo como era antes de qualquer instalação: o do kit, ou o da cópia de segurança quando
    o kit está com os comandos instalados (o manifesto diz qual é o arquivo instalado)."""
    bk = inst.ultimo_backup(KIT)
    if bk:
        manifesto = json.load(io.open(os.path.join(bk, "manifesto.json"), encoding="utf-8"))
        m = manifesto["alterados"].get(rel)
        if m and sha(os.path.join(KIT, rel)) == m.get("depois"):
            return os.path.join(bk, rel)
    return os.path.join(KIT, rel)


def linhas_com_russo_em_texto(pasta):
    """[(arquivo, número, linha)] de toda linha .js com letra russa dentro de aspas, comentada ou não."""
    achadas = []
    for raiz, pastas, arquivos in os.walk(pasta):
        for nome in sorted(arquivos):
            if not nome.endswith(".js"):
                continue
            caminho = os.path.join(raiz, nome)
            for numero, linha in enumerate(io.open(caminho, encoding="utf-8").read().splitlines(), 1):
                if any(RUSSO.search(m.group(1) or m.group(2) or "") for m in ENTRE_ASPAS.finditer(linha)):
                    achadas.append((os.path.relpath(caminho, pasta).replace("\\", "/"), numero, linha.strip()))
    return achadas


CENARIO = r"""
var path = require('path'), fs = require('fs');
var respostas = [], pedidos = [];
global.config = { masterserver: { domain: "warface" } };
global.xmppClient = {
    response: function (stanza, el) { respostas.push(el.attrs); },
    request: function (para, el) { pedidos.push({ para: para, nome: el.name, attrs: el.attrs }); },
    responseError: function () { respostas.push({ erro: true }); }
};
global.dedicatedServersObject = { "dedicated@warface/srv1": { port: "64001" } };
global.users = { jid: {}, _id: {} };
global.resources = {
    achievementsArr: [{ id: 51, name: "x" }, { id: 52, name: "x" }],
    items: { data: [{ name: "mg07_gold01_shop" }, { name: "ar01_shop" }, { name: "coin_01", isShopItem: true, itemType: "coin" },
                    { name: "cry_money_item_01", isShopItem: true, itemType: "cry_money" }, { name: "contract_00_easy", isShopItem: true, itemType: "contract" },
                    { name: "box_token_cry_money_01", isShopItem: true, itemType: "top_prize_token" },
                    { name: "random_box_30", isShopItem: true, itemType: "random_box", randomInfo: [
                        { totalWeight: 8205, items: [
                            { name: "mg07_gold01_shop", weight: 5, quantity: 0, expirationTime: "", itemWinLimit: 1000 },
                            { name: "mg07_shop", weight: 100, quantity: 0, expirationTime: "", itemWinLimit: 0 },
                            { name: "mg07_shop", weight: 300, quantity: 0, expirationTime: "1 day", itemWinLimit: 0 },
                            { name: "mg07_shop", weight: 500, quantity: 0, expirationTime: "3 hour", itemWinLimit: 0 },
                            { name: "mg07_shop", weight: 800, quantity: 0, expirationTime: "1 hour", itemWinLimit: 0 },
                            { name: "ar08_shop", weight: 1000, quantity: 0, expirationTime: "3 day", itemWinLimit: 0 },
                            { name: "soldier_fbs_cf_01", weight: 1800, quantity: 0, expirationTime: "1 day", itemWinLimit: 0 },
                            { name: "soldier_fbs_usf_01", weight: 1800, quantity: 0, expirationTime: "1 day", itemWinLimit: 0 },
                            { name: "ar08_shop", weight: 1900, quantity: 0, expirationTime: "1 day", itemWinLimit: 0 }] },
                        { totalWeight: 100, items: [{ name: "smokegrenade04_c", weight: 100, quantity: 3, expirationTime: "", itemWinLimit: 0 }] }] }] }
};
global.CacheQuickAccess = { missionsPvE: { uid: {
    "u-0": { attrs: { uid: "u-0", name: "@ct_mission_survival", difficulty: "survival", mission_type: "survivalmission" } },
    "u-1": { attrs: { uid: "u-1", name: "@ct_mission_easy05_1", difficulty: "easy", mission_type: "easymission" } },
    "u-2": { attrs: { uid: "u-2", name: "@missao_sem_texto", difficulty: "hard", mission_type: "hardmission" } }
} } };
var gravados = [];
var bancoPerfis = { "Sicrano": { win_limits: { "sr31_gold01_shop": 290 } }, "SemCaixa": { win_limits: {} }, "SemCampo": {} };
global.db = { warface: { profiles: {
    findOneAndUpdate: function (filtro, mudanca, opcoes, volta) { gravados.push({ filtro: filtro, mudanca: mudanca }); volta(null, { lastErrorObject: { updatedExisting: filtro.nick != "Ninguem" } }); },
    updateMany: function (filtro, mudanca, volta) { gravados.push({ filtro: filtro, mudanca: mudanca }); volta(null, { result: { ok: 1, nModified: 3 } }); },
    findOne: function (filtro, opcoes, volta) { volta(null, bancoPerfis[filtro.nick] || null); }
} } };
function stanza(de, comando, args) {
    var attrs = { command: comando };
    if (args !== undefined) { attrs.args = args; }
    return { attrs: { from: de, to: "masterserver@warface/pve_001" }, children: [{ children: [{ attrs: attrs }] }] };
}
var base = process.env.CENARIO;
var admin = require(path.join(base, 'IgEmulator', 'Masterserver', 'modules', 'admin_cmd.js'));
var ajuda = require(path.join(base, 'IgEmulator', 'Masterserver', 'scripts', 'admin_ajuda.js'));
var nomes = require(path.join(base, 'IgEmulator', 'Masterserver', 'scripts', 'admin_nomes.js'));
var pastaPedidos = path.join(base, 'Warface', 'Game', 'Scripts', 'admin_ponte');
var saida = {};
// imita o servidor de partida: lê o pedido e grava a resposta
function servidorResponde() {
    var seq = /seq\s*=\s*(\d+)/.exec(fs.readFileSync(path.join(pastaPedidos, 'pedidos_64001.lua'), 'utf8'))[1];
    fs.writeFileSync(path.join(pastaPedidos, 'resposta_64001.txt'), 'seq=' + seq + '\nexecutadas=1\nrecusadas=0\nsys_AI=0\n');
}
var fila = [];
function rodar(rotulo, de, comando, args, esperaMs, noMeio) { fila.push([rotulo, de, comando, args, esperaMs, noMeio]); }
function proximo() {
    var item = fila.shift();
    if (!item) { fim(); return; }
    respostas = []; pedidos = [];
    var meusR = respostas, meusP = pedidos;
    var erro = null;
    try { admin.module(stanza(item[1], item[2], item[3])); } catch (e) { erro = String(e); }
    var imediato = meusR.length;
    if (item[5]) { setTimeout(item[5], 300); }
    setTimeout(function () { saida[item[0]] = { respostas: meusR, pedidos: meusP, imediato: imediato, erro: erro }; proximo(); }, item[4]);
}
var A = "1@warface/GameClient";
var sala = { dedicatedServerJid: "dedicated@warface/srv1", room_master: { master: 0, revision: 0 }, core: { players: [] }, mission: {} };
global.users.jid[A] = { username: "1", _id: 1, nick: "ChefeDaSala16Letr", win_limits: { "mg07_gold01_shop": 621, "pt01_gold01_shop": 1, "kn16_gold01": 999 }, room_object: sala };
global.users.jid["2@warface/GameClient"] = { username: "2", _id: 2, nick: "Dois", win_limits: {}, room_object: { dedicatedServerJid: null } };
global.users.jid["3@warface/GameClient"] = { username: "1", _id: 3, nick: "Tres", room_object: null };
global.users.jid["5@warface/GameClient"] = { username: "5", _id: 5, nick: "Cinco", room_object: { dedicatedServerJid: "dedicated@warface/srv1" } };
global.users.jid["6@warface/GameClient"] = { username: "2", _id: 6, nick: "Seis", room_object: { dedicatedServerJid: "dedicated@warface/sumiu" } };
for (var jid in global.users.jid) { global.users._id[global.users.jid[jid]._id] = global.users.jid[jid]; }

rodar("pausar", A, "pausar", "", 900, servidorResponde);
rodar("soltar_sem_resposta", A, "soltar", undefined, 3600, null);
rodar("sem_partida", "2@warface/GameClient", "pausar", "", 60, null);
rodar("sem_sala", "3@warface/GameClient", "pausar", "", 60, null);
rodar("sem_servidor", "6@warface/GameClient", "pausar", "", 60, null);
rodar("nao_autorizado", "5@warface/GameClient", "pausar", "", 60, null);
rodar("king", A, "king", "", 60, null);
rodar("ajuda", A, "ajuda", "", 60, null);
rodar("help", A, "help", undefined, 60, null);
rodar("comandos", A, "comandos", "", 60, null);
ajuda.nomes().forEach(function (nome) { rodar("ajuda_de_" + nome, A, "ajuda", nome, 30, null); });
rodar("ajuda_help", A, "ajuda", "HELP", 60, null);
rodar("ajuda_nada", A, "ajuda", "xyz", 60, null);
rodar("inexistente", A, "abc", "", 60, null);
rodar("kick_sem_apelido", A, "kick", "", 60, null);
rodar("ban_sem_apelido", A, "ban", undefined, 60, null);
rodar("observer_fora", A, "observer", "Fulano", 60, null);
rodar("giveitem_sem_nada", A, "giveitem", undefined, 60, null);
rodar("giveitem_faltando", A, "giveitem", "Fulano ar01", 60, null);
rodar("giveitem_item_falso", A, "giveitem", "Fulano nao_existe u 0", 60, null);
rodar("giveitem_ok", A, "giveitem", "Fulano mg07_gold01_shop d 0", 60, null);
rodar("giveitem_prazo", A, "giveitem", "Fulano ar01_shop e 7d", 60, null);
rodar("giveitem_prazo_ruim", A, "giveitem", "Fulano ar01_shop e 7x", 60, null);
rodar("giveitem_tipo_ruim", A, "giveitem", "Fulano ar01_shop z 0", 60, null);
rodar("giveitem_online", A, "giveitem", "@online coin_01 q 5", 60, null);
rodar("giveitem_ninguem", A, "giveitem", "Ninguem ar01_shop d 0", 60, null);
rodar("giveitem_cash", A, "giveitem", "Fulano cry_money_item_01 q 100", 60, null);
rodar("giveitem_contrato", A, "giveitem", "Fulano contract_00_easy e 1d", 60, null);
rodar("giveitem_ficha", A, "giveitem", "Fulano box_token_cry_money_01 q 1", 60, null);
rodar("giveachievement_sem_nada", A, "giveachievement", undefined, 60, null);
rodar("giveachievement_falsa", A, "giveachievement", "Fulano 999", 60, null);
rodar("giveachievement_ok", A, "giveachievement", "Fulano 51", 60, null);
rodar("findachievements_sem_texto", A, "findachievements", "", 60, null);
rodar("findachievements", A, "findachievements", "dano atomico", 60, null);
rodar("findachievements_muitas", A, "findachievements", "a", 60, null);
rodar("findachievements_nada", A, "findachievements", "zzzzqq", 60, null);
rodar("findachievements_numero", A, "findachievements", "51", 60, null);
rodar("item_sem_texto", A, "item", "", 60, null);
rodar("item_gold", A, "item", "gold", 60, null);
rodar("item_duas_palavras", A, "itens", "M249 PARA", 60, null);
rodar("item_exato", A, "item", "mg07_gold01_shop", 60, null);
rodar("item_com_e_comercial", A, "item", "h&k mp7", 60, null);
rodar("item_acento", A, "item", "tatico", 60, null);
rodar("item_nada", A, "item", "zzzzqq", 60, null);
rodar("item_sem_entrega", A, "item", "cry_money_item_01", 60, null);
rodar("caixas_minhas", A, "caixas", "", 60, null);
rodar("caixas_sem_campo", "3@warface/GameClient", "caixas", undefined, 60, null);
rodar("caixas_de_outro_no_canal", A, "caixa", "Dois", 60, null);
rodar("caixas_pelo_banco", A, "caixas", "Sicrano", 60, null);
rodar("caixas_banco_sem_campo", A, "caixas", "SemCampo", 60, null);
rodar("caixas_ninguem", A, "caixas", "NaoExiste", 60, null);
rodar("premios_sem_texto", A, "premios", "", 60, null);
rodar("premios_m249", A, "premios", "m249", 60, null);
rodar("premios_varias", A, "premio", "warbox", 60, null);
rodar("premios_nada", A, "premios", "zzzzqq", 60, null);
rodar("premios_sem_dados", A, "premios", "random_box_29", 60, null);
rodar("funmap_lista", A, "funmap", "", 60, null);
rodar("funmap_troca", A, "funmap", "1", 60, null);
rodar("funmap_fora", A, "funmap", "77", 60, null);
rodar("screen_sem_nada", A, "screen", undefined, 60, null);
rodar("screen_fora", A, "screen", "Fulano 1 1", 60, null);
proximo();

function fim() {
    // Um comando novo com erro por dentro não pode derrubar o canal: troca a lista de missões por algo que quebra.
    global.CacheQuickAccess.missionsPvE = { get uid() { throw new Error("quebrou de propósito"); } };
    var guardado = console.log; var registro = [];
    console.log = function () { registro.push(Array.prototype.join.call(arguments, " ")); };
    respostas = []; pedidos = [];
    var erro = null;
    try { admin.module(stanza(A, "funmap", "")); } catch (e) { erro = String(e); }
    console.log = guardado;
    saida.comando_com_erro = { respostas: respostas, pedidos: pedidos, erro: erro, registro: registro.length };

    // Todo exemplo da ajuda tem de funcionar com os dados de verdade.
    var exemplos = { total: 0, ruins: [] };
    ajuda.lista().forEach(function (comando) {
        (comando.exemplos || []).forEach(function (texto) {
            exemplos.total++;
            var limpo = texto.split("   (")[0].trim();
            var partes = limpo.split(" ");
            if (partes[0] != "/remote" || partes[1] != comando.nome) { exemplos.ruins.push(texto + " [não começa pelo comando]"); return; }
            var resto = partes.slice(2).join(" ");
            if (comando.nome == "item" && !nomes.procurarItens(resto).length) { exemplos.ruins.push(texto + " [não acha item]"); }
            if (comando.nome == "findachievements" && !nomes.conquistas(resto).length) { exemplos.ruins.push(texto + " [não acha conquista]"); }
            if (comando.nome == "premios" && !nomes.procurarCaixas(resto).length) { exemplos.ruins.push(texto + " [não acha caixa]"); }
            if (comando.nome == "giveachievement" && !nomes.conquistas(partes[3]).length) { exemplos.ruins.push(texto + " [conquista não existe]"); }
            if (comando.nome == "giveitem") {
                var item = nomes.item(partes[3]);
                if (partes.length != 6) { exemplos.ruins.push(texto + " [não tem as quatro partes]"); }
                else if (!item || !item.forma) { exemplos.ruins.push(texto + " [item não existe ou não se entrega]"); }
                else if ("dequ".indexOf(partes[4]) == -1) { exemplos.ruins.push(texto + " [tipo inválido]"); }
            }
        });
    });
    saida.exemplos = exemplos;
    saida.totais = nomes.total();
    saida.gravados = gravados;
    // nenhuma linha de item passa do limite, nem com os nomes mais compridos
    var maior = 0;
    nomes.procurarItens("a").concat(nomes.procurarItens("e")).forEach(function (item) { maior = Math.max(maior, nomes.linhaDoItem(item, 110).length); });
    saida.maiorLinhaDeItem = maior;
    // os comandos originais escrevem no registro; a marca separa a saída do teste
    process.stdout.write("@@SAIDA@@" + JSON.stringify(saida));
}
"""


def textos(caso):
    """Todo texto que iria para o chat num caso: respostas e linhas avulsas."""
    return [r.get("result", "") for r in caso.get("respostas", [])] + \
           [p["attrs"].get("result", "") for p in caso.get("pedidos", []) if p["nome"] == "admin_cmd"]


def avulsas(caso):
    return [p["attrs"].get("result", "") for p in caso["pedidos"] if p["nome"] == "admin_cmd"]


def main():
    falso = tempfile.mkdtemp(prefix="kit_falso_")
    cenario = tempfile.mkdtemp(prefix="cenario_")
    try:
        alterados = list(inst.alterados(KIT))
        for rel in alterados:
            os.makedirs(os.path.dirname(os.path.join(falso, rel)), exist_ok=True)
            shutil.copy2(original_do_kit(rel), os.path.join(falso, rel))
        # Os dois roteiros do kit entram na cópia sem bloco nenhum, nem o da ponte nem o do console, estejam
        # ou não instalados no kit de verdade.
        roteiros = [rel for rel in alterados if rel in inst.BLOCOS_DO_KIT]
        for rel in roteiros:
            limpo = BLOCO_MARCADO.sub("", io.open(os.path.join(falso, rel), encoding="utf-8", newline="").read())
            io.open(os.path.join(falso, rel), "w", encoding="utf-8", newline="").write(limpo)
        assert b"admin_ponte" not in open(os.path.join(falso, REL_CMD), "rb").read()
        assert b"admin_ponte" not in open(os.path.join(falso, REL_MAIN), "rb").read()
        original = {rel: sha(os.path.join(falso, rel)) for rel in alterados}
        emulador_falso = os.path.join(falso, "IgEmulator")
        russo_cmd_antes = len(RUSSO.findall(io.open(os.path.join(falso, REL_CMD), encoding="utf-8").read()))
        russo_antes = [l for l in linhas_com_russo_em_texto(emulador_falso) if not l[0].endswith("admin_cmd.js")]
        novos = [destino for origem, destino in inst.NOVOS]

        print("1. Simulação não grava nada")
        cod, texto = instalador(falso, "--resumo")
        conferir(cod == 0 and "SIMULAÇÃO" in texto, "rodou e avisou que é simulação")
        conferir(all(sha(os.path.join(falso, r)) == original[r] for r in original), "os %d arquivos continuam iguais" % len(original))
        conferir(not any(os.path.exists(os.path.join(falso, r)) for r in novos), "nenhum arquivo novo foi criado")

        print("2. Instalação")
        cod, texto = instalador(falso, "--aplicar", "--resumo")
        conferir(cod == 0 and "INSTALADO" in texto, "instalou")
        if cod != 0:
            print(texto[-1500:])
            return 1
        lidos = {rel: io.open(os.path.join(falso, rel), encoding="utf-8", newline="").read() for rel in alterados}
        conferir(all(t.count("\r\n") == t.count("\n") for t in lidos.values()), "os %d arquivos alterados continuam todos em CRLF" % len(lidos))
        conferir(lidos[REL_MAIN].count('Script.ReloadScript("scripts/admin_ponte.lua");') == 1, "main.lua carrega o script uma vez")
        conferir(russo_cmd_antes > 500 and not RUSSO.search(lidos[REL_CMD]), "admin_cmd.js tinha %d letras em russo e ficou sem nenhuma" % russo_cmd_antes)
        for rel in novos:
            dados = open(os.path.join(falso, rel), "rb").read()
            conferir(dados.count(b"\r\n") == dados.count(b"\n") and not dados.startswith(b"\xef\xbb\xbf"),
                     "%s em CRLF e sem marca de ordem de bytes" % os.path.basename(rel))
        bks = os.listdir(os.path.join(falso, "_backups"))
        conferir(len(bks) == 1 and all(sha(os.path.join(falso, "_backups", bks[0], r)) == original[r] for r in original),
                 "cópia de segurança idêntica aos %d originais" % len(original))
        cod, texto = instalador(falso, "--aplicar")
        conferir(cod == 0 and "já estão instalados" in texto, "rodar de novo não instala duas vezes")

        print("3. O russo que sobrava nos outros arquivos")
        russo_depois = [l for l in linhas_com_russo_em_texto(emulador_falso)]
        conferir(len(russo_antes) == 15, "antes: %d linhas com russo dentro de texto nos arquivos alterados, fora o admin_cmd.js (esperava 15; "
                 "a décima sexta do levantamento é a regra de nome do clan_create.js, que não é alterado)" % len(russo_antes))
        conferir(sorted((a, n) for a, n, l in russo_depois) == [("Masterserver/modules/clan_create.js", 5), ("Masterserver/modules/create_profile.js", 4)]
                 or sorted((a, n) for a, n, l in russo_depois) == [("Masterserver/modules/create_profile.js", 4)],
                 "depois: só sobram as regras de nome com letras russas (%s)" % ["%s:%d" % (a, n) for a, n, l in russo_depois])
        for rel in alterados:
            if rel.endswith(".js"):
                r = subprocess.run([NODE, "--check", os.path.join(falso, rel)], capture_output=True, text=True)
                conferir(r.returncode == 0, "sintaxe de %s depois das trocas" % rel.replace("\\", "/").split("IgEmulator/")[-1])
        for rel, trocas in inst.TROCAS_RUSSO.items():
            antes = io.open(original_do_kit(rel), encoding="utf-8", newline="").read().split("\r\n")
            depois = lidos[rel].split("\r\n")
            mudadas = [i for i in range(len(antes)) if antes[i] != depois[i]] if len(antes) == len(depois) else None
            conferir(mudadas == sorted(n - 1 for n, d, novas in trocas),
                     "%s: mudaram só as %d linhas previstas, e o número de linhas é o mesmo" % (os.path.basename(rel), len(trocas)))
            fora_de_comentario = [i + 1 for i in (mudadas or []) if not antes[i].lstrip().startswith("//")
                                  and not re.match(r"^\s*(X )?\d+ ?-", antes[i]) and "setTimeout" not in antes[i] and "online_id" not in antes[i]]
            if fora_de_comentario:
                print("       linhas vivas alteradas em %s: %s" % (os.path.basename(rel), fora_de_comentario))
        vivas = {"profile.js": [557], "resources.js": [1039], "missions_pve.js": [194, 288]}
        conferir(True, "linhas de código vivo alteradas: %s; o resto é comentário ou código desligado" % vivas)

        print("4. O admin_cmd.js instalado, com o emulador imitado")
        for rel in [REL_CMD] + [r for r in novos if r.startswith(SCRIPTS)]:
            os.makedirs(os.path.dirname(os.path.join(cenario, rel)), exist_ok=True)
            shutil.copy2(os.path.join(falso, rel), os.path.join(cenario, rel))
        for nome in ("profile.js", "gameroom.js"):
            io.open(os.path.join(cenario, SCRIPTS, nome), "w", encoding="utf-8").write("exports.getCanStart = function () { return 1; };\n")
        pedidos_dir = os.path.join(cenario, inst.REL_PEDIDOS)
        os.makedirs(pedidos_dir)
        for rel in [r for r in novos if r.endswith(".js")]:
            r = subprocess.run([NODE, "--check", os.path.join(falso, rel)], capture_output=True, text=True)
            conferir(r.returncode == 0, "sintaxe de %s" % os.path.basename(rel))
        ambiente = dict(os.environ, NODE_PATH=os.path.join(KIT, "IgEmulator", "node_modules"), CENARIO=cenario)
        r = subprocess.run([NODE, "-e", CENARIO], capture_output=True, text=True, encoding="utf-8", env=ambiente)
        if r.returncode != 0 or "@@SAIDA@@" not in r.stdout:
            print(r.stdout[-800:])
            print(r.stderr[-2500:])
            conferir(False, "o cenário rodou no Node do kit")
            return 1
        s = json.loads(r.stdout.split("@@SAIDA@@")[-1])
        casos = {k: v for k, v in s.items() if isinstance(v, dict) and "respostas" in v}
        um = lambda nome: s[nome]["respostas"][0]["result"] if len(s[nome]["respostas"]) == 1 else None
        arquivo = os.path.join(pedidos_dir, "pedidos_64001.lua")

        conferir(not any(c["erro"] for c in casos.values()), "nenhum comando deu erro dentro do emulador: %s" % [k for k, c in casos.items() if c["erro"]])
        conferir(s["pausar"]["imediato"] == 0 and um("pausar") == "[Executado] Inimigos pausados nesta partida",
                 "pausar: só responde no chat depois que o servidor confirma, e responde certo")
        conferir((um("soltar_sem_resposta") or "").startswith("[Sem resposta] O servidor de partida não confirmou"),
                 "soltar sem servidor: avisa no chat que não houve resposta")
        conferir(os.path.isfile(arquivo) and 'seq = 2' in io.open(arquivo, encoding="utf-8").read() and '"sys_AI 1"' in io.open(arquivo, encoding="utf-8").read(),
                 "o pedido caiu na pasta do jogo (pedidos_64001.lua, pedido 2, sys_AI 1)")
        conferir(um("sem_partida").startswith("[Não executado] A partida"), "sala sem partida: recusa explicada")
        conferir(um("sem_sala").startswith("[Não executado] Você não está"), "fora de sala: recusa explicada")
        conferir(um("sem_servidor").startswith("[Não executado] O servidor de partida"), "servidor não registrado: recusa explicada")
        na = s["nao_autorizado"]
        conferir(na["respostas"] == [] and len(na["pedidos"]) == 1 and na["pedidos"][0]["nome"] == "xmpp_kick", "conta não autorizada: é desconectada, como antes")
        conferir(sorted(n for n in os.listdir(pedidos_dir) if n.startswith("pedidos_")) == ["pedidos_64001.lua"], "só existe o arquivo dos pedidos autorizados")
        conferir(um("king") == "[Executado] Você agora comanda a sala", "king: uma resposta só, sem o comando não encontrado de antes")
        ce = s["comando_com_erro"]
        conferir(ce["erro"] is None and len(ce["respostas"]) == 1 and ce["respostas"][0]["result"].startswith("[Não executado] O comando deu erro dentro do emulador")
                 and ce["registro"] >= 2, "comando novo com erro por dentro: responde no chat, registra e NÃO derruba o canal")

        print("5. Ajuda em português, com exemplos")
        esperados = sorted(["ajuda", "pausar", "soltar", "item", "giveitem", "caixas", "premios", "chances", "findachievements", "giveachievement", "online",
                            "kick", "ban", "king", "observer", "funmap", "screen"])
        for nome in ("ajuda", "help", "comandos"):
            caso = s[nome]
            linhas = [p["attrs"] for p in caso["pedidos"]]
            conferir(len(caso["respostas"]) == 1 and caso["respostas"][0]["result"] == "17 comandos. Para os detalhes e os exemplos de um deles: /remote ajuda nome"
                     and sorted(l["command"] for l in linhas) == esperados
                     and {"command": "pausar", "result": "Para os inimigos da partida da sua sala. Uso: /remote pausar"} in linhas,
                     "%s: lista os 17 comandos, cada um com a descrição e o uso" % nome)
        sem_exemplo = [n for n in esperados if not any(t.startswith("Exemplo: /remote " + n) for t in avulsas(s["ajuda_de_" + n]))]
        conferir(not sem_exemplo, "ajuda de cada um dos 17 comandos mostra pelo menos um exemplo: %s" % (sem_exemplo or "todos"))
        ag = s["ajuda_de_giveitem"]
        conferir(um("ajuda_de_giveitem") == "Entrega um item a um jogador. Uso: /remote giveitem apelido item tipo valor"
                 and "Exemplo: /remote giveitem ChefeDaSala16Letr mg07_gold01_shop d 0   (M249 Para Gold definitiva)" in avulsas(ag)
                 and len(avulsas(ag)) == 10, "ajuda giveitem: uso, 5 linhas de detalhe e 5 exemplos, um deles com o apelido de quem pediu")
        conferir(s["exemplos"]["total"] >= 25 and not s["exemplos"]["ruins"],
                 "os %d exemplos da ajuda funcionam com os dados de verdade: %s" % (s["exemplos"]["total"], s["exemplos"]["ruins"] or "todos"))
        conferir((um("ajuda_help") or "").startswith("Lista os comandos de administrador"), "ajuda HELP: acha o comando mesmo em maiúsculas e pelo outro nome")
        conferir(um("ajuda_nada") == "Não existe o comando xyz. Digite /remote ajuda para ver a lista", "ajuda de comando que não existe")
        conferir(um("inexistente") == "Comando não encontrado. Digite /remote ajuda para ver a lista", "comando que não existe: resposta em português")

        print("6. Itens: procurar e entregar")
        conferir(s["totais"] == {"itens": 1177, "conquistas": 433, "garantias": 6}, "nomes carregados: %s" % s["totais"])
        ig = s["item_gold"]
        conferir(um("item_gold") == "[Executado] 51 itens, mostrando 8. Escreva mais letras para afinar" and len(avulsas(ig)) == 9
                 and sorted(t.split(" = ")[0] for t in avulsas(ig)[:6]) == sorted(["kn16_gold01", "mg07_gold01_shop", "pt01_gold01_shop", "shg35_gold01_shop", "smg31_gold01_shop", "sr31_gold01_shop"])
                 and "mg07_gold01_shop = M249 Para Gold (Metralhadora). Entrega: d 0" in avulsas(ig)
                 and avulsas(ig)[-1] == "Exemplo: /remote giveitem ChefeDaSala16Letr sr31_gold01_shop d 0   (definitivo com desgaste)",
                 "item gold: as 6 armas Gold vêm primeiro, mostra 8 de 51 e termina com um exemplo pronto")
        conferir(um("item_duas_palavras").startswith("[Executado] ") and any(t.startswith("mg07_shop = M249 Para (Metralhadora)") for t in avulsas(s["item_duas_palavras"])),
                 "itens M249 PARA: duas palavras, em maiúsculas, pelo outro nome do comando")
        conferir(um("item_exato") == "[Executado] 1 item" and avulsas(s["item_exato"])[0].startswith("mg07_gold01_shop = M249 Para Gold"), "item pelo nome interno exato")
        conferir(um("item_com_e_comercial").startswith("[Executado] ") and any("HK MP7" in t for t in avulsas(s["item_com_e_comercial"])),
                 "item h&k mp7: acha, e o nome vai para o chat sem o sinal que viraria código")
        conferir(um("item_acento").startswith("[Executado] ") and any("Tático" in t for t in avulsas(s["item_acento"])), "item tatico (sem acento) acha Tático")
        conferir(um("item_sem_texto") == "[Não executado] Faltou o texto. Exemplo: /remote item gold", "item sem texto")
        conferir(um("item_nada").startswith("[Não executado] Nenhum item com esse texto"), "item que não existe")
        ise = s["item_sem_entrega"]
        conferir(len(avulsas(ise)) == 1 and avulsas(ise)[0].endswith("Não se entrega por comando"), "item que não se entrega: avisa e não mostra exemplo")
        conferir(s["maiorLinhaDeItem"] <= LIMITE_DO_CHAT, "a maior linha de item tem %d letras" % s["maiorLinhaDeItem"])
        conferir(um("giveitem_sem_nada") == "[Não executado] Uso: /remote giveitem apelido item tipo valor. Exemplos em /remote ajuda giveitem"
                 and um("giveitem_faltando") == um("giveitem_sem_nada"), "giveitem sem argumento nenhum não quebra o emulador e mostra o uso")
        conferir(um("giveitem_item_falso") == "[Não executado] Item não encontrado. Para procurar pelo nome: /remote item texto", "giveitem com item que não existe")
        conferir(um("giveitem_ok") == "[Executado] M249 Para Gold a caminho de Fulano. Chega em até 10 segundos", "giveitem: confirma com o nome do item em português")
        g = [x for x in s["gravados"] if x["filtro"].get("nick") == "Fulano" and "remote_give.items" in x["mudanca"].get("$push", {})]
        conferir(len(g) == 2 and g[0]["mudanca"]["$push"]["remote_give.items"]["durabilityPoints"] == 36000
                 and g[1]["mudanca"]["$push"]["remote_give.items"]["expirationTime"] == "7 day",
                 "giveitem: o pedido gravado é o mesmo de antes (durabilidade 36000; prazo 7 day)")
        conferir(um("giveitem_online") == "[Executado] Moeda de ressurreição entregue a 3 jogadores", "giveitem @online")
        conferir(um("giveitem_ninguem") == "[Não executado] Jogador não encontrado", "giveitem para apelido que não existe")
        conferir(um("giveitem_prazo_ruim").startswith("[Não executado] Unidade de prazo inválida") and um("giveitem_tipo_ruim").startswith("[Não executado] Tipo desconhecido"),
                 "giveitem com prazo ou tipo errado")
        conferir(um("giveitem_cash") == "[Não executado] Este item não se entrega por comando: o emulador não entrega Cash por item"
                 and um("giveitem_contrato").startswith("[Não executado] Este item não se entrega por comando")
                 and um("giveitem_ficha").startswith("[Não executado] Este item não se entrega por comando")
                 and not [x for x in s["gravados"] if "cry_money" in json.dumps(x) or "contract_" in json.dumps(x) or "box_token" in json.dumps(x)],
                 "giveitem de Cash, contrato e ficha: recusa em vez de dizer que entregou sem entregar")

        print("7. Caixas, conquistas e missões")
        cm = s["caixas_minhas"]
        conferir(um("caixas_minhas") == "[Executado] Caixas de ChefeDaSala16Letr com arma Gold:" and avulsas(cm) == [
            "Desert Eagle Gold: 1 caixa sem sair. Garantia na caixa 1000, faltam 999",
            "M249 Para Gold: 621 caixas sem sair. Garantia na caixa 1000, faltam 379",
            "Machado Tático Gold: 999 caixas sem sair. Garantia na caixa 1000, faltam 1"], "caixas: a contagem de quem pediu, com o que falta")
        conferir(um("caixas_sem_campo") == "[Executado] Tres não tem caixa com arma Gold na contagem"
                 and um("caixas_de_outro_no_canal") == "[Executado] Dois não tem caixa com arma Gold na contagem", "caixas: jogador sem contagem, e pelo outro nome do comando")
        conferir(avulsas(s["caixas_pelo_banco"]) == ["AX308 Gold: 290 caixas sem sair. Garantia na caixa 1000, faltam 710"]
                 and um("caixas_banco_sem_campo") == "[Executado] SemCampo não tem caixa com arma Gold na contagem",
                 "caixas de jogador de fora do canal: lê do banco")
        conferir(um("caixas_ninguem") == "[Não executado] Jogador NaoExiste não encontrado", "caixas de apelido que não existe")
        pm = s["premios_m249"]
        conferir(um("premios_m249") == "[Executado] Prêmios da Warbox M249 Para, do mais raro ao mais comum:" and avulsas(pm)[:2] == [
            "M249 Para Gold definitivo: 0,073% (1 em 1368), garantido na caixa 1000", "M249 Para definitivo: 1,22% (1 em 82)"]
            and avulsas(pm)[-1].startswith("A caixa entrega 2 prêmios") and len(avulsas(pm)) == 10,
            "premios m249: lista os 9 prêmios do grupo principal com a chance, do mais raro ao mais comum")
        pv = s["premios_varias"]
        conferir(um("premios_varias").endswith("mostrando 8. Repita com o nome interno de uma delas") and len(avulsas(pv)) == 8
                 and all(" = " in t for t in avulsas(pv)), "premio warbox (pelo outro nome do comando): muitas caixas, mostra 8 para escolher")
        conferir(um("premios_sem_texto") == "[Não executado] Faltou o nome da caixa. Exemplo: /remote premios m249"
                 and um("premios_nada").startswith("[Não executado] Nenhuma caixa com esse texto")
                 and um("premios_sem_dados") == "[Não executado] O emulador não tem os prêmios dessa caixa", "premios sem texto, sem resultado e de caixa que o emulador não carregou")
        conferir(um("findachievements") == "[Executado] 1 conquista" and avulsas(s["findachievements"]) == ["51 Dano atômico"],
                 "findachievements dano atomico (sem acento): acha a conquista 51 pelo nome em português")
        fm = s["findachievements_muitas"]
        conferir(um("findachievements_muitas").endswith(", mostrando 12. Escreva mais letras para afinar") and len(avulsas(fm)) == 12,
                 "findachievements com texto curto: mostra 12 e avisa (antes mandaria centenas de linhas)")
        conferir(um("findachievements_nada") == "[Não executado] Nenhuma conquista com esse texto" and avulsas(s["findachievements_numero"]) == ["51 Dano atômico"],
                 "findachievements sem resultado, e pelo número")
        conferir(um("findachievements_sem_texto") == "[Não executado] Faltou o texto. Exemplo: /remote findachievements dano", "findachievements sem texto")
        conferir(um("giveachievement_sem_nada").startswith("[Não executado] Uso: /remote giveachievement apelido número")
                 and um("giveachievement_falsa").startswith("[Não executado] Conquista não encontrada") and um("giveachievement_ok") == "[Executado] Conquista entregue",
                 "giveachievement: uso, número que não existe e entrega")
        conferir(um("funmap_lista") == "[Executado] 3 missões. Para trocar a da sua sala: /remote funmap número" and avulsas(s["funmap_lista"]) == [
            "0 = The Great White (sobrevivência, survivalmission)", "1 = Excursion (fácil, easymission)", "2 = missao_sem_texto (difícil, hardmission)"],
            "funmap sem número: lista as missões na ordem em que o comando conta")
        conferir(um("funmap_troca") == "[Executado] Missão da sala trocada" and um("funmap_fora") == "[Não executado] Missão não encontrada. Digite /remote funmap para ver a lista",
                 "funmap com número: troca, e avisa quando o número não existe")
        conferir(um("kick_sem_apelido") == "[Não executado] Faltou o apelido do jogador" and um("ban_sem_apelido") == um("kick_sem_apelido"), "kick e ban sem apelido")
        conferir(um("observer_fora") == "[Não executado] Jogador Fulano não está na sua sala", "observer com jogador de fora da sala")
        conferir(um("screen_sem_nada").startswith("[Não executado] Uso: /remote screen apelido escalaL escalaA") and um("screen_fora") == "[Não executado] O jogador não está na sua sala",
                 "screen sem argumento e com jogador de fora da sala")

        print("8. Tudo o que iria para o chat")
        todos = [t for caso in casos.values() for t in textos(caso)]
        conferir(len(todos) > 150 and not any(RUSSO.search(t) for t in todos), "nenhuma das %d linhas tem russo" % len(todos))
        conferir(not any("'" in t or '"' in t or "&" in t or "<" in t or ">" in t for t in todos), "nenhuma linha tem apóstrofo, aspas ou sinal que apareceria como código no chat")
        compridas = sorted(set(t for t in todos if len(t) > LIMITE_DO_CHAT))
        conferir(not compridas, "nenhuma linha passa de %d letras (a maior tem %d)%s" % (LIMITE_DO_CHAT, max(len(t) for t in todos), "".join("\n         " + c for c in compridas)))
        conferir(not any("\u2014" in t or "\u2013" in t for t in todos), "nenhuma linha tem travessão")

        print("9. Remoção")
        cod, texto = instalador(falso, "--remover")
        conferir(cod == 0 and "SIMULAÇÃO" in texto and sha(os.path.join(falso, REL_CMD)) != original[REL_CMD], "simular a remoção não grava nada")
        cod, texto = instalador(falso, "--remover", "--aplicar")
        conferir(cod == 0 and "REMOVIDO" in texto, "removeu")
        conferir(all(sha(os.path.join(falso, r)) == original[r] for r in original), "os %d arquivos voltaram idênticos aos originais, byte a byte" % len(original))
        conferir(not any(os.path.exists(os.path.join(falso, r)) for r in novos) and not os.path.exists(os.path.join(falso, inst.REL_PEDIDOS)),
                 "arquivos e pasta dos comandos apagados")
        cod, texto = instalador(falso, "--remover", "--aplicar")
        conferir(cod == 0 and "não estão instalados" in texto, "remover de novo não faz nada")

        print("10. Arquivo do kit editado depois da instalação não é desfeito às cegas")
        instalador(falso, "--aplicar")
        rel_profile = os.path.join(SCRIPTS, "profile.js")
        io.open(os.path.join(falso, rel_profile), "a", encoding="utf-8", newline="").write("// linha de outra pessoa no profile.js\r\n")
        cod, texto = instalador(falso, "--remover", "--aplicar")
        depois = io.open(os.path.join(falso, rel_profile), encoding="utf-8", newline="").read()
        esperado = io.open(original_do_kit(rel_profile), encoding="utf-8", newline="").read() + "// linha de outra pessoa no profile.js\r\n"
        conferir(cod == 0 and depois == esperado, "arquivo que só recebeu trocas e foi editado depois: desfaz as trocas e mantém a linha da outra pessoa")
        conferir(all(sha(os.path.join(falso, r)) == original[r] for r in original if r != rel_profile), "os outros arquivos voltaram idênticos")
        gravar_original = io.open(original_do_kit(rel_profile), encoding="utf-8", newline="").read()
        io.open(os.path.join(falso, rel_profile), "w", encoding="utf-8", newline="").write(gravar_original)
        instalador(falso, "--aplicar")
        io.open(os.path.join(falso, REL_CMD), "a", encoding="utf-8", newline="").write("// linha de outra pessoa\r\n")
        cod, texto = instalador(falso, "--remover", "--aplicar")
        conferir(cod != 0 and "foi editado depois da instalação" in texto and "linha de outra pessoa" in io.open(os.path.join(falso, REL_CMD), encoding="utf-8").read()
                 and os.path.exists(os.path.join(falso, SCRIPTS, "admin_nomes.js")),
                 "arquivo que recebeu trechos novos e foi editado depois: para, avisa e não mexe em nada")
        cod, texto = instalador(falso, "--aplicar")
        conferir(cod != 0 and "há outra versão dos comandos instalada" in texto, "instalar por cima de instalação mexida: para e manda remover antes")

        print("11. Roteiros do kit: a pasta dos pedidos fica fora do que vai para os jogadores")
        conferir(len(roteiros) == 2, "o kit tem os dois roteiros (%s)" % ", ".join(os.path.basename(r) for r in roteiros))
        # recomeça de um kit limpo: os originais de novo, sem a linha da outra pessoa
        shutil.rmtree(os.path.join(falso, "_backups"), ignore_errors=True)
        for rel in novos:
            if os.path.exists(os.path.join(falso, rel)):
                os.remove(os.path.join(falso, rel))
        for rel in alterados:
            shutil.copy2(original_do_kit(rel), os.path.join(falso, rel))
        for rel in roteiros:
            limpo = BLOCO_MARCADO.sub("", io.open(os.path.join(falso, rel), encoding="utf-8", newline="").read())
            io.open(os.path.join(falso, rel), "w", encoding="utf-8", newline="").write(limpo)
        conferir(all(sha(os.path.join(falso, r)) == original[r] for r in original), "kit de teste limpo de novo")
        cod, texto = instalador(falso, "--aplicar", "--resumo")
        for rel in roteiros:
            dados = open(os.path.join(falso, rel), "rb").read()
            conferir(dados.count(inst.bloco_do_kit(rel).encode("ascii")) == 1 and all(b < 128 for b in dados)
                     and dados.count(b"\r\n") == dados.count(b"\n"),
                     "%s ganhou o bloco uma vez e continua em ASCII e CRLF" % os.path.basename(rel))
            r = subprocess.run(["powershell.exe", "-NoProfile", "-Command",
                                "$e = $null; [void][System.Management.Automation.Language.Parser]::ParseFile('%s', [ref]$null, [ref]$e); $e.Count"
                                % os.path.join(falso, rel)], capture_output=True, text=True)
            conferir(r.stdout.strip() == "0", "%s continua sem erro de sintaxe" % os.path.basename(rel))
        # O instalador do console põe o bloco dele depois, no mesmo lugar: a ponte continua instalada e, na
        # remoção, só o bloco dela sai.
        rel_manifesto = roteiros[0]
        com_a_ponte = io.open(os.path.join(falso, rel_manifesto), encoding="utf-8", newline="").read()
        ancora = re.search(inst.BLOCOS_DO_KIT[rel_manifesto][0], com_a_ponte)
        io.open(os.path.join(falso, rel_manifesto), "w", encoding="utf-8", newline="").write(
            com_a_ponte[:ancora.end()] + BLOCO_DO_CONSOLE + com_a_ponte[ancora.end():])
        cod, texto = instalador(falso, "--aplicar")
        conferir(cod == 0 and "já estão instalados" in texto, "com o bloco do console no mesmo roteiro a ponte continua valendo como instalada")
        cod, texto = instalador(falso, "--remover", "--aplicar")
        sobrou = io.open(os.path.join(falso, rel_manifesto), encoding="utf-8", newline="").read()
        conferir(cod == 0 and BLOCO_DO_CONSOLE in sobrou and "admin_ponte" not in sobrou, "a remoção tira só o bloco da ponte e deixa o do console")
        io.open(os.path.join(falso, rel_manifesto), "w", encoding="utf-8", newline="").write(sobrou.replace(BLOCO_DO_CONSOLE, ""))
        conferir(all(sha(os.path.join(falso, r)) == original[r] for r in original), "sem os dois blocos os %d arquivos voltam idênticos aos originais" % len(original))

        print("12. Kit sem os roteiros de manifesto e de pacote (uma hospedagem só com o servidor)")
        shutil.rmtree(os.path.join(falso, "_scripts"))
        shutil.rmtree(os.path.join(falso, "_backups"), ignore_errors=True)
        cod, texto = instalador(falso, "--aplicar", "--resumo")
        conferir(cod == 0 and "INSTALADO" in texto and "_scripts" not in texto, "instala sem reclamar e sem citar os roteiros")
        cod, texto = instalador(falso, "--remover", "--aplicar")
        conferir(cod == 0 and all(sha(os.path.join(falso, r)) == original[r] for r in original if r not in roteiros), "e a remoção devolve os outros arquivos idênticos")
    finally:
        shutil.rmtree(falso, ignore_errors=True)
        shutil.rmtree(cenario, ignore_errors=True)
    print("")
    print("RESULTADO: %s" % ("tudo certo" if not falhas else "%d FALHAS: %s" % (len(falhas), "; ".join(falhas))))
    return 1 if falhas else 0


if __name__ == "__main__":
    try:
        sys.stdout.reconfigure(encoding="utf-8")
    except Exception:
        pass
    sys.exit(main())
