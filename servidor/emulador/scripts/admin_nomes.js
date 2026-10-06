// Nomes em português dos itens, das conquistas e das missões, para os comandos de administrador
// (modules/admin_cmd.js): item, caixas, findachievements, giveitem e funmap.
//
// Os nomes ficam em admin_nomes.json, montado a partir dos textos do próprio jogo
// (servidor/ferramentas/gerar_lista_de_itens.py, no repositório do Console WarOne). Aqui não há texto traduzido à mão.
//
// As linhas vão para o chat do jogo, que não desfaz o código do apóstrofo nem o das aspas: por isso
// todo nome passa por paraChat antes de sair.

var dados = { itens: [], conquistas: [], garantias: [], missoes: {} };

try {
    dados = require("./admin_nomes.json");
} catch (erro) {
    // Sem o arquivo os comandos continuam de pé, só sem os nomes em português.
    console.log("[AdminNomes]:Não consegui ler admin_nomes.json (" + erro.message + ")");
}

// Tipos de item de loja para os quais o giveGameItem do emulador não tem tratamento, ou que não fazem
// sentido entregues por comando. Quem decide é o tipo que o próprio emulador leu do arquivo do item.
var TIPOS_SEM_ENTREGA = {
    cry_money: "o emulador não entrega Cash por item",
    key: "o emulador não tem tratamento para chave de caixa",
    top_prize_token: "a garantia das caixas é contada por dentro, sem ficha",
    contract: "contrato se aceita pela tela de contratos"
};

var FORMAS = { d: "definitivo com desgaste", e: "por prazo", q: "por quantidade", u: "definitivo sem desgaste" };
// Na busca, arma vem antes de equipamento e de caixa, e acessório de arma vem por último.
var ARMAS = ["Fuzil de assalto", "Metralhadora", "Escopeta", "Submetralhadora", "Fuzil de precisão", "Pistola", "Corpo a corpo"];
var DIFICULDADES = { easy: "fácil", normal: "normal", hard: "difícil", survival: "sobrevivência" };

// Minúsculas, sem acento e sem os sinais que o chat não aceita: serve para comparar o que foi digitado.
function simples(texto) {
    return String(texto == null ? "" : texto).toLowerCase().normalize("NFD").replace(/[̀-ͯ]/g, "").replace(/[&"'<>]/g, "");
}

// Tira do texto o que o chat do jogo mostraria como código.
function paraChat(texto) {
    return String(texto == null ? "" : texto).replace(/[&"'<>]/g, "").replace(/\s+/g, " ").trim();
}

var itens = (dados.itens || []).map(function (registro) {
    return { nome: registro[0], portugues: registro[1] || "", grupo: registro[2] || "", forma: registro[3] || "", busca: simples(registro[0] + " " + registro[1]) };
});

var itensPorNome = {};
itens.forEach(function (item) {
    itensPorNome[item.nome.toLowerCase()] = item;
});

var conquistas = (dados.conquistas || []).map(function (registro) {
    return { id: Number(registro[0]), name: paraChat(registro[1]) || "(sem nome)", busca: simples(registro[1]) };
});

exports.paraChat = paraChat;

// Item pelo nome interno exato, ou null.
exports.item = function (nome) {
    return itensPorNome[String(nome || "").toLowerCase()] || null;
};

// Itens que têm todas as palavras do texto, no nome em português ou no nome interno.
// Na frente vem o nome exato; depois as armas, o resto do que dá para entregar, os acessórios de arma e,
// por último, o que não se entrega. Dentro de cada parte, ordem alfabética do nome no jogo.
exports.procurarItens = function (texto) {

    var pedido = simples(texto).trim();
    var palavras = pedido.split(/\s+/).filter(function (palavra) { return palavra.length > 0; });

    if (!palavras.length) {
        return [];
    }

    function peso(item) {
        if (item.nome.toLowerCase() == pedido) {
            return 0;
        }
        if (simples(item.portugues) == pedido) {
            return 1;
        }
        if (!item.forma) {
            return 5;
        }
        if (item.grupo == "Acessório de arma") {
            return 4;
        }
        return ARMAS.indexOf(item.grupo) != -1 ? 2 : 3;
    }

    var achados = itens.filter(function (item) {
        return palavras.every(function (palavra) { return item.busca.indexOf(palavra) != -1; });
    });

    achados.sort(function (a, b) {
        var diferenca = peso(a) - peso(b);
        if (diferenca != 0) {
            return diferenca;
        }
        var nomeA = simples(a.portugues || "~") + a.nome, nomeB = simples(b.portugues || "~") + b.nome;
        return nomeA < nomeB ? -1 : (nomeA > nomeB ? 1 : 0);
    });

    return achados;
};

// Uma linha de chat para o item: nome interno, nome no jogo, o que é e como entregar.
// Se passar do limite, quem encolhe é o nome no jogo: o nome interno e a entrega têm de sair inteiros.
exports.linhaDoItem = function (item, limite) {
    var inicio = item.nome + " = ";
    var fim = " (" + item.grupo + ")" + (item.forma ? ". Entrega: " + item.forma : ". Não se entrega por comando");
    var nome = paraChat(item.portugues) || "(sem nome no jogo)";
    var sobra = (limite || 110) - inicio.length - fim.length;
    if (nome.length > sobra) {
        nome = sobra > 3 ? nome.slice(0, sobra - 3) + "..." : "";
    }
    return inicio + nome + fim;
};

// O que a letra da entrega quer dizer, para mostrar junto do exemplo.
exports.descreverForma = function (forma) {
    return FORMAS[String(forma || "").charAt(0)] || "";
};

// Nome do item para o chat; se o jogo não tem nome para ele, o nome interno.
exports.nomeDoItem = function (nome) {
    var item = exports.item(nome);
    return (item && paraChat(item.portugues)) || String(nome);
};

// Motivo pelo qual o item não deve ser entregue por comando, ou vazio se pode.
// Recebe o item como o emulador leu (global.resources.items.data).
exports.motivoSemEntrega = function (itemDoEmulador) {
    if (itemDoEmulador && itemDoEmulador.isShopItem && TIPOS_SEM_ENTREGA[itemDoEmulador.itemType]) {
        return TIPOS_SEM_ENTREGA[itemDoEmulador.itemType];
    }
    return "";
};

// Conquistas que têm o texto no nome (sem ligar para acento nem maiúscula), ou a de número igual ao texto.
exports.conquistas = function (texto) {
    var pedido = simples(texto).trim();
    if (!pedido) {
        return [];
    }
    return conquistas.filter(function (conquista) {
        return String(conquista.id) == pedido || conquista.busca.indexOf(pedido) != -1;
    });
};

// Linhas de chat com a contagem das caixas de um jogador (campo win_limits do perfil).
// Só entram as caixas com prêmio de garantia que ele já abriu sem o prêmio sair.
exports.linhasDasCaixas = function (contagens) {
    var linhas = [];
    (dados.garantias || []).forEach(function (garantia) {
        var premio = garantia[0], nomeDoPremio = garantia[1], limite = Number(garantia[4]);
        var abertas = Number((contagens || {})[premio]) || 0;
        if (abertas < 1) {
            return;
        }
        var faltam = Math.max(limite - abertas, 0);
        linhas.push((paraChat(nomeDoPremio) || premio) + ": " + abertas + (abertas == 1 ? " caixa" : " caixas") + " sem sair. Garantia na caixa " + limite + (faltam > 0 ? ", faltam " + faltam : ", a próxima é a da garantia"));
    });
    return linhas;
};

// Linha de chat para uma missão da lista do funmap: posição, nome e dificuldade.
// Recebe os atributos da missão como estão no cache do emulador.
exports.linhaDaMissao = function (posicao, atributos) {
    var chave = String((atributos || {}).name || "").replace(/^@/, "").toLowerCase();
    var nome = paraChat((dados.missoes || {})[chave]) || chave || "(sem nome)";
    var dificuldade = DIFICULDADES[(atributos || {}).difficulty] || String((atributos || {}).difficulty || "");
    var tipo = String((atributos || {}).mission_type || "");
    return posicao + " = " + nome + (dificuldade ? " (" + dificuldade + (tipo ? ", " + tipo : "") + ")" : "");
};

// Caixas (Warbox) que têm todas as palavras do texto no nome em português ou no nome interno.
exports.procurarCaixas = function (texto) {
    return exports.procurarItens(texto).filter(function (item) { return item.grupo == "Warbox"; });
};

function porcento(chance) {
    var valor = chance * 100;
    var casas = valor < 0.1 ? 3 : (valor < 10 ? 2 : 1);
    return valor.toFixed(casas).replace(".", ",") + "%";
}

function formaDoPremio(premio) {
    if (premio.quantity) {
        return premio.quantity + (premio.quantity == 1 ? " unidade" : " unidades");
    }
    if (premio.expirationTime) {
        var partes = String(premio.expirationTime).split(" ");
        var nomes = { hour: ["hora", "horas"], day: ["dia", "dias"], month: ["mês", "meses"] }[partes[1]] || [partes[1], partes[1]];
        return "por " + partes[0] + " " + (partes[0] == "1" ? nomes[0] : nomes[1]);
    }
    return "definitivo";
}

// Chance de cada prêmio de um grupo, pela regra do sorteio do emulador (scripts/profile.js, openRandomBox):
// sorteia um número de 0 a total-1 e entrega o primeiro prêmio, na ordem do grupo, cuja soma dos pesos
// alcança o número. O primeiro da lista leva um número a mais e o último um a menos.
function chancesDoGrupo(grupo) {
    var total = Number(grupo.totalWeight) || 1;
    return (grupo.items || []).map(function (premio, posicao) {
        var numeros = Number(premio.weight) || 0;
        if (posicao == 0) {
            numeros += 1;
        }
        if (posicao == grupo.items.length - 1) {
            numeros -= 1;
        }
        return { premio: premio, chance: Math.max(0, Math.min(1, numeros / total)) };
    });
}

// Linhas de chat com os prêmios do grupo principal de uma caixa e a chance de cada um.
// Recebe a caixa como o emulador leu (global.resources.items.data): os pesos são os que o sorteio usa.
// O grupo principal é o que tem o prêmio definitivo mais raro; os outros grupos são prêmios menores.
exports.linhasDosPremios = function (caixaDoEmulador, limite) {
    var grupos = (caixaDoEmulador && caixaDoEmulador.randomInfo) || [];
    if (!grupos.length) {
        return [];
    }
    var principal = 0, menorChance = 2;
    grupos.forEach(function (grupo, indice) {
        chancesDoGrupo(grupo).forEach(function (entrada) {
            var definitivo = !entrada.premio.quantity && !entrada.premio.expirationTime;
            if (definitivo && entrada.chance < menorChance) {
                menorChance = entrada.chance;
                principal = indice;
            }
        });
    });
    var entradas = chancesDoGrupo(grupos[principal]);
    entradas.sort(function (a, b) { return a.chance - b.chance; });
    var linhas = entradas.slice(0, 10).map(function (entrada) {
        var premio = entrada.premio;
        var fim = " " + formaDoPremio(premio) + ": " + porcento(entrada.chance) + (entrada.chance > 0 ? " (1 em " + Math.round(1 / entrada.chance) + ")" : "") +
                  (premio.itemWinLimit ? ", garantido na caixa " + premio.itemWinLimit : "");
        var nome = exports.nomeDoItem(premio.name);
        var sobra = (limite || 110) - fim.length;
        if (nome.length > sobra) {
            nome = nome.slice(0, Math.max(sobra - 3, 0)) + "...";
        }
        return nome + fim;
    });
    if (entradas.length > 10) {
        linhas.push("E mais " + (entradas.length - 10) + " prêmios neste grupo, todos mais comuns que os de cima");
    }
    linhas.push(grupos.length == 1 ? "A caixa entrega um prêmio: um dos listados acima"
                                   : "A caixa entrega " + grupos.length + " prêmios: um dos listados acima e um de cada outro grupo, de prêmios menores");
    return linhas;
};

exports.total = function () {
    return { itens: itens.length, conquistas: conquistas.length, garantias: (dados.garantias || []).length };
};
