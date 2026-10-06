// Exporta do kit, só lendo, os dados que a lista de itens precisa: os itens que o emulador conhece
// (pela leitura real do scripts/resources.js), os campos de cada arquivo de item, as conquistas e as
// ofertas da loja que estão no banco. Grava em ../dados. Não altera nada no kit.
// Uso (com o Node do kit): node exportar_dados_do_kit.js [pasta do kit]
var fs = require("fs");
var path = require("path");
var Module = require("module");

var KIT = process.argv[2] || "D:/Level Up Local 3";
var EMULADOR = path.join(KIT, "IgEmulator");
var MASTER = path.join(EMULADOR, "Masterserver");
var LOCALE = "br", VERSAO = "1.11700.452.21500";
var DADOS = path.join(__dirname, "..", "dados");
var ltx = require(path.join(EMULADOR, "node_modules", "ltx"));

process.chdir(MASTER);
global.startupParams = { locale: LOCALE, ver: VERSAO };

// A lista de itens vem do leitor de verdade do emulador, com uma porta a mais só para chamar essa parte.
var caminhoRes = path.join(MASTER, "scripts", "resources.js");
var moduloRes = new Module(caminhoRes, module);
moduloRes.filename = caminhoRes;
moduloRes.paths = Module._nodeModulePaths(path.dirname(caminhoRes));
var escrever = console.log;
console.log = function () { };
moduloRes._compile(fs.readFileSync(caminhoRes, "utf8") + "\nexports.__loadItems = loadItems;\n", caminhoRes);
moduloRes.exports.__loadItems();
console.log = escrever;

function arquivosDe(pasta, lista) {
	lista = lista || [];
	// Pasta que não existe conta como vazia, como no leitor do emulador.
	if (!fs.existsSync(pasta)) {
		return lista;
	}
	fs.readdirSync(pasta).forEach(function (nome) {
		var caminho = pasta + "/" + nome;
		if (fs.statSync(caminho).isDirectory()) {
			arquivosDe(caminho, lista);
		} else {
			lista.push(caminho);
		}
	});
	return lista;
}

function parametros(elemento) {
	var saida = {};
	if (!elemento) {
		return saida;
	}
	elemento.getChildren("param").forEach(function (p) {
		saida[p.attrs.name] = p.attrs.value;
	});
	return saida;
}

var pastaItens = path.join(MASTER, "gamedata", LOCALE + "_" + VERSAO, "Items").replace(/\\/g, "/");
var campos = {};
arquivosDe(pastaItens).forEach(function (caminho) {
	if (!/\.xml$/i.test(caminho)) {
		return;
	}
	var raiz;
	try {
		raiz = ltx.parse(fs.readFileSync(caminho));
	} catch (erro) {
		return;
	}
	if (!raiz.getChild("UI_stats") || !raiz.attrs.name) {
		return;
	}
	var relativo = caminho.slice(pastaItens.length + 1);
	var conteudo = [];
	var elementoConteudo = raiz.getChild("content");
	if (elementoConteudo) {
		elementoConteudo.getChildren("item").forEach(function (i) { conteudo.push(i.attrs.name); });
	}
	campos[raiz.attrs.name] = {
		arquivo: relativo,
		pasta: relativo.split("/")[0],
		raiz: raiz.name,
		tipo: raiz.attrs.type || "",
		mmo: parametros(raiz.getChild("mmo_stats")),
		ui: parametros(raiz.getChild("UI_stats")),
		conteudo: conteudo
	};
});

var itens = global.resources.items.data.map(function (item) {
	var c = campos[item.name] || {};
	var registro = {
		nome: item.name,
		pasta: c.pasta || "",
		arquivo: c.arquivo || "",
		raiz: c.raiz || "",
		tipo: c.tipo || "",
		eDeLoja: !!item.isShopItem,
		tipoDeLoja: item.itemType || "",
		categoria: (c.mmo || {}).item_category || "",
		classes: (c.mmo || {}).classes || "",
		naLojaDoJogo: (c.mmo || {}).shopcontent || "",
		chaveDoNome: (c.ui || {}).name || "",
		chaveDaDescricao: (c.ui || {}).description || "",
		conteudo: c.conteudo || []
	};
	if (item.randomInfo) {
		registro.caixa = item.randomInfo.map(function (grupo) {
			return {
				pesoTotal: grupo.totalWeight, itens: grupo.items.map(function (i) {
					return { nome: i.name, peso: i.weight, quantidade: i.quantity, prazo: i.expirationTime, limite: i.itemWinLimit };
				})
			};
		});
	}
	if (item.bundleInfo) {
		registro.pacote = item.bundleInfo.map(function (i) { return { nome: i.name, quantidade: i.quantity, prazo: i.expirationTime }; });
	}
	return registro;
});

// Conquistas: mesmo caminho que o emulador lê
var pastaConfig = path.join(MASTER, "gamedata", LOCALE + "_" + VERSAO, "libs", "config").replace(/\\/g, "/");
var descricoes = ltx.parse(fs.readFileSync(pastaConfig + "/achievementdesc.xml"));
arquivosDe(pastaConfig + "/achievements").forEach(function (caminho) {
	descricoes.children.push(ltx.parse(fs.readFileSync(caminho, "utf-8")));
});
var conquistas = descricoes.getChildren("Achievement").map(function (a) {
	var ui = a.getChild("UI") || { attrs: {} };
	return { id: Number(a.attrs.id), quantidade: Number(a.attrs.amount), chaveDoNome: ui.attrs.name || "", chaveDaDescricao: ui.attrs.desc || ui.attrs.description || "" };
});

function gravar(nome, dados) {
	fs.mkdirSync(DADOS, { recursive: true });
	fs.writeFileSync(path.join(DADOS, nome), JSON.stringify(dados, null, 1) + "\n");
	console.log("gravado dados/" + nome + ": " + (Array.isArray(dados) ? dados.length : Object.keys(dados).length) + " registros");
}

gravar("itens_do_emulador.json", itens);
gravar("conquistas_do_emulador.json", conquistas);

// Ofertas da loja: estão no banco do emulador (só leitura)
var MongoClient = require(path.join(EMULADOR, "node_modules", "mongodb")).MongoClient;
MongoClient.connect("mongodb://127.0.0.1:27017/", { useUnifiedTopology: true }, function (erro, cliente) {
	if (erro) {
		console.log("banco fora do ar, ofertas não exportadas: " + erro.message);
		process.exit(0);
	}
	cliente.db("warface").collection("cache_" + LOCALE + "_" + VERSAO).findOne({ _id: "shop" }, function (erroLoja, loja) {
		if (erroLoja || !loja) {
			console.log("não achei o cache da loja no banco");
			cliente.close();
			return;
		}
		var ofertas = loja.data.map(function (o) {
			return { id: o.id, nome: o.name, dinheiro: o.game_price, kredits: o.cry_price, coroas: o.crown_price, durabilidade: o.durabilityPoints, prazo: o.expirationTime, quantidade: o.quantity, patente: o.rank };
		});
		gravar("ofertas_da_loja.json", ofertas);
		cliente.close();
	});
});
