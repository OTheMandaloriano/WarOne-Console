# -*- coding: utf-8 -*-
"""Instala (ou remove) os comandos de administrador em português no kit legado de Warface.

Sem argumento, só SIMULA: mostra o que mudaria e não grava nada.

    python instalar_ponte.py                      simula a instalação
    python instalar_ponte.py --aplicar            instala, com cópia de segurança em <kit>\\_backups
    python instalar_ponte.py --remover            simula a remoção
    python instalar_ponte.py --remover --aplicar  desfaz a instalação
    python instalar_ponte.py --resumo ...         não mostra as diferenças linha a linha
    python instalar_ponte.py --kit "<kit legado>" ...

Para trocar uma versão instalada por outra: --remover --aplicar e depois --aplicar.

O que a instalação faz, tudo dentro do kit:
  1. copia admin_ponte.lua para Warface\\Game\\Scripts e acrescenta ao main.lua a linha que o carrega
  2. cria a pasta Warface\\Game\\Scripts\\admin_ponte, onde ficam os pedidos
  3. copia admin_ponte.js, admin_ajuda.js, admin_nomes.js e admin_nomes.json para IgEmulator\\Masterserver\\scripts
  4. em modules\\admin_cmd.js: traduz as respostas do russo para o português, acrescenta os comandos pausar,
     soltar, ajuda, item, caixas e premios, faz o findachievements achar pelo nome em português, protege os comandos
     que quebravam sem argumento e põe o break que faltava no king
  5. traduz o russo que sobrava dentro de texto em outros 9 arquivos do emulador (quase tudo comentário
     ou código desligado; nenhuma regra muda)
  6. quando o kit tem os roteiros _scripts\\GERAR-MANIFESTO.ps1 e _scripts\\EMPACOTAR.ps1, acrescenta a cada um
     o bloco que deixa a pasta dos pedidos fora do manifesto e do pacote de quem joga

Os arquivos do kit usam fim de linha CRLF; a instalação mantém.
Depois de instalar é preciso reiniciar os Masterservers. Os servidores de partida só precisam reiniciar
se o admin_ponte.lua mudou ou se é a primeira instalação.
"""
import argparse, difflib, hashlib, io, json, os, re, shutil, sys, time

AQUI = os.path.dirname(os.path.abspath(__file__))
KIT_PADRAO = os.environ.get("WARONE_LEGACY_KIT")
VERSAO = 4

SCRIPTS = os.path.join("IgEmulator", "Masterserver", "scripts")
MODULES = os.path.join("IgEmulator", "Masterserver", "modules")

REL_LUA = os.path.join("Warface", "Game", "Scripts", "admin_ponte.lua")
REL_MAIN = os.path.join("Warface", "Game", "Scripts", "main.lua")
REL_PEDIDOS = os.path.join("Warface", "Game", "Scripts", "admin_ponte")
REL_CMD = os.path.join(MODULES, "admin_cmd.js")

# ---- arquivos NOVOS: (origem dentro deste projeto, destino dentro do kit) -----------------------------
NOVOS = [
    (os.path.join("jogo", "Scripts", "admin_ponte.lua"), REL_LUA),
    (os.path.join("emulador", "scripts", "admin_ponte.js"), os.path.join(SCRIPTS, "admin_ponte.js")),
    (os.path.join("emulador", "scripts", "admin_ajuda.js"), os.path.join(SCRIPTS, "admin_ajuda.js")),
    (os.path.join("emulador", "scripts", "admin_nomes.js"), os.path.join(SCRIPTS, "admin_nomes.js")),
    (os.path.join("emulador", "scripts", "admin_nomes.json"), os.path.join(SCRIPTS, "admin_nomes.json")),
    (os.path.join("emulador", "scripts", "admin_chances.js"), os.path.join(SCRIPTS, "admin_chances.js")),
]

# ---- main.lua: uma linha a mais -----------------------------------------------------------------------
MAIN_ANCORA = '\tScript.ReloadScript("scripts/Tweaks.lua");\r\n'
MAIN_NOVO = ('\r\n'
             '\t-- Comandos de administrador pedidos pelo chat (admin_ponte.lua)\r\n'
             '\tScript.ReloadScript("scripts/admin_ponte.lua");\r\n')

# ---- admin_cmd.js: linhas TROCADAS --------------------------------------------------------------------
# Cada entrada: número da linha no arquivo original do kit, impressão digital dessa linha (para ter certeza
# de que é a linha esperada) e o que entra no lugar. O recuo da linha original é mantido.
# O chat do jogo não desfaz o código do apóstrofo, então nenhum texto novo usa apóstrofo.
R = 'CommandResult(stanza, "%s");'
NAO = "[Não executado] "
SIM = "[Executado] "
SEM_APELIDO = R % (NAO + "Faltou o apelido do jogador")
ERRO_BANCO = R % (NAO + "O banco de dados devolveu um erro")
FORA_DE_CANAL = R % (NAO + "Você não está em um canal")
FORA_DE_SALA = R % (NAO + "Você não está em uma sala")
JOGADOR_NAO_ACHADO = 'CommandResult(stanza, "' + NAO + 'Jogador " + args + " não encontrado");'
ARGS_PROTEGIDOS = 'var args = (stanza.children[0].children[0].attrs.args || "").split(" ");'

TROCAS_CMD = [
    # kick
    (14, "8e80ff451038", [SEM_APELIDO]),
    (21, "967bbd355d58", [ERRO_BANCO]),
    (26, "428b0a8cf395", [JOGADOR_NAO_ACHADO]),
    (30, "c98b563580e5", ['CommandResult(stanza, "' + SIM + 'Jogador " + args + " desconectado do servidor");']),
    # ban
    (41, "8e80ff451038", [SEM_APELIDO]),
    (48, "967bbd355d58", [ERRO_BANCO]),
    (53, "428b0a8cf395", [JOGADOR_NAO_ACHADO]),
    (60, "90a9a378c6e4", ['CommandResult(stanza, "' + SIM + 'Jogador " + args + " bloqueado");']),
    (63, "abc68070b13f", ['CommandResult(stanza, "' + SIM + 'Jogador " + args + " já estava bloqueado");']),
    # observer (no original as duas últimas diziam "não executada" mesmo quando a troca era feita)
    (74, "8e80ff451038", [SEM_APELIDO]),
    (81, "24ade34fb930", [FORA_DE_CANAL]),
    (88, "a1c05f18c71b", [FORA_DE_SALA]),
    (95, "a3d8daea504c", ['CommandResult(stanza, "' + NAO + 'Jogador " + args + " não está na sua sala");']),
    (101, "4395e8f0340f", ['CommandResult(stanza, "' + SIM + 'Jogador " + args + " voltou a ser jogador");']),
    (104, "8624cd6c71b4", ['CommandResult(stanza, "' + SIM + 'Jogador " + args + " virou observador");']),
    # findachievements: o emulador nunca carregou o nome das conquistas (todas ficavam com o mesmo texto fixo),
    # então a busca não achava nada. Passa a procurar nos nomes em português de scripts/admin_nomes.js,
    # sem ligar para acento, e a mostrar no máximo 12 por vez.
    (116, "1020f121d2be", [R % (NAO + "Faltou o texto. Exemplo: /remote findachievements dano")]),
    (122, "dd86f968dcd6", [
        "var achados = scriptAdminNomes.conquistas(achievementPartialName);",
        "",
        "if (!achados.length) {",
        "    " + R % (NAO + "Nenhuma conquista com esse texto"),
        "    return;",
        "}",
        "",
        'CommandResult(stanza, "' + SIM + '" + achados.length + (achados.length == 1 ? " conquista" : " conquistas") + (achados.length > 12 ? ", mostrando 12. Escreva mais letras para afinar" : ""));',
    ]),
    (124, "7be646f56bc6", ["for (var i = 0; i < achados.length && i < 12; i++) {"]),
    (126, "c5c7d1f940e3", ["var achievementInfo = achados[i];"]),
    (128, "55e361eab95b", ["if (achievementInfo) {"]),
    # giveachievement
    (136, "f2561a44bc7c", [ARGS_PROTEGIDOS]),
    (139, "99f263d5d2bf", [R % (NAO + "Uso: /remote giveachievement apelido número. Exemplo: /remote giveachievement Fulano 51")]),
    (149, "f44c0936bd2b", [R % (NAO + "Conquista não encontrada. Para achar o número: /remote findachievements texto")]),
    (166, "1f3f6b993d7a", [ERRO_BANCO]),
    (171, "1f3f6b993d7a", [ERRO_BANCO]),
    (175, "f3922140fbcd", ['CommandResult(stanza, "' + SIM + 'Conquista entregue a " + resultUpdate.result.nModified + " jogadores");']),
    (181, "1f3f6b993d7a", [ERRO_BANCO]),
    (186, "e79f840791f7", [R % (NAO + "Jogador não encontrado")]),
    (190, "62679d2d762d", [R % (SIM + "Conquista entregue")]),
    # giveitem
    (197, "f2561a44bc7c", [ARGS_PROTEGIDOS]),
    (200, "99f263d5d2bf", [R % (NAO + "Uso: /remote giveitem apelido item tipo valor. Exemplos em /remote ajuda giveitem")]),
    (212, "fe007b51bd67", [R % (NAO + "Item não encontrado. Para procurar pelo nome: /remote item texto")]),
    # tipos de item que o emulador aceitava e não entregava (respondia que entregou e nada chegava)
    (214, "e266bf187351", [
        "}",
        "",
        "var motivoSemEntrega = scriptAdminNomes.motivoSemEntrega(gameItemObject);",
        "",
        "if (motivoSemEntrega) {",
        '    CommandResult(stanza, "' + NAO + 'Este item não se entrega por comando: " + motivoSemEntrega);',
        "    return;",
        "}",
    ]),
    (228, "cd60237adad6", [R % (NAO + "Prazo inválido. Exemplos: 7d, 12h, 1m")]),
    (245, "a382a28a7d97", [R % (NAO + "Unidade de prazo inválida. Use d (dias), h (horas) ou m (meses)")]),
    (256, "cf837ad29241", [R % (NAO + "Quantidade inválida")]),
    (264, "992bf804e7b6", [R % (NAO + "Tipo desconhecido. Use d, e, q ou u. Exemplos em /remote ajuda giveitem")]),
    (281, "1f3f6b993d7a", [ERRO_BANCO]),
    (286, "1f3f6b993d7a", [ERRO_BANCO]),
    (290, "df2e8bf016c5", ['CommandResult(stanza, "' + SIM + '" + scriptAdminNomes.nomeDoItem(argName).slice(0, 40) + " entregue a " + resultUpdate.result.nModified + " jogadores");']),
    (296, "1f3f6b993d7a", [ERRO_BANCO]),
    (301, "e79f840791f7", [R % (NAO + "Jogador não encontrado")]),
    (305, "c96a3deb426d", ['CommandResult(stanza, "' + SIM + '" + scriptAdminNomes.nomeDoItem(argName).slice(0, 40) + " a caminho de " + argNick + ". Chega em até 10 segundos");']),
    # funmap: sem número, mostra a lista
    (316, "1b7acbde2452", ["protegido(stanza, function () { listarMissoes(stanza); });"]),
    (325, "24ade34fb930", [FORA_DE_CANAL]),
    (332, "a1c05f18c71b", [FORA_DE_SALA]),
    (348, "f9b957a75f05", [R % (NAO + "Missão não encontrada. Digite /remote funmap para ver a lista")]),
    (355, "65baed11417d", [R % (SIM + "Missão da sala trocada")]),
    # online
    (362, "967bbd355d58", [ERRO_BANCO]),
    (366, "8d644c1db577", ['CommandResult(stanza, "' + SIM + 'Jogadores conectados: " + resultProfiles);']),
    # screen
    (372, "f2561a44bc7c", [ARGS_PROTEGIDOS]),
    (375, "99f263d5d2bf", [R % (NAO + "Uso: /remote screen apelido escalaL escalaA. Exemplo: /remote screen Fulano 1 1")]),
    (386, "a1c05f18c71b", [FORA_DE_SALA]),
    (391, "e99b561c5d50", [R % (NAO + "A partida não está em andamento")]),
    (398, "78fee1b021a9", [R % (NAO + "O jogador não está na sua sala")]),
    (408, "dd86f968dcd6", [R % (SIM + "Capturas de tela pedidas")]),
    # king
    (416, "ea2b9c2661c9", [FORA_DE_SALA]),
    (423, "dd86f968dcd6", [R % (SIM + "Você agora comanda a sala")]),
    # lista de comandos: help ganha os nomes ajuda e comandos e passa a explicar todos
    (442, "530afbc6b71b", ['case "help":', 'case "ajuda":', 'case "comandos":']),
    (443, "09e656a837b1", ["protegido(stanza, function () { handlerCommandAjuda(stanza, profileObject); });"]),
    # king: faltava o break, e depois de executar ele ainda respondia "comando não encontrado"
    (473, "917aa961162b", ["hadlerCommandKing(stanza, profileObject);", "break;"]),
    (475, "d5d7ed2af0a1", [R % "Comando não encontrado. Digite /remote ajuda para ver a lista"]),
]

# ---- admin_cmd.js: trechos ACRESCENTADOS --------------------------------------------------------------
CMD_REQ_ANCORA = "var scriptGameroom = require('../scripts/gameroom.js')\r\n"
CMD_REQ_NOVO = ("var scriptAdminPonte = require('../scripts/admin_ponte.js')\r\n"
                "var scriptAdminAjuda = require('../scripts/admin_ajuda.js')\r\n"
                "var scriptAdminNomes = require('../scripts/admin_nomes.js')\r\n"
                "var scriptAdminChances = require('../scripts/admin_chances.js')\r\n")

CMD_FUNC_ANCORA = "exports.module = function (stanza, profileObject) {\r\n"
CMD_FUNC_NOVO = "\r\n".join([
    "// Manda ao chat de quem pediu uma linha a mais, fora da resposta do pedido. É o mesmo jeito que o",
    "// findachievements usa para mandar a lista dele.",
    "function linhaAvulsa(stanza, nome, texto) {",
    '    global.xmppClient.request(stanza.attrs.from, new ltxElement("admin_cmd", { command: nome, result: texto }));',
    "}",
    "",
    "// O emulador não tem proteção contra erro: uma exceção dentro de um comando derruba o canal inteiro.",
    "// Os comandos acrescentados aqui passam por esta função, que registra o erro e responde no chat.",
    "function protegido(stanza, funcao) {",
    "    try {",
    "        funcao();",
    "    } catch (erro) {",
    '        console.log("[" + stanza.attrs.from + "][AdminCmd]:erro no comando " + stanza.children[0].children[0].attrs.command);',
    "        console.log(erro && erro.stack ? erro.stack : erro);",
    '        CommandResult(stanza, "[Não executado] O comando deu erro dentro do emulador. O erro está no registro do Masterserver");',
    "    }",
    "}",
    "",
    "// Comandos que vão para o servidor de partida da sala (scripts/admin_ponte.js).",
    "function handlerCommandPonte(stanza, profileObject, nome) {",
    "",
    "    var roomObject = profileObject.room_object;",
    "",
    "    if (!roomObject) {",
    '        CommandResult(stanza, "[Não executado] Você não está em uma sala");',
    "        return;",
    "    }",
    "",
    "    if (!roomObject.dedicatedServerJid) {",
    '        CommandResult(stanza, "[Não executado] A partida desta sala não está em andamento");',
    "        return;",
    "    }",
    "",
    "    var serverInfo = global.dedicatedServersObject[roomObject.dedicatedServerJid];",
    "",
    "    if (!serverInfo) {",
    '        CommandResult(stanza, "[Não executado] O servidor de partida desta sala não está registrado");',
    "        return;",
    "    }",
    "",
    "    var pedido = scriptAdminPonte.pedir(serverInfo.port, nome);",
    "",
    "    if (!pedido.ok) {",
    '        CommandResult(stanza, "[Não executado] " + pedido.erro);',
    "        return;",
    "    }",
    "",
    '    console.log("[" + stanza.attrs.from + "][AdminCmd]:" + nome + " -> servidor de partida na porta " + serverInfo.port + " (pedido " + pedido.seq + ")");',
    "",
    "    // Só responde no chat depois que o servidor de partida confirma (ou depois de 3 segundos sem resposta).",
    "    scriptAdminPonte.esperar(pedido, function (confirmado) {",
    "",
    "        if (confirmado) {",
    '            CommandResult(stanza, "[Executado] " + pedido.texto);',
    "        } else {",
    '            console.log("[" + stanza.attrs.from + "][AdminCmd]:" + nome + " sem resposta do servidor de partida na porta " + serverInfo.port + " (pedido " + pedido.seq + ")");',
    '            CommandResult(stanza, "[Sem resposta] O servidor de partida não confirmou o pedido. Ele foi reiniciado depois da instalação da ponte?");',
    "        }",
    "    });",
    "}",
    "",
    "// Lista os comandos em português, ou explica um só com exemplos (scripts/admin_ajuda.js).",
    "// A primeira linha é a resposta do pedido; as outras vão como linhas avulsas.",
    "function handlerCommandAjuda(stanza, profileObject) {",
    "",
    '    var pedido = String(stanza.children[0].children[0].attrs.args || "").trim().toLowerCase();',
    "",
    "    if (pedido) {",
    "",
    "        var comando = scriptAdminAjuda.achar(pedido);",
    "",
    "        if (!comando) {",
    '            CommandResult(stanza, "Não existe o comando " + pedido + ". Digite /remote ajuda para ver a lista");',
    "            return;",
    "        }",
    "",
    "        CommandResult(stanza, scriptAdminAjuda.linha(comando));",
    "",
    "        comando.detalhes.forEach(function (texto) {",
    "            linhaAvulsa(stanza, comando.nome, texto);",
    "        });",
    "",
    "        scriptAdminAjuda.exemplos(comando, profileObject.nick).forEach(function (texto) {",
    "            linhaAvulsa(stanza, comando.nome, texto);",
    "        });",
    "",
    "        return;",
    "    }",
    "",
    '    CommandResult(stanza, scriptAdminAjuda.lista().length + " comandos. Para os detalhes e os exemplos de um deles: /remote ajuda nome");',
    "",
    "    scriptAdminAjuda.lista().forEach(function (comando) {",
    "        linhaAvulsa(stanza, comando.nome, scriptAdminAjuda.linha(comando));",
    "    });",
    "}",
    "",
    "// Procura itens pelo nome em português ou pelo nome interno e mostra como entregar (scripts/admin_nomes.js).",
    "function handlerCommandItem(stanza, profileObject) {",
    "",
    '    var texto = String(stanza.children[0].children[0].attrs.args || "").trim();',
    "",
    "    if (!texto) {",
    '        CommandResult(stanza, "[Não executado] Faltou o texto. Exemplo: /remote item gold");',
    "        return;",
    "    }",
    "",
    "    var achados = scriptAdminNomes.procurarItens(texto);",
    "",
    "    if (!achados.length) {",
    '        CommandResult(stanza, "[Não executado] Nenhum item com esse texto. Tente um pedaço menor do nome");',
    "        return;",
    "    }",
    "",
    '    CommandResult(stanza, "[Executado] " + achados.length + (achados.length == 1 ? " item" : " itens") + (achados.length > 8 ? ", mostrando 8. Escreva mais letras para afinar" : ""));',
    "",
    "    achados.slice(0, 8).forEach(function (item) {",
    '        linhaAvulsa(stanza, "item", scriptAdminNomes.linhaDoItem(item, 110));',
    "    });",
    "",
    "    // Exemplo pronto para o primeiro da lista, com o apelido de quem pediu.",
    "    if (achados[0].forma) {",
    '        var exemplo = "Exemplo: /remote giveitem " + profileObject.nick + " " + achados[0].nome + " " + achados[0].forma;',
    '        var explicacao = "   (" + scriptAdminNomes.descreverForma(achados[0].forma) + ")";',
    '        linhaAvulsa(stanza, "item", exemplo.length + explicacao.length <= 110 ? exemplo + explicacao : exemplo);',
    "    }",
    "}",
    "",
    "// Mostra quantas caixas com prêmio de garantia um jogador abriu sem o prêmio sair (campo win_limits do perfil).",
    "function handlerCommandCaixas(stanza, profileObject) {",
    "",
    '    var apelido = String(stanza.children[0].children[0].attrs.args || "").trim() || profileObject.nick;',
    "",
    "    function responder(contagens) {",
    "",
    "        var linhas = scriptAdminNomes.linhasDasCaixas(contagens);",
    "",
    "        if (!linhas.length) {",
    '            CommandResult(stanza, "[Executado] " + apelido + " não tem caixa com arma Gold na contagem");',
    "            return;",
    "        }",
    "",
    '        CommandResult(stanza, "[Executado] Caixas de " + apelido + " com arma Gold:");',
    "",
    "        linhas.forEach(function (texto) {",
    '            linhaAvulsa(stanza, "caixas", texto);',
    "        });",
    "    }",
    "",
    "    // Quem está neste canal tem a contagem na memória, mais nova que a do banco (o perfil é gravado a cada minuto).",
    "    for (var chave in global.users._id) {",
    "        if (global.users._id[chave].nick == apelido) {",
    "            responder(global.users._id[chave].win_limits);",
    "            return;",
    "        }",
    "    }",
    "",
    '    global.db.warface.profiles.findOne({ nick: apelido }, { projection: { "win_limits": 1 } }, function (errProfile, resultProfile) {',
    "",
    "        if (errProfile) {",
    '            CommandResult(stanza, "[Não executado] O banco de dados devolveu um erro");',
    "            return;",
    "        }",
    "",
    "        if (!resultProfile) {",
    '            CommandResult(stanza, "[Não executado] Jogador " + apelido + " não encontrado");',
    "            return;",
    "        }",
    "",
    "        responder(resultProfile.win_limits);",
    "    });",
    "}",
    "",
    "// Lista as missões PvE na mesma ordem em que o funmap conta, com o número de cada uma.",
    "function listarMissoes(stanza) {",
    "",
    "    var linhas = [];",
    "    var missoes = (global.CacheQuickAccess && global.CacheQuickAccess.missionsPvE && global.CacheQuickAccess.missionsPvE.uid) || {};",
    "",
    "    for (var keyMission in missoes) {",
    "        linhas.push(scriptAdminNomes.linhaDaMissao(linhas.length, missoes[keyMission] && missoes[keyMission].attrs));",
    "    }",
    "",
    "    if (!linhas.length) {",
    '        CommandResult(stanza, "[Não executado] Este canal não tem lista de missões PvE");',
    "        return;",
    "    }",
    "",
    '    CommandResult(stanza, "[Executado] " + linhas.length + " missões. Para trocar a da sua sala: /remote funmap número");',
    "",
    "    linhas.forEach(function (texto) {",
    '        linhaAvulsa(stanza, "funmap", texto);',
    "    });",
    "}",
    "",
    "// Mostra os prêmios de uma caixa (Warbox) e a chance de cada um, pelos pesos que o sorteio do emulador usa.",
    "function handlerCommandPremios(stanza) {",
    "",
    '    var texto = String(stanza.children[0].children[0].attrs.args || "").trim();',
    "",
    "    if (!texto) {",
    '        CommandResult(stanza, "[Não executado] Faltou o nome da caixa. Exemplo: /remote premios m249");',
    "        return;",
    "    }",
    "",
    "    var achadas = scriptAdminNomes.procurarCaixas(texto);",
    "",
    "    if (!achadas.length) {",
    '        CommandResult(stanza, "[Não executado] Nenhuma caixa com esse texto. Tente um pedaço menor do nome");',
    "        return;",
    "    }",
    "",
    "    // Mais de uma caixa e nenhuma com o nome interno exato: mostra quais são, para a pessoa escolher.",
    "    if (achadas.length > 1 && achadas[0].nome.toLowerCase() != texto.toLowerCase()) {",
    '        CommandResult(stanza, "[Executado] " + achadas.length + " caixas com esse texto" + (achadas.length > 8 ? ", mostrando 8" : "") + ". Repita com o nome interno de uma delas");',
    "        achadas.slice(0, 8).forEach(function (item) {",
    '            linhaAvulsa(stanza, "premios", item.nome + " = " + (scriptAdminNomes.paraChat(item.portugues) || "(sem nome no jogo)"));',
    "        });",
    "        return;",
    "    }",
    "",
    "    var caixa = global.resources.items.data[global.resources.items.data.findIndex(function (x) { return x.isShopItem == true && x.itemType == \"random_box\" && x.name == achadas[0].nome; })];",
    "    var linhas = scriptAdminNomes.linhasDosPremios(caixa, 110);",
    "",
    "    if (!linhas.length) {",
    '        CommandResult(stanza, "[Não executado] O emulador não tem os prêmios dessa caixa");',
    "        return;",
    "    }",
    "",
    '    CommandResult(stanza, "[Executado] Prêmios da " + (scriptAdminNomes.paraChat(achadas[0].portugues) || achadas[0].nome).slice(0, 60) + ", do mais raro ao mais comum:");',
    "",
    "    linhas.forEach(function (linha) {",
    '        linhaAvulsa(stanza, "premios", linha);',
    "    });",
    "}",
    "",
    '// Chances de uma caixa (Warbox): ver, ajustar e devolver ao original (scripts/admin_chances.js). O painel do',
    '// console usa as três formas. O ajuste vale para os próximos sorteios, sem reiniciar nada.',
    'function handlerCommandChances(stanza, profileObject) {',
    '',
    '    var partes = String(stanza.children[0].children[0].attrs.args || "").trim().split(/\\s+/);',
    '    var acao = (partes[0] || "").toLowerCase();',
    '    var nomeDaCaixa = (acao == "aplicar" || acao == "restaurar") ? partes[1] : partes[0];',
    '',
    '    if (!nomeDaCaixa) {',
    '        CommandResult(stanza, "[Não executado] Faltou o nome interno da caixa. Para achar: /remote premios texto");',
    '        return;',
    '    }',
    '',
    '    var caixa = global.resources.items.data[global.resources.items.data.findIndex(function (x) { return x.isShopItem == true && x.itemType == "random_box" && x.name == nomeDaCaixa; })];',
    '',
    '    if (!caixa || !caixa.randomInfo) {',
    '        CommandResult(stanza, "[Não executado] Nenhuma caixa com esse nome interno. Para achar: /remote premios texto");',
    '        return;',
    '    }',
    '',
    '    if (acao == "restaurar") {',
    '        if (scriptAdminChances.restaurar(caixa.name, profileObject.nick)) {',
    '            CommandResult(stanza, "[Executado] " + caixa.name + " voltou às chances originais do jogo");',
    '        } else {',
    '            CommandResult(stanza, "[Executado] " + caixa.name + " já estava com as chances originais do jogo");',
    '        }',
    '        return;',
    '    }',
    '',
    '    if (acao == "aplicar") {',
    '        var pesos = String(partes[3] || "").split(",").map(Number);',
    '        var garantia = partes[4] == null ? null : Number(partes[4]);',
    '        var erro = scriptAdminChances.aplicar(caixa, Number(partes[2]), pesos, garantia, profileObject.nick);',
    '        if (erro) {',
    '            CommandResult(stanza, "[Não executado] " + erro);',
    '            return;',
    '        }',
    '        CommandResult(stanza, "[Executado] Chances de " + caixa.name + " ajustadas. Valem para os próximos sorteios");',
    '        return;',
    '    }',
    '',
    '    var linhas = scriptAdminChances.linhas(caixa, function (nome) { return scriptAdminNomes.paraChat(scriptAdminNomes.nomeDoItem(nome)); });',
    '    CommandResult(stanza, "[Executado] Chances de " + caixa.name + ": " + (linhas.length - 1) + " prêmios, " + (scriptAdminChances.ajustada(caixa.name) ? "ajustadas pela equipe" : "as originais do jogo"));',
    '',
    '    linhas.forEach(function (linha) {',
    '        linhaAvulsa(stanza, "chances", linha);',
    '    });',
    '}',
    '',
    "",
])

CMD_CASE_ANCORA = '        case "king":\r\n'
CMD_CASE_NOVO = "\r\n".join([
    '        case "pausar":',
    '        case "soltar":',
    "            protegido(stanza, function () { handlerCommandPonte(stanza, profileObject, stanza.children[0].children[0].attrs.command); });",
    "            break;",
    '        case "item":',
    '        case "itens":',
    "            protegido(stanza, function () { handlerCommandItem(stanza, profileObject); });",
    "            break;",
    '        case "caixas":',
    '        case "caixa":',
    "            protegido(stanza, function () { handlerCommandCaixas(stanza, profileObject); });",
    "            break;",
    '        case "premios":',
    '        case "premio":',
    "            protegido(stanza, function () { handlerCommandPremios(stanza); });",
    "            break;",
    '        case "chances":',
    "            protegido(stanza, function () { handlerCommandChances(stanza, profileObject); });",
    "            break;",
    "",
])

# ---- o russo que sobrava dentro de texto nos outros arquivos do emulador ------------------------------
# Quase tudo é comentário (tabelas dos códigos de resposta do jogo) ou código desligado. As duas linhas
# vivas são o texto fixo das conquistas (resources.js) e uma letra russa perdida num registro (profile.js).
# Nas tabelas dos códigos entrou o texto que o jogo brasileiro mostra para cada código.
# As regras de nome com letras russas (create_profile.js e clan_create.js) ficam como estão: são regra.
CLA = "Houve um erro com o convite do clã para %1: "
INFO_BOTS = "A lógica original dos bots não foi preservada. Ela foi reescrita do zero, então pode ser diferente"

TROCAS_RUSSO = {
    os.path.join("IgEmulator", "ComponentConference", "index.js"): [
        (10, "19b98d02e50b", ["//Número máximo de usuários até o qual as mensagens de presence são trocadas (é o que faz funcionar a aba dos jogadores conectados). Não é recomendado passar de 200: o cliente não aguenta mais do que isso, e sobrecarrega o prosody."]),
    ],
    os.path.join(MODULES, "create_profile.js"): [
        (313, "9c7f2c85e5c2", ["1-O nome '****' já está em uso"]),
        (314, "296ca61000d5", ["2-Nome de soldado inválido"]),
        (315, "cd2209deff07", ["3-Este nome já está reservado por outro jogador"]),
        (316, "988c238c07f1", ["4-Versão do jogo diferente da do servidor"]),
        (319, "536a98693cb1", ["7-O nome 'Ivani' já está em uso"]),
    ],
    os.path.join(MODULES, "gameroom_join.js"): [
        (181, "fcf076980f61", ['setTimeout(global.xmppClient.request, 3000, stanza.attrs.from, new ltxElement("admin_cmd", { command: "Info", result: "' + INFO_BOTS + '" }));']),
        (188, "62ec25aeaad0", ['global.xmppClient.request(roomObject.core.players.online_id, new ltxElement("admin_cmd", { command: "Info", result: "" }));']),
    ],
    os.path.join(MODULES, "gameroom_open.js"): [
        (332, "60b1822580bf", ['setTimeout(global.xmppClient.request, 3000, stanza.attrs.from, new ltxElement("admin_cmd", { command: "Info", result: "' + INFO_BOTS + '" }));']),
    ],
    os.path.join(MODULES, "send_invitation.js"): [
        (152, "e9eb0fe19800", ["0 - @clans_invite_result_accepted - O usuário %1 aceitou o seu convite para o clã"]),
        (153, "1133b327342c", ["1 - @clans_invite_result_rejected - " + CLA + "Convite recusado"]),
        (154, "7fcc49565dcf", ["2 - @clans_invite_result_invite_in_progress - O convite para %1 para ingressar no clã está em processamento"]),
        (155, "86a99fb9f3bd", ["X 4 - @clans_invite_result_duplicate - " + CLA + "Convite pendente"]),
        (156, "cf7028254f3f", ["X 5 - @clans_invite_result_already_clan_member - " + CLA + "O usuário já é um integrante do clã"]),
        (157, "d2f31cbbfd28", ["X 6 - @clans_invite_result_no_permission - " + CLA + "O usuário não possui permissão"]),
        (158, "20ddc6caa90a", ["X 7 - @clans_invite_result_kick_timeout - " + CLA + "O usuário foi expulso recentemente"]),
        (159, "ae60c090c8c6", ["X 8 - @clans_invite_result_user_offline - " + CLA + "Usuário off-line"]),
        (160, "a2558b1cd49d", ["X 9 - talvez o convidado não exista"]),
        (161, "f4d4078f6980", ["X 10 - @clans_invite_result_invalid_state - " + CLA + "O usuário não está em pré-jogo"]),
        (162, "595f2d999a4c", ["X 11 - @clans_invite_result_limit_reached - " + CLA + "O seu clã já atingiu o tamanho máximo"]),
        (163, "cc487c80a9bf", ["X 12 - ao tentar mandar o convite para si mesmo"]),
        (164, "f05fe6032c06", ["X 13 - quem convida não está em um clã"]),
        (165, "0baf908efae4", ["X 14 - @clans_invite_result_expired - " + CLA + "O convite expirou"]),
        (166, "9bd0a4c8a0f0", ['X 15 - @clans_invite_result_dnd - O convite de clã enviado a %1 falhou: usuário está em "Não Perturbe"']),
        (167, "0b8011ca5161", ["X 16 - @clans_invite_result_low_rank - A patente do jogador %1 é baixa demais para o convite ao clã"]),
        (247, "18925bd4ee99", ["0 - @ui_lobby_friends_invitation_response_ok - %1 adicionou você à lista de amigos"]),
        (248, "a1ff6d022189", ["1 - @ui_lobby_friends_invitation_response_rejected - %1 recusou a sua solicitação"]),
        (249, "020d7f1ff15a", ["2 - @ui_find_friends_invitation_inprogress - O convite de amigo para %1 está em andamento. Aguarde a resposta."]),
        (250, "d2b5d4b89bd6", ["3 - @ui_find_friend_request_sent - A solicitação ao jogador %1 foi enviada!"]),
        (251, "591484366a68", ["4 - @ui_find_friends_invitation_response_duplicate - O usuário %1 já está na lista de amigos"]),
        (255, "013cbc3afc90", ["8 - @ui_lobby_friends_invitation_response_offline - O jogador %1 agora está off-line. Tente novamente mais tarde..."]),
        (256, "4b3561c1e6f9", ["9 - @ui_lobby_friends_invitation_response_targetinvalid - O usuário com o apelido %1 não existe."]),
        (257, "9942c1638079", ["10 - @ui_lobby_friends_invitation_response_invalidstate - O usuário %1 não está no lobby"]),
        (258, "f1d1d29487f4", ["11 - @ui_lobby_friends_invitation_response_limit - Não é possível enviar convites. Limite máximo de amigos atingido"]),
        (259, "dddcea1c82d4", ["12 - @ui_lobby_friends_invitation_response_target_limit_reached - Você não pode convidar %1: o usuário está com a lista de amigos lotada"]),
        (261, "2d8e0a5ff8e2", ["14 - @ui_lobby_friends_invitation_response_expired - %1 não respondeu a tempo. Tente novamente mais tarde"]),
        (262, "0331bbaaed58", ["15 - @ui_lobby_dnd_mode_restriction - Usuário em modo NÃO PERTURBE!"]),
    ],
    os.path.join(MODULES, "setcharacter.js"): [
        (9, "00db05bc1156", ['//console.log("["+stanza.attrs.from+"][SetCharacter]:Profile not found");']),
        (20, "e92e2ced154c", ['//console.log("["+stanza.attrs.from+"][SetCharacter]:Incorrect paket");']),
    ],
    os.path.join(SCRIPTS, "profile.js"): [
        # Esta primeira não é russo: é a única linha do sorteio das caixas que muda. Cada grupo de prêmios passa a
        # ser pedido ao admin_chances.js, que devolve o original do emulador quando a equipe não ajustou nada.
        (307, "2a2fc18fc1e5", ["var groupInfo = require('./admin_chances.js').grupo(randomBoxInfo, g);"]),
        (557, "f7e655078730", ['console.log("[Profile][GiveGameItem][Item]:Couldn\'t find a handler for \'" + specialItemInfo.itemType + "\' item type");']),
        (753, "551cd92d2ff4", ['//console.log("[Tools][updateAchievementsAmmount][" + profileObject._id + "]:Couldn\'t find information about the achievement \'" + achievementObject.id + "\'");']),
    ],
    os.path.join(SCRIPTS, "resources.js"): [
        (1039, "b91cb624aa0d", ['var LocalizeUiName = "Sem tradução";']),
    ],
    os.path.join("IgEmulator", "Tools", "Cache", "missions_pve.js"): [
        (194, "b57383d51748", ['throw "SubMission do levelgraph:" + cur_MissionGraph.attrs.name + " não encontrada.";']),
        (288, "c2073076b1a3", ['throw "Erro -> tipo:" + Settings_c[mtcount].attrs.propagate_on_expire + " não encontrado";']),
    ],
}

# ---- roteiros do kit que montam o manifesto e o pacote de quem joga ----------------------------------
# A pasta dos pedidos é estado do servidor de partida: não pode entrar no manifesto nem no pacote dos jogadores.
# Cada roteiro ganha um bloco marcado, logo depois da lista de pastas que ele já deixa de fora. O instalador do
# console põe o bloco dele do mesmo jeito, no mesmo lugar, e um não depende do outro, em qualquer ordem.
# Um kit sem esses roteiros (uma hospedagem só com o servidor) fica como está.
BLOCO_INICIO = "# >>> Ponte de administrador: estado do servidor de partida, nunca vai para os jogadores"
BLOCO_FIM = "# <<< Ponte de administrador"
BLOCOS_DO_KIT = {
    os.path.join("_scripts", "GERAR-MANIFESTO.ps1"): (r"(?m)^\$pastasDeFora = @\([^\r\n]*\)\r\n", "$pastasDeFora += 'admin_ponte'"),
    os.path.join("_scripts", "EMPACOTAR.ps1"): (r"(?ms)^\$ClienteForaPastas = @\(.*?^\)\r\n", "$ClienteForaPastas += 'admin_ponte'"),
}


def bloco_do_kit(rel):
    return BLOCO_INICIO + "\r\n" + BLOCOS_DO_KIT[rel][1] + "\r\n" + BLOCO_FIM + "\r\n"


def com_bloco(texto, rel):
    if bloco_do_kit(rel) in texto:
        return texto
    ancora = re.search(BLOCOS_DO_KIT[rel][0], texto)
    if not ancora:
        parar("não achei em %s a lista de pastas que ficam de fora, onde o bloco entra." % rel)
    return texto[:ancora.end()] + bloco_do_kit(rel) + texto[ancora.end():]


def ler(caminho):
    with io.open(caminho, "r", encoding="utf-8", newline="") as f:
        return f.read()


def gravar(caminho, texto):
    with io.open(caminho, "w", encoding="utf-8", newline="") as f:
        f.write(texto)


def crlf(texto):
    return texto.replace("\r\n", "\n").replace("\n", "\r\n")


def sha(caminho):
    with open(caminho, "rb") as f:
        return hashlib.sha256(f.read()).hexdigest()


def sha_texto(texto):
    return hashlib.sha256(texto.encode("utf-8")).hexdigest()


def digital(linha):
    return hashlib.sha1(linha.encode("utf-8")).hexdigest()[:12]


def parar(mensagem):
    raise SystemExit("PARADO: " + mensagem + " Nada foi alterado.")


def inserir_depois(texto, ancora, novo, rotulo):
    if texto.count(ancora) != 1:
        parar("esperava achar 1 vez o trecho de referência de %s e achei %d." % (rotulo, texto.count(ancora)))
    return texto.replace(ancora, ancora + novo)


def inserir_antes(texto, ancora, novo, rotulo):
    if texto.count(ancora) != 1:
        parar("esperava achar 1 vez o trecho de referência de %s e achei %d." % (rotulo, texto.count(ancora)))
    return texto.replace(ancora, novo + ancora)


def recuo_de(linha):
    return linha[:len(linha) - len(linha.lstrip(" \t"))]


def com_recuo(recuo, novas):
    return [(recuo + n) if n else "" for n in novas]


def trocar_linhas(texto, trocas, nome):
    """Aplica as trocas. Confere a impressão digital de cada linha original antes de mexer."""
    linhas = texto.split("\r\n")
    for numero, esperada, novas in trocas:
        if numero > len(linhas):
            parar("%s tem menos linhas do que o original que eu conheço." % nome)
        atual = linhas[numero - 1]
        if digital(atual) != esperada:
            parar("a linha %d de %s não é a que eu esperava (%s)." % (numero, nome, atual.strip()[:60]))
    for numero, esperada, novas in sorted(trocas, reverse=True):       # de baixo para cima: os números continuam valendo
        linhas[numero - 1:numero] = com_recuo(recuo_de(linhas[numero - 1]), novas)
    return "\r\n".join(linhas)


def destrocar_linhas(atual, original, trocas, nome):
    """Desfaz as trocas num arquivo que foi editado depois da instalação: acha cada trecho novo pelo conteúdo
    e devolve a linha original. Só serve para arquivo que recebeu apenas trocas. Para se não achar exatamente."""
    linhas = atual.split("\r\n")
    originais = original.split("\r\n")
    for numero, esperada, novas in trocas:
        linha_original = originais[numero - 1]
        if digital(linha_original) != esperada:
            parar("a cópia de segurança de %s não é o original que eu conheço." % nome)
        trecho = com_recuo(recuo_de(linha_original), novas)
        posicoes = [i for i in range(len(linhas) - len(trecho) + 1) if linhas[i:i + len(trecho)] == trecho]
        if len(posicoes) != 1:
            parar("%s foi editado depois da instalação e não achei o trecho da linha %d para desfazer." % (nome, numero))
        linhas[posicoes[0]:posicoes[0] + len(trecho)] = [linha_original]
    return "\r\n".join(linhas)


def novo_main(texto):
    return inserir_depois(texto, MAIN_ANCORA, MAIN_NOVO, "main.lua")


def novo_cmd(texto):
    texto = trocar_linhas(texto, TROCAS_CMD, "admin_cmd.js")
    texto = inserir_depois(texto, CMD_REQ_ANCORA, CMD_REQ_NOVO, "admin_cmd.js (require)")
    texto = inserir_antes(texto, CMD_FUNC_ANCORA, CMD_FUNC_NOVO, "admin_cmd.js (função)")
    texto = inserir_antes(texto, CMD_CASE_ANCORA, CMD_CASE_NOVO, "admin_cmd.js (comandos)")
    return texto


def alterados(kit):
    """Arquivos do kit que mudam: caminho -> função que devolve o texto novo."""
    tabela = {REL_MAIN: novo_main, REL_CMD: novo_cmd}
    for rel, trocas in TROCAS_RUSSO.items():
        tabela[rel] = (lambda texto, trocas=trocas, rel=rel: trocar_linhas(texto, trocas, os.path.basename(rel)))
    for rel in BLOCOS_DO_KIT:
        if os.path.isfile(os.path.join(kit, rel)):
            tabela[rel] = (lambda texto, rel=rel: com_bloco(texto, rel))
    return tabela


def diferenca(antes, depois, nome):
    a = antes.replace("\r\n", "\n").split("\n")
    d = depois.replace("\r\n", "\n").split("\n")
    return "\n".join(difflib.unified_diff(a, d, nome + " (antes)", nome + " (depois)", lineterm="", n=1))


def linhas_diferentes(antes, depois):
    return sum(1 for l in diferenca(antes, depois, "x").split("\n")[2:] if l[:1] in "+-")


def ultimo_backup(kit):
    raiz = os.path.join(kit, "_backups")
    if not os.path.isdir(raiz):
        return None
    pastas = sorted(p for p in os.listdir(raiz) if p.startswith("ponte-admin-")
                    and os.path.isfile(os.path.join(raiz, p, "manifesto.json")))
    return os.path.join(raiz, pastas[-1]) if pastas else None


def estado(kit):
    """Devolve (situação, manifesto, pasta da cópia). Situação: 'nada', 'instalado' (esta versão, inteira),
    'outra' (outra versão ou arquivo editado depois) ou 'metade' (sinais de instalação sem cópia de segurança)."""
    main = ler(os.path.join(kit, REL_MAIN))
    cmd = ler(os.path.join(kit, REL_CMD))
    sinais = ['scripts/admin_ponte.lua' in main, 'scriptAdminPonte' in cmd] + \
             [os.path.exists(os.path.join(kit, destino)) for origem, destino in NOVOS]
    if not any(sinais):
        return "nada", None, None
    bk = ultimo_backup(kit)
    if not bk:
        return "metade", None, None
    with io.open(os.path.join(bk, "manifesto.json"), encoding="utf-8") as f:
        manifesto = json.load(f)
    def como_instalado(rel, m):
        caminho = os.path.join(kit, rel)
        if not os.path.isfile(caminho):
            return False
        if rel in BLOCOS_DO_KIT:        # o instalador do console também escreve nesses dois: basta o bloco estar lá
            return bloco_do_kit(rel) in ler(caminho)
        return sha(caminho) == m.get("depois")

    inteiro = (manifesto.get("versao") == VERSAO
               and all(como_instalado(rel, m) for rel, m in manifesto["alterados"].items())
               and all(os.path.isfile(os.path.join(kit, rel)) and sha(os.path.join(kit, rel)) == marca
                       for rel, marca in manifesto["criados"].items())
               and set(manifesto["alterados"]) == set(alterados(kit))
               and all(sha_texto(crlf(ler(os.path.join(AQUI, origem)))) == manifesto["criados"].get(destino)
                       for origem, destino in NOVOS))
    return ("instalado" if inteiro else "outra"), manifesto, bk


def conferir_kit(kit):
    faltam = [r for r in alterados(kit) if not os.path.isfile(os.path.join(kit, r))]
    if faltam:
        parar("não achei no kit: " + ", ".join(faltam) + ".")
    for origem, destino in NOVOS:
        if not os.path.isfile(os.path.join(AQUI, origem)):
            parar("falta o arquivo de origem " + origem + ".")
    for r in alterados(kit):
        t = ler(os.path.join(kit, r))
        if t.count("\r\n") != t.count("\n"):
            parar("%s não está todo em CRLF; não mexo sem conferir à mão." % r)


def instalar(kit, aplicar, resumo):
    conferir_kit(kit)
    situacao, manifesto, bk = estado(kit)
    if situacao == "instalado":
        print("Os comandos já estão instalados neste kit, nesta versão. Nada a fazer.")
        return 0
    if situacao == "outra":
        parar("há outra versão dos comandos instalada (ou um arquivo foi editado depois). "
              "Rode --remover --aplicar e depois --aplicar.")
    if situacao == "metade":
        parar("há sinais de instalação pela metade e nenhuma cópia de segurança. Confira à mão.")

    antes = {rel: ler(os.path.join(kit, rel)) for rel in alterados(kit)}
    depois = {rel: funcao(antes[rel]) for rel, funcao in alterados(kit).items()}
    novos = [(destino, crlf(ler(os.path.join(AQUI, origem)))) for origem, destino in NOVOS]

    print("Kit: %s" % kit)
    print("")
    print("Arquivos NOVOS:")
    for rel, texto in novos:
        print("  %s  (%d linhas)" % (rel, texto.count("\r\n")))
    print("  %s\\  (pasta dos pedidos)" % REL_PEDIDOS)
    print("")
    print("Arquivos do kit ALTERADOS:")
    for rel in alterados(kit):
        print("  %-62s %3d linhas diferentes" % (rel, linhas_diferentes(antes[rel], depois[rel])))
    if not resumo:
        for rel in alterados(kit):
            print("")
            print(diferenca(antes[rel], depois[rel], rel))
    print("")
    if not aplicar:
        print("SIMULAÇÃO: nada foi gravado. Para instalar, rode de novo com --aplicar.")
        return 0

    carimbo = time.strftime("%Y%m%d-%H%M%S")
    pasta_bk = os.path.join(kit, "_backups", "ponte-admin-" + carimbo)
    manifesto = dict(versao=VERSAO, instalado_em=carimbo, alterados={}, criados={}, pasta_criada=REL_PEDIDOS)
    for rel in alterados(kit):
        destino = os.path.join(pasta_bk, rel)
        os.makedirs(os.path.dirname(destino), exist_ok=True)
        shutil.copy2(os.path.join(kit, rel), destino)
        if sha(destino) != sha(os.path.join(kit, rel)):
            parar("a cópia de segurança de %s não conferiu." % rel)
        manifesto["alterados"][rel] = dict(antes=sha(destino))

    for rel, texto in novos:
        gravar(os.path.join(kit, rel), texto)
        manifesto["criados"][rel] = sha(os.path.join(kit, rel))
    os.makedirs(os.path.join(kit, REL_PEDIDOS), exist_ok=True)
    for rel in alterados(kit):
        gravar(os.path.join(kit, rel), depois[rel])
        manifesto["alterados"][rel]["depois"] = sha(os.path.join(kit, rel))
    with io.open(os.path.join(pasta_bk, "manifesto.json"), "w", encoding="utf-8") as f:
        json.dump(manifesto, f, ensure_ascii=False, indent=1)

    # conferência depois de gravar
    assert all(ler(os.path.join(kit, rel)) == depois[rel] for rel in alterados(kit))
    assert all(sha_texto(texto) == manifesto["criados"][rel] for rel, texto in novos)
    print("INSTALADO. Cópia de segurança em: %s" % pasta_bk)
    print("Falta reiniciar os Masterservers para valer (e os servidores de partida, se o admin_ponte.lua mudou).")
    return 0


def remover(kit, aplicar):
    situacao, manifesto, bk = estado(kit)
    if situacao == "nada":
        print("Os comandos não estão instalados neste kit. Nada a fazer.")
        return 0
    if situacao == "metade":
        parar("há sinais de instalação e nenhuma cópia de segurança. Confira à mão.")

    # Cada arquivo alterado volta ao que era. Se ninguém mexeu nele depois da instalação, volta pela cópia
    # exata. Se alguém mexeu e ele só recebeu trocas de linha, desfaz as trocas e mantém a edição da pessoa.
    # Se alguém mexeu num arquivo que recebeu trechos novos, para: não desfaz às cegas.
    voltar = {}
    for rel, m in manifesto["alterados"].items():
        caminho = os.path.join(kit, rel)
        copia = os.path.join(bk, rel)
        if not os.path.isfile(caminho):
            parar("%s sumiu do kit." % rel)
        if not os.path.isfile(copia) or sha(copia) != m["antes"]:
            parar("a cópia de segurança de %s não confere com o manifesto." % rel)
        if sha(caminho) == m.get("depois"):
            voltar[rel] = (ler(copia), "cópia exata")
        elif sha(caminho) == m["antes"]:
            voltar[rel] = (None, "já estava como o original")
        elif rel in BLOCOS_DO_KIT:
            atual = ler(caminho)
            if bloco_do_kit(rel) in atual:
                voltar[rel] = (atual.replace(bloco_do_kit(rel), ""), "bloco retirado, o resto do arquivo mantido")
            else:
                voltar[rel] = (None, "o bloco já não estava lá")
        elif manifesto.get("versao") == VERSAO and rel in TROCAS_RUSSO:
            voltar[rel] = (destrocar_linhas(ler(caminho), ler(copia), TROCAS_RUSSO[rel], os.path.basename(rel)),
                           "trocas desfeitas, edição de depois mantida")
        else:
            parar("%s foi editado depois da instalação. Não desfaço sozinho; o original está em %s." % (rel, bk))

    apagar = [os.path.join(kit, rel) for rel in manifesto["criados"] if os.path.isfile(os.path.join(kit, rel))]
    pasta = os.path.join(kit, manifesto.get("pasta_criada") or REL_PEDIDOS)
    if os.path.isdir(pasta):
        # pedidos e respostas são descartáveis; o registro do que foi executado fica
        apagar += [os.path.join(pasta, n) for n in sorted(os.listdir(pasta))
                   if (n.startswith("pedidos_") and (n.endswith(".lua") or n.endswith(".tmp")))
                   or (n.startswith("resposta_") and n.endswith(".txt"))]

    print("Kit: %s" % kit)
    print("Cópia de segurança usada: %s" % os.path.basename(bk))
    print("Arquivos do kit que voltam ao que eram:")
    for rel, (texto, como) in voltar.items():
        print("  %-62s %s" % (rel, como))
    print("Arquivos apagados:")
    for a in apagar:
        print("  " + os.path.relpath(a, kit))
    if not aplicar:
        print("SIMULAÇÃO: nada foi gravado. Para remover de verdade, rode --remover --aplicar.")
        return 0
    for rel, (texto, como) in voltar.items():
        if texto is not None:
            gravar(os.path.join(kit, rel), texto)
    for a in apagar:
        os.remove(a)
    if os.path.isdir(pasta) and not os.listdir(pasta):
        os.rmdir(pasta)
    print("REMOVIDO. Falta reiniciar os Masterservers (e os servidores de partida, para o script sair deles).")
    return 0


if __name__ == "__main__":
    for saida in (sys.stdout, sys.stderr):
        try:
            saida.reconfigure(encoding="utf-8")
        except Exception:
            pass
    ap = argparse.ArgumentParser(description="Instala ou remove os comandos de administrador (simula se não pedir --aplicar).")
    ap.add_argument("--kit", default=KIT_PADRAO, help="pasta do kit legado (ou WARONE_LEGACY_KIT)")
    ap.add_argument("--aplicar", action="store_true", help="grava de verdade")
    ap.add_argument("--remover", action="store_true", help="desfaz a instalação")
    ap.add_argument("--resumo", action="store_true", help="não mostra as diferenças linha a linha")
    a = ap.parse_args()
    if not a.kit:
        ap.error("informe --kit ou defina WARONE_LEGACY_KIT")
    sys.exit(remover(a.kit, a.aplicar) if a.remover else instalar(a.kit, a.aplicar, a.resumo))
