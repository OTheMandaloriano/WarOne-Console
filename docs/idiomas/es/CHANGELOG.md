<!-- idiomas -->
<p align="right">
<a href="../../../CHANGELOG.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/CHANGELOG.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="CHANGELOG.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/CHANGELOG.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/CHANGELOG.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Historial de cambios

El formato sigue [Keep a Changelog](https://keepachangelog.com/es-ES/1.1.0/) y las versiones siguen el
[versionado semántico](https://semver.org/lang/es/).

## [Unreleased]

### Documentación

- El README y las guías describen V1 y DEV20, ofrecen páginas de consulta de objetos y Warbox en los cinco idiomas y explican que los nombres del juego se mantienen en portugués.
- La documentación de seguridad distingue el control de cuentas de V1, la validación de build de DEV20 y la autorización del Masterserver; la licencia MIT tiene resúmenes informativos localizados.
- El código de conducta y la política de seguridad ahora describen la distribución pública comunitaria y el canal privado para informar vulnerabilidades en los cinco idiomas.
- Las páginas de compatibilidad y estado distinguen la V1 estable de DEV20 RC3 y explican por qué se rechazan las builds desconocidas.

## [2.0.0-rc.3] - 2026-12-12

### Corregido

- Los interruptores remotos distinguen los estados activado, desactivado, pendiente y sin lectura; las solicitudes sin confirmación salen del estado pendiente y la consulta automática deja de emitir avisos internos de timeout.
- El marcador pendiente ahora contrasta con el riel ámbar; las consultas de probabilidades usan correctamente el prefijo reservado y no pasan por la búsqueda de comandos nativos.
- Los interruptores sin lectura mantienen un indicador tenue a la izquierda y la etiqueta **Sin lectura**; los pendientes usan riel oscuro, borde ámbar e indicador claro.
- La lectura remota quita la etiqueta `estado :` antes de interpretar valores; las respuestas de probabilidades ahora llevan un solo token de correlación.
- El prefijo interno de probabilidades usa literales separados para evitar el escape C++ `\x01c`; los interruptores pendientes muestran un riel oscuro y un indicador contrastado.
- La enumeración de `IConsole` ya no se repite cada 15 segundos; WER registró un fast-fail dos segundos después del último escaneo, pero no hay un volcado que pruebe causalidad.
- La pestaña Logs combina líneas nuevas de `Game.log` con la salida nativa de `IConsole`, filtra por origen/nivel y usa un búfer limitado.
- El inventario DEV20 se relee cuando `admin_cmd` queda listo, al abrir Panel/Cheats/Variables y una vez cuando responde una sala local; los nombres ausentes se indican como ausentes del inventario actual. Los interruptores remotos explican si falta sala o servidor dedicado.
- El estado sin sala ahora indica que Masterserver no asoció la sesión a una sala; el interruptor permanece bloqueado para no enviar comandos a otro dedicado.
- La búsqueda del panel queda alineada con la columna de controles, con el icono y el campo integrados.
- El instalador universal detecta V1 x86 o DEV20 x64 por arquitectura y hash; `-Alvo` permite elegir explícitamente. El empaquetador crea un ZIP con ambas DLL separadas y excluye PAKs e `imagens.bin`.
- Se bloquean los valores positivos de `cl_hack_recoil` tras el cierre de `Game.exe`; la inmortalidad identifica la lectura del dedicado como estado de la CVar, sin afirmar un efecto en el jugador. Los avisos muestran el detalle de respuesta.
- `cl_ds_command` con una CVar remota solo se envía tras una lectura reciente de sala/servidor; los interruptores remotos permanecen deshabilitados si el estado es desconocido o antiguo.
- El paquete y el instalador universales detectan V1 x86 o DEV20 x64 mediante el manifiesto; cada carpeta recibe solo su DLL compatible y el paquete excluye PAK e `imagens.bin`.

### Limitaciones

- El juego identifica la proxy D3D9 como `CHEAT: library_location`; WarOne no suprime el aviso ni modifica la verificación del juego.

## [2.0.0] - 2026-12-10

### Añadido

- Destino x64 separado para Warface DEV20 `1.22400.5519.45100`, con identidad PE, hashes, tamaños de imagen y RVA validados en `dll/src/dev20_build.h`.
- Enumeración dinámica de CVars mediante `IConsole::VisitVariables`, listado de comandos desde el árbol actual de la consola y ejecución mediante `IConsole::ExecuteString`; se mantienen las protecciones `CHEAT` del juego.
- Handler XMPP `admin_cmd` de DEV20 conectado a la consola y al callback de respuesta, conservando la autorización del Masterserver.
- Compilación y paquete x64 en `dll/saida/DEV20-x64`, con datos del panel generados desde los catálogos DEV20 actuales.
- Búsqueda del panel DEV20 por etiqueta/CVar/comando, pestaña Cheats y árbol `IConsole` buscable, 13 grupos y 118 controles; los toasts distinguen comandos en cola de éxitos confirmados. El atajo predeterminado conserva comillas/Ё y F1.
- Catálogo Markdown por build en `catalogos/dev20/1.22400.5519.45100/`, con acciones del panel, comandos de Masterserver, presets testmode y 1.823 CVar candidatas únicas de los PAK; la lista runtime se marca por separado.

### Corregido
- La inicialización/renderizado del overlay se serializa entre Present, WndProc y Reset de los dispositivos D3D9; un fallo SEH registra dirección/hilo y desactiva nuevos intentos del overlay.
- Present en varios dispositivos D3D9, el handler WndProc de ImGui y Reset ahora comparten una sección crítica recursiva; un fallo SEH del overlay registra dirección/hilo y desactiva nuevos intentos de renderizado.
- Los toasts ahora respetan el ancho de la pantalla, ajustan el texto y distinguen cola, envío, confirmación, rechazo, fallo local y timeout. El panel solo espera la respuesta admin cuando el dispatcher local está listo y asocia la respuesta al comando correspondiente.
- El panel de probabilidades ahora separa un fallo de envío local de la falta de respuesta del servidor; cada incompatibilidad del callback `admin_cmd` tiene un motivo propio en el registro.
- La validación de `admin_cmd` ahora comprueba el `this` capturado y los invocadores en `+0x60`, `+0x68`, `+0x98` y `+0xA0`; `+0x50` y `+0x88` son campos internos del wrapper, no el `this`.

- `giveitem` usa los handlers DEV20 para monedas, llaves y `meta_game`; rechaza los tipos de objeto sin handler en lugar de informar falsamente que se entregaron. La forma `d` ya no se deduce solo del XML, y se valida la cantidad de aperturas de cajas o paquetes.
- `pausar` y `soltar` usan el puente local con confirmación de `sys_AI`, serialización por servidor y restauración al cambiar de misión. El instalador DEV20 conserva el bootstrap Lua compilado del PAK e integra `WarOneTweaks.lua`, que carga el Tweaks original y después el puente.
- Las respuestas administrativas se asocian al nombre del comando antes de llegar al parser; las solicitudes repetidas del mismo comando se serializan y un timeout ajeno no elimina otra solicitud pendiente.
- El proxy DEV20 no depende de `-uid` local: valida la build/hash y deja la autorización administrativa en el Masterserver. La inicialización de WndProc ya no consulta sincrónicamente el título de la ventana dentro de `Present`.
- La copia de la vtable recorre regiones adyacentes de la misma asignación, hasta 2.048 entradas ejecutables, y registra si se instaló cada hook de dispositivo.
- La disponibilidad local de `admin_cmd` se comprueba cada 500 ms y registra el motivo del fallo; las solicitudes administrativas esperan hasta 15 segundos.
- `funmap` ahora procesa solo el encabezado correcto y las filas numeradas. Los errores del servidor quedan visibles y no borran la lista.

### Limitaciones

- `pausar` y `soltar` usan `admin_ponte.js` con confirmación Lua mediante `sys_AI`. El instalador reversible DEV20 cambia una constante Lua 5.1 del PAK para cargar `WarOneTweaks.lua`, que conserva el Tweaks original y después carga el puente. Dos logs de dedicados confirmaron el inicio de la puente; su efecto real en `sys_AI` aún requiere una prueba en partida. `screen` solo envía la solicitud y el backend no devuelve ni almacena la imagen.
- La validación runtime confirmó `admin_cmd listo` y que `/remote help` devuelve la lista con un toast de respuesta. Las acciones administrativas que modifican el estado aún requieren validación individual.
- La lista PvE depende del documento `warface.cache` con `_id: "missions_pve"`; el Masterserver necesita esa lista para que `funmap` complete el menú. Los comandos de **En observación**, `?hack` y el apóstrofo de munición infinita siguen sin verificación independiente.

## [Sin publicar]

### Añadido

- Pantalla **Probabilidades de las cajas** en el grupo Warbox del panel: se elige la caja y la tabla muestra cada premio con la probabilidad original, la actual y la media (1 de cada N). Cambiar un premio ajusta los otros del grupo en la misma proporción, la garantía también se ajusta, y **Restaurar el original** lo deshace. En el servidor es el comando nuevo `chances`: el ajuste vive en `admin_chances.json`, vale al instante y no toca los archivos del emulador.
- La consola sigue el idioma: al cambiar la bandera, las líneas ya escritas cambian también, y las respuestas de los comandos de administrador aparecen en el idioma elegido (73 respuestas conocidas; el texto del comando `ajuda` sigue en portugués).
- Botón **Limpiar** en la pestaña Consola, al lado de Enviar.
- Imagen del arma, del objeto, de la caja o del logro en las listas del panel: aparece al lado de la lista cuando el ratón pasa por una línea, y junto al puntero cuando el campo ya tiene algo elegido. Las imágenes vienen del archivo `imagens.bin`, que cada instalación genera a partir de los archivos del propio juego con `ferramentas\gerar_imagens.py` (el archivo no viene con la consola). En memoria solo queda el índice: la imagen se lee cuando pasa el ratón y solo se guardan las 12 últimas. La clave `imagens` de `config.txt` lo desactiva.
- Cambio de idioma en la propia ventana: portugués, inglés, español, ruso y chino, con el botón de la bandera arriba a la derecha. La elección se guarda en la clave `idioma` de `config.txt`. Las respuestas del servidor y los nombres de los objetos siguen en portugués.
- Monitor de memoria: la consola muestra por separado la RAM física libre y el margen de commit de Windows; `aviso_de_memoria` vigila el margen para nuevas asignaciones, no la RAM física libre.
- El registro guarda la sesión anterior en `registro.anterior.log` y tiene un tope de 256 KB por sesión. Una excepción no controlada deja una línea con código, módulo, dirección, margen de commit y RAM física disponible.
- Iconos (Font Awesome 6 Free, incluida dentro de la DLL) en las pestañas, los grupos y las acciones.

### Cambiado

- Las imágenes de la documentación existen ahora en cada uno de los cinco idiomas: 16 pantallas por idioma, tomadas dentro del juego con la consola en ese idioma.
- La interfaz vuelve a ser la de la propuesta visual. Las letras salían un cuarto más pequeñas de lo dibujado (la biblioteca mide la letra por la altura de la línea, y la propuesta por el cuerpo): ahora salen del tamaño correcto. El título está dibujado, con la marca, la versión, el idioma y el botón de cerrar; el aviso de apertura muestra las teclas como teclas; las listas tienen la flecha fina; el nombre de la variable queda debajo de la etiqueta; el estado del envío (esperando, sin respuesta) aparece junto al control.
- La lista de misiones dice el tipo con todas las letras (Cooperativa fácil, Supervivencia, Entrenamiento, Cyber Horde), y la búsqueda de las listas empieza vacía cada vez que se abre.
- El panel se ajusta a cualquier ancho de ventana: en una ventana estrecha el carril queda solo con los iconos, la etiqueta sube encima de los campos y el campo que no cabe baja de línea. El pie se convirtió en una barra de estado por segmentos, con icono y texto corto.
- Nuevo aspecto de la ventana: la pestaña Painel gana un carril de grupos, separados en Equipe (equipo) y Meu jogo (mi juego); los botones sin campos llevan el nombre de la acción; la línea que se va a enviar aparece debajo de la entrega; `ban` y `@all` piden confirmación; el pie muestra el estado del juego y el margen de commit.
- Contraste: la acción principal pasa a ser ámbar con texto oscuro, la pestaña activa se marca con un subrayado y los campos tienen borde. Los colores y las medidas están en `dll/src/tema.h`.
- El puntero del ratón se comprobó en una partida de verdad y salió de la lista de limitaciones.
- Console y Logs ahora ajustan el salto de línea a la escala de fuente y al ancho real del panel. Logs descuentan el prefijo del nivel y actualizan sus etiquetas al cambiar el idioma.
- La entrega muestra un resumen legible del jugador y el objeto, sin exponer la sintaxis del comando. Los filtros usan opciones XML dependientes y selectores más grandes; SED aparece sin datos de compatibilidad hasta confirmar un mapeo.
- Las etiquetas del panel son más cortas y están traducidas a los cinco idiomas. Los toggles sin lectura de estado autorizada permanecen pendientes y no muestran éxito confirmado.
- Los tooltips ahora se ajustan al ancho de la ventana y la ayuda de memoria es más breve. Los toggles remotos sin lectura muestran `?` cuando el estado es desconocido; activar y desactivar usan el mismo resaltado pendiente.
- Los toggles remotos ahora leen CVars permitidas del dedicado mediante el puente Lua; el panel muestra Activado/Desactivado tras la lectura. La búsqueda integra el icono y el campo alineado.
- Las respuestas administrativas sin prefijo de estado ahora cierran solo la solicitud pendiente del mismo comando y muestran un aviso genérico; WarOne no las trata como éxito.
- El panel DEV20 genera filtros desde clase XML, `item_category`, `root_type`, slots y relaciones de compatibilidad; los toggles locales esperan la lectura de vuelta y Magnet usa un deslizador. Las acciones sin validar muestran una alerta y las etiquetas largas saltan de línea.
- La salida larga del Console se ajusta en varias líneas; la pestaña Logs separa hasta 512 líneas recientes de `GameClient\\Game.log`. El stdout de `DedicatedServer.exe` pertenece a otro proceso y no está incluido.
- Las consultas de probabilidades llevan un ID por petición y solo confirman al recibir todos los bloques esperados. El handler del Masterserver se actualizó en disco; los procesos activos no se reiniciaron en este cambio.
- Las CVars marcadas `CHEAT` siguen protegidas por el juego y aparecen como solo lectura.

## [1.1.0] - 2026-10-06

Primera versión publicada en este repositorio. Reúne la consola (la DLL) y los comandos de administrador
del servidor, que antes eran dos proyectos separados.

### Añadido

**Consola**

- Panel con **listas de selección con búsqueda**: 350 armas, 171 piezas de equipamiento, 922 objetos en
  total, 27 cajas y 432 logros se eligen por su nombre. Solo se escriben el apodo del jugador y los valores.
- **Lista de misiones recibida del servidor**, pedida en silencio cuando se abre la lista: no aparece nada
  en el chat.
- Control `entrega` en el panel, que arma los cuatro campos de `giveitem` y ya sugiere la forma de entrega
  con la que la tienda vende el objeto.
- Campos entre llaves en la línea de un botón: `{apelido}` para escribir, `{caixa:caixas}` para elegir en
  una lista preparada y `{modo:a=Fácil,b=Difícil}` para elegir entre opciones escritas ahí mismo.
- La DLL **solo se activa en las cuentas del equipo**. En cualquier otra cuenta, y en los servidores
  dedicados, solo reenvía Direct3D: no dibuja, no lee el teclado y no escribe archivos.
- Ajustes `seta_do_mouse` (`auto`, `console`, `sistema`) y `aviso_segundos`.
- La DLL se identifica en las propiedades del archivo (producto Console WarOne, con la versión).

**Comandos del servidor**

- Comando `premios`: los premios de cualquier caja y la probabilidad de cada uno, con los pesos que usa el
  sorteo.
- La carpeta de las peticiones del puente queda fuera del manifiesto y del paquete de los jugadores.

**Instalación y herramientas**

- `INSTALAR.bat` y `REMOVER.bat`: instalan y quitan con dos clics. Al quitar la consola, la carpeta del
  juego vuelve a ser la que era, byte por byte.
- El instalador guarda un `d3d9.dll` de otro programa y lo devuelve al quitar la consola, no cambia un panel
  ni una configuración editados, y rechaza un juego abierto y un juego de 64 bits.
- Pruebas del instalador (37 comprobaciones) y comprobación de higiene del repositorio.
- README y guías en cinco idiomas: portugués, inglés, español, ruso y chino.
- Guion de pruebas dentro del juego, con el juego bloqueado para teclado y ratón mientras se ejecuta.

### Cambiado

- Los archivos de la consola en la carpeta del juego están todos en una sola carpeta, `ConsoleWarOne`,
  junto al ejecutable. Antes estaban sueltos.
- El **aviso de las teclas** aparece en la parte superior de la pantalla al abrir el juego y **desaparece
  solo** a los 5 segundos. Antes se quedaba en pantalla todo el tiempo.
- Las listas del juego solo se copian cuando cambian, y no en cada cuadro.
- Los dos instaladores escriben en los guiones del kit con bloques marcados, y ninguno depende del otro.

### Corregido

- **El puntero del ratón desaparecía con la consola abierta.** El tamaño del puntero que dibuja la consola
  sigue la escala de la interfaz, y la biblioteca redondea ese tamaño hacia abajo: con la pantalla por
  debajo de 1000 píxeles de alto la escala es menor que 1 y el tamaño se quedaba en cero. El puntero se
  dibujaba, pero sin tamaño. Ahora nunca es menor que el normal, y en el lobby el que aparece es el propio
  puntero de Windows.
- El movimiento del ratón que mueve el puntero de la consola no llegaba: el juego lee el ratón por el
  estado del dispositivo, y la consola solo miraba la cola. Con el puntero de Windows oculto, el de la
  consola no se movía.
- La misión elegida en el panel se perdía mientras la lista nueva estaba llegando del servidor.
- El archivo de inicio de sesión de la cuenta 1 del kit traía la contraseña anterior al cambio de
  contraseñas, y el juego se cerraba con "cuenta o contraseña incorrecta".
- Los textos del juego con guion largo pasan a guion corto en las listas: la fuente del panel y el chat no
  tienen ese signo.

### Seguridad

- `d3d9.dll` y la carpeta `ConsoleWarOne` entran en la lista de lo que nunca va a los jugadores, en el
  manifiesto y en el paquete del cliente.
- Ningún comando se envía al servidor solo porque el panel esté en pantalla: la lista de misiones se pide
  cuando la persona abre la lista.

### Conocido

- El puntero del ratón dentro de una partida real no se comprobó. Se comprobó, dentro del juego, el caso
  equivalente con el puntero oculto por simulación.
- La lista completa está en el [README](../README.es.md#limitations).

## [1.0.0] - 2026-10-06

Versión de trabajo, no publicada.

### Añadido

- Consola en la pantalla del juego, abierta con la tecla debajo de Esc o con F1, en cuatro pestañas:
  Console, Painel, Variáveis y Ajuda.
- Lectura de las 1.749 variables de la consola del juego, con el valor actual y la marca de las 231
  protegidas.
- Comandos de administrador por la consola, por el mismo camino del chat, con la respuesta del servidor en
  pantalla.
- Panel definido en un archivo de texto, con botón, casilla, barra, lista y campo de texto.
- En el servidor: `pausar` y `soltar` (el puente con el servidor dedicado), `ajuda` con descripción y
  ejemplos de cada comando, `item`, `caixas`, las respuestas de los comandos traducidas del ruso y los
  nombres en portugués de objetos, logros y misiones.

[1.1.0]: https://github.com/OTheMandaloriano/WarOne-Console/releases/tag/v1.1.0
[2.0.0-rc.3]: https://github.com/OTheMandaloriano/WarOne-Console/releases/tag/v2.0.0-rc.3
