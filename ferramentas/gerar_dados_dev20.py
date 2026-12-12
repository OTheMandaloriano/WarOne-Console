#!/usr/bin/env python3
"""Gera as listas do painel DEV20 a partir dos dados ativos de XmppServer e do cliente local."""
from __future__ import annotations

import argparse
import io
import json
import logging
import os
import re
import sys
import zipfile
from pathlib import Path
from xml.etree import ElementTree as ET


LOGGER = logging.getLogger("warone.dev20.data")


def workspace_padrao():
    configurado = os.environ.get("WARONE_DEV20_WORKSPACE")
    if configurado:
        return Path(configurado).expanduser()
    repo = Path(__file__).resolve().parents[1]
    for candidato in (repo, repo.parent):
        if (candidato / "GameClient" / "Bin64" / "Game.exe").is_file() and (
            candidato / "XmppServer" / "Masterserver"
        ).is_dir():
            return candidato
    return None


GROUPS = {
    "assault_rifle": "Fuzil de assalto",
    "assaultrifle": "Fuzil de assalto",
    "machinegun": "Metralhadora",
    "shotgun": "Escopeta",
    "smg": "Submetralhadora",
    "sniperrifle": "Fuzil de precisão",
    "pistol": "Pistola",
    "melee": "Corpo a corpo",
    "grenade": "Granada e explosivo",
    "explosive": "Granada e explosivo",
    "pveonlyshared": "Arma especial de missão",
    "helmet": "Capacete",
    "vest": "Colete",
    "gloves": "Luvas",
    "boots": "Calçados",
    "skin": "Traje",
    "ammopack": "Pacote de munição",
    "medkit": "Medkit",
    "armorkit": "Kit de colete",
    "defibrillator": "Desfibrilador",
    "randombox": "Warbox",
    "random_box": "Warbox",
    "bundle": "Pacote",
    "booster": "Booster",
    "contract": "Contrato",
    "exp": "Experiência e moedas",
    "game_money": "Experiência e moedas",
    "crown_money": "Experiência e moedas",
    "cry_money": "Experiência e moedas",
    "meta_game": "Conquista liberada por item",
    "key": "Chave de caixa",
    "coin": "Moeda de ressurreição",
    "mission_access": "Acesso a missão",
    "clan": "Criação de clã",
    "resurrectioncoins": "Moeda de ressurreição",
    "missionaccesstoken": "Acesso a missão",
    "clancreation": "Criação de clã",
    "topprizetoken": "Ficha de Warbox",
    "attachment": "Acessório de arma",
    "face": "Rosto do personagem",
    "decal": "Emblema",
    "primaryskin": "Visual de arma",
    "secondaryskin": "Visual de arma",
    "meleeskin": "Visual de arma",
}
FIXED_FORM = {
    "exp": "q 1000",
    "game_money": "q 1000",
    "crown_money": "q 100",
    "cry_money": "q 1000",
    "key": "q 1",
    "random_box": "u 0",
    "bundle": "u 0",
    "meta_game": "u 0",
    "booster": "e 7d",
    "coin": "q 5",
    "mission_access": "q 5",
    "clan": "q 1",
}
NO_FORM = {"top_prize_token", "contract"}


def local_name(tag: str) -> str:
    return tag.rsplit("}", 1)[-1]


def clean(value: object) -> str:
    return re.sub(r"[\r\n|]+", "/", str(value or "")).strip()


def translations_from_pak(path: Path) -> dict[str, str]:
    translations: dict[str, str] = {}
    with zipfile.ZipFile(path) as pak:
        for info in pak.infolist():
            name = info.filename.replace("\\", "/").lower()
            if not name.startswith("languages/") or not name.endswith(".xml"):
                continue
            try:
                with pak.open(info) as stream:
                    for _, entry in ET.iterparse(stream, events=("end",)):
                        if local_name(entry.tag) != "entry":
                            continue
                        key = entry.attrib.get("key", "").lstrip("@").lower()
                        if key:
                            text = None
                            for child in entry:
                                if local_name(child.tag) in ("translation", "original"):
                                    text = child.attrib.get("value")
                                    if text:
                                        break
                            if text:
                                translations[key] = text
                        entry.clear()
            except (ET.ParseError, OSError, RuntimeError) as exc:
                LOGGER.debug("Pulando %s: %s", info.filename, exc)
    return translations


def xml_item_index(root: Path) -> dict[str, dict[str, str]]:
    items: dict[str, dict[str, str]] = {}
    for filename in root.rglob("*.xml"):
        try:
            element = ET.parse(filename).getroot()
        except (ET.ParseError, OSError):
            continue
        name = element.attrib.get("name")
        if not name:
            continue
        params: dict[str, str] = {}
        for section_name in ("mmo_stats", "UI_stats"):
            section = next((e for e in element if local_name(e.tag) == section_name), None)
            if section is None:
                continue
            for param in section:
                if local_name(param.tag) == "param" and param.attrib.get("name"):
                    params[param.attrib["name"].lower()] = param.attrib.get("value", "")
        slots: list[str] = []
        for section in element:
            if local_name(section.tag) != "slots":
                continue
            for slot in section:
                if local_name(slot.tag) != "slot":
                    continue
                name_slot = clean(slot.attrib.get("name", ""))
                if name_slot and name_slot not in slots:
                    slots.append(name_slot)
        info = {
            "root_type": element.attrib.get("type", ""),
            "root_tag": local_name(element.tag),
            "classes": params.get("classes", ""),
            "item_category": params.get("item_category", ""),
            "name_key": params.get("name", "").lstrip("@"),
            "durability": params.get("durability", ""),
            "shopcontent": params.get("shopcontent", ""),
            "slots": ",".join(slots),
        }
        items[name.lower()] = info
        if name.lower().endswith("_shop"):
            items.setdefault(name[:-5].lower(), info)
        else:
            items.setdefault((name + "_shop").lower(), info)
    return items


def compatibility_pairs(root: Path) -> list[tuple[str, str, str]]:
    """Read real weapon socket support links, without inferring from item names."""
    weapons_root = root / "weapons"
    if not weapons_root.is_dir():
        return []

    pairs: set[tuple[str, str, str]] = set()
    for filename in sorted(weapons_root.rglob("*.xml")):
        try:
            weapon = ET.parse(filename).getroot()
        except (ET.ParseError, OSError):
            continue
        if local_name(weapon.tag) != "item":
            continue
        weapon_name = clean(weapon.attrib.get("name", ""))
        if not weapon_name:
            continue
        for sockets in weapon:
            if local_name(sockets.tag) != "sockets":
                continue
            for socket in sockets:
                if local_name(socket.tag) != "socket":
                    continue
                socket_name = clean(socket.attrib.get("name", ""))
                for support in socket:
                    if local_name(support.tag) != "support":
                        continue
                    support_name = clean(support.attrib.get("name", ""))
                    if support_name:
                        pairs.add((weapon_name, socket_name, support_name))
    return sorted(pairs, key=lambda row: tuple(value.casefold() for value in row))


def visual_pairs(root: Path, catalog_names: set[str], xml_index: dict[str, dict[str, str]]) -> list[tuple[str, str]]:
    """Read shop-weapon to skin links declared by weapon shop_item.skin_content."""
    weapons_root = root / "weapons"
    if not weapons_root.is_dir():
        return []

    pairs: set[tuple[str, str]] = set()
    for filename in sorted(weapons_root.rglob("*.xml")):
        try:
            weapon_offer = ET.parse(filename).getroot()
        except (ET.ParseError, OSError):
            continue
        if local_name(weapon_offer.tag) != "shop_item" or weapon_offer.attrib.get("type", "").lower() != "weapon":
            continue
        offer_name = clean(weapon_offer.attrib.get("name", ""))
        if not offer_name or offer_name.lower() not in catalog_names:
            continue
        if xml_index.get(offer_name.lower(), {}).get("root_type", "").lower() != "weapon":
            continue

        for section in weapon_offer:
            if local_name(section.tag) != "skin_content":
                continue
            for skin in section:
                if local_name(skin.tag) != "item":
                    continue
                skin_name = clean(skin.attrib.get("name", ""))
                if not skin_name or skin_name.lower() not in catalog_names:
                    continue
                if xml_index.get(skin_name.lower(), {}).get("root_type", "").lower() != "weapon_skin":
                    continue
                pairs.add((offer_name, skin_name))
    return sorted(pairs, key=lambda row: tuple(value.casefold() for value in row))


def achievements(root: Path, translations: dict[str, str]) -> list[tuple[int, str, str]]:
    entries: dict[int, tuple[str, str]] = {}
    files = [root / "achievementdesc.xml"]
    nested = root / "achievements"
    if nested.exists():
        files.extend(sorted(nested.rglob("*.xml")))
    for filename in files:
        if not filename.is_file():
            continue
        try:
            document = ET.parse(filename).getroot()
        except (ET.ParseError, OSError):
            continue
        nodes = [document] if local_name(document.tag) == "Achievement" else list(document.iter())
        for node in nodes:
            if local_name(node.tag) != "Achievement" or not node.attrib.get("id", "").isdigit():
                continue
            ui = next((e for e in node if local_name(e.tag) == "UI"), None)
            key = ui.attrib.get("name", "").lstrip("@") if ui is not None else ""
            label = translations.get(key.lower(), key or "Conquista " + node.attrib["id"])
            entries[int(node.attrib["id"])] = (clean(label), key)
    return [(ident, label, key) for ident, (label, key) in sorted(entries.items())]


def group_for(item: dict[str, object], xml: dict[str, str]) -> str:
    item_type = str(item.get("itemType") or "").lower()
    category = str(xml.get("item_category") or "")
    group = GROUPS.get(item_type) or GROUPS.get(category.lower())
    if group:
        return group
    if xml.get("root_type", "").lower() == "weapon":
        return GROUPS.get(category.lower(), "Outros")
    return GROUPS.get(xml.get("root_type", "").lower(), "Outros")


def form_for(item: dict[str, object], xml: dict[str, str]) -> str:
    item_type = str(item.get("itemType") or "").lower()
    if item_type in NO_FORM:
        return ""
    if item_type in FIXED_FORM:
        return FIXED_FORM[item_type]
    # Forma d depende de uma oferta permanente ativa no cache da loja do servidor.
    # O XML do item e repair_cost não provam que essa oferta exista nesta build.
    if xml.get("root_type", "").lower() in ("weapon", "armor", "equipment"):
        return "u 0"
    return ""


def render(items: list[dict[str, object]], xml_index: dict[str, dict[str, str]], translations: dict[str, str], achievements_data: list[tuple[int, str]], compatibility: list[tuple[str, str, str]], visuals: list[tuple[str, str]]) -> str:
    rows = []
    seen: set[str] = set()
    for item in items:
        name = clean(item.get("name"))
        if not name or name.lower() in seen:
            continue
        seen.add(name.lower())
        xml = xml_index.get(name.lower(), {})
        key = xml.get("name_key", "").lstrip("@").lower()
        label = translations.get(key, name)
        group = group_for(item, xml)
        form = form_for(item, xml)
        rows.append((
            name,
            clean(label),
            clean(group),
            clean(form),
            clean(xml.get("classes", "")),
            clean(xml.get("item_category", "")),
            clean(xml.get("slots", "")),
            clean(xml.get("root_type", "")),
            str(item.get("itemType") or "").lower(),
        ))
    rows.sort(key=lambda r: (r[1].casefold(), r[0].casefold()))

    boxes = [row for row in rows if row[8] == "random_box"]
    output = [
        "# Dados do Console WarOne DEV20. Gerado por ferramentas/gerar_dados_dev20.py.",
        "# Fonte: XmppServer/Masterserver/cache_json/items.json, GameClient/Portuguese.pak e gamedata atual.",
        "# [itens] nome interno | nome localizado | grupo | forma sugerida | classes XML | item_category XML | slots XML | root_type XML",
        "# [caixas] nome interno | nome localizado | nota",
        "# [conquistas] ID | nome localizado",
        "# [compatibilidade] arma base XML | socket XML | support name XML",
        "# [visuais] shop_item de arma do catálogo | skin do catálogo, ambos ligados por skin_content XML",
        "",
        "[itens]",
    ]
    for row in rows:
        output.append("|".join(row[:8]))
    output.extend(("", "[caixas]"))
    for name, label, *_ in boxes:
        output.append("|".join((name, label, "")))
    output.extend(("", "[conquistas]"))
    for ident, label, _ in achievements_data:
        output.append("|".join((str(ident), label)))
    output.extend(("", "[compatibilidade]"))
    for weapon_name, socket_name, support_name in compatibility:
        output.append("|".join((weapon_name, socket_name, support_name)))
    output.extend(("", "[visuais]"))
    for weapon_offer, skin_name in visuals:
        output.append("|".join((weapon_offer, skin_name)))
    return "\n".join(output) + "\n"


def render_server_names(items: list[dict[str, object]], xml_index: dict[str, dict[str, str]],
                        translations: dict[str, str], achievements_data: list[tuple[int, str, str]]) -> str:
    item_names: dict[str, str] = {}
    for item in items:
        name = clean(item.get("name"))
        if not name:
            continue
        xml = xml_index.get(name.lower(), {})
        key = xml.get("name_key", "").lstrip("@").lower()
        label = clean(translations.get(key, name))
        item_names[name.lower()] = label
        if name.lower().endswith("_shop"):
            item_names.setdefault(name[:-5].lower(), label)
        else:
            item_names.setdefault((name + "_shop").lower(), label)
    data = {
        "versao": 1,
        "itens": item_names,
        "conquistas": {str(ident): label for ident, label, _ in achievements_data},
        # As missões ativas vêm do cache dinâmico; o token de display_name vem da localização do jogo.
        "missoes": {key: clean(label) for key, label in translations.items() if key.startswith("na_mission_")},
    }
    return json.dumps(data, ensure_ascii=False, sort_keys=True, separators=(",", ":")) + "\n"


def write_atomic(path: Path, contents: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    temporary = path.with_name(path.name + ".novo")
    temporary.write_text(contents, encoding="utf-8", newline="\n")
    os.replace(temporary, path)


def main() -> int:
    parser = argparse.ArgumentParser(description="Gera dados.txt a partir dos catálogos atuais do DEV20.")
    parser.add_argument("--workspace", type=Path, default=workspace_padrao(),
                        help="Raiz que contém GameClient e XmppServer (ou WARONE_DEV20_WORKSPACE)")
    parser.add_argument("--output", type=Path, default=None, help="Arquivo de saída (padrão: dll/saida/DEV20-x64/ConsoleWarOne/dados.txt)")
    parser.add_argument("--server-names-output", type=Path, default=None,
                        help="JSON local para nomes do dispatcher XmppServer (padrão: Masterserver/scripts/admin_nomes_dev20.json)")
    parser.add_argument("--verbose", action="store_true", help="Mostra fontes e contagens")
    parser.add_argument("--debug", action="store_true", help="Ativa log de arquivos XML ignorados")
    parser.add_argument("--dry-run", action="store_true", help="Conta itens e caixas sem gravar o arquivo")
    args = parser.parse_args()
    if args.workspace is None:
        parser.error("informe --workspace ou defina WARONE_DEV20_WORKSPACE")
    logging.basicConfig(level=logging.DEBUG if args.debug else (logging.INFO if args.verbose else logging.WARNING), format="%(levelname)s: %(message)s")

    root = args.workspace.resolve()
    base = root / "XmppServer" / "Masterserver"
    items_path = base / "cache_json" / "items.json"
    items_xml = base / "gamedata" / "items"
    achievements_root = base / "gamedata" / "libs" / "config"
    pak_path = root / "GameClient" / "Game" / "Localized" / "Portuguese.pak"
    output = args.output or (Path(__file__).resolve().parent.parent / "dll" / "saida" / "DEV20-x64" / "ConsoleWarOne" / "dados.txt")

    for required in (items_path, items_xml, achievements_root / "achievementdesc.xml"):
        if not required.exists():
            LOGGER.error("Fonte ausente: %s", required)
            return 1
    try:
        item_data = json.loads(items_path.read_text(encoding="utf-8-sig"))
        items = item_data.get("data", [])
        if not isinstance(items, list) or not items:
            LOGGER.error("items.json não contém uma lista data válida")
            return 1
        translations = translations_from_pak(pak_path) if pak_path.is_file() else {}
        xml_index = xml_item_index(items_xml)
        compatibility = compatibility_pairs(items_xml)
        catalog_names = {clean(item.get("name")).lower() for item in items if clean(item.get("name"))}
        visuals = visual_pairs(items_xml, catalog_names, xml_index)
        achs = achievements(achievements_root, translations)
        contents = render(items, xml_index, translations, achs, compatibility, visuals)
        names_contents = render_server_names(items, xml_index, translations, achs)
    except (OSError, ValueError, zipfile.BadZipFile, ET.ParseError) as exc:
        LOGGER.error("Falha ao ler catálogos DEV20: %s", exc)
        return 1

    boxes = sum(1 for item in items if str(item.get("itemType") or "").lower() == "random_box")
    if args.verbose or args.debug:
        total_items = len({clean(item.get("name")).lower() for item in items if clean(item.get("name"))})
        with_classes = sum(1 for item in items if xml_index.get(clean(item.get("name")).lower(), {}).get("classes"))
        with_category = sum(1 for item in items if xml_index.get(clean(item.get("name")).lower(), {}).get("item_category"))
        with_slots = sum(1 for item in items if xml_index.get(clean(item.get("name")).lower(), {}).get("slots"))
        with_root_type = sum(1 for item in items if xml_index.get(clean(item.get("name")).lower(), {}).get("root_type"))
        LOGGER.info("itens=%d caixas=%d conquistas=%d traduções=%d", len(items), boxes, len(achs), len(translations))
        LOGGER.info("XML mapeados=%d", len(xml_index))
        LOGGER.info("metadados em [itens]: classes=%d/%d item_category=%d/%d slots=%d/%d root_type=%d/%d", with_classes, total_items,
                    with_category, total_items, with_slots, total_items, with_root_type, total_items)
        LOGGER.info("compatibilidade arma/socket/support=%d relações XML", len(compatibility))
        LOGGER.info("visuais shop_item/skin=%d relações skin_content resolvidas no catálogo", len(visuals))
        LOGGER.info("saída=%s", output)
    if args.dry_run:
        return 2 if not translations else 0
    write_atomic(output, contents)
    server_names_output = args.server_names_output or (root / "XmppServer" / "Masterserver" / "scripts" / "admin_nomes_dev20.json")
    if server_names_output.parent.is_dir():
        write_atomic(server_names_output, names_contents)
        if args.verbose or args.debug:
            LOGGER.info("mapa de nomes do Masterserver=%s", server_names_output)
    return 2 if not translations else 0


if __name__ == "__main__":
    sys.exit(main())
