<!-- idiomas -->
<p align="right">
<a href="../../INSTALACAO.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/INSTALACAO.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="INSTALACAO.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/INSTALACAO.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/INSTALACAO.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Instalación

El proyecto tiene dos partes, que se instalan en lugares distintos:

| Parte | Quién la instala | Dónde |
|---|---|---|
| La consola (`d3d9.dll`) | Cada miembro del equipo | En la carpeta de su juego |
| Los comandos de administrador | Quien administra el servidor, una sola vez | En el kit del servidor |

El paquete universal contiene dos objetivos. El instalador elige uno según la arquitectura y el SHA-256 de `Game.exe`:

| Consola | Build del juego | Arquitectura | Carpeta del ejecutable |
|---|---|---|---|
| V1 1.1.0 | `1.11700.452.21500` | x86 | `Bin32Release` |
| DEV20 2.0.0 | `1.22400.5519.45100` | x64 | `GameClient/Bin64` |

Se rechazan las builds que no aparecen en esta matriz. Para añadir otra versión hay que validar sus ejecutables y módulos exactos y compilar una DLL compatible. La arquitectura o la versión que muestra el launcher no bastan para confirmar compatibilidad; el instalador exige hashes conocidos.

Si usas ambas builds, instala una vez por cada carpeta del juego. Cada carpeta solo puede tener una DLL D3D9.

La consola funciona sin los comandos nuevos, pero entonces solo valen los comandos que el emulador ya
tenía, con las respuestas en ruso.

## La consola

### Con el instalador

1. Descarga el paquete de la versión y extrae la carpeta entera. Ejecutar `INSTALAR.bat` desde dentro del
   archivo comprimido no funciona: necesita los archivos que tiene al lado.
2. Cierra el juego.
3. Doble clic en `INSTALAR.bat`.

El instalador busca en las carpetas superiores al paquete y en ubicaciones conocidas. Si encuentra varias, pregunta cuál usar. Si no encuentra ninguna, abre un selector. Después muestra el objetivo detectado, V1 x86 o DEV20 x64.

Antes de escribir nada muestra lo que va a hacer y pide confirmación. El instalador habla portugués; esto
es lo que imprime, y se responde con `S` (sim, sí) o `Y`:

```
Console WarOne
Pasta do jogo: D:\Jogo\Bin32Release
Alvo detectado: Legado x86, Warface 1.11700.452.21500
Console WarOne 1.1.0, SHA-256 de Game.exe confirmado.

A instalação da versão 1.1.0 vai:
  copiar d3d9.dll (arquivo novo)
  copiar ConsoleWarOne\dados.txt (itens, caixas e conquistas das listas de escolha)
  copiar ConsoleWarOne\painel.txt (o painel padrão)
  copiar ConsoleWarOne\config.txt (a configuração padrão)

Instalar o console nesta pasta? Digite S e Enter para continuar, ou só Enter para desistir
```

| Opción | Qué hace |
|---|---|
| `INSTALAR.bat -Simular` | Simula: muestra lo que se haría y no escribe nada |
| `INSTALAR.bat -Alvo Auto -Jogo "D:\Carpeta"` | Detecta la arquitectura y la build de `Game.exe` |
| `INSTALAR.bat -Alvo Legado` | Selecciona V1 x86; la arquitectura y el hash deben coincidir |
| `INSTALAR.bat -Alvo DEV20` | Selecciona DEV20 x64; la arquitectura y los módulos deben coincidir |
| `INSTALAR.bat -Jogo "D:\Carpeta"` | Instala en la carpeta indicada, sin buscar |
| `REMOVER.bat` | Quita la consola y deja la carpeta del juego como estaba |
| `REMOVER.bat -Simular` | Muestra lo que se borraría y no borra nada |
| `REMOVER.bat -GuardarPainel` | Antes de borrar, guarda tu `painel.txt` junto a `REMOVER.bat` |

### Qué comprueba el instalador

| Situación | Qué hace |
|---|---|
| El juego está abierto | Se detiene y pide cerrarlo. Con el juego abierto, Windows no deja cambiar la DLL |
| La arquitectura no coincide con el objetivo elegido | Se detiene antes de escribir archivos |
| El hash de `Game.exe` es desconocido | Se detiene sin instalar una DLL incompatible |
| El hash de un módulo DEV20 no coincide | Se detiene si `CrySystem.dll`, `CryGame.dll` o `CryOnline.dll` no coinciden con la build validada |
| Ya existe un `d3d9.dll` de otro programa | Lo guarda en `ConsoleWarOne\original` y lo devuelve al quitar la consola |
| Ya está la consola, en otra versión | Cambia la DLL y los datos |
| Editaste `painel.txt` o `config.txt` | Conserva el tuyo y deja el nuevo por defecto al lado, como `painel.padrao.txt` o `config.padrao.txt`, para comparar |
| El panel o la configuración son los que traía la versión anterior, sin editar | Los cambia por los de la versión nueva |
| No hay permiso para escribir | Se detiene y dice que lo ejecutes como administrador |

### A mano, V1 x86

Instalar es solo copiar. Del paquete, copia a la carpeta del ejecutable del juego (`Bin32Release`):

```
arquivos\d3d9.dll            ->  Bin32Release\d3d9.dll
arquivos\ConsoleWarOne\      ->  Bin32Release\ConsoleWarOne\
```

Para quitarla, borra `d3d9.dll` y la carpeta `ConsoleWarOne`. La consola no escribe nada fuera de ella.

Para DEV20 x64, copia los archivos de `arquivos/dev20-x64` a `Bin64`. El paquete mantiene las DLL en carpetas separadas y omite `imagens.bin`, que se genera localmente a partir de los datos del juego.

### En el kit del servidor

Cuando la carpeta del juego forma parte del kit del servidor (la carpeta dos niveles más arriba tiene
`_scripts\GERAR-MANIFESTO.ps1` y `_scripts\EMPACOTAR.ps1`), el instalador añade a cada uno de esos dos
guiones un bloque marcado:

```powershell
# >>> Console WarOne: ferramenta da equipe, nunca vai para os jogadores
$forasDeSerie += 'd3d9.dll'
$pastasDeFora += 'ConsoleWarOne'
# <<< Console WarOne
```

Con eso, la DLL y la carpeta de la consola nunca entran en el manifiesto que comprueba el launcher ni en
el paquete del cliente. Al quitar la consola, el bloque sale y se comprueba por SHA-256 que el guion volvió
a ser el de antes.

> [!WARNING]
> Si armas el paquete de los jugadores de otra manera, deja fuera a mano `d3d9.dll` y la carpeta
> `ConsoleWarOne`. La consola es una herramienta del equipo.

## Los comandos de administrador

Requiere Python 3.8 o más reciente en la máquina del servidor. En la carpeta `servidor`:

```
python instalar_ponte.py --kit "<kit legado>"             simula la instalación (no escribe nada)
python instalar_ponte.py --kit "<kit legado>" --aplicar instala con copia de seguridad reversible
python instalar_ponte.py --kit "<kit legado>" --remover simula la desinstalación
python instalar_ponte.py --kit "<kit legado>" --remover --aplicar deshace la instalación
python instalar_ponte.py --kit "D:\Otra carpeta" ...
```

Define `WARONE_LEGACY_KIT` o pasa `--kit` en cada comando. Para cambiar una versión instalada:
`--remover --aplicar` y después `--aplicar`.

### Qué hace la instalación, todo dentro del kit

| Paso | Archivos |
|---|---|
| Copia 5 archivos nuevos | `admin_ponte.lua` en `Warface\Game\Scripts`; `admin_ponte.js`, `admin_ajuda.js`, `admin_nomes.js` y `admin_nomes.json` en `IgEmulator\Masterserver\scripts` |
| Crea la carpeta de las peticiones | `Warface\Game\Scripts\admin_ponte` |
| Conecta el script con el juego | Una línea más en `main.lua` |
| Traduce y amplía los comandos | `modules\admin_cmd.js`: respuestas en portugués, 6 comandos nuevos, protección contra errores |
| Traduce el ruso que quedaba | 9 archivos del emulador, casi todo comentarios o código desactivado. No cambia ninguna regla |
| Deja la carpeta de las peticiones fuera del paquete de los jugadores | Un bloque marcado en `_scripts\GERAR-MANIFESTO.ps1` y `_scripts\EMPACOTAR.ps1`, cuando el kit los tiene |

La desinstalación devuelve cada archivo a como estaba. Si alguien editó uno de ellos después de la
instalación, deshace solo sus propias partes y conserva la edición; en `main.lua` y `admin_cmd.js`, que
recibieron partes nuevas, se detiene y avisa.

### Después de instalar o desinstalar

Hay que reiniciar los Masterservers y, a continuación, los servidores dedicados (un servidor dedicado
puede no volver a registrarse solo):

```
powershell -File ferramentas\reiniciar_masterservers.ps1 -Kit "<kit>" -Aplicar
powershell -File ferramentas\reiniciar_servidores_de_partida.ps1 -Aplicar
```

Los dos reinician cada proceso con los mismos argumentos de antes y se niegan a ejecutarse si hay un juego
abierto.

## Configuración de la consola

El archivo `ConsoleWarOne\config.txt` vale la próxima vez que se abra el juego.

| Clave | Por defecto | Qué es |
|---|---|---|
| `tecla_abrir` | `aspas` | La tecla que abre y cierra. Nombres: `aspas` (la tecla debajo de Esc), `F1` a `F12`, `insert`, `home`, `end`, `pause`, `delete`, `nenhuma` (ninguna), o el número de la tecla |
| `tecla_abrir_2` | `F1` | Segundo atajo predeterminado; usa `nenhuma` para desactivarlo |
| `aviso_segundos` | `5` | Durante cuántos segundos aparece el aviso de las teclas en la parte superior de la pantalla al abrir el juego. Con `0` no aparece |
| `escala` | `auto` | Tamaño de las letras: `auto` (según la altura de la pantalla) o un número de 0.8 a 2.0 |
| `opacidade` | `0.94` | Opacidad de la ventana, de 0.3 a 1 |
| `seta_do_mouse` | `auto` | `auto` usa el puntero de Windows cuando el juego lo deja visible y dibuja el de la consola cuando el juego lo oculta. `console` lo dibuja siempre. `sistema` usa siempre el de Windows |
| `aviso_de_memoria` | `1500` | Umbral de margen de commit en MB, no de RAM física libre. Avisa cuando puedan fallar nuevas asignaciones. Con `0` no avisa |
| `idioma` | `pt` | Idioma de la interfaz: `pt`, `en`, `es`, `ru` o `zh`. También se cambia con el botón de la bandera, en lo alto de la ventana, y entonces vale al instante |
| `imagens` | `sim` | Muestra la imagen del objeto, de la caja o del logro en las listas del panel. `nao` lo desactiva. Necesita el archivo `imagens.bin` (ver abajo) |

## Las imágenes de las listas

Con el archivo `imagens.bin` en la carpeta `ConsoleWarOne`, el panel muestra la imagen del arma, del objeto,
de la caja o del logro cuando el ratón pasa por una línea de la lista. Sin el archivo el panel funciona
igual, solo que sin imágenes.

Las imágenes son del juego, por eso el archivo no viene en el paquete: cada instalación genera el suyo, a
partir de los archivos del propio juego.

```
python ferramentas\gerar_imagens.py GAMEDATA --saida "D:\Juego\Bin32Release\ConsoleWarOne\imagens.bin"
```

- `GAMEDATA` es el `GameData.pak` del juego ya abierto: un `.zip` normal o una carpeta. El paquete del juego
  viene cifrado y este repositorio no trae ninguna herramienta para abrirlo.
- Necesita Python con el paquete Pillow en una versión que grabe DXT5 (comprobado con la 12.2).
- El archivo ocupa unos 19 MB: 917 de los 922 objetos, las 27 cajas y los 432 logros. En memoria solo queda
  el índice. La imagen se lee cuando pasa el ratón, y solo se guardan las 12 últimas.
- Después de generarlo, pulsa **Recargar** en la pestaña Panel o abre el juego de nuevo.
- `REMOVER.bat` borra el archivo junto con la carpeta `ConsoleWarOne`.

## Si algo no funciona

| Qué pasa | Qué mirar |
|---|---|
| El aviso de las teclas no aparece al abrir el juego | ¿Se abrió el juego con una cuenta del equipo? En otra cuenta la DLL queda apagada a propósito. Después, mira si existe `ConsoleWarOne\registro.log`: si no existe, la DLL no se cargó |
| La consola se abre y dice que no reconoció el juego | `Game.exe` no es el de la versión `1.11700.452.21500` |
| Un comando de administrador se queda sin respuesta | ¿Estás en el lobby, con la cuenta de administrador? ¿Se instalaron los comandos nuevos en el servidor y se reiniciaron los servidores? |
| `pausar` responde que el servidor dedicado no confirmó | El servidor dedicado no se reinició después de instalar los comandos |
| El puntero del ratón desaparece con la consola abierta | Escribe `seta_do_mouse = console` en `config.txt` y cuenta el caso, con el `registro.log` |
| El juego se cierra solo con un error de memoria | Mira la memoria del equipo. El cliente es de 32 bits y se cierra cuando Windows se queda sin memoria que entregar |

El `registro.log` se reescribe cada vez que se abre el juego y dice qué reconoció la consola, qué teclas
valen y quién está dibujando el puntero del ratón. El de la vez anterior queda guardado en `registro.anterior.log`, y cada uno tiene un tope de 256 KB.
