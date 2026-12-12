--------------------------------------------------------------------------
-- Ponte de administração do servidor de partida (Level Up Local 3)
--
-- Quando uma conta autorizada pede uma ação ou estado remoto, o emulador grava
-- scripts/admin_ponte/pedidos_<porta>.lua. Este script confere o arquivo uma
-- vez por segundo, executa apenas as linhas mutáveis da whitelist, consulta
-- somente leitura as CVars permitidas e grava a resposta em resposta_<porta>.txt.
--
-- No jogo do jogador ele não faz nada: confere uma vez que não está num
-- servidor de partida e para.
--
-- O motor zera todos os temporizadores de script quando uma missão é
-- descarregada ou carregada. Por isso a ponte não depende só do próprio
-- temporizador: ela também recebe um "pulso" toda vez que um script do jogo
-- arma um temporizador ou consulta uma variável, e se rearma por ele.
--
-- Carregado pelo main.lua. Para desligar a ponte, basta tirar de lá a
-- linha que carrega este arquivo.
--------------------------------------------------------------------------
AdminPonte = AdminPonte or {}

AdminPonte.INTERVALO_MS = 1000
AdminPonte.PASTA = "scripts/admin_ponte/"
AdminPonte.MAXIMO_DE_LINHAS = 8
AdminPonte.MAXIMO_DE_CONSULTAS = 16

-- Variáveis que a ponte aceita mudar, com o nome em minúsculas.
-- Qualquer outra linha do pedido é recusada e registrada.
AdminPonte.PERMITIDAS = {
	["sys_ai"] = true,		-- 0 pausa os inimigos, 1 solta
}

-- Leitura somente dos estados que os toggles remotos exibem. Esta lista não autoriza escrita.
AdminPonte.CVARS_PARA_LEITURA = {
	["g_cheats"] = "g_cheats",
	["g_godmode"] = "g_godMode",
	["ai_draw_fire_pos"] = "ai_draw_fire_pos",
	["ai_draw_goalpipe"] = "ai_draw_goalpipe",
	["ai_draw_attention_target"] = "ai_draw_attention_target",
	["ai_ignoreplayer"] = "ai_ignoreplayer",
	["ai_ignorevisualstimulus"] = "ai_ignoreVisualStimulus",
	["ai_systemupdate"] = "ai_systemupdate",
}

--------------------------------------------------------------------------
-- O motor desta versão ignora as funções de registro dos scripts, então o
-- registro vai para registro_<porta>.txt, ao lado dos pedidos. A pasta no
-- disco só é conhecida depois do primeiro pedido, que traz o caminho.
local function registrar(texto)
	System.LogAlways("[AdminPonte] " .. tostring(texto))
	local pasta = AdminPonte.pastaNoDisco
	if not pasta or type(io) ~= "table" then
		return
	end
	pcall(function()
		local arquivo = io.open(pasta .. "registro_" .. AdminPonte.portaDoPedido .. ".txt", "a")
		if arquivo then
			local quando = (type(os) == "table" and os.date) and os.date("%Y-%m-%d %H:%M:%S") or "?"
			arquivo:write(quando .. " " .. tostring(texto) .. "\n")
			arquivo:close()
		end
	end)
end

--------------------------------------------------------------------------
-- O motor põe con_restricted em 0 só em servidor dedicado (ou em modo de
-- desenvolvedor, que esta versão nunca liga). No jogo do jogador fica em 1.
local function ehServidorDePartida()
	return System.GetCVar("con_restricted") == 0
end

--------------------------------------------------------------------------
-- Nomes possíveis do arquivo de pedidos deste servidor. O segundo cobre
-- porta acima de 65535, que o sistema reduz para 16 bits.
local function portasDesteServidor()
	local porta = System.GetCVar("sv_port")
	if type(porta) ~= "number" then
		return {}
	end
	local lista = { string.format("%d", porta) }
	local reduzida = string.format("%d", porta % 65536)
	if reduzida ~= lista[1] then
		lista[2] = reduzida
	end
	return lista
end

--------------------------------------------------------------------------
-- Lê o pedido mais recente. O arquivo é um script que só preenche a
-- variável AdminPonte_Pedido. O carregamento é forçado (relê do disco) e
-- silencioso quando o arquivo ainda não existe.
local function lerPedido()
	local portas = AdminPonte.portas
	for i = 1, #portas do
		AdminPonte_Pedido = nil
		Script.LoadScript(AdminPonte.PASTA .. "pedidos_" .. portas[i] .. ".lua", true, false)
		local pedido = AdminPonte_Pedido
		AdminPonte_Pedido = nil
		if type(pedido) == "table" and tostring(pedido.porta) == portas[i]
			and type(pedido.seq) == "number" and type(pedido.linhas) == "table" then
			return pedido, portas[i]
		end
	end
	return nil
end

--------------------------------------------------------------------------
-- O emulador informa onde quer a resposta. Só é aceito um arquivo chamado
-- resposta_<porta>.txt dentro de uma pasta chamada admin_ponte; daí sai a
-- pasta no disco, usada também pelo registro.
local function pastaDaResposta(pedido, porta)
	if type(pedido.resposta) ~= "string" then
		return nil
	end
	return string.match(pedido.resposta, "^(.*[/\\]admin_ponte[/\\])resposta_" .. porta .. "%.txt$")
end

--------------------------------------------------------------------------
local function valorCVarParaResposta(nome)
	local canonico = AdminPonte.CVARS_PARA_LEITURA[string.lower(tostring(nome or ""))]
	if not canonico then return "?" end
	local ok, valor = pcall(System.GetCVar, canonico)
	if not ok then return "?" end
	local numero = tonumber(valor)
	if not numero or numero ~= numero or numero == math.huge or numero == -math.huge then return "?" end
	return string.format("%.9g", numero)
end

local function responder(pedido, executadas, recusadas)
	local pasta = AdminPonte.pastaNoDisco
	if not pasta or type(io) ~= "table" then
		return
	end
	pcall(function()
		local arquivo = io.open(pasta .. "resposta_" .. AdminPonte.portaDoPedido .. ".txt", "w")
		if arquivo then
			arquivo:write("seq=" .. string.format("%d", pedido.seq) .. "\n")
			arquivo:write("executadas=" .. executadas .. "\n")
			arquivo:write("recusadas=" .. recusadas .. "\n")
			local consultas = type(pedido.consultas) == "table" and pedido.consultas or {}
			local limiteConsultas = math.min(#consultas, AdminPonte.MAXIMO_DE_CONSULTAS)
			for i = 1, limiteConsultas do
				local nome = tostring(consultas[i] or "")
				local canonico = AdminPonte.CVARS_PARA_LEITURA[string.lower(nome)]
				if canonico then
					arquivo:write("cvar_" .. string.lower(nome) .. "=" .. valorCVarParaResposta(nome) .. "\n")
				end
			end
			arquivo:write("sys_AI=" .. tostring(System.GetCVar("sys_AI")) .. "\n")
			arquivo:close()
		end
	end)
end

--------------------------------------------------------------------------
-- A pausa vale só para a partida em que foi pedida. Estes dois valores
-- mudam quando outra missão é carregada.
local function partidaAtual()
	return g_gameRules, System.GetCVar("sv_map")
end

--------------------------------------------------------------------------
local function executarLinha(linha)
	if type(linha) ~= "string" then
		registrar("linha recusada (nao e texto)")
		return false
	end
	local nome, valor = string.match(linha, "^%s*([%w_]+)%s+(%-?%d+%.?%d*)%s*$")
	if not nome or not AdminPonte.PERMITIDAS[string.lower(nome)] then
		registrar("linha recusada: " .. linha)
		return false
	end

	System.ExecuteCommand(nome .. " " .. valor)
	registrar("executou '" .. nome .. " " .. valor .. "'; agora " .. nome .. " = " .. tostring(System.GetCVar(nome)))

	if string.lower(nome) == "sys_ai" then
		if tonumber(valor) == 0 then
			local regras, mapa = partidaAtual()
			AdminPonte.pausa = { regras = regras, mapa = mapa }
		else
			AdminPonte.pausa = nil
		end
	end
	return true
end

--------------------------------------------------------------------------
-- Se a partida mudou com os inimigos pausados, solta. Sem isto a próxima
-- sala que caísse neste servidor começaria com os inimigos parados.
local function soltarSeAPartidaMudou()
	local pausa = AdminPonte.pausa
	if not pausa then
		return
	end
	local regras, mapa = partidaAtual()
	if regras ~= pausa.regras or mapa ~= pausa.mapa then
		System.ExecuteCommand("sys_AI 1")
		AdminPonte.pausa = nil
		registrar("a partida mudou com os inimigos pausados: soltos (sys_AI = " .. tostring(System.GetCVar("sys_AI")) .. ")")
	end
end

--------------------------------------------------------------------------
function AdminPonte.Passo()
	if AdminPonte.servidor == nil then
		AdminPonte.servidor = ehServidorDePartida()
		if not AdminPonte.servidor then
			AdminPonte.ligada = false		-- jogo do jogador: para aqui
			return
		end
		AdminPonte.portas = portasDesteServidor()
		registrar("ponte ativa; portas=" .. table.concat(AdminPonte.portas, ","))
		AdminPonte.InstalarPulsos()
	end

	soltarSeAPartidaMudou()

	local pedido, porta = lerPedido()
	if AdminPonte.ultimoSeq == nil then
		-- Primeira leitura depois de o servidor subir: o que já estava no
		-- arquivo é pedido antigo e não é executado. Uma consulta somente de
		-- leitura pode responder já neste primeiro pulso; nenhuma linha é executada.
		AdminPonte.ultimoSeq = pedido and pedido.seq or 0
		if pedido and type(pedido.consultas) == "table" and #pedido.consultas > 0 and #pedido.linhas == 0 then
			AdminPonte.portaDoPedido = porta
			AdminPonte.pastaNoDisco = pastaDaResposta(pedido, porta) or AdminPonte.pastaNoDisco
			responder(pedido, 0, 0)
		end
		return
	end
	if pedido and pedido.seq ~= AdminPonte.ultimoSeq then
		AdminPonte.ultimoSeq = pedido.seq
		AdminPonte.portaDoPedido = porta
		AdminPonte.pastaNoDisco = pastaDaResposta(pedido, porta) or AdminPonte.pastaNoDisco

		local total = #pedido.linhas
		if total > AdminPonte.MAXIMO_DE_LINHAS then
			total = AdminPonte.MAXIMO_DE_LINHAS
		end
		local executadas, recusadas = 0, 0
		for i = 1, total do
			if executarLinha(pedido.linhas[i]) then
				executadas = executadas + 1
			else
				recusadas = recusadas + 1
			end
		end
		responder(pedido, executadas, recusadas)
	end
end

--------------------------------------------------------------------------
-- Funções originais do motor, guardadas antes de receberem o pulso. A ponte
-- usa sempre estas, para não pulsar a si mesma.
local SetTimerDoMotor = Script.SetTimer
local SetTimerPorNomeDoMotor = Script.SetTimerForFunction
local relogio = (type(os) == "table" and os.clock) or function() return 0 end

--------------------------------------------------------------------------
-- Rearma o temporizador. Há três formas de pedir: a primeira continua
-- contando com o jogo em pausa; as outras são mais simples. A forma que
-- funcionar da primeira vez fica guardada e as outras não são mais tentadas.
-- Cada rearme leva o número da geração: se a ponte for reativada, o
-- temporizador antigo, caso ainda exista, para sozinho.
local FORMAS = {
	function(geracao) return SetTimerDoMotor(AdminPonte.INTERVALO_MS, function() AdminPonte_Tique(geracao) end, {}, true) end,
	function(geracao) return SetTimerDoMotor(AdminPonte.INTERVALO_MS, function() AdminPonte_Tique(geracao) end) end,
	function(geracao) return SetTimerPorNomeDoMotor(AdminPonte.INTERVALO_MS, "AdminPonte_TiquePorNome") end,
}

local function armar()
	local primeira = AdminPonte.forma or 1
	local ultima = AdminPonte.forma or #FORMAS
	for i = primeira, ultima do
		local ok, id = pcall(FORMAS[i], AdminPonte.geracao)
		if ok and id then
			AdminPonte.forma = i
			return true
		end
	end
	return false
end

--------------------------------------------------------------------------
function AdminPonte_Tique(geracao)
	if geracao ~= nil and geracao ~= AdminPonte.geracao then
		return		-- temporizador de antes de uma reativação
	end
	AdminPonte.ultimoSinal = relogio()
	local ok, erro = pcall(AdminPonte.Passo)
	if not ok then
		AdminPonte.erros = (AdminPonte.erros or 0) + 1
		if AdminPonte.erros <= 5 then
			registrar("erro: " .. tostring(erro))
		end
	end
	if AdminPonte.ligada then
		if not armar() then
			AdminPonte.ligada = false
			registrar("o temporizador nao armou; ponte desligada")
		end
	end
end

--------------------------------------------------------------------------
-- Entrada usada só pela terceira forma de armar, que chama pelo nome e não
-- tem como levar o número da geração.
function AdminPonte_TiquePorNome()
	AdminPonte_Tique(nil)
end

--------------------------------------------------------------------------
-- Chamado quando o temporizador da ponte ficou mudo (o motor zerou os
-- temporizadores na troca de missão) e um script do jogo deu sinal de vida.
function AdminPonte.Reativar()
	soltarSeAPartidaMudou()
	AdminPonte.geracao = AdminPonte.geracao + 1
	AdminPonte.reativacoes = (AdminPonte.reativacoes or 0) + 1
	if armar() and AdminPonte.reativacoes <= AdminPonte.REATIVACOES_NO_REGISTRO then
		registrar("temporizador da ponte parado: reativada (" .. AdminPonte.reativacoes .. ")")
	end
end

--------------------------------------------------------------------------
-- O pulso tem de ser leve e nunca pode dar erro: ele roda dentro das
-- chamadas dos scripts do próprio jogo.
function AdminPonte_Pulso()
	if not AdminPonte.ligada or AdminPonte.noPulso then
		return
	end
	local pausa = AdminPonte.pausa
	if pausa and g_gameRules ~= pausa.regras then
		-- A partida em que os inimigos foram pausados acabou. Solta já, sem
		-- esperar o temporizador, que o motor zera na troca de missão.
		AdminPonte.noPulso = true
		pcall(soltarSeAPartidaMudou)
		AdminPonte.noPulso = false
	end
	local agora = relogio()
	if agora - (AdminPonte.ultimoSinal or 0) < AdminPonte.SILENCIO_S then
		return		-- o temporizador da ponte está vivo
	end
	AdminPonte.noPulso = true
	AdminPonte.ultimoSinal = agora
	pcall(AdminPonte.Reativar)
	AdminPonte.noPulso = false
end

--------------------------------------------------------------------------
-- Põe o pulso na frente de funções do motor que os scripts do jogo chamam
-- o tempo todo. A função original é chamada logo em seguida, sem mudança.
local function pulsarEm(tabela, nome)
	local original = tabela[nome]
	if type(original) ~= "function" then
		return
	end
	tabela[nome] = function(...)
		AdminPonte_Pulso()
		return original(...)
	end
end

function AdminPonte.InstalarPulsos()
	if AdminPonte.pulsosInstalados then
		return
	end
	AdminPonte.pulsosInstalados = true
	pulsarEm(Script, "SetTimer")
	pulsarEm(Script, "SetTimerForFunction")
	pulsarEm(Script, "KillTimer")
	pulsarEm(System, "GetCVar")
	pulsarEm(System, "GetCurrTime")
	pulsarEm(System, "GetFrameTime")
end

--------------------------------------------------------------------------
if not AdminPonte.armada then
	AdminPonte.armada = true
	AdminPonte.ligada = true
	AdminPonte.geracao = 1
	AdminPonte.SILENCIO_S = 2.5
	AdminPonte.REATIVACOES_NO_REGISTRO = 5
	if not armar() then
		AdminPonte.ligada = false
	end
end
