// Ponte de administração: entrega um pedido ao servidor de partida.
//
// O servidor de partida não tem uma entrada de comandos gerais durante a partida.
// A ponte usa arquivos por porta: o script dedicado executa linhas mutáveis
// whitelisted ou lê CVars whitelisted, e grava a resposta no disco local.
//
// Quem pode pedir é decidido antes, em modules/admin_cmd.js.

var fs = require('fs');
var path = require('path');

// Comando do chat -> linhas executadas no console do servidor de partida.
// O script do servidor só aceita as variáveis da lista dele (PERMITIDAS).
var COMANDOS = {
    pausar: { linhas: ["sys_AI 0"], sysAI: 0, feito: "Inimigos pausados nesta partida" },
    soltar: { linhas: ["sys_AI 1"], sysAI: 1, feito: "Inimigos soltos nesta partida" }
};
var CVARS_LEITURA = {
    g_cheats: "g_cheats",
    g_godmode: "g_godMode",
    ai_draw_fire_pos: "ai_draw_fire_pos",
    ai_draw_goalpipe: "ai_draw_goalpipe",
    ai_draw_attention_target: "ai_draw_attention_target",
    ai_ignoreplayer: "ai_ignoreplayer",
    ai_ignorevisualstimulus: "ai_ignoreVisualStimulus",
    ai_systemupdate: "ai_systemupdate"
};
var pedidosAtivos = Object.create(null);
var tiposPedidosAtivos = Object.create(null);

exports.cvarsDisponiveis = function () {
    return Object.keys(CVARS_LEITURA);
};

// O contador vai para o servidor de partida como número de script, que nesta
// versão do jogo só guarda inteiros exatos até 16 milhões.
var SEQ_MAXIMO = 9000000;

// O servidor de partida confere os pedidos uma vez por segundo.
var ESPERA_MS = 3000;
var INTERVALO_MS = 150;

function pasta() {
    if (global.config && global.config.admin_ponte && global.config.admin_ponte.pasta) {
        return path.resolve(global.config.admin_ponte.pasta);
    }
    var raiz = path.resolve(__dirname, "..", "..", "..");
    var dev20 = path.join(raiz, "GameClient", "Game", "Scripts", "admin_ponte");
    if (fs.existsSync(dev20)) return dev20;
    return path.join(raiz, "Warface", "Game", "Scripts", "admin_ponte");
}

function proximoSeq(arquivo) {
    try {
        var achado = /seq\s*=\s*(\d+)/.exec(fs.readFileSync(arquivo, "utf8"));
        if (achado) {
            var seq = Number(achado[1]) + 1;
            return seq > SEQ_MAXIMO ? 1 : seq;
        }
    } catch (e) {
        // arquivo ainda não existe
    }
    return 1;
}

function gravar(arquivo, texto) {
    var temporario = arquivo + ".tmp";
    fs.writeFileSync(temporario, texto, "utf8");
    // O servidor de partida pode estar lendo o arquivo neste instante.
    var ultimoErro = null;
    for (var tentativa = 0; tentativa < 5; tentativa++) {
        try {
            fs.renameSync(temporario, arquivo);
            return;
        } catch (e) {
            ultimoErro = e;
        }
    }
    try { fs.unlinkSync(temporario); } catch (e) { }
    throw ultimoErro;
}

function lerResposta(arquivo) {
    var texto;
    try {
        texto = fs.readFileSync(arquivo, "utf8");
    } catch (e) {
        return null;
    }
    var resposta = { cvars: Object.create(null) };
    texto.split(/\r?\n/).forEach(function (linha) {
        var cvar = /^cvar_([A-Za-z][A-Za-z0-9_]*)=(-?[\d.]+|\?)$/.exec(linha);
        if (cvar) {
            resposta.cvars[cvar[1].toLowerCase()] = cvar[2] === "?" ? null : Number(cvar[2]);
            return;
        }
        var partes = /^(seq|executadas|recusadas|sys_AI)=(-?[\d.]+)$/.exec(linha);
        if (partes) {
            resposta[partes[1]] = Number(partes[2]);
        }
    });
    // o servidor grava sys_AI por último: sem ele o arquivo ainda está pela metade
    return (resposta.seq !== undefined && resposta.sys_AI !== undefined) ? resposta : null;
}

exports.comandos = function () {
    return Object.keys(COMANDOS);
};

// Grava o pedido. Não espera o servidor de partida: para isso existe esperar().
exports.pedir = function (porta, nome) {

    var comando = COMANDOS[nome];

    if (!comando) {
        return { ok: false, erro: "Comando desconhecido" };
    }

    var numeroPorta = Number(porta);
    if (!Number.isInteger(numeroPorta) || numeroPorta < 1 || numeroPorta > 100000) {
        return { ok: false, erro: "O servidor de partida não informou a porta" };
    }
    porta = String(numeroPorta);
    if (pedidosAtivos[porta] != null && tiposPedidosAtivos[porta] === "consulta") {
        // A mutação tem prioridade: substitui uma consulta read-only ainda em voo.
        delete pedidosAtivos[porta];
        delete tiposPedidosAtivos[porta];
    }
    if (pedidosAtivos[porta] != null) {
        return { ok: false, erro: "Já existe um comando aguardando confirmação deste servidor" };
    }

    var dir = pasta();
    var arquivo = path.join(dir, "pedidos_" + porta + ".lua");
    var resposta = path.join(dir, "resposta_" + porta + ".txt");

    // O caminho da resposta vai dentro de um texto de script: barras normais e nada de aspas.
    var respostaNoScript = resposta.replace(/\\/g, "/");

    if (/["\r\n]/.test(respostaNoScript)) {
        return { ok: false, erro: "A pasta da ponte tem um nome que o script não aceita" };
    }

    try {
        if (!fs.existsSync(dir)) {
            return { ok: false, erro: "A pasta da ponte não existe. Instale admin_ponte.lua no servidor dedicado e configure admin_ponte.pasta" };
        }

        var seq = proximoSeq(arquivo);
        var linhas = comando.linhas.map(function (linha) { return '"' + linha + '"'; }).join(", ");

        try { fs.unlinkSync(resposta); } catch (e) { }

        gravar(arquivo,
            "-- Arquivo gerado pelo emulador (scripts/admin_ponte.js).\r\n" +
            'AdminPonte_Pedido = { porta = "' + porta + '", seq = ' + seq + ', linhas = { ' + linhas + ' }, resposta = "' + respostaNoScript + '" }\r\n');

        pedidosAtivos[porta] = seq;
        tiposPedidosAtivos[porta] = "comando";
        return { ok: true, porta: porta, texto: comando.feito, seq: seq, sysAI: comando.sysAI, arquivo: arquivo, resposta: resposta };
    } catch (e) {
        return { ok: false, erro: "Não consegui gravar o pedido (" + e.code + ")" };
    }
};

// Espera o servidor de partida confirmar o pedido e chama pronto(confirmado, resposta).
exports.esperar = function (pedido, pronto) {

    var inicio = Date.now();
    var terminou = false;

    function finalizar(confirmado, resposta) {
        if (terminou) return;
        terminou = true;
        if (pedidosAtivos[String(pedido.porta)] === pedido.seq) {
            delete pedidosAtivos[String(pedido.porta)];
            delete tiposPedidosAtivos[String(pedido.porta)];
        }
        pronto(confirmado, resposta);
    }

    function conferir() {
        var resposta = lerResposta(pedido.resposta);

        if (resposta && resposta.seq === pedido.seq) {
            var confirmouEstado = resposta.sys_AI === pedido.sysAI;
            finalizar(resposta.executadas > 0 && resposta.recusadas === 0 && confirmouEstado, resposta);
            return;
        }

        if (Date.now() - inicio >= ESPERA_MS) {
            finalizar(false, null);
            return;
        }

        setTimeout(conferir, INTERVALO_MS);
    }

    conferir();
};

// Consulta CVar(s) em leitura somente no servidor dedicado da porta informada.
exports.consultar = function (porta, nomes) {
    var numeroPorta = Number(porta);
    if (!Number.isInteger(numeroPorta) || numeroPorta < 1 || numeroPorta > 100000) {
        return { ok: false, erro: "O servidor de partida não informou a porta" };
    }
    if (!Array.isArray(nomes)) nomes = [];
    if (!nomes.length) nomes = Object.keys(CVARS_LEITURA);
    if (nomes.length > 16) {
        return { ok: false, erro: "Informe de 1 a 16 CVars permitidas" };
    }
    var unicos = Object.create(null);
    var consultas = [];
    for (var i = 0; i < nomes.length; i++) {
        var chave = String(nomes[i] || "").trim().toLowerCase();
        var canonico = CVARS_LEITURA[chave];
        if (!canonico) return { ok: false, erro: "CVar fora da lista de consulta permitida" };
        if (!unicos[chave]) {
            unicos[chave] = true;
            consultas.push(canonico);
        }
    }
    var portaTexto = String(numeroPorta);
    if (pedidosAtivos[portaTexto] != null) {
        return { ok: false, erro: "Já existe um pedido aguardando este servidor" };
    }

    var dir = pasta();
    var arquivo = path.join(dir, "pedidos_" + portaTexto + ".lua");
    var resposta = path.join(dir, "resposta_" + portaTexto + ".txt");
    var respostaNoScript = resposta.replace(/\\/g, "/");
    if (/["\r\n]/.test(respostaNoScript)) {
        return { ok: false, erro: "A pasta da ponte tem um nome que o script não aceita" };
    }
    try {
        if (!fs.existsSync(dir)) return { ok: false, erro: "A pasta da ponte não existe no servidor local" };
        var seq = proximoSeq(arquivo);
        var consultaLua = consultas.map(function (nome) { return '"' + nome + '"'; }).join(", ");
        try { fs.unlinkSync(resposta); } catch (e) { }
        gravar(arquivo,
            "-- Consulta somente leitura gerada pelo emulador (scripts/admin_ponte.js).\r\n" +
            'AdminPonte_Pedido = { porta = "' + portaTexto + '", seq = ' + seq + ', linhas = {}, consultas = { ' + consultaLua + ' }, resposta = "' + respostaNoScript + '" }\r\n');
        pedidosAtivos[portaTexto] = seq;
        tiposPedidosAtivos[portaTexto] = "consulta";
        return { ok: true, porta: portaTexto, seq: seq, consultas: consultas, resposta: resposta };
    } catch (e) {
        return { ok: false, erro: "Não consegui gravar a consulta (" + e.code + ")" };
    }
};

exports.esperarConsulta = function (pedido, pronto) {
    var inicio = Date.now();
    var terminou = false;
    function finalizar(resposta) {
        if (terminou) return;
        terminou = true;
        if (pedidosAtivos[String(pedido.porta)] === pedido.seq) {
            delete pedidosAtivos[String(pedido.porta)];
            delete tiposPedidosAtivos[String(pedido.porta)];
        }
        pronto(resposta);
    }
    function conferir() {
        var resposta = lerResposta(pedido.resposta);
        if (resposta && resposta.seq === pedido.seq) {
            finalizar(resposta.cvars || Object.create(null));
            return;
        }
        if (Date.now() - inicio >= ESPERA_MS) {
            finalizar(null);
            return;
        }
        setTimeout(conferir, INTERVALO_MS);
    }
    conferir();
};
