#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Gera o inventário de comandos e CVars do Warface DEV20 a partir dos arquivos locais."""

from __future__ import annotations

import argparse
import hashlib
import json
import logging
import os
import re
import sys
from datetime import date
from pathlib import Path
from zipfile import BadZipFile, ZipFile


VERSAO = "1.22400.5519.45100"


def workspace_padrao(repo: Path):
    configurado = os.environ.get("WARONE_DEV20_WORKSPACE")
    if configurado:
        return Path(configurado).expanduser()
    for candidato in (repo, repo.parent):
        if (candidato / "GameClient" / "Bin64" / "Game.exe").is_file() and (
            candidato / "XmppServer" / "Masterserver"
        ).is_dir():
            return candidato
    return None
PAK_CVARS = (
    "scripts/network/cvars.txt",
    "scripts/network/client_cvars.txt",
    "scripts/network/release_client_cvars.txt",
    "scripts/network/server_cvars.txt",
)
ALIASES_ADMIN = {
    "ajuda": "help",
    "itens": "item",
    "caixa": "caixas",
    "premio": "premios",
    "procurarconquista": "findachievements",
}
LIMITES_ADMIN = {
    "help": "Sem argumento lista os comandos e descrições atuais; `help nome` detalha uma entrada.",
    "item": "Pesquisa nome interno, nome localizado ou tipo; retorna até 8 resultados e pede refinamento se houver mais.",
    "giveitem": "Formas: `d` oferta permanente com desgaste, `e` duração em h/d/m, `q` quantidade, `u` item-meta/caixa. Quantidade de caixa/pacote: 1 a 100; `u` usa valor 0.",
    "caixas": "Sem apelido usa o perfil admin. Mostra até 50 fichas com contagem positiva e prêmio mapeado.",
    "premios": "Nome interno exato ou busca; lista até 8 sugestões de caixas quando a busca é parcial.",
    "chances": "Consulta, aplica ou restaura ajustes. Grupo é índice zero-based; pesos inteiros entre 0 e 10.000.000, quantidade igual ao número de prêmios e soma maior que zero. Garantia opcional de 0 a 100.000.",
    "findachievements": "Pesquisa por nome ou ID e devolve até 12 resultados.",
    "giveachievement": "ID precisa ser inteiro não negativo presente nos recursos DEV20; aplica progresso completo e salva o perfil.",
    "online": "Retorna apenas a contagem de perfis conectados, não a lista de apelidos.",
    "kick": "Busca o apelido exato no Mongo e envia `xmpp_kick`; a resposta é escrita antes de confirmar a desconexão.",
    "ban": "Busca o apelido exato, grava expiração em 315.360.000 segundos (10 anos), `cause: 20`, e solicita kick.",
    "king": "Exige sala atual; define o perfil admin como líder e incrementa a revisão. O handler não verifica o estado da partida.",
    "observer": "Reutiliza `gameroom_set_observer`; exige admin líder, sala tipo 2 ou 4, partida parada e alvo ativo na mesma sala.",
    "funmap": "Sem argumento lista PvE; aceita índice zero-based ou UID. Troca só em sala tipo 1/2/4, admin líder e não pronto, partida parada e missão disponível.",
    "screen": "Exige sala e dedicado atribuído; escala opcional positiva, padrão 800x600. Envia pedido `remote_screenshot`; não há handler de retorno/armazenamento da imagem no código auditado.",
    "test1": "Tenta enviar `rg01_shop` e `rg01_zsd01_shop` ao perfil admin. Responde antes da notificação; o código auditado não confirma persistência do perfil.",
    "tu": "Exige sala; define o status do admin como não pronto e incrementa revisão. Argumentos são ignorados; não valida liderança ou estado da partida.",
    "pausar": "Envia `sys_AI 0` pela ponte Lua carregada no dedicado; exige sala e dedicado registrado. Aguarda confirmação de arquivo por até 3 s.",
    "soltar": "Envia `sys_AI 1` pela ponte Lua carregada no dedicado; exige sala e dedicado registrado. Aguarda confirmação de arquivo por até 3 s. A Lua também libera IA quando muda a missão.",
    "estado": "Consulta apenas as oito CVars whitelisted no dedicado da sala pela ponte Lua; não altera valores. Sem sala, dedicado ou CVar registrada, o estado continua desconhecido.",
}
OBSERVADOS_RUNTIME = [
    ("cl_hack_sway", "CVar", "0", "Valor observado em captura de runtime; não é default universal"),
    ("g_hack_magnet_offset", "CVar", "10", "Valor observado em captura de runtime; não é default universal"),
    ("dumpSMHelpersInfo", "Comando", "n/a", "Nome observado em captura de runtime; efeito não documentado"),
    ("es_helpers", "CVar", "0", "Valor observado em captura de runtime; efeito não documentado"),
    ("p_draw_helpers", "CVar", "0", "Valor observado em captura de runtime; efeito não documentado"),
    ("p_draw_helpers_num", "CVar", "0", "Valor observado em captura de runtime; efeito não documentado"),
    ("p_draw_helpers_opacity", "CVar", "0", "Valor observado em captura de runtime; efeito não documentado"),
    ("r_BeamHelpers", "CVar", "0", "Nome observado em captura; grafia e registro runtime precisam de confirmação"),
    ("theme_help_mode", "CVar", "0", "Valor observado em captura de runtime; efeito não documentado"),
    ("ui_weapon_helpers", "CVar", "0", "Valor observado em captura de runtime; efeito não documentado"),
    ("validateHelpers", "Comando", "n/a", "Nome observado em captura de runtime; efeito não documentado"),
    ("g_position_hack_test", "Comando", "n/a", "Nome observado em captura de runtime; efeito não documentado"),
    ("hack_hit_actor", "Comando", "n/a", "Nome observado em captura de runtime; sintaxe não documentada"),
    ("hack_pos_dir_clear", "Comando", "n/a", "Nome observado em captura de runtime; efeito não documentado"),
    ("hack_pos_dir_save", "Comando", "n/a", "Nome observado em captura de runtime; efeito não documentado"),
]


def ler_pak(pak: Path) -> dict[str, list[str]]:
    if not pak.is_file():
        raise FileNotFoundError(pak)
    with ZipFile(pak) as arquivo:
        resultado: dict[str, list[str]] = {}
        for membro in PAK_CVARS:
            conteudo = arquivo.read(membro).decode("utf-8-sig", errors="replace")
            nomes: list[str] = []
            for linha in conteudo.splitlines():
                texto = linha.strip()
                if not texto or texto.startswith(("#", ";", "//")):
                    continue
                nome = texto.split("=", 1)[0].strip()
                if nome and nome not in nomes:
                    nomes.append(nome)
            resultado[membro] = sorted(nomes, key=str.casefold)
        return resultado


def ler_testmode(pak: Path) -> dict[str, list[str]]:
    nomes = ("config/testmode.cfg", "config/testmodehud20.cfg", "config/testmodepvp.cfg", "config/testmodever1.cfg")
    comandos: dict[str, list[str]] = {}
    with ZipFile(pak) as arquivo:
        for membro in nomes:
            if membro not in arquivo.namelist():
                continue
            texto = arquivo.read(membro).decode("utf-8-sig", errors="replace")
            linhas = []
            for linha in texto.splitlines():
                valor = linha.strip()
                minusculo = valor.casefold()
                if any(chave in minusculo for chave in ("cl_ds_command", "cl_background_server_command")):
                    linhas.append(valor)
            comandos[membro] = linhas
    return comandos


def ler_painel(caminho: Path) -> list[tuple[str, str, str, str, str]]:
    grupo = "Geral"
    controles = []
    for numero, linha in enumerate(caminho.read_text(encoding="utf-8-sig").splitlines(), 1):
        texto = linha.strip()
        if not texto or texto.startswith("#"):
            continue
        if texto.startswith("[") and texto.endswith("]"):
            grupo = texto[1:-1].strip()
            continue
        partes = [parte.strip() for parte in texto.split("|", 3)]
        tipo = partes[0]
        rotulo = partes[1] if len(partes) > 1 else ""
        alvo = partes[2] if len(partes) > 2 else ""
        descricao = partes[3] if len(partes) > 3 else ""
        if tipo == "nota":
            rotulo, alvo, descricao = "Nota", "", partes[1] if len(partes) > 1 else ""
        controles.append((grupo, tipo, rotulo, alvo, descricao or "Sem descrição adicional na fonte do painel."))
    return controles


def ler_ajuda_admin(caminho: Path) -> tuple[dict[str, str], list[str]]:
    texto = caminho.read_text(encoding="utf-8-sig")
    inicio = texto.find("function handlerCommandHelp(stanza)")
    if inicio < 0:
        raise ValueError("handlerCommandHelp não encontrado em admin_cmd.js")
    fim = texto.find("\n    };", inicio)
    if fim < 0:
        raise ValueError("fim do objeto de ajuda não encontrado em admin_cmd.js")
    bloco = texto[inicio:fim]
    ajuda: dict[str, str] = {}
    padrao = re.compile(r'^\s*([A-Za-z][A-Za-z0-9_]*)\s*:\s*("(?:\\.|[^"\\])*")\s*,?\s*$', re.M)
    for nome, literal in padrao.findall(bloco):
        ajuda[nome] = json.loads(literal)

    despacho_inicio = texto.find("switch (command)", texto.find("exports.module"))
    despacho = texto[despacho_inicio:] if despacho_inicio >= 0 else ""
    casos = re.findall(r'case\s+"([a-zA-Z0-9_]+)"\s*:', despacho)
    aliases = sorted(set(casos) - set(ajuda))
    return ajuda, aliases


def md_cell(texto: str) -> str:
    return texto.replace("|", "\\|").replace("\r", " ").replace("\n", " ")


def renderizar(args: argparse.Namespace) -> str:
    cvars = ler_pak(args.game_scripts_pak)
    testmode = ler_testmode(args.engine_pak)
    painel = ler_painel(args.panel)
    ajuda, aliases = ler_ajuda_admin(args.admin_cmd)
    dedicated_hash = hashlib.sha256(args.dedicated_server.read_bytes()).hexdigest().upper()
    dedicated_size = args.dedicated_server.stat().st_size
    uniao = set().union(*(set(nomes) for nomes in cvars.values()))
    grupos: dict[str, list[tuple[str, str, str, str]]] = {}
    for grupo, tipo, rotulo, alvo, descricao in painel:
        grupos.setdefault(grupo, []).append((tipo, rotulo, alvo, descricao))

    linhas = [
        "# Catálogo de comandos e funções Warface DEV20",
        "",
        f"Build documentada: `{VERSAO}`. Gerado em {date.today().isoformat()} por `ferramentas/gerar_catalogo_comandos_dev20.py`.",
        "",
        "> Este catálogo separa nomes registrados em runtime, nomes encontrados em PAKs e comandos administrativos. A ocorrência de um nome em um PAK não prova que esteja registrado, permitido ou ativo na sessão atual.",
        "",
        "## Como consultar a console nativa pelo WarOne",
        "",
        "| Entrada | O que faz | Evidência/limite |",
        "|---|---|---|",
        "| `?texto` | Pesquisa por substring os nomes de CVars e comandos da sessão, dentro do WarOne. `?hack` e `?help` são filtros de nome. | Usa as listas dinâmicas do `IConsole`; mostra até 160 resultados por consulta. |",
        "| `nome` | Lê e mostra o valor atual de uma CVar. | O valor é lido do `ICVar` em runtime. |",
        "| `nome valor` | Pede a alteração de uma CVar registrada. | O motor valida flags, tipo e autoridade; o WarOne mostra readback. |",
        "| `comando argumentos` | Executa um comando que consta na árvore do `IConsole`. | Nomes não registrados são recusados; a saída síncrona é capturada pelo sink. |",
        "| `comando ?` | Pede a ajuda nativa do comando ou CVar selecionado. | A resposta só existe se a build tiver registrado texto de ajuda. |",
        "| `warone help` | Mostra ajuda da interface WarOne. | Comando local, não enviado ao jogo. |",
        "| `/remote comando` | Envia um comando administrativo ao Masterserver via XMPP. | Não é comando da console nativa nem do DedicatedServer. |",
        "",
        "A aba **Variáveis → Árvore do console** enumera nomes atuais; a aba **Cheats** e o painel mostram funções curadas com estado de validação. O WarOne usa `IConsole::VisitVariables`, a árvore de comandos e `IConsole::ExecuteString`; a saída de `comando ?` usa `IConsole::AddOutputPrintSink`.",
        "",
        "A API documenta comandos, CVars, `comando ?` e o sink de saída na [referência IConsole do CRYENGINE](https://www.cryengine.com/docs/static/engines/cryengine-3/categories/17399809/pages/17074726) e na [referência IOutputPrintSink](https://www.cryengine.com/docs/static/engines/cryengine-3/categories/17399809/pages/17074907). A assinatura e os slots usados pelo WarOne foram conferidos na CrySystem.dll DEV20 com IDA.",
        "",
        "### Funções do IConsole usadas pelo WarOne",
        "",
        "| Função | Para que serve no WarOne |",
        "|---|---|",
        "| `VisitVariables` | Enumera CVars registradas na sessão, com valor e flags atuais. |",
        "| `GetCVar` | Resolve uma CVar pelo nome para readback. |",
        "| `LookupCommand` e árvore interna | Confirma nomes de comando registrados antes de executar; a travessia atual lê a árvore RB. |",
        "| `ExecuteString` | Executa CVar/comando dentro do motor, em modo silencioso para não ecoar na UI nativa. |",
        "| `AddOutputPrintSink` / `RemoveOutputPrintSink` | Captura e solta o callback que entrega texto do motor ao histórico WarOne. |",
        "",
        "## Comandos internos do WarOne",
        "",
        "| Nome | Função |",
        "|---|---|",
        "| `?texto` | Busca local nomes de CVars/comandos. |",
        "| `warone`, `warone help`, `ajuda-warone`, `ajuda-console` | Ajuda local do WarOne. |",
        "| `limpar`, `clear` | Limpa o histórico visível, preservando o histórico de entrada. |",
        "| `procurar texto` | Busca CVars pelo nome. `?texto` também procura comandos. |",
        "| `fechar`, `Esc` | Fecha o overlay. |",
        "| `Tab`, `↑`, `↓` | Completa o primeiro nome e percorre o histórico de entrada. |",
        "",
        "## Nomes observados em capturas de runtime",
        "",
        "Estes nomes aparecem em capturas de runtime de `?hack`/`?help`. Os valores são observações pontuais, não defaults universais.",
        "",
        "| Nome | Tipo observado | Valor visto | Descrição confirmada |",
        "|---|---|---:|---|",
    ]
    for nome, tipo, valor, fonte in OBSERVADOS_RUNTIME:
        linhas.append(f"| `{md_cell(nome)}` | {tipo} | `{md_cell(valor)}` | {md_cell(fonte)} |")
    linhas.extend([
        "",
        "## Ações e controles do painel WarOne",
        "",
        f"O painel tem {len(grupos)} grupos e {len(painel)} controles. As descrições abaixo preservam o texto e o estado de evidência do arquivo-fonte `dll/dados/painel-dev20.txt`.",
        "",
    ])
    for grupo, itens in grupos.items():
        linhas.extend([f"### {grupo}", "", "| Tipo | Ação | Comando/CVar | Descrição e estado |", "|---|---|---|---|"])
        for tipo, rotulo, alvo, descricao in itens:
            linhas.append(f"| `{md_cell(tipo)}` | {md_cell(rotulo)} | `{md_cell(alvo)}` | {md_cell(descricao)} |")
        linhas.append("")

    linhas.extend([
        "## Comandos do Masterserver (`/remote`)",
        "",
        f"O dispatcher é `<workspace>/XmppServer/Masterserver/modules/admin_cmd.js`. O módulo atual tem {len(ajuda)} nomes canônicos na ajuda e {len(aliases)} aliases de despacho. O gate de autorização é aplicado no Masterserver; o código atual compara `profileObject.username` com `1`. Descrições extraídas do objeto `handlerCommandHelp`; quando o código diverge da ajuda, a observação abaixo prevalece.",
        "",
        "| Comando canônico | Alias | Sintaxe/efeito descrito no código | Estado e limites |",
        "|---|---|---|---|",
    ])
    for nome, descricao in ajuda.items():
        alias = ", ".join(f"`{a}`" for a, destino in ALIASES_ADMIN.items() if destino == nome) or "sem alias"
        limite = LIMITES_ADMIN.get(nome, "")
        descr_exibida = descricao
        if nome == "pausar":
            descr_exibida = "Pausa a IA da missão pela ponte dedicada (`sys_AI 0`)."
        elif nome == "soltar":
            descr_exibida = "Retoma a IA da missão pela ponte dedicada (`sys_AI 1`)."
        linhas.append(f"| `{md_cell(nome)}` | {alias} | {md_cell(descr_exibida)} | {md_cell(limite)} |")
    linhas.extend([
        "",
        "Aliases encontrados no despacho: " + ", ".join(f"`{a}` → `{d}`" for a, d in ALIASES_ADMIN.items()) + ".",
        "",
        "### Comandos da ponte dedicada",
        "",
        "| Comando | Linha fixa no servidor de partida | Limite |",
        "|---|---|---|",
        "| `/remote pausar` | `sys_AI 0` | Sala com dedicado registrado e ponte Lua carregada; confirmação por arquivo em até 3 s; a ponte só aceita `sys_AI`. |",
        "| `/remote soltar` | `sys_AI 1` | Mesmas validações; a Lua também libera IA quando muda a missão. |",
        "",
        "A ponte Masterserver está em `XmppServer/Masterserver/scripts/admin_ponte.js`; a ponta Lua está em `servidor/jogo/Scripts/admin_ponte.lua`. Ela executa apenas as duas linhas fixas acima. Os outros comandos `/remote` são handlers do Masterserver, não comandos livres do DedicatedServer.",
        "",
        "## DedicatedServer",
        "",
        "`<workspace>/GameClient/Bin64/DedicatedServer.exe` é o loader do servidor de partida no build DEV20, não um arquivo que contenha sozinho a lista de comandos. A console do servidor usa o `IConsole` do motor carregado pelo processo; os nomes de `server_cvars.txt` abaixo são candidatos estáticos. A enumeração runtime do processo dedicado não foi coletada nesta geração.",
        "",
        f"Versão observada: `{VERSAO}`; o binário auditado tem {dedicated_size:,} bytes e SHA-256 `{dedicated_hash}`.",
        "",
        "`cl_ds_command` e `cl_background_server_command` são linhas de comunicação com o servidor local encontradas em presets de testmode. `g_cheats` pode habilitar a CVar de desenvolvimento quando aceita pela sessão; não desliga a verificação anti-cheat do cliente.",
        "",
        "## Presets de testmode encontrados em `Engine.pak`",
        "",
        "Estes trechos são presets de testmode do PAK. São evidência de linhas configuradas nesses presets, não prova de que cada nome esteja registrado no cliente de produção nem de que desative anti-cheat.",
        "",
    ])
    for membro, comandos in testmode.items():
        if not comandos:
            continue
        linhas.extend([f"### `{membro}`", "", "```text", *comandos, "```", ""])

    linhas.extend([
        "## Listas de CVars em `GameScriptsC_x64.pak`",
        "",
        "Os arquivos seguintes são listas de rede/configuração. O gerador registra nomes e omite valores padrão; nenhum deles traz descrição de ajuda. As cópias x86 consultadas têm o mesmo conteúdo. São candidatos estáticos, não prova de registro runtime.",
        "",
        "| Membro do PAK | Nomes únicos | Conteúdo |",
        "|---|---:|---|",
        f"| `scripts/network/cvars.txt` | {len(cvars[PAK_CVARS[0]])} | Nomes de CVars. |",
        f"| `scripts/network/client_cvars.txt` | {len(cvars[PAK_CVARS[1]])} | Nomes de CVars com defaults omitidos. |",
        f"| `scripts/network/release_client_cvars.txt` | {len(cvars[PAK_CVARS[2]])} | Nomes de CVars com defaults omitidos. |",
        f"| `scripts/network/server_cvars.txt` | {len(cvars[PAK_CVARS[3]])} | Nomes de CVars de servidor. |",
        f"| União | {len(uniao)} | Nomes únicos entre os quatro membros. |",
        "",
    ])
    for membro in PAK_CVARS:
        linhas.extend([f"### `{membro}`", "", "```text", *cvars[membro], "```", ""])

    linhas.extend([
        "## Limites da auditoria",
        "",
        "- A lista runtime completa do `IConsole` não foi exportada durante esta geração porque `Game.exe` estava fechado. A enumeração do WarOne mostra todos os nomes que a sessão atual registrar quando o jogo estiver aberto; ela não infere argumentos, efeitos ou ajuda ausente.",
        "- A auditoria dos 372 PAKs encontrou os quatro arquivos de CVar listados acima. O PAK `GameData.pak` contém `libs/ui/cvartune.xml` com oito CVars de presets de interface, não outra lista completa. `fonts/console.xml` é um recurso visual.",
        "- `DedicatedServer.exe` é um loader do build CryEngine; seu binário sozinho não contém um catálogo textual completo. Os 17 nomes de `server_cvars.txt` são candidatos estáticos. Comandos adicionais registrados em runtime no processo dedicado exigem uma coleta IConsole nesse processo.",
        "- A ocorrência de `g_cheats` em preset habilita a CVar de cheats da sessão quando aceita pelo servidor. Não desliga a verificação de biblioteca nem evita o alerta `CHEAT: library_location` da proxy `d3d9.dll`.",
        "",
        "### Como atualizar",
        "",
        "```powershell",
        "python .\\ferramentas\\gerar_catalogo_comandos_dev20.py --workspace \"<workspace>\"",
        "```",
        "",
    ])
    return "\n".join(linhas)


def main() -> int:
    repo = Path(__file__).resolve().parent.parent
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--workspace", type=Path, default=workspace_padrao(repo),
                        help="Raiz que contém GameClient e XmppServer (ou WARONE_DEV20_WORKSPACE)")
    parser.add_argument("--output", type=Path, default=repo / "catalogos" / "dev20" / VERSAO / "catalogo.md", help="Arquivo Markdown de saída")
    parser.add_argument("--game-scripts-pak", type=Path, default=None, help="GameScriptsC_x64.pak")
    parser.add_argument("--engine-pak", type=Path, default=None, help="Engine.pak")
    parser.add_argument("--panel", type=Path, default=None, help="painel-dev20.txt")
    parser.add_argument("--admin-cmd", type=Path, default=None, help="modules/admin_cmd.js ativo")
    parser.add_argument("--dedicated-server", type=Path, default=None, help="DedicatedServer.exe do build")
    parser.add_argument("--verbose", action="store_true", help="Mostra os caminhos usados")
    args = parser.parse_args()
    if args.workspace is None:
        parser.error("informe --workspace ou defina WARONE_DEV20_WORKSPACE")
    logging.basicConfig(level=logging.INFO if args.verbose else logging.WARNING, format="%(levelname)s: %(message)s")

    args.game_scripts_pak = args.game_scripts_pak or args.workspace / "GameClient" / "Game" / "GameScriptsC_x64.pak"
    args.engine_pak = args.engine_pak or args.workspace / "GameClient" / "Engine" / "Engine.pak"
    args.panel = args.panel or repo / "dll" / "dados" / "painel-dev20.txt"
    args.admin_cmd = args.admin_cmd or args.workspace / "XmppServer" / "Masterserver" / "modules" / "admin_cmd.js"
    args.dedicated_server = args.dedicated_server or args.workspace / "GameClient" / "Bin64" / "DedicatedServer.exe"
    for path in (args.game_scripts_pak, args.engine_pak, args.panel, args.admin_cmd, args.dedicated_server):
        if not path.is_file():
            logging.error("Arquivo ausente: %s", path)
            return 2
    try:
        markdown = renderizar(args)
    except (OSError, BadZipFile, KeyError, ValueError) as erro:
        logging.error("Falha ao montar o catálogo: %s", erro)
        return 1
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(markdown, encoding="utf-8", newline="\n")
    logging.info("PAK cliente: %s", args.game_scripts_pak)
    logging.info("PAK motor: %s", args.engine_pak)
    logging.info("Painel: %s", args.panel)
    logging.info("Dispatcher: %s", args.admin_cmd)
    logging.info("DedicatedServer: %s", args.dedicated_server)
    print(f"Catálogo gerado: {args.output}")
    print(f"{len(markdown.splitlines())} linhas; {len(markdown.encode('utf-8'))} bytes")
    return 0


if __name__ == "__main__":
    sys.exit(main())
