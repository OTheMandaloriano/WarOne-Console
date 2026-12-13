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

Última actualización: 12 de diciembre de 2026.

## Dónde está

| Parte | Situación |
|---|---|
| Versiones | V1 1.1.0 estable; DEV20 2.0.0-rc.3 en pre-lanzamiento. El manifiesto limita la instalación a builds con hashes conocidos |
| Consola y panel | Interfaz en cinco idiomas; objetivos x86 y x64 compilados; selección automática desde `Game.exe` |
| Comandos del servidor | V1: 17 comandos. DEV20: 20 nombres canónicos en la ayuda y 5 alias de despacho |
| Verificación | Pasaron el harness de la DLL y la suite del instalador. La estabilidad DEV20 en el juego sigue pendiente por el crash en `cryaction.dll` |
| Paquetes | V1 1.1.0 sigue estable; el paquete universal V1/DEV20 2.0.0-rc.3 está publicado como pre-lanzamiento en GitHub |

## Qué falta

Pendientes que siguen abiertos en el proyecto.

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

| Tema | Estado |
|---|---|
| Validar la estabilidad DEV20 dentro del juego | Pendiente: WER no guardó el dump ni la pila del crash en `cryaction.dll` |
| Añadir otra build del juego | Pendiente: requiere su `Game.exe`, módulos y validación binaria |
| Hacer público el repositorio | Solicitado; pendiente de limpiar el historial Git y habilitar informes privados de vulnerabilidades |

## Cómo rehacer las imágenes de la documentación

```
python ferramentas\no_jogo\fotos_por_idioma.py
```

Abre el juego cinco veces, una por idioma, con el guion de prueba de la consola, y guarda las 16 pantallas de cada idioma en
`docs/imagens/<idioma>/`. Necesita el servidor en marcha, el juego cerrado, una cuenta del equipo y `imagens.bin` en la carpeta
de la consola. Al final deja `config.txt` como estaba.
