<!-- idiomas -->
<p align="right">
<a href="../../ESTADO.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/ESTADO.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="ESTADO.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/ESTADO.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/ESTADO.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Estado y próximos pasos

Dónde está Console WarOne, qué falta y qué tiene que hacer cada cosa que falta. Es la memoria del proyecto: vive en el
repositorio para viajar con él. Cuando algo de aquí se entrega o se decide, este archivo cambia en el mismo commit.

Última actualización: 8 de octubre de 2026.

## Dónde está

| Parte | Situación |
|---|---|
| Versión | 1.1.0 en el archivo. Lo que vino después está en "Sin publicar" en el [historial](CHANGELOG.md) |
| Consola y panel | Interfaz en cinco idiomas, panel que se ajusta al ancho, imagen del objeto bajo el ratón y pantalla de probabilidades de las cajas |
| Comandos del servidor | 17 comandos. Instalador en la versión 4 |
| Comprobado en el juego | En el vestíbulo, a 1600 por 900. Falta comprobar dentro de una partida y en las escalas 0,8 y 2,0 |
| Paquete publicado | El paquete 1.1.0 es anterior a todo lo que está en "Sin publicar" |

## Qué falta

En el orden en que lo pidió quien cuida el servidor.

### 1. Elegir la misión e iniciarla desde el panel

- Hoy: `funmap` cambia la misión de una sala que ya existe, y la lista es la rotación del día del servidor, que trae pocas cooperativas.
- Petición: marcar en el panel una o más misiones y pulsar Iniciar. La sala se abre y carga una de las misiones marcadas, sin que la persona tenga que estar antes en una sala. La lista tiene que traer las cooperativas.
- Lo que se sabe: el emulador tiene 220 misiones cooperativas en los datos del juego, la rotación sale de `mission_generation_configuration.xml`, y la imagen de cada misión está en la caché del servidor.
- Depende de: comandos nuevos en el servidor y una prueba con una partida de verdad.

### 2. Imagen de la misión en la lista

- Como ya ocurre con armas, objetos, cajas y logros. El servidor tiene que decir cuál es la imagen de cada misión. Entra junto con el punto 1.

### 3. Quitar objetos

- Por jugador, por familia de evento (objetos de fechas señaladas) y por campaña de entrega del equipo.
- Siempre simular antes, pedir confirmación y guardar lo que salió, para poder devolverlo.

### 4. Funciones de prueba para el equipo

- No recibir daño y completar la misión. La variable `g_godmode` no existe en esta versión del juego: el camino es un script en el servidor de partida, por el puente que ya existe.

### 5. Ayuda de los comandos en los otros idiomas

- La consola ya traduce 73 respuestas del servidor. Falta el texto del comando `ajuda`.

### 6. Restos de la propuesta visual

- Atributos opcionales `icone=`, `acao=` y `risco=` en `painel.txt`, un mínimo de opacidad en las zonas de lectura, y la comprobación en partida y en las escalas 0,8 y 2,0.

### 7. Registros del lado del servidor

- Un tope de tamaño para los archivos de respuesta del puente y la limpieza de los archivos de puertos que ya no existen.

## Decisiones abiertas

| Decisión | De quién |
|---|---|
| Publicar la versión nueva: el número y el paquete | Dueño del servidor |
| Hacer público el repositorio, y antes qué hacer con los archivos derivados de los textos del juego | Dueño del servidor |
| Cómo recibe el equipo el paquete mientras el repositorio es privado | Dueño del servidor |

## Cómo rehacer las imágenes de la documentación

```
python ferramentas\no_jogo\fotos_por_idioma.py
```

Abre el juego cinco veces, una por idioma, con el guion de prueba de la consola, y guarda las 16 pantallas de cada idioma en
`docs/imagens/<idioma>/`. Necesita el servidor en marcha, el juego cerrado, una cuenta del equipo y `imagens.bin` en la carpeta
de la consola. Al final deja `config.txt` como estaba.
