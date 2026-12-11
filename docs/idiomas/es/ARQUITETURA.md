<!-- idiomas -->
<p align="right">
<a href="../../ARQUITETURA.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/ARQUITETURA.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="ARQUITETURA.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/ARQUITETURA.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/ARQUITETURA.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Arquitectura

Cómo entra la consola en el juego, cómo habla con el motor y cómo llega un comando de administrador al
servidor dedicado.

```mermaid
flowchart LR
    subgraph Jogo["Juego de un miembro del equipo (Game.exe, 32 bits)"]
        DLL["d3d9.dll de la consola"]
        MOTOR["Motor del juego"]
        DLL -- "variables y comandos de la consola" --> MOTOR
        DLL -- "comando de administrador, por el ejecutor del chat" --> MOTOR
    end
    subgraph Servidor["Servidor (misma máquina)"]
        MS["Masterserver del emulador<br>admin_cmd.js"]
        ARQ[("Scripts/admin_ponte<br>peticiones y respuestas")]
        DS["Servidor dedicado<br>admin_ponte.lua"]
        MS -- "escribe la petición" --> ARQ
        ARQ -- "lee una vez por segundo" --> DS
        DS -- "escribe la respuesta" --> ARQ
        ARQ -- "lee la respuesta" --> MS
    end
    MOTOR -- "XMPP" --> MS
    MS -- "respuesta en el chat y en la consola" --> MOTOR
```

## Por qué una DLL

El cliente de 2015 no tiene una consola utilizable: la del motor existe, pero la tecla que la abre está
desactivada en esta versión, y nada dentro de los archivos `.pak` del juego puede activarla. Para dibujar
en pantalla y leer el teclado hace falta código ejecutándose dentro del proceso del juego.

El juego carga Direct3D por su nombre (`d3d9.dll`), y Windows busca primero en la carpeta del ejecutable.
Una DLL con ese nombre en esa carpeta se carga en lugar de la del sistema, sin cambiar ningún archivo del
juego. Carga la verdadera y lo reenvía todo.

## La DLL, archivo por archivo

| Archivo | Qué hace |
|---|---|
| `proxy.cpp` | Es el `d3d9.dll`: reenvía las 8 funciones que el juego busca por nombre y sigue al dispositivo de vídeo |
| `entrada.cpp` | Ventana, teclado y ratón: la tecla de abrir, el bloqueo del juego mientras la consola está abierta, el puntero del ratón |
| `motor.cpp` | La conversación con el juego: lista las variables, ejecuta líneas, envía comandos de administrador y recibe la respuesta |
| `interface.cpp` | Lo que aparece en pantalla: las cuatro pestañas, dibujadas con Dear ImGui |
| `painel.cpp` | Lee `painel.txt` y arma los controles |
| `dados.cpp` | Lee `dados.txt`: objetos, cajas y logros de las listas de selección |
| `registro.cpp` | El `registro.log`, la configuración y utilidades de texto |
| `roteiro.cpp` | El guion de pruebas, detenido en el uso normal |
| `vigia.cpp` | Margen de commit de Windows, RAM física y espacio virtual de Game; mide, registra y avisa en pantalla |
| `idiomas.cpp` | Los textos de la interfaz en los cinco idiomas y la elección del idioma |
| `imagens.cpp` | La imagen de la opción bajo el ratón en las listas del panel: lee el índice de `imagens.bin` y crea la textura en el momento |
| `tema.h` | Los colores y las medidas de la interfaz, en un solo lugar |
| `versao.h`, `versao.rc` | La versión, en un solo lugar, y las propiedades del archivo |

### Cuándo queda apagada la DLL

Lo primero que hace es leer la línea de comandos del proceso. Solo se activa si el juego se abrió con el
`-uid` de una cuenta del equipo (`CONTAS_DA_EQUIPE`, en `comum.h`) y no es un servidor dedicado. En
cualquier otro caso solo reenvía Direct3D: no sigue al dispositivo, no lee el teclado, no escribe archivos
y no escribe registro. Los servidores dedicados, que también son `Game.exe`, ni siquiera llegan a cargar
Direct3D.

### Cómo dibuja

El objeto de Direct3D y el dispositivo que recibe el juego son los verdaderos, con una copia de la tabla de
funciones en la que cuatro entradas apuntan a la consola: crear el dispositivo, reiniciarlo y presentar el
cuadro (en el dispositivo y en la cadena de intercambio). La copia tiene 320 entradas y no solo las 119
públicas, porque Direct3D llama a funciones internas que están después de ellas.

Al presentar el cuadro, con el cuadro del juego ya terminado, la consola guarda el estado del dispositivo
y los destinos de dibujo, dibuja encima y lo devuelve todo como estaba. Cerrada y sin aviso en pantalla,
sale antes de cualquier llamada a Direct3D: el coste para el juego es cero.

### Teclado y ratón

El juego lee el teclado y el ratón con el DirectInput antiguo (`DINPUT.dll`), en modo no exclusivo, y los
mensajes normales de la ventana siguen llegando. La consola:

- se pone delante del tratamiento de mensajes de la ventana, para recibir letras, teclas y clics;
- sigue dos funciones de la tabla del dispositivo de DirectInput, que está en `DINPUT.dll`. Con la consola
  abierta, lo que el juego lee vuelve vacío, y las teclas que creía pulsadas se sueltan.

No se modifica ningún código del juego.

El puntero del ratón depende de lo que el juego hace con el puntero de Windows:

| Situación | Cuál aparece | De dónde viene la posición |
|---|---|---|
| Puntero de Windows visible (el lobby) | El de Windows. La consola solo elige la forma | Del propio puntero |
| Puntero de Windows oculto (dentro de la partida) | El de la consola, dibujado en el cuadro | Del movimiento que el juego lee por DirectInput |
| Puntero de Windows visible, pero fijo en un punto | El de la consola | De DirectInput |

Las llamadas que tocan el puntero de Windows solo valen en el hilo dueño de la ventana, así que todas están
en el tratamiento de los mensajes. El cuadro solo decide y pide.

> [!NOTE]
> El puntero que dibuja la consola tiene un tamaño que sigue la escala de la interfaz. La biblioteca
> redondea ese tamaño hacia abajo, y con la pantalla por debajo de 1000 píxeles de alto se quedaba en cero:
> el puntero se dibujaba sin tamaño. `interface.cpp` fija el tamaño mínimo, y la prueba comprueba el puntero
> en la captura.

### La conversación con el juego

La consola usa objetos del motor en direcciones fijas de la versión `1.11700.452.21500`. Antes de usar
cualquiera, comprueba que la tabla de funciones de la consola del motor y el comienzo de las dos funciones
del chat son los esperados. Si no lo son, el juego se da por no reconocido y no se llama a nada. Cada
llamada está protegida contra errores.

| Qué | Dónde, en esta versión |
|---|---|
| Entorno global del motor | puntero en `0x1867D30`; la consola del motor está en `+0x30` |
| Tabla de funciones de la consola del motor | `0x15B5550`; ejecutar una línea en la posición `0x80`, buscar una variable en la `0xF0` |
| Árboles de la consola | comandos en `+0x78`, variables en `+0xA8` |
| Ejecutor de los comandos del chat | `[[0x181F9D0] + 0x1C8]` |
| Ejecutar un texto del chat | función en `0x602E80` |
| Entrega de la respuesta del servidor | función en `0x602E00`, cuya dirección el ejecutor guarda en `+0x50` |

Las llamadas al motor ocurren en el hilo principal del juego: la consola pone la línea en una cola y envía
un mensaje a la ventana, y es el tratamiento de ese mensaje el que la ejecuta.

Para mostrar la respuesta del servidor, la consola cambia la dirección que guarda el ejecutor (un dato del
objeto, no código) por la de una función propia, que anota la respuesta y llama a la original. La
respuesta sigue yendo al chat como siempre.

La lista de misiones es el mismo comando `funmap`, pedido en silencio cuando se abre la lista: en ese caso
las líneas de la lista se guardan y no siguen hacia el chat ni hacia la consola.

## Los comandos en el servidor

El emulador ya tenía comandos de administrador por el chat, en la forma `/remote comando`, que respondían
en ruso. El instalador de `servidor/`:

- cambia las respuestas por texto en portugués, línea por línea, comprobando la huella de cada línea
  original antes de tocarla;
- añade `ajuda`, `item`, `caixas`, `premios`, `pausar` y `soltar`;
- pasa los comandos nuevos por una función que atrapa los errores: en el emulador original, una excepción
  dentro de un comando tumba el canal entero.

### El puente con el servidor dedicado

`pausar` y `soltar` necesitan cambiar una variable dentro del servidor dedicado de la sala, que es otro
proceso. El emulador no tiene forma de mandarle una línea de consola, así que la conversación es por
archivo:

1. La cuenta autorizada pide `pausar`. El emulador comprueba la cuenta y la sala, y escribe la petición en
   `Warface\Game\Scripts\admin_ponte\pedidos_<puerto>.lua`.
2. `admin_ponte.lua`, dentro del servidor dedicado, lee ese archivo una vez por segundo, ejecuta la línea
   (solo las variables de la lista `PERMITIDAS`) y escribe `resposta_<puerto>.txt`.
3. El emulador lee la respuesta y solo entonces responde en el chat.

El juego pone a cero los temporizadores de script cuando se carga una misión. Por eso el script no depende
solo de su propio temporizador: recibe un pulso cada vez que un script del juego arma un temporizador o
consulta una variable, y se vuelve a armar con él.

Lo que se ejecutó queda en `registro_<puerto>.txt`, en la misma carpeta. En el juego de quien juega, el
script comprueba una vez que no es un servidor dedicado y se detiene.

### Los nombres en portugués

`admin_nomes.json` trae el nombre de cada objeto, logro y misión, tomado de los textos del propio juego. El
emulador nunca cargó el nombre de los logros, así que la búsqueda por nombre no encontraba nada: ahora
busca en esos nombres, sin importar acentos ni mayúsculas.

Los mismos datos alimentan las listas del panel (`dll/dados/dados.txt`) y las guías de `docs/`. Todo sale
de un solo lugar:

```
servidor\ferramentas\exportar_dados_do_kit.js   lee el kit y escribe servidor\dados\*.json
servidor\ferramentas\gerar_lista_de_itens.py    arma admin_nomes.json, dados.txt, ITENS.md, itens.csv y WARBOX.md
```

## Decisiones

| Decisión | Motivo |
|---|---|
| Cambiar una dirección guardada en un objeto, y no código del juego | Un dato vuelve a ser lo que era cuando el juego se cierra, y no depende de permiso de escritura en memoria de código |
| Puente por archivo | Es lo que los dos lados ya saben hacer sin cambiar el protocolo del juego. El límite es tener el emulador y el servidor dedicado en la misma máquina |
| Listas de selección en un archivo de datos, y no dentro de la DLL | Cambiar la tienda del servidor no obliga a recompilar: basta con generar `dados.txt` otra vez |
| Misiones pedidas al servidor, y no en un archivo | El servidor cambia las misiones, y el número de cada una cambia con ellas |
| Bloques marcados en los guiones del kit | El instalador de la consola y el de los comandos escriben en el mismo lugar sin depender uno del otro, y al desinstalar cada uno quita solo lo suyo |
