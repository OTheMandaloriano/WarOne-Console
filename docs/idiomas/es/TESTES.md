<!-- idiomas -->
<p align="right">
<a href="../../TESTES.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/TESTES.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="TESTES.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/TESTES.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/TESTES.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Pruebas

Cuatro conjuntos de pruebas y dos comprobaciones se ejecutan sin el juego y sin el servidor. Un quinto
conjunto se ejecuta dentro del juego, con un guion.

| Prueba | Comando | Qué usa |
|---|---|---|
| La DLL fuera del juego | `powershell -File dll\testes\rodar_teste.ps1` | Un programa que imita al juego |
| El instalador de la consola | `powershell -File instalador\testes\testar_instalador.ps1` | Una carpeta de juego falsa |
| Los comandos de administrador | `python servidor\testes\teste_instalador.py --kit "<kit>"` | Una copia de los archivos del kit y Node |
| El puente con el servidor dedicado | `python servidor\testes\teste_ponte.py` | El motor del juego imitado |
| El ajuste de las probabilidades de las cajas | `node servidor\testes\teste_chances.js` | Solo Node |
| Higiene del repositorio | `python ferramentas\conferir.py` | Solo los archivos del repositorio |
| Las traducciones | `python ferramentas\idiomas.py` | Solo los archivos del repositorio |

Todas terminan con `RESULTADO: tudo certo` (resultado: todo bien) y código de salida 0, o dicen qué falló.

## La DLL fuera del juego

`hospedeiro.exe` hace lo que hace el juego: carga `d3d9.dll` por su nombre, desde su propia carpeta, crea
el dispositivo de vídeo, lee teclado y ratón por el DirectInput de `DINPUT.dll` y presenta cuadros. La
consola se maneja con un guion y fotografía cada pestaña.

Qué se comprueba:

- la DLL tiene las 8 funciones que el juego busca por nombre, y las reenviadas responden;
- los estados del dispositivo vuelven a como estaban después de que la consola dibuja;
- todos los cuadros se presentan sin error, y el teclado por DirectInput sigue funcionando;
- reiniciar el dispositivo con otra resolución funciona con la consola cargada;
- **el puntero del ratón**: con el puntero de Windows oculto, la consola dibuja el suyo en el punto
  correcto (la prueba busca el puntero en la captura); con el puntero de Windows visible, no dibuja ninguno;
- **el aviso de las teclas** desaparece solo;
- **el registro y el aviso de memoria**: el registro de la sesión anterior queda guardado, se anotan la caída
  y la recuperación de la memoria, la línea de fallo sale con el código, el módulo y la dirección, y el aviso aparece en pantalla;
- **el cambio de idioma** vuelve a dibujar el panel (capturas en ruso y en chino);
- **la imagen de la opción bajo el ratón**: con un archivo de imágenes de mentira, el guion pone el ratón en
  un campo ya elegido y en una línea de la lista abierta, y la prueba cuenta en la captura los puntos de la imagen;
- con otra cuenta (`-uid 7`) y como servidor dedicado (`-server`) la DLL queda inerte: no escribe ni el
  registro.

Las capturas quedan en `dll\saida\ConsoleWarOne\foto_N.png`. La prueba también copia a `dll\dados` el panel
y la configuración por defecto que creó la DLL, que son los que lleva el instalador.

## El instalador de la consola

Arma una carpeta de juego suelta y un kit de servidor falso en una carpeta temporal, y pasa por 37
comprobaciones:

- simular no escribe nada;
- instalar, instalar de nuevo, actualizar, quitar, quitar de nuevo;
- después de cada desinstalación la carpeta es **idéntica, byte por byte**, a la que era antes de instalar;
- el juego falso se abre con la consola instalada, y la consola no crea nada fuera de la carpeta
  `ConsoleWarOne`;
- con el juego abierto, la desinstalación se niega;
- un panel y una configuración editados no se cambian en una actualización; los antiguos por defecto, sin
  editar, sí;
- un `d3d9.dll` de otro programa se guarda y se devuelve idéntico;
- si otro programa cambió `d3d9.dll` después, la desinstalación se detiene y no borra lo que no es suyo;
- un `Game.exe` sin un objetivo correspondiente en el manifiesto (arquitectura/hash) y una carpeta sin `Game.exe` son rechazados;
- en el kit, los dos guiones siguen en ASCII y CRLF, se ejecutan, pasan a dejar fuera la DLL y la carpeta
  de la consola, y vuelven idénticos al desinstalar, incluso con el bloque de los comandos en el mismo lugar.

## Los comandos de administrador

Copia a una carpeta temporal los archivos originales que la instalación modifica, instala en esa copia y
carga el `admin_cmd.js` instalado en el Node del kit, con el resto del emulador imitado. El kit real solo
se lee. Son 118 comprobaciones:

- simular no escribe nada; la instalación conserva el CRLF de los archivos y hace la copia de seguridad;
- no queda ninguna letra en ruso en las respuestas;
- cada uno de los 16 comandos responde lo esperado, incluidos los casos de error (sin argumento, jugador
  que no existe, fuera de una sala);
- una cuenta no autorizada es desconectada, como antes;
- ninguna de las más de 150 líneas que irían al chat tiene apóstrofo, comillas o raya, y ninguna pasa de
  110 letras;
- la desinstalación devuelve los archivos idénticos a los originales, byte por byte;
- un archivo editado después de la instalación no se deshace a ciegas;
- los dos guiones del kit reciben el bloque de la carpeta de las peticiones, siguen sin errores de sintaxis
  y vuelven idénticos; un kit sin esos guiones se instala igual.

`teste_ponte.py` prueba las dos mitades del puente (el lado del emulador y el script del servidor
dedicado) con el motor del juego imitado.

## Higiene del repositorio

`ferramentas\conferir.py` mira los archivos que entran en el repositorio y busca:

| Qué | Por qué |
|---|---|
| El usuario y el nombre de esta máquina, una ruta dentro de la carpeta de usuario, un correo electrónico | Ningún dato personal entra en el repositorio |
| Una contraseña, token o clave escritos con su valor | Ningún secreto entra en el repositorio |
| Rayas y guiones largos | Este proyecto no los usa |
| Un `.ps1` con acentos y sin la marca de UTF-8 | Windows PowerShell lo lee como ANSI sin la marca y estropea los acentos |
| Un `.bat` fuera de ASCII o sin CRLF | `cmd` estropea los acentos y falla en los bloques de varias líneas |
| Un binario, o un archivo de más de 1 MB | La DLL lista sale en los paquetes de versión, no en el historial |

El usuario y el nombre de la máquina se leen del entorno en el momento de comprobar: no quedan escritos en
ningún sitio. `--corrigir` arregla por sí solo la marca de UTF-8 y los finales de línea.

`ferramentas\idiomas.py` comprueba la documentación en los cinco idiomas: cada traducción tiene que
existir, tener la misma estructura que el original en portugués (títulos, bloques de código, tablas,
listas y avisos) y enlaces que llevan a archivos que existen. Con `--atualizar` reescribe la fila de
banderas de cada documento y la tabla de documentos de los README.

## Dentro del juego

La consola tiene un guion de pruebas, detenido en el uso normal. Solo se ejecuta si la variable de entorno
`WARONE_CONSOLE_TESTE` existe cuando se abre el juego. Trae pasos separados por punto y coma:

| Paso | Qué hace |
|---|---|
| `esperar=segundos` | Espera |
| `esperarjogo` | Espera a que el juego sea reconocido (3 minutos como máximo) |
| `abrir`, `fechar` | Abre y cierra la consola |
| `aba=0..3` | Console, Painel, Variáveis, Ajuda |
| `texto=...` | Deja el texto escrito en el campo de la consola |
| `linha=...` | Envía la línea, como si se hubiera escrito |
| `campo=Etiqueta\|N\|valor` | Rellena el campo N (empezando en 0) del control del panel con esa etiqueta |
| `missoes` | Pide al servidor la lista de misiones, como hace el panel cuando se abre la lista |
| `mouse=x,y` | Pone el ratón de la consola en ese punto |
| `sobre=Etiqueta\|N` | Pone el ratón de la consola sobre el campo N del control del panel con esa etiqueta |
| `sobre=linha` | Pone el ratón de la consola sobre la primera línea de la lista que esté abierta |
| `grupo=Título` | Lleva el panel hasta el grupo con ese título (el que está escrito en `painel.txt`) |
| `clique` | Pulsa y suelta el botón izquierdo donde está el ratón de la consola |
| `digitar=texto` | Escribe en el campo que tenga el teclado |
| `rolar=pasos` | Gira la rueda del ratón (un número negativo baja) |
| `seta=escondida` | Finge que el juego ocultó el puntero de Windows (`visivel` finge lo contrario, `normal` lo deshace) |
| `andar=dx,dy` | Finge un movimiento del ratón leído por DirectInput |
| `idioma=código` | Cambia el idioma de la interfaz (`pt`, `en`, `es`, `ru`, `zh`) sin escribir en `config.txt` |
| `janela=ancho,alto` | Da ese tamaño a la ventana de la consola |
| `memoria=megabytes` | Simula el margen de commit disponible de Windows (un número negativo lo deshace) |
| `falha` | Escribe en el registro una línea de fallo de ejemplo |
| `foto` | Guarda el cuadro terminado como `ConsoleWarOne\foto_N.bmp` |

Mientras el guion se ejecuta, el juego no recibe teclado ni ratón y las teclas de abrir no valen. Quien
esté usando el equipo durante la prueba no cambia el resultado ni pulsa nada en el juego sin querer.

> [!NOTE]
> En el kit, con los servidores dedicados en la misma máquina, el juego pregunta "There is already an
> application running. Do you want to start another one?" cada vez que se abre. Es del propio juego, y la
> respuesta es Sí.

### Qué se comprobó en el juego, el 6 de octubre de 2026

Cliente `1.11700.452.21500`, ventana de 1600 por 900, con la sesión iniciada en la cuenta 1, en el lobby.

| Qué | Resultado |
|---|---|
| El juego reconocido | 1.749 variables leídas, 231 protegidas, 9 comandos del juego |
| Comandos de administrador por la consola | `online`, `ajuda`, `premios m249` y `funmap` respondieron en portugués |
| Lista de misiones en el panel | 14 misiones, pedidas en silencio: no apareció nada en la consola ni en el chat |
| Listas de selección con búsqueda | La lista de equipamiento se abrió y filtró: 33 de 171 con la palabra colete |
| Puntero del ratón en el lobby, consola abierta | El puntero de Windows visible, con forma de flecha, en 30 de 30 mediciones, y la consola siguiendo su posición |
| Puntero del ratón con el puntero de Windows oculto | El puntero de la consola dibujado en el punto correcto, comprobado en la captura en 5 posiciones |
| Movimiento por DirectInput | El juego lee el ratón por el estado del dispositivo, y la consola recibió el movimiento por ahí |
| Aviso de las teclas | Aparece al abrir el juego y ya no está en pantalla segundos después |
| Puente con el servidor dedicado | `pausar` y `soltar` ejecutados en los cuatro servidores dedicados del kit |
| Puntero del ratón en una partida de verdad | El 7 de octubre de 2026, en una partida PvE: el puntero de la consola apareció y siguió al ratón. Lo comprobó quien lleva el servidor; el registro muestra a la consola asumiendo el puntero cuando el juego escondió el de Windows |

Lo que **no** se comprobó:

| Qué | Por qué |
|---|---|
| `pausar` y `soltar` escritos dentro de una partida | Los dos se ejecutaron directamente en los cuatro servidores dedicados, y ya se habían usado por el chat, en una partida, en una versión anterior |
| `giveitem`, `kick`, `ban` y los demás que cambian una cuenta | Solo en las pruebas en seco: en el juego cambiarían la cuenta de alguien |
