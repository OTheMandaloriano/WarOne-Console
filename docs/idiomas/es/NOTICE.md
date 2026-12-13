<!-- idiomas -->
<p align="right">
<a href="../../../NOTICE.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/NOTICE.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="NOTICE.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/NOTICE.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/NOTICE.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Avisos de terceros

El código de este repositorio es del proyecto WarOne y está bajo la licencia MIT (archivo
[LICENSE](../../../LICENSE)). Usa y menciona material de terceros, que se enumera aquí.

## Dear ImGui

La interfaz de la consola se dibuja con [Dear ImGui](https://github.com/ocornut/imgui), versión 1.89.9, de
Omar Cornut y colaboradores, bajo la licencia MIT. Los archivos están en `dll/terceiros/imgui`, sin
cambios, con la licencia original en `dll/terceiros/imgui/LICENSE.txt`.

## Fuentes

La consola no distribuye ninguna fuente. Carga, desde la carpeta de fuentes de Windows de quien la usa,
Segoe UI y Consolas, que son de Microsoft y ya vienen con el sistema. Si no existen, vale la fuente
incluida en Dear ImGui.

## Iconos y banderas

El repositorio trae en `dll/terceiros/` tres materiales para la próxima versión de la consola. La DLL de
la versión 1.1.0 no usa ninguno.

| Material | Versión | Licencia | Dónde |
|---|---|---|---|
| [Font Awesome Free](https://fontawesome.com), fuente de iconos Solid | 6.7.2 | SIL OFL 1.1 en la fuente, CC BY 4.0 en los iconos | `dll/terceiros/fontawesome/` |
| [IconFontCppHeaders](https://github.com/juliettef/IconFontCppHeaders), códigos de los iconos | commit `8a381189ecfe` | zlib | `dll/terceiros/iconfontcppheaders/` |
| [flag-icons](https://github.com/lipis/flag-icons), cinco banderas | 7.5.0 | MIT | `dll/terceiros/flag-icons/` |

## El juego y el emulador

Este repositorio no trae ningún archivo del juego ni del emulador.

- **Warface** es de Crytek y de sus distribuidores. La consola es una herramienta para el equipo de un
  servidor privado, hecha para el cliente de 2015 (versión `1.11700.452.21500`).
- **IgEmulator** es el emulador de servidor en el que se instalan los comandos de administrador. El
  instalador de `servidor/` modifica sus archivos en el lugar donde ya están: lo que queda aquí son los
  cambios (el texto nuevo y la huella de la línea antigua), no los archivos.
- **Las imágenes de las listas del panel** son del juego. El repositorio trae solo la herramienta que las
  recorta (`ferramentas/gerar_imagens.py`): el archivo `imagens.bin` se genera en cada instalación, a partir
  de los archivos del propio juego, y no se publica.

## Nombres tomados de los textos del juego

Las listas de selección y la documentación usan el nombre que el juego da a cada objeto, caja, logro y
misión. Esos nombres vienen de los textos del propio juego y pertenecen a sus dueños. Están en:

| Archivo | Qué trae |
|---|---|
| `dll/dados/dados.txt` | objetos, cajas y logros de las listas del panel |
| `servidor/emulador/scripts/admin_nomes.json` | los mismos nombres, para los comandos del chat |
| `servidor/dados/*.json` | objetos, logros y ofertas de la tienda tal como los conoce el emulador |
| `docs/ITENS.md`, `docs/itens.csv`, `docs/WARBOX.md` | las guías generadas a partir de ellos |

> [!IMPORTANT]
> Los nombres y datos del juego indicados arriba derivan de los textos de Warface y no están cubiertos por
> la licencia MIT del código. Publicar este repositorio no reivindica derechos sobre el juego ni concede
> una licencia sobre ese material; Warface pertenece a sus titulares.
