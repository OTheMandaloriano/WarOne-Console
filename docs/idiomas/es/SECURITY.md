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
| **Distribución** | La versión pública incluye las builds administrativas; el paquete del cliente de los jugadores no | `ferramentas/empacotar.ps1` y bloques marcados en los guiones del kit |

La protección de verdad es la primera. Las otras dos evitan ruido y errores, y no deben tratarse como una
barrera: una DLL puede ser modificada por alguien con conocimientos técnicos.

## Si `d3d9.dll` se instala en el cliente de un jugador

Para el servidor no cambia nada.

- Los comandos de administrador son rechazados, y la cuenta es desconectada, porque el servidor comprueba
  la cuenta que ha iniciado sesión.
- Las variables protegidas del juego siguen protegidas: la consola usa la función normal del juego para
  cambiar una variable, y esa función rechaza las protegidas.
- Las variables que la consola puede cambiar son las que el juego ya deja cambiar a cualquier jugador.

La versión administrativa está separada del cliente que se distribuye a los jugadores. Revisa los guiones
del kit para asegurarte de que `d3d9.dll` y `ConsoleWarOne` no se copien al paquete del cliente.

## Lo que nunca hay que hacer

> [!WARNING]
> - No expongas a internet el puerto de la API del juego. No tiene autenticación.
> - No pongas contraseñas, tokens ni direcciones de servidor en este repositorio. La consola y los
>   instaladores no necesitan ninguno.
> - Mantén el paquete administrativo separado del cliente distribuido a los jugadores.

## Qué escribe la consola en el equipo

Solo dentro de la carpeta `ConsoleWarOne`, junto al ejecutable del juego: la configuración, el panel, los
datos de las listas, la ficha de la instalación y el `registro.log`. El registro trae lo que la consola
reconoció en el juego y no trae línea de comandos, cuenta ni contraseña. Lo que se escribió solo aparece en
él si el juego da un error al ejecutar la línea.

La consola no abre ninguna conexión. Los comandos de administrador salen por el camino que el propio juego
ya usa para el chat.

## Informar de un problema

Informa de las vulnerabilidades mediante el [formulario privado de seguridad de GitHub](https://github.com/OTheMandaloriano/WarOne-Console/security/advisories/new), disponible cuando se habiliten los informes privados. No publiques detalles de explotación en las issues.

Di qué pasa, cómo reproducirlo y la versión de la consola (aparece en la parte superior de la pestaña
Console y en las propiedades de `d3d9.dll`). Si corresponde, envía el `registro.log`.
