<div align="center">

<a href="../../README.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=26" alt="Português" title="Português" /></a>
&nbsp;
<a href="README.en.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=26" alt="English" title="English" /></a>
&nbsp;
<a href="README.es.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=26" alt="Español" title="Español" /></a>
&nbsp;
<a href="README.ru.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=26" alt="Русский" title="Русский" /></a>
&nbsp;
<a href="README.zh.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=26" alt="中文" title="中文" /></a>

# Console WarOne

**Consola y panel dentro del juego para el equipo de un servidor privado de Warface**

> **Dos objetivos:** el instalador universal detecta la build de `Game.exe` e instala la DLL compatible. V1 usa x86 y DEV20 usa x64. Para usar ambos, instala una vez en cada carpeta del juego. Consulta [DEV20](es/DEV20.md) e [Instalación](es/INSTALACAO.md).

[![C++](https://img.shields.io/badge/C%2B%2B-MSVC_x86_%2B_x64-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](../../dll/)
[![Dear ImGui](https://img.shields.io/badge/Dear_ImGui-1.89.9-1F6FEB?style=for-the-badge)](es/NOTICE.md)
[![Direct3D 9](https://img.shields.io/badge/Direct3D-9-0078D6?style=for-the-badge&logo=windows11&logoColor=white)](es/ARQUITETURA.md)
[![Node.js](https://img.shields.io/badge/Node.js-emulador-339933?style=for-the-badge&logo=nodedotjs&logoColor=white)](../../servidor/)
[![Python](https://img.shields.io/badge/Python-herramientas-3776AB?style=for-the-badge&logo=python&logoColor=white)](../../servidor/ferramentas/)
[![PowerShell](https://img.shields.io/badge/PowerShell-instalador-5391FE?style=for-the-badge&logo=powershell&logoColor=white)](../../instalador/)

[![Paquete](https://img.shields.io/badge/paquete-2.0.0--rc.3-00D96A?style=flat-square)](es/CHANGELOG.md)
[![Juego](https://img.shields.io/badge/juego-V1_x86_%7C_DEV20_x64-F97316?style=flat-square)](#game-version)
[![Plataforma](https://img.shields.io/badge/plataforma-Windows_10_%7C_11-0078D6?style=flat-square)](es/INSTALACAO.md)
[![Pruebas](https://img.shields.io/badge/pruebas-DLL_%7C_instalador_%7C_servidor-22C55E?style=flat-square)](es/TESTES.md)
[![Idiomas](https://img.shields.io/badge/idiomas-PT_%7C_EN_%7C_ES_%7C_RU_%7C_ZH-8B5CF6?style=flat-square)](./)
[![Licencia](https://img.shields.io/badge/licencia-MIT-EAB308?style=flat-square)](../../LICENSE)

<br>

<img src="../imagens/es/painel.jpg" alt="La pestaña Painel de Console WarOne, abierta sobre el lobby del juego" width="900" />

</div>

---

Console WarOne se abre sobre las builds compatibles de Warface, con la tecla configurada o F1. Combina una
**consola** para consultar variables y enviar comandos de administrador con un **panel** de botones, listas y
barras para esas mismas tareas.

Tiene dos partes que trabajan juntas:

| Parte | Dónde se ejecuta | Qué es |
|---|---|---|
| **Consola V1** ([dll/](../../dll/)) | Warface heredado x86 | `d3d9.dll` 1.1.0 para `1.11700.452.21500` |
| **Consola DEV20** ([es/DEV20.md](es/DEV20.md)) | Warface DEV20 x64 | `d3d9.dll` 2.0.0 para `1.22400.5519.45100` |
| **Los comandos** ([servidor/](../../servidor/)) | En el emulador y en el servidor dedicado | Los comandos de administrador dependen de la build del servidor e incluyen ayuda y ejemplos |

> [!NOTE]
> La interfaz de la consola está en los cinco idiomas: se elige con el botón de la bandera, en lo alto de la
> ventana. La consola también muestra las respuestas de los comandos en el idioma elegido. El texto de ayuda de
> los comandos y los nombres de los objetos siguen en portugués de Brasil, igual que los nombres de los comandos: `ajuda` es ayuda, `pausar` pausar, `soltar` soltar y `premios` premios.
> Las guías están en los [cinco idiomas](#docs).

**[Capturas](#screenshots) · [Qué hace](#features) · [Versión del juego](#game-version) · [Instalar y quitar](#install) · [Cómo se usa](#usage) · [Quién tiene acceso](#access) · [Limitaciones](#limitations) · [Organización](#layout) · [Desarrollo](#development) · [Documentación](#docs) · [Próximos pasos](#roadmap)**

---

<a name="screenshots"></a>

<h2><img src="https://api.iconify.design/solar/gallery-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Capturas</h2>

Las capturas se tomaron dentro del juego, en el lobby, con el guion de pruebas de la propia consola.

| Consola: comandos de administrador | Consola: variables del juego |
|---|---|
| <img src="../imagens/es/console-administrador.jpg" alt="Consola: comandos de administrador" /> | <img src="../imagens/es/console-variaveis.jpg" alt="Consola: variables del juego" /> |

| Panel | Probabilidades de las cajas |
|---|---|
| <img src="../imagens/es/painel.jpg" alt="Panel" /> | <img src="../imagens/es/painel-chances.jpg" alt="Probabilidades de las cajas" /> |

| Armas con imagen | Otra arma |
|---|---|
| <img src="../imagens/es/painel-arma-1.jpg" alt="Armas con imagen" /> | <img src="../imagens/es/painel-arma-2.jpg" alt="Otra arma" /> |

| Equipamiento con imagen | Otro equipamiento |
|---|---|
| <img src="../imagens/es/painel-equipamento-1.jpg" alt="Equipamiento con imagen" /> | <img src="../imagens/es/painel-equipamento-2.jpg" alt="Otro equipamiento" /> |

| Cajas | Logros |
|---|---|
| <img src="../imagens/es/painel-caixa.jpg" alt="Cajas" /> | <img src="../imagens/es/painel-conquista.jpg" alt="Logros" /> |

| Misiones que vienen del servidor | Cambio de idioma |
|---|---|
| <img src="../imagens/es/painel-missoes.jpg" alt="Misiones que vienen del servidor" /> | <img src="../imagens/es/idiomas.jpg" alt="Cambio de idioma" /> |

<details>
<summary><b>Más imágenes: ajustes, variables, ayuda y el aviso de apertura</b></summary>

<br>

| Ajustes del juego | Variables |
|---|---|
| <img src="../imagens/es/painel-ajustes.jpg" alt="Ajustes del juego" /> | <img src="../imagens/es/variaveis.jpg" alt="Variables" /> |

<img src="../imagens/es/ajuda.jpg" alt="Ayuda" width="900" />

El aviso de las teclas aparece en lo alto de la pantalla cuando se abre el juego y desaparece solo a los 5 segundos:

<img src="../imagens/es/aviso-de-abertura.jpg" alt="Aviso de las teclas en lo alto de la pantalla" width="600" />

</details>

---

<a name="features"></a>

<h2><img src="https://api.iconify.design/solar/widget-5-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Qué hace</h2>

<table>
<tr>
<td width="50%" valign="top">

**Consola**

- Muestra y cambia las **1.749 variables** de la consola del juego: `cl_fov` muestra el valor, `cl_fov 80`
  lo cambia
- Tab completa el nombre y la flecha hacia arriba repite lo que ya se escribió
- Envía los comandos de administrador al servidor: `pausar` equivale a escribir `/remote pausar` en el chat
- Muestra la respuesta del servidor en la misma consola

</td>
<td width="50%" valign="top">

**Panel**

- Botones, casillas, barras y listas definidos en un archivo de texto que el equipo edita
- **Sin memorizar nombres internos**: 350 armas, 171 piezas de equipamiento, 27 cajas y 432 logros se
  eligen en una lista con búsqueda; las misiones llegan del servidor
- Solo se escriben el apodo del jugador y los valores (cantidad, plazo)
- Al entregar un objeto, pasar el ratón por el botón muestra la línea exacta que se va a enviar
- Al pasar el ratón por una línea de la lista aparece la imagen del arma, del objeto, de la caja o del logro
- Las probabilidades de cada caja se ajustan en una pantalla del panel, con el valor original al lado y un botón para volver a lo que trae el juego

</td>
</tr>
<tr>
<td width="50%" valign="top">

**Comandos de administrador**

- V1: 17 comandos. DEV20: 20 nombres canónicos en la ayuda y 5 alias de despacho.
- `pausar` y `soltar` detienen y sueltan a los enemigos de la partida
- `item` busca un objeto por su nombre; `giveitem` lo entrega
- `premios` muestra los premios de cualquier caja y la probabilidad de cada uno

</td>
<td width="50%" valign="top">

**Discreta y fácil de quitar**

- El aviso de las teclas desaparece solo; cerrada, la consola no dibuja nada
- Solo se activa en las cuentas del equipo; en cualquier otra cuenta queda apagada
- Se instala y se quita con dos clics, y al quitarla la carpeta del juego vuelve a ser la que era, byte
  por byte
- No se modifica ningún archivo del juego

</td>
</tr>
</table>

---

<a name="game-version"></a>

<h2><img src="https://api.iconify.design/solar/target-bold.svg?color=%23F97316&width=26" align="top" /> &nbsp;Versión del juego</h2>

| Objetivo | Build del juego | Arquitectura | Carpeta del ejecutable |
|---|---|---|---|
| Consola V1 1.1.0 | `1.11700.452.21500` | x86 | `Bin32Release` |
| Consola DEV20 2.0.0 | `1.22400.5519.45100` | x64 | `GameClient/Bin64` |

La tabla siguiente detalla la identidad de V1.

### Detalles del cliente heredado V1

| | |
|---|---|
| **Juego** | Warface, cliente de 2015 distribuido en Brasil |
| **Versión** | `1.11700.452.21500` |
| **Ejecutable** | `Bin32Release\Game.exe`, de 32 bits |
| **Servidor** | IgEmulator, con el emulador y el servidor dedicado en la misma máquina |

> [!IMPORTANT]
> Cada DLL valida la identidad de su build antes de usar direcciones del juego. El instalador comprueba la arquitectura PE y el SHA-256 de `Game.exe`; rechaza builds desconocidas antes de escribir archivos.

---

<a name="install"></a>

<h2><img src="https://api.iconify.design/solar/download-minimalistic-bold.svg?color=%2322C55E&width=26" align="top" /> &nbsp;Instalar y quitar</h2>

### La consola, en el juego de cada miembro del equipo

1. Descarga el paquete de la versión en [Releases](https://github.com/OTheMandaloriano/WarOne-Console/releases)
   y extráelo en cualquier carpeta.
2. Cierra el juego.
3. Doble clic en **`INSTALAR.bat`**. Busca la carpeta del juego (si no la encuentra, abre una ventana para
   que la elijas), muestra lo que va a hacer y pide confirmación.

Para quitarla: doble clic en **`REMOVER.bat`**. La carpeta del juego vuelve a ser exactamente la que era.

El instalador detecta V1 x86 o DEV20 x64 en la carpeta elegida. Para usar ambas builds, ejecútalo una vez por carpeta. También puedes indicar `-Alvo Legado` o `-Alvo DEV20`; la arquitectura y los hashes deben coincidir.

> [!NOTE]
> El instalador habla portugués. Cuando pida confirmación, escribe `S` (sim) o `Y` y pulsa Enter.

Ejemplos para elegir el objetivo desde la línea de comandos:

```text
INSTALAR.bat -Alvo Legado -Jogo "<carpeta Bin32Release>"
INSTALAR.bat -Alvo DEV20 -Jogo "<carpeta Bin64>"
```

En la carpeta del juego solo entra esto. El ejemplo muestra V1; DEV20 usa `Bin64`:

```
Bin32Release\
  d3d9.dll                    la DLL de la consola
  ConsoleWarOne\
    dados.txt                 objetos, cajas y logros de las listas de selección
    painel.txt                el panel (puedes editarlo)
    config.txt                teclas, tamaño, opacidad, puntero del ratón (puedes editarlo)
    instalacao.json           lo que se instaló, para que al quitar se deshaga exactamente eso
    registro.log              el registro, creado por la consola al abrir el juego
```

### Los comandos, en el servidor

Requiere Python 3. Dentro de la carpeta `servidor`:

```
python instalar_ponte.py --kit "<kit>"             simula y muestra lo que cambiaría
python instalar_ponte.py --kit "<kit>" --aplicar instala con copia de seguridad reversible

Define `WARONE_LEGACY_KIT` o pasa `--kit` para indicar el kit del servidor.
```

Después hay que reiniciar los Masterservers y, a continuación, los servidores dedicados.

El paso a paso completo, la instalación manual y lo que comprueba cada instalador están en
[INSTALACAO.md](es/INSTALACAO.md).

---

<a name="usage"></a>

<h2><img src="https://api.iconify.design/solar/keyboard-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Cómo se usa</h2>

| Tecla | Qué hace |
|---|---|
| La tecla debajo de Esc, o F1 | Abre y cierra la consola |
| Esc | La cierra |
| Tab | Completa el nombre de la variable o del comando |
| Flechas arriba y abajo | Repiten lo que ya se escribió |
| Shift + la tecla debajo de Esc, con la consola abierta | Escribe el carácter en lugar de cerrar |

En la pestaña **Console**:

```
cl_fov                          muestra el valor de la variable
cl_fov 80                       cambia la variable
ajuda                           lista los comandos de administrador
ajuda giveitem                  explica un comando y muestra ejemplos
pausar                          detiene a los enemigos de la partida de tu sala
item m249                       busca objetos con ese nombre
giveitem Fulano ar01_shop e 7d  entrega el arma al jugador Fulano durante 7 días
premios m249                    muestra los premios de la caja y la probabilidad de cada uno
```

En la pestaña **Painel** las mismas cosas están en botones. El panel es un archivo de texto, `painel.txt`,
que se edita con el Bloc de notas: [PAINEL.md](es/PAINEL.md) explica cada tipo de control.

Todos los comandos de administrador, con ejemplos, están en [COMANDOS.md](es/COMANDOS.md). La lista
de objetos está en [docs/ITENS.md](../ITENS.md) y la de las cajas, con la probabilidad de cada premio, en
[docs/WARBOX.md](../WARBOX.md). Estas dos listas conservan los nombres que muestra el juego, en portugués.

---

<a name="access"></a>

<h2><img src="https://api.iconify.design/solar/shield-keyhole-bold.svg?color=%23F97316&width=26" align="top" /> &nbsp;Quién tiene acceso</h2>

La consola es una herramienta del equipo. Tres cosas, cada una independiente de las otras, impiden que se
convierta en una ventaja para un jugador:

| Barrera | Cómo funciona |
|---|---|
| **El archivo no se distribuye** | El instalador añade `d3d9.dll` y la carpeta `ConsoleWarOne` a la lista de lo que nunca entra en el manifiesto ni en el paquete de los jugadores |
| **La DLL solo se activa en las cuentas del equipo** | Lee la cuenta con la que se abrió el juego. Fuera de las cuentas 1 y 2 solo reenvía Direct3D: no dibuja, no lee el teclado y no escribe ningún archivo |
| **Quien decide es el servidor** | Cada comando de administrador se comprueba en el servidor, con la cuenta que ha iniciado sesión. Una cuenta que no es de administrador es desconectada, con o sin la consola |

> [!WARNING]
> La segunda barrera es comodidad, no seguridad: alguien con conocimientos técnicos puede modificar una
> DLL. Lo que protege al servidor es la tercera. La consola no le da a nadie un poder que el servidor no
> le haya dado ya a la cuenta: las variables protegidas del juego siguen protegidas, y los comandos siguen
> siendo rechazados para quien no es del equipo.

Los detalles, y qué hacer si el archivo se filtra, están en [SECURITY.md](es/SECURITY.md).

---

<a name="limitations"></a>

<h2><img src="https://api.iconify.design/solar/danger-triangle-bold.svg?color=%23F97316&width=26" align="top" /> &nbsp;Limitaciones conocidas</h2>

| Limitación | Por qué |
|---|---|
| Solo las builds de `instalador/alvos.json` | El instalador verifica arquitectura y SHA-256 y rechaza builds no admitidas |
| 231 de las 1.749 variables no se pueden cambiar | Son las protegidas del juego: solo deja cambiarlas en modo de desarrollo. La consola lo avisa y el valor queda como estaba |
| `pausar` y `soltar` necesitan el emulador y el servidor dedicado en la misma máquina | Los dos se comunican mediante un archivo |
| La ayuda del servidor y los nombres originales de los objetos permanecen en portugués | Hay guías de objetos y Warbox en cinco idiomas; la interfaz y las respuestas traducidas usan el idioma elegido |
| `screen` solo hace la petición | El emulador no recibe ni guarda la imagen |
| `d3d9.dll` no está firmado | Un antivirus puede desconfiar de una DLL con ese nombre. Se identifica en las propiedades del archivo como Console WarOne |
| No convive con otro `d3d9.dll` en la carpeta | Solo cabe uno. El instalador guarda el que había y lo devuelve al quitar la consola |
| La lista de misiones solo llega en el lobby | Viene del servidor, y antes del lobby la cuenta todavía no está conectada |
| Las imágenes de las listas no vienen con la consola | Son del juego: cada instalación genera su `imagens.bin` con `ferramentas\gerar_imagens.py`. Sin el archivo el panel funciona igual, solo que sin imágenes |

---

<a name="layout"></a>

<h2><img src="https://api.iconify.design/solar/folder-with-files-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Organización</h2>

```
INSTALAR.bat, REMOVER.bat   instalan y quitan la consola en la carpeta del juego
dll/                        la consola: la DLL que se ejecuta dentro del juego
  src/                      código (un archivo por tema: ventana y ratón, juego, panel, interfaz)
  dados/                    lo que va a la carpeta del juego: listas, panel y configuración por defecto
  terceiros/imgui/          Dear ImGui 1.89.9, sin cambios
  testes/                   programa que imita al juego y guion que fotografía cada pestaña
compilar.bat              compila el cliente V1 x86
  compilar-dev20.bat        compila el cliente DEV20 x64
compilar-dev20.bat        compila el cliente DEV20 x64
servidor/                   los comandos de administrador
  emulador/scripts/         archivos nuevos del emulador (ayuda, nombres, puente)
  jogo/Scripts/             el script que se ejecuta dentro del servidor dedicado
  instalar_ponte.py         instala y quita en el kit del servidor, con copia de seguridad
  ferramentas/              generan las listas y las guías, reinician los servidores
  testes/                   pruebas en seco, sin juego y sin servidor
instalador/                 instalador universal, manifiesto alvos.json y prueba
ferramentas/                comprobación de higiene, comprobación de las traducciones y armado del paquete de versión
docs/                       guías de uso, arquitectura, pruebas y las capturas
  idiomas/                  el README y las guías en inglés, español, ruso y chino
```

Los nombres de carpetas y archivos están en portugués: `ferramentas` es herramientas, `testes` pruebas,
`dados` datos, `terceiros` terceros, `jogo` juego.

---

<a name="development"></a>

<h2><img src="https://api.iconify.design/solar/code-square-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Desarrollo</h2>

Requiere Visual Studio con C++ x86/x64, MASM y Python 3 para generar los datos DEV20.

```
dll\compilar.bat                                         compila el objetivo legado V1 x86
dll\compilar-dev20.bat "<workspace>"                    compila el objetivo DEV20 x64
dll\compilar-dev20.bat "<workspace>"                    compila el objetivo DEV20 x64
powershell -File dll\testes\rodar_teste.ps1              compila y prueba fuera del juego
powershell -File instalador\testes\testar_instalador.ps1 prueba instalar y quitar en una carpeta de juego falsa
python servidor\testes\teste_instalador.py --kit "<kit>" prueba los comandos en una copia del kit
python ferramentas\conferir.py                           busca datos personales, secretos y problemas de codificación
python ferramentas\idiomas.py                            comprueba que las traducciones siguen a los originales
powershell -File ferramentas\empacotar.ps1               genera el paquete universal y su SHA-256
```

| Documento | Para qué |
|---|---|
| [ARQUITETURA.md](es/ARQUITETURA.md) | Cómo entra la consola en el juego y cómo llegan los comandos al servidor dedicado |
| [TESTES.md](es/TESTES.md) | Qué comprueba cada prueba y qué se comprobó dentro del juego |
| [AGENTS.md](es/AGENTS.md) | Reglas del repositorio para agentes de IA y para quien llega ahora |
| [CONTRIBUTING.md](es/CONTRIBUTING.md) | Cómo proponer un cambio y cómo escribir el commit |
| [CHANGELOG.md](es/CHANGELOG.md) | Qué cambió en cada versión |

---

<a name="docs"></a>

<h2><img src="https://api.iconify.design/solar/book-2-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Documentación</h2>

Cada documento existe en los cinco idiomas. El original es el que está en portugués.

<!-- documentos -->
| Documento | <img src="https://api.iconify.design/flag/br-4x3.svg?width=20" alt="Português" title="Português" /> | <img src="https://api.iconify.design/flag/us-4x3.svg?width=20" alt="English" title="English" /> | <img src="https://api.iconify.design/flag/es-4x3.svg?width=20" alt="Español" title="Español" /> | <img src="https://api.iconify.design/flag/ru-4x3.svg?width=20" alt="Русский" title="Русский" /> | <img src="https://api.iconify.design/flag/cn-4x3.svg?width=20" alt="中文" title="中文" /> |
|---|:-:|:-:|:-:|:-:|:-:|
| Instalación | [pt](../INSTALACAO.md) | [en](en/INSTALACAO.md) | [es](es/INSTALACAO.md) | [ru](ru/INSTALACAO.md) | [zh](zh/INSTALACAO.md) |
| El panel | [pt](../PAINEL.md) | [en](en/PAINEL.md) | [es](es/PAINEL.md) | [ru](ru/PAINEL.md) | [zh](zh/PAINEL.md) |
| Comandos de administrador | [pt](../COMANDOS.md) | [en](en/COMANDOS.md) | [es](es/COMANDOS.md) | [ru](ru/COMANDOS.md) | [zh](zh/COMANDOS.md) |
| Arquitectura | [pt](../ARQUITETURA.md) | [en](en/ARQUITETURA.md) | [es](es/ARQUITETURA.md) | [ru](ru/ARQUITETURA.md) | [zh](zh/ARQUITETURA.md) |
| Pruebas | [pt](../TESTES.md) | [en](en/TESTES.md) | [es](es/TESTES.md) | [ru](ru/TESTES.md) | [zh](zh/TESTES.md) |
| Estado y próximos pasos | [pt](../ESTADO.md) | [en](en/ESTADO.md) | [es](es/ESTADO.md) | [ru](ru/ESTADO.md) | [zh](zh/ESTADO.md) |
| Seguridad | [pt](../../.github/SECURITY.md) | [en](en/SECURITY.md) | [es](es/SECURITY.md) | [ru](ru/SECURITY.md) | [zh](zh/SECURITY.md) |
| Cómo contribuir | [pt](../../.github/CONTRIBUTING.md) | [en](en/CONTRIBUTING.md) | [es](es/CONTRIBUTING.md) | [ru](ru/CONTRIBUTING.md) | [zh](zh/CONTRIBUTING.md) |
| Código de conducta | [pt](../../.github/CODE_OF_CONDUCT.md) | [en](en/CODE_OF_CONDUCT.md) | [es](es/CODE_OF_CONDUCT.md) | [ru](ru/CODE_OF_CONDUCT.md) | [zh](zh/CODE_OF_CONDUCT.md) |
| Licencia MIT | [pt](../LICENCA.md) | [en](en/LICENCA.md) | [es](es/LICENCA.md) | [ru](ru/LICENCA.md) | [zh](zh/LICENCA.md) |
| Historial de cambios | [pt](../../CHANGELOG.md) | [en](en/CHANGELOG.md) | [es](es/CHANGELOG.md) | [ru](ru/CHANGELOG.md) | [zh](zh/CHANGELOG.md) |
| Avisos de terceros | [pt](../../NOTICE.md) | [en](en/NOTICE.md) | [es](es/NOTICE.md) | [ru](ru/NOTICE.md) | [zh](zh/NOTICE.md) |
| Guía para agentes de IA | [pt](../../AGENTS.md) | [en](en/AGENTS.md) | [es](es/AGENTS.md) | [ru](ru/AGENTS.md) | [zh](zh/AGENTS.md) |
| La carpeta dll | [pt](../../dll/README.md) | [en](en/DLL.md) | [es](es/DLL.md) | [ru](ru/DLL.md) | [zh](zh/DLL.md) |
| La carpeta servidor | [pt](../../servidor/README.md) | [en](en/SERVIDOR.md) | [es](es/SERVIDOR.md) | [ru](ru/SERVIDOR.md) | [zh](zh/SERVIDOR.md) |
| Catálogo de objetos (guía traducida; el catálogo conserva los nombres del juego en portugués) | [pt](../ITENS.md) | [en](en/ITENS.md) | [es](es/ITENS.md) | [ru](ru/ITENS.md) | [zh](zh/ITENS.md) |
| Cajas y probabilidades (guía traducida; el catálogo conserva los nombres del juego en portugués) | [pt](../WARBOX.md) | [en](en/WARBOX.md) | [es](es/WARBOX.md) | [ru](ru/WARBOX.md) | [zh](zh/WARBOX.md) |
<!-- /documentos -->

---

<a name="roadmap"></a>

<h2><img src="https://api.iconify.design/solar/map-arrow-right-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Próximos pasos</h2>

| Qué | Estado |
|---|---|
| Elegir la misión e iniciarla desde el panel, con las cooperativas y la imagen de cada misión | Planeado |
| Quitar objetos por jugador, por evento y por campaña | Planeado |
| Funciones de prueba para el equipo (sin daño, completar misión) | En estudio |

El detalle de cada punto, y lo que falta además de estos, está en [Estado y próximos pasos](es/ESTADO.md).

---

<a name="license"></a>

<h2><img src="https://api.iconify.design/solar/document-text-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Licencia y créditos</h2>

El código de WarOne usa la licencia MIT. Consulta el [resumen en español](es/LICENCA.md) y el texto legal
oficial en [LICENSE](../../LICENSE). La interfaz usa [Dear ImGui](https://github.com/ocornut/imgui), también
MIT. El juego, el emulador y los nombres tomados de sus textos pertenecen a sus dueños; [NOTICE.md](es/NOTICE.md)
detalla las atribuciones.
