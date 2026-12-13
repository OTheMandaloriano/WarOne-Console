<!-- idiomas -->
<p align="right">
<a href="../../../.github/SECURITY.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/SECURITY.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="SECURITY.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/SECURITY.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/SECURITY.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Seguridad

## Qué es este proyecto

Console WarOne es una herramienta para el equipo de un servidor privado. Se ejecuta dentro del juego de
cada miembro del equipo y envía comandos de administrador al servidor. Esta página dice qué protege al
servidor, qué no lo protege y qué hacer si algo sale mal.

## Quién puede usar qué

| Capa | Qué comprueba | Dónde |
|---|---|---|
| **Servidor** | `admin_cmd` decide qué perfiles pueden ejecutar comandos; la DLL no sustituye esa comprobación | `modules/admin_cmd.js`, en el Masterserver |
| **DLL V1** | El overlay solo se activa en las cuentas incluidas como equipo | `CONTAS_DA_EQUIPE`, en `dll/src/comum.h` |
| **DLL DEV20** | Valida la build y los hashes DEV20; los comandos siguen requiriendo autorización del Masterserver | `dll/src/dev20_build.h` y `modules/admin_cmd.js` |
| **Distribución** | La DLL y la carpeta de la consola no entran en el manifiesto ni en el paquete de los jugadores | Bloques marcados en los guiones del kit |

La protección de verdad es la primera. Las otras dos evitan ruido y errores, y no deben tratarse como una
barrera: una DLL puede ser modificada por alguien con conocimientos técnicos.

## Si `d3d9.dll` llega a un jugador

Para el servidor no cambia nada.

- Los comandos de administrador son rechazados, y la cuenta es desconectada, porque el servidor comprueba
  la cuenta que ha iniciado sesión.
- Las variables protegidas del juego siguen protegidas: la consola usa la función normal del juego para
  cambiar una variable, y esa función rechaza las protegidas.
- Las variables que la consola puede cambiar son las que el juego ya deja cambiar a cualquier jugador.

Aun así, quita el archivo de donde se filtró y revisa los guiones del kit: `d3d9.dll` y la carpeta
`ConsoleWarOne` tienen que estar en el bloque de lo que nunca va a los jugadores.

## Lo que nunca hay que hacer

> [!WARNING]
> - No expongas a internet el puerto de la API del juego. No tiene autenticación.
> - No pongas contraseñas, tokens ni direcciones de servidor en este repositorio. La consola y los
>   instaladores no necesitan ninguno.
> - No distribuyas `d3d9.dll` junto con el cliente de los jugadores.

## Qué escribe la consola en el equipo

Solo dentro de la carpeta `ConsoleWarOne`, junto al ejecutable del juego: la configuración, el panel, los
datos de las listas, la ficha de la instalación y el `registro.log`. El registro trae lo que la consola
reconoció en el juego y no trae línea de comandos, cuenta ni contraseña. Lo que se escribió solo aparece en
él si el juego da un error al ejecutar la línea.

La consola no abre ninguna conexión. Los comandos de administrador salen por el camino que el propio juego
ya usa para el chat.

## Informar de un problema

Este repositorio es privado. Si encontraste un fallo, habla directamente con quien mantiene el proyecto,
por el canal del equipo, y no abras una issue con los detalles.

Di qué pasa, cómo reproducirlo y la versión de la consola (aparece en la parte superior de la pestaña
Console y en las propiedades de `d3d9.dll`). Si corresponde, envía el `registro.log`.
