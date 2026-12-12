// Lista dos comandos de administrador, com a descrição e os exemplos de cada um em português.
// Usada pelo comando ajuda (também help e comandos) de modules/admin_cmd.js.
//
// As linhas vão para o chat do jogo, que mostra "comando : texto". O jogo não
// desfaz o código do apóstrofo, então nenhum texto daqui usa apóstrofo nem aspas.
//
// Nos exemplos, {eu} vira o apelido de quem pediu a ajuda. Fulano é o apelido de outro jogador.

var COMANDOS = [
    {
        nome: "ajuda", uso: "[comando]",
        resumo: "Lista os comandos de administrador",
        detalhes: [
            "Com o nome de um comando, explica só aquele e mostra exemplos",
            "Também atende por help e por comandos"
        ],
        exemplos: [
            "/remote ajuda",
            "/remote ajuda giveitem"
        ]
    },
    {
        nome: "pausar", uso: "",
        resumo: "Para os inimigos da partida da sua sala",
        detalhes: [
            "Você precisa estar na sala, com a partida em andamento. Os inimigos ficam parados onde estão",
            "Dura até você digitar /remote soltar. Quando a partida acaba eles voltam sozinhos"
        ],
        exemplos: [
            "/remote pausar"
        ]
    },
    {
        nome: "soltar", uso: "",
        resumo: "Solta os inimigos que foram pausados",
        detalhes: [
            "Desfaz o /remote pausar na partida da sua sala"
        ],
        exemplos: [
            "/remote soltar"
        ]
    },
    {
        nome: "estado", uso: "[cvar,cvar,...]",
        resumo: "Consulta o estado de toggles remotos no servidor dedicado",
        detalhes: [
            "A consulta é somente leitura e aceita apenas CVars da lista permitida",
            "Precisa estar em uma sala com servidor dedicado; CVar ausente aparece como desconhecida"
        ],
        exemplos: [
            "/remote estado",
            "/remote estado g_cheats,ai_systemupdate"
        ]
    },
    {
        nome: "item", uso: "texto",
        resumo: "Procura um item pelo nome e mostra como entregar",
        detalhes: [
            "Procura no nome em português e no nome interno, sem ligar para acento nem maiúscula",
            "Cada linha traz: nome interno = nome no jogo (o que é). Entrega: tipo e valor do giveitem",
            "Mostra até 8 por vez. Se vier muita coisa, escreva mais letras ou mais uma palavra"
        ],
        exemplos: [
            "/remote item gold",
            "/remote item m249 para",
            "/remote item colete"
        ]
    },
    {
        nome: "giveitem", uso: "apelido item tipo valor",
        resumo: "Entrega um item a um jogador",
        detalhes: [
            "O item é o nome interno. Para achar: /remote item texto",
            "Tipo d: definitivo com desgaste, valor 0. Tipo u: definitivo sem desgaste, valor 0",
            "Tipo e: por prazo, e o valor é 12h, 7d ou 1m (horas, dias, meses). Tipo q: quantidade",
            "São sempre quatro partes. O item chega em até 10 segundos, ou quando o jogador entrar",
            "No lugar do apelido, @online entrega a quem está conectado e @all a todas as contas"
        ],
        exemplos: [
            "/remote giveitem {eu} mg07_gold01_shop d 0   (M249 Para Gold definitiva)",
            "/remote giveitem Fulano ar01_shop e 7d   (Tavor TAR-21 por 7 dias)",
            "/remote giveitem Fulano coin_01 q 5   (5 moedas de ressurreição)",
            "/remote giveitem Fulano exp_item_01 q 5000   (5000 de experiência)",
            "/remote giveitem @online game_money_item_01 q 10000   (10000 GP a quem está conectado)"
        ]
    },
    {
        nome: "caixas", uso: "[apelido]",
        resumo: "Mostra a contagem da garantia das caixas de um jogador",
        detalhes: [
            "Sem apelido, mostra a sua. Só as caixas com arma Gold têm garantia: as outras não têm contagem",
            "A garantia vem na caixa 1000 do mesmo tipo, e a contagem volta a zero quando a Gold sai"
        ],
        exemplos: [
            "/remote caixas",
            "/remote caixas Fulano"
        ]
    },
    {
        nome: "premios", uso: "caixa",
        resumo: "Mostra os prêmios de uma caixa e a chance de cada um",
        detalhes: [
            "Procura a caixa pelo nome em português ou pelo nome interno. Vale para todas as caixas",
            "Lista do prêmio mais raro ao mais comum. Cada caixa entrega um prêmio de cada grupo",
            "Ganhar de novo uma arma definitiva que você já tem soma durabilidade na mesma arma"
        ],
        exemplos: [
            "/remote premios m249",
            "/remote premios random_box_30"
        ]
    },
    {
        nome: "chances", uso: "caixa",
        resumo: "Mostra e ajusta a chance de cada prêmio de uma caixa",
        detalhes: [
            "Com o nome interno da caixa, lista os prêmios com o peso original e o de agora. É o que o painel do console lê",
            "chances aplicar caixa grupo pesos garantia: troca os pesos de um grupo. O painel do console monta essa linha",
            "chances restaurar caixa: devolve a caixa às chances do jogo. O ajuste vale na hora, sem reiniciar o servidor"
        ],
        exemplos: [
            "/remote chances random_box_30",
            "/remote chances restaurar random_box_30"
        ]
    },
    {
        nome: "findachievements", uso: "texto",
        resumo: "Lista o número e o nome das conquistas que têm esse texto",
        detalhes: [
            "Serve para achar o número pedido pelo giveachievement. Não liga para acento nem maiúscula",
            "Mostra até 12 por vez"
        ],
        exemplos: [
            "/remote findachievements dano",
            "/remote findachievements elite"
        ]
    },
    {
        nome: "giveachievement", uso: "apelido número",
        resumo: "Entrega uma conquista a um jogador",
        detalhes: [
            "O número da conquista aparece em /remote findachievements",
            "No lugar do apelido, @online entrega a quem está conectado e @all a todas as contas"
        ],
        exemplos: [
            "/remote giveachievement Fulano 51"
        ]
    },
    {
        nome: "online", uso: "",
        resumo: "Mostra quantos jogadores estão conectados",
        detalhes: [],
        exemplos: [
            "/remote online"
        ]
    },
    {
        nome: "kick", uso: "apelido",
        resumo: "Desconecta o jogador do servidor",
        detalhes: [
            "O jogador pode entrar de novo. Para impedir a volta, use ban"
        ],
        exemplos: [
            "/remote kick Fulano"
        ]
    },
    {
        nome: "ban", uso: "apelido",
        resumo: "Bloqueia a conta do jogador e desconecta",
        detalhes: [
            "O bloqueio dura cerca de 10 anos. Não existe comando para desfazer: é no banco de dados"
        ],
        exemplos: [
            "/remote ban Fulano"
        ]
    },
    {
        nome: "king", uso: "",
        resumo: "Passa o comando da sala para você",
        detalhes: [
            "Você vira o dono da sala em que está"
        ],
        exemplos: [
            "/remote king"
        ]
    },
    {
        nome: "observer", uso: "apelido",
        resumo: "Troca um jogador da sua sala entre jogador e observador",
        detalhes: [
            "Você e o jogador precisam estar na mesma sala. Repetir o comando desfaz a troca"
        ],
        exemplos: [
            "/remote observer Fulano"
        ]
    },
    {
        nome: "funmap", uso: "[número]",
        resumo: "Troca a missão da sua sala por outra missão PvE",
        detalhes: [
            "Sem número, mostra a lista das missões com o número de cada uma",
            "Com o número, troca a missão da sala em que você está. Use antes de iniciar a partida"
        ],
        exemplos: [
            "/remote funmap",
            "/remote funmap 3"
        ]
    },
    {
        nome: "screen", uso: "apelido escalaL escalaA",
        resumo: "Pede duas capturas da tela de um jogador da sua sala",
        detalhes: [
            "A partida precisa estar em andamento. escalaL e escalaA são a escala da largura e da altura",
            "Este emulador só faz o pedido: ele não recebe nem guarda a imagem"
        ],
        exemplos: [
            "/remote screen Fulano 1 1"
        ]
    }
];

// Nomes que levam ao mesmo comando.
var APELIDOS = { help: "ajuda", comandos: "ajuda", itens: "item", caixa: "caixas", premio: "premios" };

exports.lista = function () {
    return COMANDOS;
};

exports.nomes = function () {
    return COMANDOS.map(function (comando) { return comando.nome; });
};

exports.achar = function (nome) {
    nome = String(nome || "").trim().toLowerCase();
    nome = APELIDOS[nome] || nome;
    for (var i = 0; i < COMANDOS.length; i++) {
        if (COMANDOS[i].nome == nome) {
            return COMANDOS[i];
        }
    }
    return null;
};

// Uma linha de chat para o comando: o que faz e como se escreve.
exports.linha = function (comando) {
    return comando.resumo + ". Uso: /remote " + comando.nome + (comando.uso ? " " + comando.uso : "");
};

// Os exemplos do comando, prontos para o chat, com o apelido de quem pediu no lugar de {eu}.
exports.exemplos = function (comando, apelido) {
    return (comando.exemplos || []).map(function (texto) {
        return "Exemplo: " + texto.replace(/\{eu\}/g, apelido || "SeuApelido");
    });
};
