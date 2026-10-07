// Teste do ajuste das chances das caixas (emulador/scripts/admin_chances.js), sem o emulador.
//
//     node servidor\testes\teste_chances.js
//
// Monta uma caixa de mentira, do jeito que o emulador guarda, e confere: sem ajuste o sorteio recebe o próprio
// grupo original; com ajuste recebe uma cópia com os pesos novos, e o original não muda; a proporção sorteada
// segue os pesos novos; restaurar devolve o original; o arquivo dos ajustes sobrevive a uma releitura.
var fs = require('fs');
var os = require('os');
var path = require('path');
var chances = require('../emulador/scripts/admin_chances.js');

var arquivo = path.join(os.tmpdir(), 'teste_admin_chances_' + process.pid + '.json');
chances.usarArquivo(arquivo);

var falhas = 0;
function confere(certo, texto) {
    console.log((certo ? '  [ok] ' : '  [FALHOU] ') + texto);
    if (!certo) {
        falhas++;
    }
}

// Como o emulador guarda: itens em ordem crescente de peso, e o total do grupo.
function caixaDeTeste() {
    return {
        name: 'random_box_teste', randomInfo: [{
            totalWeight: 10000, items: [
                { name: 'arma_gold', weight: 7, quantity: 0, expirationTime: '', durabilityPoints: 36000, itemWinLimit: 1000 },
                { name: 'arma', weight: 123, quantity: 0, expirationTime: '', durabilityPoints: 36000, itemWinLimit: 0 },
                { name: 'arma', weight: 980, quantity: 0, expirationTime: '7 day', durabilityPoints: 0, itemWinLimit: 0 },
                { name: 'arma', weight: 3890, quantity: 0, expirationTime: '1 day', durabilityPoints: 0, itemWinLimit: 0 },
                { name: 'arma', weight: 5000, quantity: 0, expirationTime: '3 hour', durabilityPoints: 0, itemWinLimit: 0 }
            ]
        }, {
            totalWeight: 100, items: [
                { name: 'granada', weight: 40, quantity: 3, expirationTime: '', durabilityPoints: 0, itemWinLimit: 0 },
                { name: 'granada', weight: 60, quantity: 1, expirationTime: '', durabilityPoints: 0, itemWinLimit: 0 }
            ]
        }]
    };
}

// O sorteio do emulador (scripts/profile.js), sem a parte da garantia.
function sortear(grupo) {
    var sorteado = Math.floor(Math.random() * grupo.totalWeight), soma = 0;
    for (var i = 0; i < grupo.items.length; i++) {
        soma += grupo.items[i].weight;
        if (soma >= sorteado) {
            return grupo.items[i];
        }
    }
    return null;
}

var caixa = caixaDeTeste();
var antes = JSON.stringify(caixa);

console.log('=== sem ajuste');
confere(chances.grupo(caixa, 0) === caixa.randomInfo[0], 'o sorteio recebe o próprio grupo original do emulador');
var linhas = chances.linhas(caixa, function (nome) { return 'Nome de ' + nome; });
confere(linhas[0] == 'info|random_box_teste|7||', 'a primeira linha diz a caixa, os 7 prêmios e que ninguém ajustou');
confere(linhas[1] == 'p|0|0|arma_gold|d|7|7|1000|1000|Nome de arma_gold', 'a linha de um prêmio traz forma, pesos, garantia e nome');
confere(linhas[3].split('|')[4] == 'e:7 day' && linhas[6].split('|')[4] == 'q:3', 'o prazo e a quantidade saem na forma');

console.log('=== aplicar');
confere(chances.aplicar(caixa, 0, [1, 2, 3], null, 'Fulano') == 'Os pesos não conferem com os prêmios do grupo', 'recusa quantidade de pesos diferente da de prêmios');
confere(chances.aplicar(caixa, 0, [0, 0, 0, 0, 0], null, 'Fulano') != null, 'recusa a soma zero');
confere(chances.aplicar(caixa, 0, [1.5, 2, 3, 4, 5], null, 'Fulano') != null, 'recusa peso que não é inteiro');
confere(chances.aplicar(caixa, 5, [1], null, 'Fulano') == 'Grupo não encontrado nessa caixa', 'recusa grupo que não existe');
confere(chances.aplicar(caixa, 0, [500, 1210, 9760, 38740, 49790], 400, 'Fulano') == null, 'aceita os pesos novos e a garantia nova');
confere(JSON.stringify(caixa) == antes, 'o que o emulador leu dos arquivos do jogo não mudou');
var ajustado = chances.grupo(caixa, 0);
confere(ajustado !== caixa.randomInfo[0] && ajustado.totalWeight == 100000, 'o sorteio passa a receber uma cópia, com o total novo');
confere(ajustado.items[0].name == 'arma_gold' && ajustado.items[0].weight == 500 && ajustado.items[0].itemWinLimit == 400, 'a cópia traz o peso e a garantia novos');
confere(chances.grupo(caixa, 1) === caixa.randomInfo[1], 'o grupo que ninguém ajustou continua sendo o original');
var info = chances.linhas(caixa, function (nome) { return nome; })[0].split('|');
confere(info[3] == 'Fulano' && info[4].length > 10, 'fica registrado quem ajustou e quando');

var saidas = 0, rodadas = 200000;
for (var i = 0; i < rodadas; i++) {
    if (sortear(ajustado).name == 'arma_gold') {
        saidas++;
    }
}
var proporcao = saidas / rodadas * 100;
confere(proporcao > 0.42 && proporcao < 0.58, 'em ' + rodadas + ' sorteios a arma Gold saiu em ' + proporcao.toFixed(3) + '% (o ajuste pede 0,5%; o original era 0,07%)');

console.log('=== o arquivo dos ajustes');
chances.usarArquivo(arquivo);       // relê do disco, como o emulador ao reiniciar
confere(chances.ajustada('random_box_teste') && chances.grupo(caixa, 0).items[0].weight == 500, 'o ajuste sobrevive à releitura do arquivo');
confere(chances.aplicar(caixa, 0, [0, 1210, 9760, 38740, 49790], null, 'Fulano') == null && chances.grupo(caixa, 0).items.length == 5,
    'prêmio com chance zero continua no grupo quando tem garantia');
confere(chances.aplicar(caixa, 1, [0, 100], null, 'Fulano') == null && chances.grupo(caixa, 1).items.length == 1, 'prêmio com chance zero e sem garantia sai do sorteio');

console.log('=== restaurar');
confere(chances.aplicar(caixa, 1, [40, 60], null, 'Fulano') == null && chances.grupo(caixa, 1) === caixa.randomInfo[1], 'aplicar os pesos originais tira o ajuste do grupo');
confere(chances.restaurar('random_box_teste', 'Fulano') === true && chances.grupo(caixa, 0) === caixa.randomInfo[0], 'restaurar devolve o grupo original');
confere(chances.restaurar('random_box_teste', 'Fulano') === false, 'restaurar de novo diz que já estava no original');
var gravado = JSON.parse(fs.readFileSync(arquivo, 'utf8'));
confere(Object.keys(gravado.caixas).length == 0 && gravado.historico.length > 0 && gravado.historico.length <= 40, 'o arquivo fica sem caixa ajustada e com o histórico, que tem teto');

fs.unlinkSync(arquivo);
console.log('');
console.log(falhas ? 'RESULTADO: ' + falhas + ' ponto(s) para ver.' : 'RESULTADO: tudo certo.');
process.exit(falhas ? 1 : 0);
