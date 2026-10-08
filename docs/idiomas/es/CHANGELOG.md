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

## [Sin publicar]

### Añadido

- Pantalla **Probabilidades de las cajas** en el grupo Warbox del panel: se elige la caja y la tabla muestra cada premio con la probabilidad original, la actual y la media (1 de cada N). Cambiar un premio ajusta los otros del grupo en la misma proporción, la garantía también se ajusta, y **Restaurar el original** lo deshace. En el servidor es el comando nuevo `chances`: el ajuste vive en `admin_chances.json`, vale al instante y no toca los archivos del emulador.
- La consola sigue el idioma: al cambiar la bandera, las líneas ya escritas cambian también, y las respuestas de los comandos de administrador aparecen en el idioma elegido (73 respuestas conocidas; el texto del comando `ajuda` sigue en portugués).
- Botón **Limpiar** en la pestaña Consola, al lado de Enviar.
- Imagen del arma, del objeto, de la caja o del logro en las listas del panel: aparece al lado de la lista cuando el ratón pasa por una línea, y junto al puntero cuando el campo ya tiene algo elegido. Las imágenes vienen del archivo `imagens.bin`, que cada instalación genera a partir de los archivos del propio juego con `ferramentas\gerar_imagens.py` (el archivo no viene con la consola). En memoria solo queda el índice: la imagen se lee cuando pasa el ratón y solo se guardan las 12 últimas. La clave `imagens` de `config.txt` lo desactiva.
- Cambio de idioma en la propia ventana: portugués, inglés, español, ruso y chino, con el botón de la bandera arriba a la derecha. La elección se guarda en la clave `idioma` de `config.txt`. Las respuestas del servidor y los nombres de los objetos siguen en portugués.
- Aviso de memoria: la consola mide la memoria de Windows y avisa en lo alto de la pantalla cuando está a punto de acabarse, antes de que el juego se cierre solo. La clave `aviso_de_memoria` de `config.txt` fija el límite en megabytes (1500 por defecto; 0 lo apaga).
- El registro guarda la sesión anterior en `registro.anterior.log` y tiene un tope de 256 KB por sesión. Una caída por una excepción no tratada deja una línea con el código, el módulo, la dirección y la memoria libre.
- Iconos (Font Awesome 6 Free, incluida dentro de la DLL) en las pestañas, los grupos y las acciones.

### Cambiado

- Las imágenes de la documentación existen ahora en cada uno de los cinco idiomas: 16 pantallas por idioma, tomadas dentro del juego con la consola en ese idioma.
- La interfaz vuelve a ser la de la propuesta visual. Las letras salían un cuarto más pequeñas de lo dibujado (la biblioteca mide la letra por la altura de la línea, y la propuesta por el cuerpo): ahora salen del tamaño correcto. El título está dibujado, con la marca, la versión, el idioma y el botón de cerrar; el aviso de apertura muestra las teclas como teclas; las listas tienen la flecha fina; el nombre de la variable queda debajo de la etiqueta; el estado del envío (esperando, sin respuesta) aparece junto al control.
- La lista de misiones dice el tipo con todas las letras (Cooperativa fácil, Supervivencia, Entrenamiento, Cyber Horde), y la búsqueda de las listas empieza vacía cada vez que se abre.
- El panel se ajusta a cualquier ancho de ventana: en una ventana estrecha el carril queda solo con los iconos, la etiqueta sube encima de los campos y el campo que no cabe baja de línea. El pie se convirtió en una barra de estado por segmentos, con icono y texto corto.
- Nuevo aspecto de la ventana: la pestaña Painel gana un carril de grupos, separados en Equipe (equipo) y Meu jogo (mi juego); los botones sin campos llevan el nombre de la acción; la línea que se va a enviar aparece debajo de la entrega; `ban` y `@all` piden confirmación; un pie muestra el estado del juego y la memoria libre.
- Contraste: la acción principal pasa a ser ámbar con texto oscuro, la pestaña activa se marca con un subrayado y los campos tienen borde. Los colores y las medidas están en `dll/src/tema.h`.
- El puntero del ratón se comprobó en una partida de verdad y salió de la lista de limitaciones.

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
