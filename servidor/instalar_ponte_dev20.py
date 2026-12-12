# -*- coding: utf-8 -*-
"""Instala a ponte de comandos e leitura de estado no kit local Warface DEV20.

Sem argumentos, apenas mostra o plano. Para aplicar/remover:
    python servidor\\instalar_ponte_dev20.py --workspace <workspace> --aplicar
    python servidor\\instalar_ponte_dev20.py --workspace <workspace> --remover

A instalação muda uma string no bootstrap Lua 5.1 dentro de GameScriptsC_x64.pak,
redirecionando a chamada original de Tweaks.lua para um wrapper solto. O wrapper
carrega Tweaks.lua e depois admin_ponte.lua, sem substituir o bootstrap do jogo.
"""

import argparse
import base64
import hashlib
import io
import json
import os
import shutil
import sys
import tempfile
import time
import zipfile
from pathlib import Path

if hasattr(sys.stdout, "reconfigure"):
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
if hasattr(sys.stderr, "reconfigure"):
    sys.stderr.reconfigure(encoding="utf-8", errors="replace")


PAK_REL = Path("GameClient/Game/GameScriptsC_x64.pak")
CONFIG_REL = Path("XmppServer/Masterserver/config.json")
ADMIN_CMD_REL = Path("XmppServer/Masterserver/modules/admin_cmd.js")
ADMIN_PONTE_JS_REL = Path("XmppServer/Masterserver/scripts/admin_ponte.js")
ADMIN_PONTE_JS_BASELINE_SHA256 = "2139222DC6E32BF3E435D0A0BDB35EFCB5114A1C7EBC3A7A460861DCF68F3A40"
GAME_SCRIPTS_REL = Path("GameClient/Game/Scripts")
GAME_PONTE_REL = GAME_SCRIPTS_REL / "admin_ponte.lua"
GAME_WRAPPER_REL = GAME_SCRIPTS_REL / "WarOneTweaks.lua"
GAME_REQUESTS_REL = GAME_SCRIPTS_REL / "admin_ponte"
SOURCE_LUA_REL = Path("servidor/jogo/Scripts/admin_ponte.lua")
SOURCE_WRAPPER_REL = Path("servidor/jogo/Scripts/WarOneTweaks.lua")

MAIN_ENTRY = "scripts/main.lua"
PAK_HEADER = b"\x1bLuaQ\x00\x01\x04\x08\x04\x04\x00"
MAIN_TWEAKS = b"scripts/Tweaks.lua"
MAIN_WRAPPER = b"scripts/WarOneTweaks.lua"

HELP_REPLACEMENTS = (
    (
        'pausar: "Bloqueado: falta ponte Lua validada no servidor de partida"',
        'pausar: "Pausa os inimigos da partida. Requer a ponte Lua carregada no dedicado"',
    ),
    (
        'soltar: "Bloqueado: falta ponte Lua validada no servidor de partida"',
        'soltar: "Retoma a IA da partida. Requer a ponte Lua carregada no dedicado"',
    ),
    (
        '[Sem confirmação] O dedicado não respondeu à ponte em 3 s. Instale admin_ponte.lua e carregue-o pelo main.lua do servidor de partida.',
        '[Sem confirmação] O dedicado não respondeu em 3 s. Confira o registro do servidor de partida.',
    ),
)

CHANCES_HANDLER_START = "function handlerCommandChances(stanza, profileObject) {"
CHANCES_HANDLER_END = "\nfunction criarStanzaNativa("
CHANCES_HANDLER_MARKER = "// WarOne chances tokenized-query errors v3."
CHANCES_HANDLER_V3 = r'''function handlerCommandChances(stanza, profileObject) {
    // WarOne chances tokenized-query errors v3.
    var partes = argumentos(stanza).split(/\s+/).filter(Boolean);
    var tokenConsulta = null;
    var posicaoToken = -1;
    var posicoesToken = [];
    partes.forEach(function (parte, indice) {
        if (/^w1id=/i.test(parte)) posicoesToken.push(indice);
    });
    if (posicoesToken.length > 1) {
        CommandResult(stanza, "[Não executado] Informe apenas um ID de consulta w1id");
        return;
    }
    if (posicoesToken.length === 1) {
        posicaoToken = posicoesToken[0];
        var tokenInformado = /^w1id=(.*)$/i.exec(partes[posicaoToken]);
        if (!tokenInformado || !/^[A-Za-z0-9_-]{1,64}$/.test(tokenInformado[1])) {
            CommandResult(stanza, "[Não executado] ID de consulta inválido");
            return;
        }
        tokenConsulta = tokenInformado[1];
        partes.splice(posicaoToken, 1);
    }
    function responderConsultaChances(resultado) {
        CommandResult(stanza, String(resultado || "") + (tokenConsulta ? " [w1id=" + tokenConsulta + "]" : ""));
    }

    if (tokenConsulta && posicaoToken !== partes.length) {
        responderConsultaChances("[Não executado] Use /remote chances caixa w1id=ID");
        return;
    }
    var acao = String(partes[0] || "").toLowerCase();
    var nomeCaixa = (acao === "aplicar" || acao === "restaurar") ? partes[1] : partes[0];
    if (tokenConsulta && (acao === "aplicar" || acao === "restaurar")) {
        responderConsultaChances("[Não executado] ID de consulta só é aceito ao consultar chances");
        return;
    }
    if (!nomeCaixa) {
        responderConsultaChances("[Não executado] Informe a caixa. Use /remote premios texto para pesquisar");
        return;
    }
    if (acao !== "aplicar" && acao !== "restaurar" && partes.length !== 1) {
        responderConsultaChances("[Não executado] Uso: /remote chances caixa [w1id=ID]");
        return;
    }
    var caixa;
    try {
        caixa = caixaPorNome(nomeCaixa);
    } catch (erroCaixa) {
        responderConsultaChances("[Não executado] Não foi possível validar a caixa: " + String(erroCaixa.message || erroCaixa).slice(0, 120));
        return;
    }
    if (!caixa) {
        responderConsultaChances("[Não executado] Caixa não encontrada: " + nomeCaixa);
        return;
    }

    if (acao === "restaurar") {
        try {
            var restaurou = scriptWarbox.restaurarChancesConsole(caixa.name);
            CommandResult(stanza, restaurou ? "[Executado] Chances de " + caixa.name + " restauradas às regras do servidor" : "[Executado] " + caixa.name + " já usa as regras do servidor");
        } catch (erroRestauro) {
            CommandResult(stanza, "[Não executado] Não foi possível restaurar: " + String(erroRestauro.message || erroRestauro).slice(0, 120));
        }
        return;
    }

    if (acao === "aplicar") {
        var grupoIndex = Number(partes[2]);
        var csv = String(partes[3] || "");
        var pesos = csv.split(",").map(function (valor) { return /^\d+$/.test(valor) ? Number(valor) : NaN; });
        var garantia = partes[4] == null ? null : Number(partes[4]);
        if (!Number.isInteger(grupoIndex) || grupoIndex < 0 || grupoIndex >= caixa.randomInfo.length) {
            CommandResult(stanza, "[Não executado] Grupo inválido para " + caixa.name);
            return;
        }
        var erro = scriptWarbox.aplicarChancesConsole(caixa.name, grupoIndex, caixa.randomInfo[grupoIndex], pesos, garantia, profileObject.nick);
        if (erro) {
            CommandResult(stanza, "[Não executado] " + erro);
            return;
        }
        CommandResult(stanza, "[Executado] Chances de " + caixa.name + " ajustadas; valem nas próximas aberturas");
        return;
    }

    try {
        var config = scriptWarbox.lerConfig();
        var ajuste = scriptWarbox.ajusteConsoleDaCaixa(caixa.name, config);
        var quantidade = caixa.randomInfo.reduce(function (soma, grupo) { return soma + grupo.items.length; }, 0);
        var prefixoToken = tokenConsulta ? tokenConsulta + "|" : "";
        var linhas = [["info", caixa.name, quantidade, ajuste ? String(ajuste.por || "") : "", ajuste ? String(ajuste.em || "") : ""].join("|")];

        caixa.randomInfo.forEach(function (grupo, g) {
            var estado = grupoWarbox(config, caixa, g);
            var pesosAtuais = pesosApresentacao(estado.pesos);
            grupo.items.forEach(function (item, posicao) {
                var garantiaOriginal = estado.premio && estado.premio.indice === posicao ? Number(estado.premio.limite) || 0 : 0;
                var garantiaAtual = estado.premio && estado.premio.indice === posicao ? Number(estado.garantiaAtual) || 0 : 0;
                var nome = String(item.name || "").replace(/\|/g, "/");
                var forma = formaDoPremio(item);
                var pesoOriginal = Math.round(Number(item.weight) || 0);
                var pesoAtual = pesosAtuais[posicao] || 0;
                var rotulo = String(nomeLocalizado(item.name) || nome).replace(/\|/g, "/").slice(0, 60);
                linhas.push(["p", g, posicao, nome, forma, pesoOriginal, pesoAtual, garantiaOriginal, garantiaAtual, rotulo].join("|"));
            });
        });

        responderConsultaChances("[Executado] Chances de " + caixa.name + ": " + quantidade + " prêmios");
        linhas.forEach(function (linha) { linhaAvulsa(stanza, "chances", prefixoToken + linha); });
    } catch (erroConsulta) {
        responderConsultaChances("[Não executado] Não foi possível consultar as chances: " + String(erroConsulta.message || erroConsulta).slice(0, 120));
    }
}'''

ESTADO_REMOTO_MARKER = "// WarOne dedicated CVar readback v1."
ESTADO_REMOTO_HANDLER = r'''// WarOne dedicated CVar readback v1.
function handlerCommandEstadoRemoto(stanza, profileObject) {
    var args = String(stanza.children[0].children[0].attrs.args || "").trim();
    var nomes = args ? args.split(/[\s,]+/).filter(Boolean) : scriptAdminPonte.cvarsDisponiveis();
    var sala = profileObject && profileObject.room_object;
    if (!sala) return CommandResult(stanza, "[Não executado] Você não está em uma sala");
    if (!sala.dedicatedServerJid) return CommandResult(stanza, "[Não executado] A partida não tem um servidor dedicado atribuído");

    var servidor = global.dedicatedServersObject && global.dedicatedServersObject[sala.dedicatedServerJid];
    if (!servidor) return CommandResult(stanza, "[Não executado] O servidor dedicado da sala não está registrado");

    var pedido = scriptAdminPonte.consultar(servidor.port, nomes);
    if (!pedido.ok) return CommandResult(stanza, "[Não executado] " + pedido.erro);

    scriptAdminPonte.esperarConsulta(pedido, function (estados) {
        if (!estados) return CommandResult(stanza, "[Sem resposta] O dedicado não devolveu o estado das opções");
        var valores = pedido.consultas.map(function (nome) {
            var chave = String(nome).toLowerCase();
            var valor = Object.prototype.hasOwnProperty.call(estados, chave) ? estados[chave] : null;
            return chave + "=" + (valor == null ? "?" : String(valor));
        });
        CommandResult(stanza, "[Estado] " + valores.join(";"));
    });
}'''
ESTADO_REMOTO_CASE = r'''        case "estado":
            return comandoProtegido(stanza, command, function () { handlerCommandEstadoRemoto(stanza, profileObject); });'''
ESTADO_REMOTO_HELP = '        estado: "Consulta o estado real dos toggles remotos: /remote estado g_cheats,ai_systemupdate",'

PATH_FALLBACK_OLD = (
    '    // .../IgEmulator/Masterserver/scripts -> .../Warface/Game/Scripts/admin_ponte\n'
    '    return path.resolve(__dirname, "..", "..", "..", "Warface", "Game", "Scripts", "admin_ponte");'
)
PATH_FALLBACK_NEW = (
    '    // Tenta o caminho DEV20 do workspace e mantém o fallback do kit legado.\n'
    '    var raiz = path.resolve(__dirname, "..", "..", "..");\n'
    '    var dev20 = path.join(raiz, "GameClient", "Game", "Scripts", "admin_ponte");\n'
    '    if (fs.existsSync(dev20)) return dev20;\n'
    '    return path.join(raiz, "Warface", "Game", "Scripts", "admin_ponte");'
)


class BridgeInstallError(RuntimeError):
    pass


def sha256_bytes(data):
    return hashlib.sha256(data).hexdigest().upper()


def read_bytes(path):
    return path.read_bytes() if path.exists() else None


def atomic_write(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    fd, temp_name = tempfile.mkstemp(prefix=path.name + ".warone-", suffix=".tmp", dir=str(path.parent))
    try:
        with os.fdopen(fd, "wb") as out:
            out.write(data)
            out.flush()
            os.fsync(out.fileno())
        os.replace(temp_name, str(path))
    except Exception:
        try:
            os.unlink(temp_name)
        except OSError:
            pass
        raise


def patch_lua_main(chunk):
    if not chunk.startswith(PAK_HEADER):
        raise BridgeInstallError("scripts/main.lua não tem o cabeçalho Lua 5.1 x64 esperado.")
    tag = b"\x04"
    old = tag + len(MAIN_TWEAKS + b"\0").to_bytes(8, "little") + MAIN_TWEAKS + b"\0"
    new = tag + len(MAIN_WRAPPER + b"\0").to_bytes(8, "little") + MAIN_WRAPPER + b"\0"
    if chunk.count(old) == 1:
        patched = chunk.replace(old, new, 1)
    elif chunk.count(new) == 1:
        return chunk
    else:
        raise BridgeInstallError("A constante scripts/Tweaks.lua no bootstrap não é única ou não corresponde à build.")
    if patched.count(new) != 1 or patched.count(old) != 0:
        raise BridgeInstallError("A validação da constante no bootstrap falhou.")
    return patched


def patch_pak(data):
    try:
        with zipfile.ZipFile(io.BytesIO(data), "r") as zin:
            names = zin.namelist()
            matches = [name for name in names if name.lower() == MAIN_ENTRY.lower()]
            if len(matches) != 1:
                raise BridgeInstallError("O PAK não contém exatamente um scripts/main.lua.")
            main_name = matches[0]
            main_chunk = patch_lua_main(zin.read(main_name))
            output_file = io.BytesIO()
            with zipfile.ZipFile(output_file, "w", allowZip64=True) as zout:
                zout.comment = zin.comment
                for info in zin.infolist():
                    payload = main_chunk if info.filename == main_name else zin.read(info.filename)
                    zout.writestr(info, payload)
            output_file.seek(0)
            patched_pak = output_file.read()
            output_file.close()
    except zipfile.BadZipFile as exc:
        raise BridgeInstallError("GameScriptsC_x64.pak não é um ZIP válido.") from exc

    with zipfile.ZipFile(__import__("io").BytesIO(patched_pak), "r") as check:
        if check.testzip() is not None:
            raise BridgeInstallError("CRC inválido após regravar o PAK.")
        if check.namelist() != names:
            raise BridgeInstallError("A lista de entradas mudou ao regravar o PAK.")
        if check.read(main_name) != main_chunk:
            raise BridgeInstallError("A validação do bootstrap no PAK falhou.")
    return patched_pak


def patch_admin_cmd(data):
    text = data.decode("utf-8-sig")
    changed = False
    for old, new in HELP_REPLACEMENTS:
        if old in text:
            text = text.replace(old, new, 1)
            changed = True
        elif new in text:
            continue
        else:
            raise BridgeInstallError("O admin_cmd.js não corresponde às descrições esperadas do DEV20.")

    newline = "\r\n" if "\r\n" in text else "\n"
    normalized = text.replace("\r\n", "\n")
    start = normalized.find(CHANCES_HANDLER_START)
    end = normalized.find(CHANCES_HANDLER_END, start + len(CHANCES_HANDLER_START)) if start >= 0 else -1
    if start < 0 or end < 0 or normalized.find(CHANCES_HANDLER_START, start + 1) >= 0:
        raise BridgeInstallError("O handler chances de admin_cmd.js não é único ou está ausente.")
    handler = normalized[start:end].rstrip("\n")
    if CHANCES_HANDLER_MARKER not in handler:
        if "var quantidade = caixa.randomInfo.reduce" not in handler or 'linhaAvulsa(stanza, "chances"' not in handler:
            raise BridgeInstallError("O handler chances de admin_cmd.js diverge da versão DEV20 esperada.")
        normalized = normalized[:start] + CHANCES_HANDLER_V3 + normalized[end:]
        changed = True

    if ESTADO_REMOTO_MARKER not in normalized:
        ancora_funcao = "function handlerCommandPausarSoltar(stanza, profileObject, nome) {"
        ancora_case = '        case "pausar":'
        ancora_help = '        help: "Lista os comandos administrativos disponíveis",'
        for ancora, rotulo in ((ancora_funcao, "função de estado"), (ancora_case, "rota de estado"), (ancora_help, "ajuda de estado")):
            if normalized.count(ancora) != 1:
                raise BridgeInstallError("A âncora da %s em admin_cmd.js não é única." % rotulo)
        normalized = normalized.replace(ancora_funcao, ESTADO_REMOTO_HANDLER + "\n\n" + ancora_funcao, 1)
        normalized = normalized.replace(ancora_case, ESTADO_REMOTO_CASE + "\n" + ancora_case, 1)
        normalized = normalized.replace(ancora_help, ancora_help + "\n" + ESTADO_REMOTO_HELP, 1)
        changed = True
    elif ('case "estado":' not in normalized or
          "handlerCommandEstadoRemoto" not in normalized or
          'estado: "Consulta o estado real dos toggles remotos:' not in normalized):
        raise BridgeInstallError("A rota de estado remoto em admin_cmd.js está incompleta.")

    text = normalized.replace("\n", "\r\n") if newline == "\r\n" else normalized
    return text.encode("utf-8-sig" if data.startswith(b"\xef\xbb\xbf") else "utf-8"), changed


def patch_admin_ponte_js(data, source_data):
    atual = data.decode("utf-8-sig")
    fonte = source_data.decode("utf-8-sig")
    fonte_lf = fonte.replace("\r\n", "\n")
    if "exports.consultar = function (porta, nomes)" in atual:
        atual_lf = atual.replace("\r\n", "\n")
        if atual_lf != fonte_lf:
            raise BridgeInstallError("admin_ponte.js ativo já tem readback, mas diverge do fonte; preservei a edição local.")
        return data
    if sha256_bytes(data) != ADMIN_PONTE_JS_BASELINE_SHA256:
        raise BridgeInstallError("admin_ponte.js ativo diverge do baseline conhecido; preservei a edição local.")
    newline = "\r\n" if "\r\n" in atual else "\n"
    instalado = fonte_lf.replace("\n", newline)
    return instalado.encode("utf-8-sig" if data.startswith(b"\xef\xbb\xbf") else "utf-8")


def process_snapshot(workspace):
    import subprocess
    game_root = str((workspace / "GameClient").resolve())
    game_root_b64 = base64.b64encode(game_root.encode("utf-8")).decode("ascii")
    command = (
        "$r=[System.Text.Encoding]::UTF8.GetString([Convert]::FromBase64String('" + game_root_b64 + "')); "
        "$prefix=$r.TrimEnd('\\')+'\\'; "
        "$p=Get-CimInstance Win32_Process -Filter \"Name='Game.exe' OR Name='DedicatedServer.exe'\" "
        "-ErrorAction SilentlyContinue | Where-Object { $_.ExecutablePath -and $_.ExecutablePath.StartsWith($prefix,[System.StringComparison]::OrdinalIgnoreCase) } "
        "| Select-Object ProcessId,Name,ExecutablePath | ConvertTo-Json -Compress"
    )
    result = subprocess.run(
        ["powershell.exe", "-NoProfile", "-NonInteractive", "-Command", command],
        check=False, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True,
    )
    if result.returncode != 0:
        raise BridgeInstallError("Não consegui verificar Game.exe/DedicatedServer.exe antes da instalação.")
    if not result.stdout.strip():
        return []
    data = json.loads(result.stdout)
    return data if isinstance(data, list) else [data]


def install(workspace, project, verbose=False):
    running = process_snapshot(workspace)
    source_lua = project / SOURCE_LUA_REL
    source_wrapper = project / SOURCE_WRAPPER_REL
    source_bridge_js = project / "servidor" / "emulador" / "scripts" / "admin_ponte.js"
    targets = [
        workspace / PAK_REL,
        workspace / CONFIG_REL,
        workspace / ADMIN_CMD_REL,
        workspace / ADMIN_PONTE_JS_REL,
        workspace / GAME_PONTE_REL,
        workspace / GAME_WRAPPER_REL,
    ]
    for target in targets:
        if not target.is_file() and target not in targets[-2:]:
            raise BridgeInstallError("Arquivo obrigatório ausente: " + str(target))
    if not source_lua.is_file() or not source_wrapper.is_file() or not source_bridge_js.is_file():
        raise BridgeInstallError("Faltam os fontes admin_ponte.lua, admin_ponte.js ou WarOneTweaks.lua no projeto.")

    pak_path = workspace / PAK_REL
    config_path = workspace / CONFIG_REL
    cmd_path = workspace / ADMIN_CMD_REL
    bridge_js_path = workspace / ADMIN_PONTE_JS_REL
    script_dir = workspace / GAME_SCRIPTS_REL
    bridge_dir = workspace / GAME_REQUESTS_REL
    files = {
        pak_path: patch_pak(pak_path.read_bytes()),
        cmd_path: patch_admin_cmd(cmd_path.read_bytes())[0],
        bridge_js_path: patch_admin_ponte_js(bridge_js_path.read_bytes(), source_bridge_js.read_bytes()),
        workspace / GAME_PONTE_REL: source_lua.read_bytes(),
        workspace / GAME_WRAPPER_REL: source_wrapper.read_bytes(),
    }
    try:
        config = json.loads(config_path.read_text(encoding="utf-8-sig"))
    except (UnicodeError, json.JSONDecodeError) as exc:
        raise BridgeInstallError("config.json do Masterserver não é JSON UTF-8 válido.") from exc
    bridge_config = config.setdefault("admin_ponte", {})
    if not isinstance(bridge_config, dict):
        raise BridgeInstallError("admin_ponte em config.json não é um objeto JSON.")
    bridge_config["pasta"] = str(bridge_dir.resolve())
    files[config_path] = (json.dumps(config, ensure_ascii=False, indent=4) + "\n").encode("utf-8")

    stamp = time.strftime("%Y%m%d-%H%M%S")
    backup_root = workspace / "_backups" / ("warone-dev20-admin-ponte-" + stamp)
    if backup_root.exists():
        raise BridgeInstallError("A pasta de backup já existe: " + str(backup_root))
    if verbose:
        print("Plano DEV20:")
        for target, payload in files.items():
            print("  " + str(target) + " (" + str(len(payload)) + " bytes)")
        print("  pedidos Lua: " + str(bridge_dir))
        print("  backup: " + str(backup_root))
    return files, backup_root, script_dir, bridge_dir, running


def apply(workspace, project, verbose=False):
    files, backup_root, script_dir, bridge_dir, running = install(workspace, project, verbose)
    games = [p for p in running if p.get("Name", "").lower() == "game.exe"]
    dedicados = [p for p in running if p.get("Name", "").lower() == "dedicatedserver.exe"]
    if games:
        raise BridgeInstallError("Feche o Game.exe antes de aplicar a ponte.")
    if dedicados:
        pids = ", ".join(str(p.get("ProcessId")) for p in dedicados)
        raise BridgeInstallError("GameScriptsC_x64.pak está aberto por DedicatedServer.exe (PID " + pids + "). Encerre ou reinicie esses dedicados antes da instalação; nenhum arquivo foi alterado.")
    backup_root.mkdir(parents=True, exist_ok=False)
    backups = {}
    installed = {}
    for target, payload in files.items():
        rel = target.relative_to(workspace).as_posix()
        original = read_bytes(target)
        backup_file = None
        if original is not None:
            backup_file = backup_root / "originals" / Path(rel)
            backup_file.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(str(target), str(backup_file))
        backups[rel] = {
            "existed": original is not None,
            "backup": backup_file.relative_to(backup_root).as_posix() if backup_file else None,
            "sha256_before": sha256_bytes(original) if original is not None else None,
            "sha256_installed": sha256_bytes(payload),
        }
    created_dirs = []
    for directory in (script_dir, bridge_dir):
        if not directory.exists():
            directory.mkdir(parents=True, exist_ok=True)
            created_dirs.append(directory.relative_to(workspace).as_posix())
    manifest = {
        "format": 1,
        "status": "prepared",
        "workspace": str(workspace),
        "created_dirs": created_dirs,
        "files": backups,
    }
    manifest_path = backup_root / "manifest.json"
    atomic_write(manifest_path, (json.dumps(manifest, ensure_ascii=False, indent=2) + "\n").encode("utf-8"))
    changed = []
    try:
        for target, payload in files.items():
            atomic_write(target, payload)
            changed.append(target)
        manifest["status"] = "applied"
        atomic_write(manifest_path, (json.dumps(manifest, ensure_ascii=False, indent=2) + "\n").encode("utf-8"))
    except Exception:
        for target in reversed(changed):
            rel = target.relative_to(workspace).as_posix()
            item = backups[rel]
            if item["existed"]:
                atomic_write(target, (backup_root / item["backup"]).read_bytes())
            else:
                try:
                    target.unlink()
                except OSError:
                    pass
        for rel in reversed(created_dirs):
            try:
                (workspace / Path(rel)).rmdir()
            except OSError:
                pass
        manifest["status"] = "rolled_back"
        atomic_write(manifest_path, (json.dumps(manifest, ensure_ascii=False, indent=2) + "\n").encode("utf-8"))
        raise
    print("Ponte Lua DEV20 instalada.")
    print("Bootstrap: scripts/main.lua passa pelo wrapper WarOneTweaks.lua.")
    print("Pasta de pedidos: " + str(bridge_dir))
    print("Backup reversível: " + str(backup_root))
    if running:
        print("DedicatedServer ativos não foram reiniciados; precisam reiniciar para carregar o Lua.")
    else:
        print("Nenhum DedicatedServer ativo no momento da instalação.")
    return 0


def remove(workspace, backup_root):
    manifest_path = backup_root / "manifest.json"
    if not manifest_path.is_file():
        raise BridgeInstallError("Manifesto da instalação não encontrado: " + str(manifest_path))
    manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    if manifest.get("status") != "applied":
        raise BridgeInstallError("O manifesto não está em estado aplicado; nenhum arquivo foi removido.")
    if Path(manifest.get("workspace", "")).resolve() != workspace:
        raise BridgeInstallError("O backup pertence a outro workspace.")
    running = process_snapshot(workspace)
    if running:
        raise BridgeInstallError("Feche o Game.exe e os DedicatedServer.exe deste workspace antes de remover a ponte.")
    for rel, item in manifest["files"].items():
        target = workspace / Path(rel)
        atual = read_bytes(target)
        if atual is None or sha256_bytes(atual) != item["sha256_installed"]:
            raise BridgeInstallError("Arquivo alterado após a instalação; preservei o estado atual: " + str(target))
    for rel, item in manifest["files"].items():
        target = workspace / Path(rel)
        if item["existed"]:
            original = backup_root / Path(item["backup"])
            atomic_write(target, original.read_bytes())
        else:
            target.unlink()
    for rel in reversed(manifest.get("created_dirs", [])):
        directory = workspace / Path(rel)
        try:
            directory.rmdir()
        except OSError:
            pass
    print("Ponte Lua DEV20 removida; GameScriptsC_x64.pak e arquivos anteriores foram restaurados.")
    return 0


def main():
    parser = argparse.ArgumentParser(description="Instala ou remove a ponte Lua do Warface DEV20.")
    repo = Path(__file__).resolve().parents[1]
    configurado = os.environ.get("WARONE_DEV20_WORKSPACE")
    padrao = Path(configurado).expanduser() if configurado else None
    if padrao is None:
        padrao = next((p for p in (repo, repo.parent)
                       if (p / "GameClient" / "Bin64" / "Game.exe").is_file()
                       and (p / "XmppServer" / "Masterserver").is_dir()), None)
    parser.add_argument("--workspace", type=Path, default=padrao,
                        help="raiz que contém GameClient e XmppServer (ou WARONE_DEV20_WORKSPACE)")
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--aplicar", action="store_true", help="aplica com backup reversível")
    mode.add_argument("--remover", action="store_true", help="restaura um backup anterior")
    parser.add_argument("--backup", type=Path, help="backup específico para --remover")
    parser.add_argument("--verbose", action="store_true", help="mostra o plano de arquivos")
    args = parser.parse_args()
    if args.workspace is None:
        parser.error("informe --workspace ou defina WARONE_DEV20_WORKSPACE")
    workspace = args.workspace.resolve()
    project = repo
    try:
        if not workspace.is_dir():
            raise BridgeInstallError("Workspace não encontrado: " + str(workspace))
        if args.remover:
            backup_root = args.backup.resolve() if args.backup else None
            if backup_root is None:
                candidates = sorted((workspace / "_backups").glob("warone-dev20-admin-ponte-*"))
                if not candidates:
                    raise BridgeInstallError("Nenhum backup da ponte foi encontrado.")
                backup_root = candidates[-1]
            return remove(workspace, backup_root)
        if args.aplicar:
            return apply(workspace, project, args.verbose)
        files, backup_root, script_dir, bridge_dir, running = install(workspace, project, True)
        print("SIMULAÇÃO: nenhum arquivo foi alterado.")
        if running:
            print("Processos com arquivos do jogo abertos: " + ", ".join(
                p.get("Name", "processo") + " PID " + str(p.get("ProcessId")) for p in running
            ))
        print("Aplique com --aplicar depois de fechar o Game.exe e todos os dedicados que mantêm o PAK aberto.")
        return 0
    except (BridgeInstallError, OSError, zipfile.BadZipFile) as exc:
        print("ERRO: " + str(exc), file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
