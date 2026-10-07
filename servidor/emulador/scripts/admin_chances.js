// Chances das caixas (Warbox) ajustadas pela equipe, sem tocar nos arquivos do emulador.
//
// O sorteio (scripts/profile.js, openRandomBox) pede cada grupo de prêmios a este arquivo. Sem ajuste, volta o
// grupo original do emulador, o mesmo objeto de sempre. Com ajuste, volta uma cópia com os pesos e a garantia
// trocados: o que o emulador leu dos arquivos do jogo continua como estava.
//
// Os ajustes moram em admin_chances.json, ao lado deste arquivo. Apagar o arquivo devolve tudo ao original.
// Ele guarda também quem mudou e quando, e as últimas mudanças (no máximo HISTORICO_MAXIMO).

var fs = require('fs');
var path = require('path');

var ARQUIVO = path.join(__dirname, 'admin_chances.json');
var HISTORICO_MAXIMO = 40;
var PESO_MAXIMO = 10000000;
var GARANTIA_MAXIMA = 100000;

var estado = { caixas: {}, historico: [] };
var prontos = {};       // caixa -> { grupo: grupo ajustado }; é refeito quando o ajuste da caixa muda

function carregar() {
    try {
        var lido = JSON.parse(fs.readFileSync(ARQUIVO, 'utf8'));
        estado = { caixas: (lido && lido.caixas) || {}, historico: (lido && lido.historico) || [] };
    } catch (erro) {
        estado = { caixas: {}, historico: [] };     // sem arquivo, ou arquivo estragado: vale o original
    }
    prontos = {};
}

function gravar() {
    var provisorio = ARQUIVO + '.novo';
    fs.writeFileSync(provisorio, JSON.stringify(estado, null, 1), 'utf8');
    fs.renameSync(provisorio, ARQUIVO);     // troca de uma vez: o arquivo nunca fica pela metade
}

function anotar(acao, caixa, grupo, quem) {
    estado.historico.push({ acao: acao, caixa: caixa, grupo: grupo, por: quem, em: new Date().toISOString() });
    if (estado.historico.length > HISTORICO_MAXIMO) {
        estado.historico = estado.historico.slice(estado.historico.length - HISTORICO_MAXIMO);
    }
}

// O que distingue um prêmio dentro do grupo: o item, o prazo e a quantidade.
function chave(premio) {
    return premio.name + '|' + (premio.expirationTime || '') + '|' + (premio.quantity || 0);
}

function montar(original, ajusteDoGrupo) {
    var itens = [];
    original.items.forEach(function (premio) {
        var copia = {};
        for (var k in premio) {
            copia[k] = premio[k];
        }
        var ajuste = ajusteDoGrupo[chave(premio)];
        if (ajuste) {
            if (typeof ajuste.peso == 'number') {
                copia.weight = ajuste.peso;
            }
            if (typeof ajuste.garantia == 'number') {
                copia.itemWinLimit = ajuste.garantia;
            }
        }
        // prêmio com chance zero sai do sorteio; o que tem garantia fica, porque a contagem dela passa por ele
        if (copia.weight > 0 || copia.itemWinLimit) {
            itens.push(copia);
        }
    });
    // O sorteio do emulador conta com a ordem crescente de peso. O prêmio com garantia vai na frente: quando a
    // garantia vence, o sorteio procura o primeiro prêmio cuja soma alcança o peso dele, e esse tem de ser ele.
    itens.sort(function (a, b) { return ((b.itemWinLimit ? 1 : 0) - (a.itemWinLimit ? 1 : 0)) || (a.weight - b.weight); });
    var total = 0;
    itens.forEach(function (premio) { total += premio.weight; });
    return { items: itens, totalWeight: total };
}

// O grupo de prêmios que vale para o sorteio. É a única função que o sorteio chama.
exports.grupo = function (caixa, g) {
    var original = caixa.randomInfo[g];
    var ajuste = estado.caixas[caixa.name];
    if (!ajuste || !ajuste.grupos || !ajuste.grupos[g]) {
        return original;
    }
    if (!prontos[caixa.name]) {
        prontos[caixa.name] = {};
    }
    if (!prontos[caixa.name][g]) {
        prontos[caixa.name][g] = montar(original, ajuste.grupos[g]);
    }
    return prontos[caixa.name][g];
};

function forma(premio) {
    if (premio.quantity) {
        return 'q:' + premio.quantity;
    }
    if (premio.expirationTime) {
        return 'e:' + premio.expirationTime;
    }
    return 'd';
}

// As linhas que o painel do console lê. A primeira diz a caixa, quantos prêmios vêm e quem ajustou; depois vem
// uma por prêmio: p|grupo|posição|nome interno|forma|peso original|peso de agora|garantia original|garantia de agora|nome.
// A posição é a do prêmio no grupo original do emulador, e é ela que o comando de aplicar usa.
exports.linhas = function (caixa, nomeDoItem) {
    var ajuste = estado.caixas[caixa.name] || {};
    var linhas = [];
    (caixa.randomInfo || []).forEach(function (grupo, g) {
        var doGrupo = (ajuste.grupos && ajuste.grupos[g]) || {};
        grupo.items.forEach(function (premio, i) {
            var a = doGrupo[chave(premio)] || {};
            linhas.push(['p', g, i, premio.name, forma(premio), premio.weight, typeof a.peso == 'number' ? a.peso : premio.weight,
                premio.itemWinLimit || 0, typeof a.garantia == 'number' ? a.garantia : (premio.itemWinLimit || 0),
                String(nomeDoItem(premio.name) || premio.name).replace(/\|/g, '/').slice(0, 60)].join('|'));
        });
    });
    linhas.unshift(['info', caixa.name, linhas.length, ajuste.por || '', ajuste.em || ''].join('|'));
    return linhas;
};

// Aplica os pesos de um grupo, na ordem em que as linhas acima os listam. Devolve um texto de erro, ou nada.
exports.aplicar = function (caixa, g, pesos, garantia, quem) {
    var grupo = (caixa.randomInfo || [])[g];
    if (!grupo) {
        return 'Grupo não encontrado nessa caixa';
    }
    if (pesos.length != grupo.items.length) {
        return 'Os pesos não conferem com os prêmios do grupo';
    }
    var soma = 0, valido = true;
    pesos.forEach(function (peso) {
        valido = valido && Number.isInteger(peso) && peso >= 0 && peso <= PESO_MAXIMO;
        soma += peso;
    });
    if (!valido || soma <= 0) {
        return 'Os pesos não conferem com os prêmios do grupo';
    }
    if (garantia != null && !(Number.isInteger(garantia) && garantia >= 0 && garantia <= GARANTIA_MAXIMA)) {
        return 'Garantia inválida';
    }
    var doGrupo = {}, mudou = false;
    grupo.items.forEach(function (premio, i) {
        var ajuste = {};
        if (pesos[i] != premio.weight) {
            ajuste.peso = pesos[i];
        }
        if (garantia != null && premio.itemWinLimit && garantia != premio.itemWinLimit) {
            ajuste.garantia = garantia;
        }
        if (Object.keys(ajuste).length) {
            doGrupo[chave(premio)] = ajuste;
            mudou = true;
        }
    });
    var registro = estado.caixas[caixa.name] || { grupos: {} };
    if (mudou) {
        registro.grupos[g] = doGrupo;
    } else {
        delete registro.grupos[g];      // igual ao original: o grupo deixa de ter ajuste
    }
    if (Object.keys(registro.grupos).length) {
        registro.por = quem;
        registro.em = new Date().toISOString();
        estado.caixas[caixa.name] = registro;
    } else {
        delete estado.caixas[caixa.name];
    }
    delete prontos[caixa.name];
    anotar('aplicar', caixa.name, g, quem);
    gravar();
    return null;
};

// Devolve a caixa às chances do jogo. Falso se ela já estava no original.
exports.restaurar = function (nomeDaCaixa, quem) {
    if (!estado.caixas[nomeDaCaixa]) {
        return false;
    }
    delete estado.caixas[nomeDaCaixa];
    delete prontos[nomeDaCaixa];
    anotar('restaurar', nomeDaCaixa, -1, quem);
    gravar();
    return true;
};

exports.ajustada = function (nomeDaCaixa) {
    return !!estado.caixas[nomeDaCaixa];
};

// Para os testes: aponta para outro arquivo e relê.
exports.usarArquivo = function (caminho) {
    ARQUIVO = caminho;
    carregar();
};

carregar();
