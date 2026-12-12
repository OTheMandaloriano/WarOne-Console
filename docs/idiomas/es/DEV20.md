# Cliente DEV20 x64
El instalador universal lee `instalador/alvos.json`, detecta V1 x86 o DEV20 x64 según el `Game.exe` elegido y comprueba los hashes. Instala cada cliente en una carpeta separada.

Este destino está separado del cliente legado de 2015. Compila una DLL x64 para `GameClient\Bin64\Game.exe` y conserva la implementación antigua en `dll\compilar.bat`.

## Identidad validada

| Módulo | Versión | Tamaño de imagen | SHA-256 |
|---|---|---:|---|
| `Game.exe` | `1.22400.5519.45100` | `0x4D000` | `5359D542CB587F3F177F8C2EB4C5C0F44A36E93C3D8D90E74426988962102507` |
| `CrySystem.dll` | `1.22400.5519.45100` | `0xD90000` | `97E9A829C17B2B2CA11B92424FF643CE9A050D4E1A7687BE990441E1D6E7CC01` |
| `CryGame.dll` | `1.22400.5519.45100` | `0xF16000` | `3692C3D0F928B96F9107041EF160D67D5EC7D10CD7CEB91B3BFDF731FF663852` |
| `CryOnline.dll` | `1.0.0.1` | `0x162000` | `21269613210714CE2AADB75A01CA89AE44A525003C7A11435198152864B98704` |

El resolver comprueba PE x64, tamaño de imagen y hash del archivo. También comprueba las firmas y los slots usados de `IConsole` en `CrySystem.dll`; los RVA están en `dll\src\dev20_build.h`. No son VA de ejecución.

## Consola y panel

- El proxy x64 reenvía los demás exports al `d3d9.dll` de Windows y sigue las interfaces D3D9/D3D9Ex que crea el juego.
- El proxy se activa solo para el hash/build DEV20 y reenvía procesos de servidor/dedicado; no depende de `-uid`. El Masterserver sigue autorizando `admin_cmd`.
- El proxy se activa después de validar el hash/build DEV20 y los flags de servidor dedicado; no depende de `-uid` en la línea de comandos. El Masterserver sigue autorizando `admin_cmd`.
- Antes de instalar hooks, el proxy se fija hasta el fin del proceso; así siguen válidas las vtables y el callback admin que apuntan a la DLL.
- `Present`, `Reset`, `PresentEx` y `ResetEx` se interceptan en vtables COM. La copia conserva los slots públicos y recorre regiones adyacentes de la misma asignación, hasta 2.048 entradas ejecutables, para preservar métodos privados. La longitud exacta de la cola sigue siendo desconocida; cada hook registra si se instaló. No se usa la tabla antigua de 320 entradas ni el ensamblador x86.
- La pestaña Variables tiene dos vistas con búsqueda: las CVars actuales de `IConsole::VisitVariables` y los nombres del árbol actual de `IConsole`. `?texto` busca nombres dentro de WarOne; selecciona un nombre y pulsa **Ayuda nativa**, o escribe `nombre ?`, para consultar IConsole y mostrar la salida capturada por `IOutputPrintSink` en la pestaña Console.
- El panel predeterminado tiene 13 grupos y 118 controles, con búsqueda por etiqueta/nombre/comando y marcas para candidatos no confirmados. Enviar `g_cheats` al dedicado no desactiva el anti-cheat; la DLL conserva la protección `CHEAT` del juego.
- La pestaña Cheats reúne acciones curadas y CVars marcadas `CHEAT`; el árbol de la consola muestra nombres dinámicos de `IConsole`. Los toasts indican “enviado” y la acción, sin afirmar éxito antes de recibir respuesta/lectura.
- WarOne usa por defecto comillas/Ё y F1; F2/F3 no son atajos del overlay. Hay informes de que F1 también activa la cámara en un contexto, pero no encontré ese bind en los PAK ni en `online.cfg` revisados. WndProc consume mensajes de las teclas configuradas y ahora también las reserva en `WM_INPUT`. No se filtra la ruta `GetAsyncKeyState` y el bloqueo DirectInput sigue sin confirmarse porque `DINPUT.dll` no estaba cargada.
- El render D3D9, el handler WndProc de ImGui y el ciclo `Reset` comparten una sección crítica recursiva. Una excepción SEH del overlay registra su dirección y el hilo, desactiva los siguientes frames del overlay y deja que Game continúe.
- El monitor distingue la RAM física libre (`ullAvailPhys`) del margen de commit de Windows (`ullAvailPageFile`). `aviso_de_memoria` mide el commit, no la RAM física; un margen bajo puede impedir nuevas asignaciones.
- La lectura y la ejecución usan `ICVar::GetString` e `IConsole::ExecuteString`; los mensajes síncronos del motor se capturan mediante `IConsole::AddOutputPrintSink`. WarOne ejecuta en modo silencioso para no repetir la línea en la consola nativa. El juego conserva sus propias reglas, incluida la protección `CHEAT`.
- Las listas de objetos, cajas y logros se generan desde `XmppServer`, los XML de DEV20 y `Portuguese.pak`; la búsqueda por nombre interno sigue disponible cuando no hay traducción.


## Diagnóstico de cierres

Hasta el 11/12/2026 a las 00:30, el registro de Aplicación contiene 11 fallos `c0000409` en `ucrtbase.dll+0xA527E`, con parámetro 1 igual a `7` (`FAST_FAIL_FATAL_APP_EXIT`); también se registraron `c0000374` y `c0000005`. El código fail-fast no demuestra falta de RAM y los informes WER archivados solo contienen `Report.wer`, sin pila ni dump del crash. [Microsoft documenta `0xC0000409` como fail-fast](https://learn.microsoft.com/en-us/shows/inside/c0000409).

En el snapshot del 11/12/2026 a las 00:50, el margen de commit bajó a 1.000 MB, la RAM física a 602 MB y Game reservaba 1.863 MB de commit; a las 00:51, el margen se recuperó hasta 2.780 MB. Esto demuestra presión de memoria en esa sesión, pero no identifica la causa del fallo WER. La build actual serializa Present, WndProc y Reset; la interfaz inició con tres hooks D3D9 confirmados. Durante la depuración, x64dbg pausaba repetidamente Game en excepciones de primera oportunidad en `gdi32full.dll`; al desconectarlo, el proceso volvió a responder. Esto explica la sesión sin respuesta bajo el debugger, no los fail-fast anteriores.

## Comandos administrativos
El inventario completo de las funciones del panel, comandos administrativos, presets de testmode y candidatos de CVar de los PAK está en el [catálogo de la build DEV20](../../../catalogos/dev20/1.22400.5519.45100/catalogo.md). Separa nombres estáticos de registros runtime; usa Árbol del console para ver la lista activa de la sesión.


El cliente usa el handler XMPP `admin_cmd` de `CryGame.dll`; el servidor sigue decidiendo el acceso. El dispatcher activo es `XmppServer\Masterserver\modules\admin_cmd.js`.

| Comandos | Estado en el backend activo |
|---|---|
| `help`, `item`, `giveitem`, `caixas`, `premios`, `chances`, `findachievements`, `giveachievement`, `online`, `kick`, `ban`, `king` | Implementados en el Masterserver |
| `observer`, `funmap` | Usan los protocolos nativos de la sala y mantienen las comprobaciones de líder y estado de la partida |
| `screen` | Envía una solicitud al servidor dedicado; XmppServer no guarda ni devuelve la imagen |
| `test1` | Comando de prueba heredado: intenta enviar `rg01_shop` y `rg01_zsd01_shop` al perfil admin; responde antes de confirmar la notificación |
| `tu` | En la sala actual, marca el perfil admin como no listo e incrementa la revisión de la sala |
| `pausar`, `soltar` | `admin_cmd.js` escribe solicitudes para `admin_ponte.lua`; Lua solo acepta `sys_AI 0/1`, confirma el valor y libera la IA al cambiar la misión. El instalador DEV20 conserva el bootstrap compilado: redirige la carga de `scripts/Tweaks.lua` a `scripts/WarOneTweaks.lua`; el wrapper carga el Tweaks original y después el puente. |

Simula con `python servidor\instalar_ponte_dev20.py --workspace "<workspace>"`. Añade `--aplicar` para guardar copias del PAK y de los archivos del Masterserver, instalar `Scripts\admin_ponte.lua` y `Scripts\WarOneTweaks.lua`, crear la carpeta de solicitudes y definir `admin_ponte.pasta`. `--remover --backup <carpeta>` restaura los originales si los archivos instalados no cambiaron. El instalador no sustituye el PAK mientras Game.exe o DedicatedServer.exe lo mantienen abierto.

Los PAK contienen nombres de CVar y `cl_ds_command` en presets de testmode, pero eso no prueba su registro en el cliente de producción. En la captura de runtime enviada en una prueba, `?hack` lista `cl_hack_sway` (no `cl_hack_sway_h`) y `g_hack_magnet_offset` está en 10; el panel usa el nombre observado, conserva el antiguo como candidato sin confirmar y ofrece 4 y 10 para la distancia. La búsqueda textual no encontró binds F1/F2/F3 en las entradas PAK/config revisadas; el origen de la cámara asignada a F1 sigue sin identificar. `r_GetScreenShot` sigue como candidato no confirmado. `test1` y `tu` ya aparecen en el panel y en `/remote help`.

`XmppServer\Masterserver\scripts\admin_nomes_dev20.json` se genera con el paquete para evitar recorrer el PAK y miles de XML dentro del bucle del Masterserver.

## Compilar y empaquetar
El ZIP universal se crea con `ferramentas/empacotar.ps1`; incluye las DLL de V1 y DEV20 en carpetas separadas y omite los PAK y `imagens.bin`.

En PowerShell:

```powershell
.\dll\compilar.bat
.\dll\compilar-dev20.bat "<workspace>"
powershell -File .\ferramentas\empacotar.ps1
```

El resultado está en `dll\saida\DEV20-x64\`: `d3d9.dll`, `ConsoleWarOne` con `dados.txt`, `painel.txt`, `config.txt` e `imagens.bin`, y `Servidor\AdminPonte` con `admin_ponte.lua`, `admin_ponte.js` y `WarOneTweaks.lua`. `GameData.pak` y `GameScriptsC_x64.pak` son ZIP en esta build. Para regenerar solo los datos:

```powershell
python .\ferramentas\gerar_dados_dev20.py --workspace "<workspace>" --verbose
```

El generador de listas lee `<workspace>\XmppServer\Masterserver\cache_json\items.json`; el de imágenes lee `<workspace>\GameClient\Game\GameData.pak` directamente como ZIP. Las vistas previas cubren los iconos presentes en los assets de esta versión.

Al 2026-12-12, WER registró dos fallos distintos: c0000409 en ucrtbase.dll después de escribir cl_hack_recoil y luego c0000005 en cryaction.dll+0x5c4b8 al entrar en bw_hideout. El último Game.log muestra no_masterserver y los envíos de cl_ds_command g_cheats 1/0 fallidos antes de cargar el mapa local. El análisis estático confirma una lectura por puntero nulo en 0x10; el llamador sigue sin identificar porque WER no conservó el dump. La proxy D3D9 estaba cargada, pero eso no demuestra que causara el fallo. El paquete universal 2.0.0-rc.3 es local y no está publicado; la protección de CVars remotas está instalada, pero la estabilidad en el juego aún debe validarse.
