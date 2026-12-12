# -*- coding: utf-8 -*-
"""Teste a seco das duas metades da ponte, sem jogo e sem servidor.

O lado do emulador (admin_ponte.js) roda no Node do próprio kit e grava os pedidos numa pasta temporária.
O lado do servidor de partida (admin_ponte.lua) roda num Lua de teste, com o motor do jogo imitado:
System.GetCVar / ExecuteCommand / LogAlways e Script.SetTimer / LoadScript. A leitura e a gravação de
arquivo do script (io) são de verdade, na pasta temporária.

Uso: python teste_ponte.py
"""
import io, json, os, shutil, subprocess, sys, tempfile, time
import lupa

AQUI = os.path.dirname(os.path.abspath(__file__))
RAIZ = os.path.dirname(AQUI)
LUA = os.path.join(RAIZ, "jogo", "Scripts", "admin_ponte.lua")
JS = os.path.join(RAIZ, "emulador", "scripts", "admin_ponte.js")
NODE = os.environ.get("WARONE_NODE") or shutil.which("node")
if not NODE:
    raise SystemExit("Node.js não encontrado. Instale Node.js ou defina WARONE_NODE.")

falhas = []


def conferir(condicao, rotulo):
    print("  [%s] %s" % ("ok" if condicao else "FALHOU", rotulo))
    if not condicao:
        falhas.append(rotulo)


def node(codigo):
    return subprocess.Popen([NODE, "-e", codigo], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, encoding="utf-8")


def pedir(pasta, porta, nome):
    """Só grava o pedido, como a primeira metade do admin_cmd.js."""
    p = node("global.config = { admin_ponte: { pasta: %s } }; var m = require(%s);"
             "process.stdout.write(JSON.stringify(m.pedir(%s, %s)));" % (json.dumps(pasta), json.dumps(JS), json.dumps(porta), json.dumps(nome)))
    saida, erro = p.communicate()
    if p.returncode != 0:
        raise RuntimeError(erro)
    return json.loads(saida)


def pedir_e_esperar(pasta, porta, nome, motor=None):
    """Grava o pedido e espera a confirmação, como o admin_cmd.js inteiro. Enquanto o emulador espera,
    o servidor de partida imitado vai dando os tiques dele."""
    p = node("global.config = { admin_ponte: { pasta: %s } }; var m = require(%s); var pedido = m.pedir(%s, %s);"
             "if (!pedido.ok) { process.stdout.write(JSON.stringify({ pedido: pedido })); } else {"
             "var t = Date.now(); m.esperar(pedido, function (confirmado, resposta) { process.stdout.write(JSON.stringify({ pedido: pedido, confirmado: confirmado, resposta: resposta, ms: Date.now() - t })); }); }"
             % (json.dumps(pasta), json.dumps(JS), json.dumps(porta), json.dumps(nome)))
    t0 = time.time()
    while p.poll() is None and time.time() - t0 < 8:
        if motor:
            motor.tique()
        time.sleep(0.1)
    saida, erro = p.communicate()
    if p.returncode != 0:
        raise RuntimeError(erro)
    r = json.loads(saida)
    r["demora"] = time.time() - t0
    return r


def consultar_estado_e_esperar(pasta, porta, nomes, motor=None):
    """Consulta CVars whitelisted sem executar linhas no console do dedicado."""
    p = node("global.config = { admin_ponte: { pasta: %s } }; var m = require(%s); var pedido = m.consultar(%s, %s);"
             "if (!pedido.ok) { process.stdout.write(JSON.stringify({ pedido: pedido })); } else {"
             "var t = Date.now(); m.esperarConsulta(pedido, function (estados) { process.stdout.write(JSON.stringify({ pedido: pedido, estados: estados, ms: Date.now() - t })); }); }"
             % (json.dumps(pasta), json.dumps(JS), json.dumps(porta), json.dumps(nomes)))
    t0 = time.time()
    while p.poll() is None and time.time() - t0 < 8:
        if motor:
            motor.tique()
        time.sleep(0.1)
    saida, erro = p.communicate()
    if p.returncode != 0:
        raise RuntimeError(erro)
    r = json.loads(saida)
    r["demora"] = time.time() - t0
    return r


class Motor(object):
    """Imita o que o script usa do motor do jogo: variáveis, console, temporizadores e relógio."""

    def __init__(self, pasta, variaveis, timer_aceita_4=True):
        self.pasta = pasta
        self.vars = dict((k.lower(), v) for k, v in variaveis.items())
        self.log = []
        self.timers = []
        self.armou = 0
        self.leituras = 0
        self.relogio = 100.0
        self.timer_aceita_4 = timer_aceita_4
        self.lua = lupa.LuaRuntime(unpack_returned_tuples=True)
        g = self.lua.globals()
        g.py_getcvar = lambda nome: self.vars.get(str(nome).lower())
        g.py_exec = self._exec
        g.py_log = lambda t: self.log.append(str(t))
        g.py_settimer = self._settimer
        g.py_loadscript = self._loadscript
        g.py_relogio = lambda: self.relogio
        self.lua.execute("""
            os.clock = function() return py_relogio() end
            System = { GetCVar = function(n) return py_getcvar(n) end,
                       GetCurrTime = function() return py_relogio() end,
                       GetFrameTime = function() return 0.03 end,
                       ExecuteCommand = function(l) py_exec(l) end,
                       LogAlways = function(t) py_log(t) end }
            Script = { SetTimer = function(ms, f, dados, pausa) return py_settimer(ms, f, dados ~= nil) end,
                       SetTimerForFunction = function(ms, nome) return py_settimer(ms, _G[nome], false) end,
                       KillTimer = function(id) end,
                       LoadScript = function(arq, recarregar, avisar) return py_loadscript(arq, recarregar, avisar) end }
        """)
        self.lua.execute(io.open(LUA, encoding="utf-8").read())

    def _exec(self, linha):
        nome, valor = str(linha).split(None, 1)
        v = float(valor)
        self.vars[nome.lower()] = int(v) if v == int(v) else v

    def _settimer(self, ms, func, com_extras):
        if com_extras and not self.timer_aceita_4:
            return None                      # motor que só aceita a forma simples
        self.timers.append(func)
        self.armou += 1
        return 1

    def _loadscript(self, arquivo, recarregar, avisar):
        self.leituras += 1
        assert recarregar is True and avisar is False, "LoadScript tem de recarregar e ficar quieto"
        assert str(arquivo).startswith("scripts/admin_ponte/")
        caminho = os.path.join(self.pasta, os.path.basename(str(arquivo)))
        if os.path.isfile(caminho):
            self.lua.execute(io.open(caminho, encoding="utf-8").read())
            return True
        return False

    @property
    def timer(self):
        return self.timers[-1] if self.timers else None

    def tique(self):
        """Passa 1 segundo e dispara os temporizadores que estavam armados."""
        self.relogio += 1.0
        pendentes, self.timers = self.timers, []
        for f in pendentes:
            f()
        return bool(pendentes)

    def zerar(self):
        """O que o motor faz na troca de missão: apaga todos os temporizadores de script."""
        self.timers = []


def texto(pasta, nome):
    c = os.path.join(pasta, nome)
    return io.open(c, encoding="utf-8").read() if os.path.isfile(c) else None


def main():
    pasta = os.path.join(tempfile.mkdtemp(prefix="ponte_teste_"), "admin_ponte")
    os.makedirs(pasta)
    barra = pasta.replace("\\", "/")
    try:
        print("1. Jogo do jogador (con_restricted = 1): a ponte tem de parar sozinha")
        m = Motor(pasta, {"con_restricted": 1, "sv_port": 64090, "sys_AI": 1})
        conferir(m.armou == 1, "armou o temporizador uma vez ao carregar")
        m.tique()
        conferir(m.timer is None and m.armou == 1, "depois do primeiro tique não rearmou")
        conferir(m.leituras == 0 and os.listdir(pasta) == [], "não leu nem gravou arquivo")

        print("2. Servidor de partida (con_restricted = 0, porta 64001): pedido, execução e confirmação")
        m = Motor(pasta, {"con_restricted": 0, "sv_port": 64001, "sys_AI": 1, "sv_map": "nolevel"})
        m.tique()
        conferir(m.timer is not None, "rearmou o temporizador")
        r = pedir_e_esperar(pasta, "64001", "pausar", m)
        conferir(r["pedido"]["ok"] and r["pedido"]["seq"] == 1, "emulador gravou o pedido 1 (pausar)")
        conferir(m.vars["sys_ai"] == 0, "sys_AI foi para 0")
        conferir(r["confirmado"] is True and r["resposta"]["seq"] == 1 and r["resposta"]["sys_AI"] == 0, "servidor confirmou o pedido 1 com sys_AI = 0")
        conferir(r["ms"] < 2500, "a confirmação chegou em %.1f s" % (r["ms"] / 1000.0))
        conferir("executou 'sys_AI 0'" in (texto(pasta, "registro_64001.txt") or ""), "a execução ficou no registro em arquivo")
        linhas_registro = len((texto(pasta, "registro_64001.txt") or "").splitlines())
        m.tique(); m.tique()
        conferir(m.vars["sys_ai"] == 0 and len(texto(pasta, "registro_64001.txt").splitlines()) == linhas_registro, "pedido repetido não é executado de novo")
        r = pedir_e_esperar(pasta, "64001", "soltar", m)
        conferir(r["confirmado"] is True and r["pedido"]["seq"] == 2 and m.vars["sys_ai"] == 1, "soltar: sys_AI voltou para 1 e foi confirmado")
        pedido = io.open(os.path.join(pasta, "pedidos_64001.lua"), encoding="utf-8", newline="").read()
        conferir(pedido.count("\r\n") == 2 and pedido.count("\n") == 2, "arquivo de pedido tem 2 linhas em CRLF")

        print("3. Linha fora da lista permitida é recusada, e o emulador fica sabendo")
        io.open(os.path.join(pasta, "pedidos_64001.lua"), "w", encoding="utf-8", newline="").write(
            'AdminPonte_Pedido = { porta = "64001", seq = 3, linhas = { "g_roundtime 999", "sys_AI 0; quit", "quit" }, resposta = "%s/resposta_64001.txt" }\r\n' % barra)
        m.vars["g_roundtime"] = 10
        m.tique()
        conferir(m.vars["g_roundtime"] == 10 and m.vars["sys_ai"] == 1, "nenhuma das três linhas foi executada")
        conferir((texto(pasta, "registro_64001.txt") or "").count("linha recusada") == 3, "as três recusas foram registradas")
        conferir("seq=3" in texto(pasta, "resposta_64001.txt") and "executadas=0" in texto(pasta, "resposta_64001.txt") and "recusadas=3" in texto(pasta, "resposta_64001.txt"),
                 "a resposta diz: 0 executadas, 3 recusadas")

        print("4. A ponte só grava resposta dentro da pasta dela")
        fora = os.path.join(os.path.dirname(pasta), "fora.txt")
        io.open(os.path.join(pasta, "pedidos_64001.lua"), "w", encoding="utf-8", newline="").write(
            'AdminPonte_Pedido = { porta = "64001", seq = 4, linhas = { "sys_AI 1" }, resposta = "%s" }\r\n' % fora.replace("\\", "/"))
        m.lua.execute("AdminPonte.pastaNoDisco = nil")
        m.tique()
        conferir(not os.path.exists(fora), "não gravou no caminho de fora")

        print("5. Pausa vale só para a partida em que foi pedida")
        m.lua.execute("g_gameRules = { id = 1 }")
        m.vars["sv_map"] = "Zombie/zombie_base,zombie/zombie_convoy"
        r = pedir_e_esperar(pasta, "64001", "pausar", m)
        conferir(r["confirmado"] is True and m.vars["sys_ai"] == 0, "pausou durante a partida")
        m.tique()
        conferir(m.vars["sys_ai"] == 0, "continua pausado na mesma partida")
        m.lua.execute("g_gameRules = { id = 2 }")
        m.tique()
        conferir(m.vars["sys_ai"] == 1 and "a partida mudou" in texto(pasta, "registro_64001.txt"), "outra partida carregou: soltou sozinho e registrou")

        print("6. Servidor que sobe com pedido antigo no arquivo não executa o antigo")
        pedir(pasta, "64001", "pausar")
        m = Motor(pasta, {"con_restricted": 0, "sv_port": 64001, "sys_AI": 1, "sv_map": "nolevel"})
        m.tique(); m.tique()
        conferir(m.vars["sys_ai"] == 1, "pedido antigo ignorado")
        r = pedir_e_esperar(pasta, "64001", "pausar", m)
        conferir(m.vars["sys_ai"] == 0 and r["confirmado"] is True, "pedido novo (seq %d) executado e confirmado" % r["pedido"]["seq"])

        print("7. Porta acima de 65535 (o kit antigo usa 66001)")
        m = Motor(pasta, {"con_restricted": 0, "sv_port": 66001, "sys_AI": 1, "sv_map": "nolevel"})
        m.tique()
        r = pedir_e_esperar(pasta, "66001", "pausar", m)
        conferir(m.vars["sys_ai"] == 0 and r["confirmado"] is True, "achou o arquivo pelo número cheio (66001) e confirmou")
        m = Motor(pasta, {"con_restricted": 0, "sv_port": 67001, "sys_AI": 1, "sv_map": "nolevel"})
        m.tique()
        r = pedir_e_esperar(pasta, str(67001 % 65536), "pausar", m)
        conferir(m.vars["sys_ai"] == 0 and r["confirmado"] is True, "achou o arquivo pelo número reduzido (%d) e confirmou" % (67001 % 65536))

        print("8. Motor que só aceita a forma simples do temporizador")
        m = Motor(pasta, {"con_restricted": 0, "sv_port": 64001, "sys_AI": 1, "sv_map": "nolevel"}, timer_aceita_4=False)
        conferir(m.timer is not None, "armou pela forma simples")
        m.tique(); m.tique()
        conferir(m.timer is not None and m.lua.eval("AdminPonte.forma") == 2, "guardou a forma que funcionou (2)")

        print("9. O motor zera os temporizadores na troca de missão: a ponte tem de voltar sozinha")
        m = Motor(pasta, {"con_restricted": 0, "sv_port": 64001, "sys_AI": 1, "sv_map": "nolevel"})
        m.tique(); m.tique()
        conferir(m.lua.eval("AdminPonte.pulsosInstalados") is True, "os pulsos foram instalados no servidor de partida")
        m.zerar()
        m.relogio += 1.0
        m.lua.execute("Script.SetTimer(500, function() end)")       # script do jogo arma um temporizador logo depois
        conferir(m.lua.eval("AdminPonte.reativacoes") is None, "silêncio curto (1 s): não reativa à toa")
        m.zerar()
        m.relogio += 3.0
        m.lua.execute("local x = System.GetCVar('g_roundtime')")    # script do jogo consulta uma variável
        conferir(m.lua.eval("AdminPonte.reativacoes") == 1 and len(m.timers) == 1, "depois de 3 s mudo, o primeiro sinal de um script do jogo reativa a ponte")
        r = pedir_e_esperar(pasta, "64001", "pausar", m)
        conferir(m.vars["sys_ai"] == 0 and r["confirmado"] is True, "a ponte reativada executa e confirma o pedido")
        m.lua.execute("g_gameRules = { id = 7 }")                   # a partida acabou e outra carregou, com os inimigos pausados
        m.zerar()
        m.relogio += 5.0
        m.lua.execute("function TemporizadorDoJogo() end  Script.SetTimerForFunction(1000, 'TemporizadorDoJogo')")
        conferir(m.vars["sys_ai"] == 1, "inimigos soltos já no primeiro sinal da missão nova, antes do primeiro tique")
        conferir("reativada (2)" in texto(pasta, "registro_64001.txt"), "a reativação ficou no registro")
        antes = m.leituras
        m.relogio += 5.0
        m.lua.execute("local t = System.GetCurrTime()")              # reativa de novo sem o motor ter zerado: sobram 2 temporizadores
        m.tique()
        conferir(m.leituras - antes == 1, "temporizador antigo que sobrou não duplica a leitura (1 leitura por segundo)")
        m = Motor(pasta, {"con_restricted": 0, "sv_port": 64001, "sys_AI": 1, "sv_map": "nolevel"})
        m.lua.execute("g_gameRules = { id = 1 }")
        m.tique(); m.tique()
        r = pedir_e_esperar(pasta, "64001", "pausar", m)
        conferir(m.vars["sys_ai"] == 0, "pausado numa partida")
        m.lua.execute("g_gameRules = nil")                           # a partida acabou e a missão foi descarregada
        m.zerar()
        m.relogio += 0.2
        m.lua.execute("Script.KillTimer(1)")                         # um script do jogo dá sinal na hora, sem silêncio longo
        conferir(m.vars["sys_ai"] == 1, "fim da partida com inimigos pausados: soltos no primeiro sinal, sem esperar")
        for i in range(12):                                          # máquina engasgada: muitas reativações seguidas
            m.zerar(); m.relogio += 3.0
            m.lua.execute("local t = System.GetFrameTime()")
        registro = texto(pasta, "registro_64001.txt")
        conferir(m.lua.eval("AdminPonte.reativacoes") >= 12 and registro.count("temporizador da ponte parado") <= 7, "reativações repetidas não enchem o registro")
        m = Motor(pasta, {"con_restricted": 1, "sv_port": 64090, "sys_AI": 1})
        m.tique()
        conferir(m.lua.eval("AdminPonte.pulsosInstalados") is None, "no jogo do jogador nenhum pulso é instalado")

        print("10. Emulador: servidor que não responde e pedidos inválidos")
        r = pedir_e_esperar(pasta, "64001", "soltar", None)
        conferir(r["pedido"]["ok"] and r["confirmado"] is False and 2900 <= r["ms"] <= 3600, "sem servidor: desiste em %.1f s e avisa que não houve resposta" % (r["ms"] / 1000.0))
        conferir(pedir(pasta, "64001", "apagar_tudo")["ok"] is False, "comando desconhecido é recusado")
        conferir(pedir(pasta, "", "pausar")["ok"] is False, "porta vazia é recusada")
        conferir(pedir(pasta, "64001; quit", "pausar")["ok"] is False, "porta com texto estranho é recusada")
        conferir(not any(n.endswith(".tmp") for n in os.listdir(pasta)), "não sobrou arquivo temporário")

        print("11. Readback remoto: consulta whitelisted sem escrever CVar")
        m = Motor(pasta, {"con_restricted": 0, "sv_port": 64002, "sys_AI": 1,
                          "g_cheats": 1, "g_godMode": 0, "ai_draw_goalpipe": 1})
        consulta = consultar_estado_e_esperar(pasta, "64002", ["g_cheats", "g_godMode", "ai_draw_goalpipe"], m)
        conferir(consulta["pedido"]["ok"] and consulta["estados"] == {"g_cheats": 1, "g_godmode": 0, "ai_draw_goalpipe": 1},
                 "CVar remotas retornam os valores atuais após o primeiro pulso")
        conferir(m.vars["sys_ai"] == 1 and not any("executou '" in linha for linha in m.log),
                 "consulta remota não executa nem altera nenhuma linha")
        fora = consultar_estado_e_esperar(pasta, "64002", ["g_anti_cheat_debug"], m)
        conferir(fora["pedido"]["ok"] is False, "CVar fora da whitelist de leitura é recusada")

        print("12. CVar não registrada fica desconhecida, não vira zero")
        m = Motor(pasta, {"con_restricted": 0, "sv_port": 64003, "sys_AI": 1})
        consulta = consultar_estado_e_esperar(pasta, "64003", ["g_cheats"], m)
        conferir(consulta["pedido"]["ok"] and consulta["estados"] == {"g_cheats": None},
                 "CVar ausente retorna estado desconhecido")
    finally:
        shutil.rmtree(os.path.dirname(pasta), ignore_errors=True)
    print("")
    print("RESULTADO: %s" % ("tudo certo" if not falhas else "%d FALHAS: %s" % (len(falhas), "; ".join(falhas))))
    return 1 if falhas else 0


if __name__ == "__main__":
    try:
        sys.stdout.reconfigure(encoding="utf-8")
    except Exception:
        pass
    sys.exit(main())
