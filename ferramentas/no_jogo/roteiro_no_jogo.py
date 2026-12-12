# -*- coding: utf-8 -*-
"""Teste do Console WarOne dentro do jogo de verdade, logado na conta 1.

Abre o jogo pelo arquivo de login do kit com um roteiro de teste, responde Sim ao aviso de aplicativo já aberto
(que o jogo mostra sempre que os servidores de partida estão na mesma máquina), acompanha o registro do console,
mede de fora como está a seta do Windows com o console aberto e fechado, e no fim fecha o jogo pela janela.
Durante o roteiro o jogo não recebe teclado nem mouse. Não mostra linha de comando nem o arquivo de login.
Uso: python roteiro_no_jogo.py --kit <kit legado>"""
import argparse, ctypes, ctypes.wintypes as w, io, os, re, subprocess, sys, time

# A pasta do kit vem de --kit, WARONE_KIT ou WARONE_LEGACY_KIT.
KIT = os.environ.get("WARONE_KIT") or os.environ.get("WARONE_LEGACY_KIT")
BIN = os.path.join(KIT, "Warface", "Bin32Release") if KIT else None
REGISTRO = os.path.join(BIN, "ConsoleWarOne", "registro.log") if BIN else None
ROTEIRO = ("esperar=1.5;foto;esperarjogo;esperar=45;"
           "abrir;aba=1;esperar=6;foto;"
           "aba=0;linha=ajuda;esperar=4;foto;"
           "aba=1;missoes;esperar=3;campo=Trocar a missão da sala|0|3;campo=Entregar arma|0|Fulano;campo=Entregar arma|1|mg07_gold01_shop;"
           "campo=Ver os prêmios e as chances|0|random_box_30;esperar=1;"
           "seta=escondida;andar=1,1;esperar=0.3;mouse=1010,330;esperar=0.4;foto;"
           "mouse=675,347;esperar=0.3;clique;esperar=0.8;digitar=colete;esperar=1.0;foto;"
           "mouse=1250,520;esperar=0.2;clique;esperar=0.4;mouse=560,205;esperar=0.3;clique;esperar=2.5;foto;"
           "mouse=1250,520;esperar=0.2;clique;esperar=0.4;mouse=900,400;esperar=0.2;rolar=-30;esperar=0.8;foto;"
           "aba=2;esperar=1;foto;aba=3;esperar=1;foto;"
           "seta=normal;fechar;esperar=6;foto")
ULTIMA_FOTO = 10

u = ctypes.windll.user32
PROC = ctypes.WINFUNCTYPE(ctypes.c_bool, w.HWND, w.LPARAM)


class CURSORINFO(ctypes.Structure):
    _fields_ = [("cbSize", w.DWORD), ("flags", w.DWORD), ("hCursor", w.HANDLE), ("pt", w.POINT)]


u.LoadCursorW.restype = w.HANDLE
u.LoadCursorW.argtypes = [w.HANDLE, ctypes.c_void_p]
PADRAO = {u.LoadCursorW(None, ctypes.c_void_p(n)): nome for nome, n in
          (("seta padrão", 32512), ("texto", 32513), ("mão", 32649), ("redimensionar", 32642), ("redimensionar", 32643),
           ("redimensionar", 32644), ("redimensionar", 32645), ("redimensionar", 32646), ("espera", 32514))}


def diz(texto):
    print("%s  %s" % (time.strftime("%H:%M:%S"), texto), flush=True)


def clientes():
    """Processos Game.exe que não são servidor de partida: [pid]."""
    saida = subprocess.run(["powershell", "-NoProfile", "-Command",
                            "$d = @(Get-CimInstance Win32_Process -Filter \"Name='DedicatedServer.exe'\" | ForEach-Object { $_.ProcessId });"
                            "Get-CimInstance Win32_Process -Filter \"Name='Game.exe'\" | Where-Object { $d -notcontains $_.ParentProcessId } | ForEach-Object { $_.ProcessId }"],
                           capture_output=True, text=True).stdout
    return [int(x) for x in saida.split() if x.strip().isdigit()]


def janelas_de(pid):
    achadas = []

    def topo(h, l):
        p = w.DWORD()
        u.GetWindowThreadProcessId(h, ctypes.byref(p))
        if p.value == pid and u.IsWindowVisible(h):
            titulo = ctypes.create_unicode_buffer(200)
            classe = ctypes.create_unicode_buffer(200)
            u.GetWindowTextW(h, titulo, 200)
            u.GetClassNameW(h, classe, 200)
            achadas.append((h, titulo.value, classe.value))
        return True

    u.EnumWindows(PROC(topo), 0)
    return achadas


def responder_sim(pid):
    for h, titulo, classe in janelas_de(pid):
        if classe == "#32770" and titulo == "Too many apps":
            botao = u.GetDlgItem(h, 6)          # IDYES
            if botao:
                u.SendMessageW(botao, 0x00F5, 0, 0)     # BM_CLICK
                return True
    return False


def janela_do_jogo(pid):
    for h, titulo, classe in janelas_de(pid):
        if classe != "#32770" and titulo.startswith("Warface"):
            return h
    return None


def seta_do_windows():
    ci = CURSORINFO()
    ci.cbSize = ctypes.sizeof(CURSORINFO)
    u.GetCursorInfo(ctypes.byref(ci))
    forma = PADRAO.get(ci.hCursor, "nenhuma" if not ci.hCursor else "própria do jogo")
    return ("à mostra" if ci.flags & 1 else "escondida"), forma


def ler_registro():
    try:
        return io.open(REGISTRO, encoding="utf-8", errors="replace").read()
    except OSError:
        return ""


def por_mouse(janela, x, y):
    ponto = w.POINT(x, y)
    u.ClientToScreen(janela, ctypes.byref(ponto))
    u.SetCursorPos(ponto.x, ponto.y)


def medir(janela, segundos, rotulo, x, y):
    """Põe o jogo na frente e o mouse em cima dele, e conta como a seta do Windows está."""
    u.ShowWindow(janela, 9)
    u.SetForegroundWindow(janela)
    time.sleep(0.4)
    por_mouse(janela, x, y)
    time.sleep(0.5)
    por_mouse(janela, x + 6, y + 4)         # um movimento de verdade, para o jogo receber o aviso de mouse
    vistos = {}
    fim = time.time() + segundos
    while time.time() < fim:
        estado, forma = seta_do_windows()
        na_frente = u.GetForegroundWindow() == janela
        vistos[(estado, forma, na_frente)] = vistos.get((estado, forma, na_frente), 0) + 1
        time.sleep(0.1)
    for (estado, forma, na_frente), n in sorted(vistos.items(), key=lambda v: -v[1]):
        diz("   %s: seta do Windows %s, forma %s, jogo %s (%d amostras)" % (
            rotulo, estado, forma, "na frente" if na_frente else "ATRÁS de outra janela (amostra não vale)", n))


def main():
    global KIT, BIN, REGISTRO
    parser = argparse.ArgumentParser(description="Executa o roteiro visual dentro do cliente legado V1.")
    parser.add_argument("--kit", default=KIT, help="raiz do kit legado (ou WARONE_LEGACY_KIT)")
    args = parser.parse_args()
    if not args.kit:
        parser.error("informe --kit ou defina WARONE_KIT/WARONE_LEGACY_KIT")
    KIT = args.kit
    BIN = os.path.join(KIT, "Warface", "Bin32Release")
    REGISTRO = os.path.join(BIN, "ConsoleWarOne", "registro.log")
    if clientes():
        diz("já há um jogo aberto: não abri outro")
        return 2
    if os.path.exists(REGISTRO):
        os.remove(REGISTRO)
    ambiente = dict(os.environ, WARONE_CONSOLE_TESTE=ROTEIRO)
    subprocess.Popen(["wscript.exe", "GameStart_UID1.vbs"], cwd=BIN, env=ambiente)
    diz("jogo pedido")

    pid, respondeu, inicio = None, False, time.time()
    while time.time() - inicio < 150:
        lista = clientes()
        if lista:
            pid = lista[0]
            if not respondeu and responder_sim(pid):
                respondeu = True
                diz("respondi Sim ao aviso de aplicativo já aberto")
            if "interface pronta" in ler_registro():
                break
        time.sleep(1)
    if not pid or "interface pronta" not in ler_registro():
        diz("o jogo não chegou a carregar o console em 2 minutos e meio")
        return 1
    diz("console carregado no jogo (processo %d)" % pid)

    janela, mediu_aberto, terminou = None, False, False
    inicio = time.time()
    while time.time() - inicio < 480:
        texto = ler_registro()
        janela = janela or janela_do_jogo(pid)
        if not clientes():
            diz("o jogo fechou antes do fim do roteiro")
            break
        if not mediu_aberto and "mouse: seta" in texto and janela:
            mediu_aberto = True
            medir(janela, 3.0, "console ABERTO", 700, 260)
        if ("foto %d gravada" % ULTIMA_FOTO) in texto:
            terminou = True
            time.sleep(1.0)
            if janela:
                medir(janela, 2.5, "console FECHADO", 800, 450)
            break
        time.sleep(0.4)

    texto = ler_registro()
    diz("linhas do registro sobre o mouse, o roteiro e erros:")
    for linha in texto.splitlines():
        if re.search(r"mouse:|roteiro:|dinput:|ERRO|motor:|interface pronta", linha):
            print("      " + linha[:210])

    if clientes():
        janela = janela or janela_do_jogo(pid)
        if janela:
            u.PostMessageW(janela, 0x0010, 0, 0)        # WM_CLOSE, como quem clica no X
            diz("pedi ao jogo para fechar pela janela")
        fim = time.time() + 100
        while time.time() < fim and clientes():
            time.sleep(2)
        diz("jogo fechado" if not clientes() else "o jogo NÃO fechou em 100 segundos; ficou aberto")
    return 0 if terminou else 1


if __name__ == "__main__":
    try:
        sys.stdout.reconfigure(encoding="utf-8")
    except Exception:
        pass
    sys.exit(main())
