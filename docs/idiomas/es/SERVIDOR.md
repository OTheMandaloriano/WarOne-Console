<!-- idiomas -->
<p align="right">
<a href="../../../servidor/README.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/SERVIDOR.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="SERVIDOR.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/SERVIDOR.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/SERVIDOR.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# servidor

Los comandos de administrador: lo que se instala en el emulador y en el servidor dedicado.

| Carpeta o archivo | Qué es |
|---|---|
| `instalar_ponte.py` | Instala y quita en el kit indicado por `--kit` o `WARONE_LEGACY_KIT` |
| `emulador/scripts/` | Archivos nuevos del emulador: la ayuda (`admin_ajuda.js`), los nombres en portugués (`admin_nomes.js` y `admin_nomes.json`) y el lado del emulador del puente (`admin_ponte.js`) |
| `jogo/Scripts/admin_ponte.lua` | El script que se ejecuta dentro del servidor dedicado y realiza `pausar` y `soltar` |
| `dados/` | Objetos, logros y ofertas de la tienda tal como los conoce el emulador, exportados del kit |
| `ferramentas/` | Generan las listas y las guías, reinician los servidores |
| `testes/` | Pruebas en seco, sin juego y sin servidor |

## Uso

```
python instalar_ponte.py --kit "<kit>"             simula la instalación
python instalar_ponte.py --kit "<kit>" --aplicar instala con backup reversible
python instalar_ponte.py --kit "<kit>" --remover --aplicar deshace la instalación
Define `WARONE_LEGACY_KIT` para no repetir `--kit`.
```

Después de instalar o desinstalar, reinicia los Masterservers y los servidores dedicados:

```
powershell -File ferramentas\reiniciar_masterservers.ps1 -Kit "<kit>" -Aplicar
powershell -File ferramentas\reiniciar_servidores_de_partida.ps1 -Aplicar
```

El paso a paso está en [INSTALACAO.md](INSTALACAO.md), los comandos en [COMANDOS.md](COMANDOS.md) y el
funcionamiento del puente en [ARQUITETURA.md](ARQUITETURA.md).

## Generar las listas de nuevo

Después de cambiar objetos o la tienda en el kit:

```
node ferramentas\exportar_dados_do_kit.js
python ferramentas\gerar_lista_de_itens.py
```

El primer paso solo lee el kit y escribe en `dados`. El segundo arma `admin_nomes.json`, el `dados.txt` de
la DLL y las guías `ITENS.md`, `itens.csv` y `WARBOX.md` de `docs/`. Los textos del juego vienen de la
carpeta indicada en `--textos`.

## Añadir un comando de partida

1. `emulador/scripts/admin_ponte.js`, tabla `COMANDOS`: el nombre del comando y las líneas de consola.
2. `jogo/Scripts/admin_ponte.lua`, tabla `PERMITIDAS`: la variable tiene que estar ahí; si no, la línea se
   rechaza.
3. `emulador/scripts/admin_ajuda.js`: la descripción y los ejemplos en portugués.
4. `instalar_ponte.py`, en `CMD_CASE_NOVO`: el `case` del comando nuevo.
5. `dll/src/motor.cpp`, en `COMANDOS_DE_ADMINISTRADOR`: para que la consola acepte el nombre sin `/remote`.

El chat del juego no descodifica el apóstrofo ni las comillas: ningún texto que va al chat puede tener
esos signos, y ninguna línea pasa de 110 letras. Las pruebas lo comprueban.
