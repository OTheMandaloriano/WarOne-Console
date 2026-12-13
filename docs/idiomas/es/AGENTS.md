<!-- idiomas -->
<p align="right">
<a href="../../../AGENTS.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/AGENTS.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="AGENTS.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/AGENTS.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/AGENTS.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Guía para agentes de IA y para quien llega ahora

Lee esto antes de tocar nada. Dice qué es el proyecto, dónde está cada cosa, cómo comprobar un cambio y
qué no hacer nunca.

## El proyecto en una frase

Consola y panel dentro del juego para el equipo de un servidor privado de Warface. El repositorio conserva el
cliente x86 heredado de 2015 (`1.11700.452.21500`) y un destino DEV20 x64 separado (`1.22400.5519.45100`),
además de los comandos administrativos en portugués de los emuladores.

## Dónde está cada cosa

| Quieres cambiar | Ve a |
|---|---|
| Lo que aparece en pantalla (pestañas, controles, textos) | `dll/src/interface.cpp` |
| Teclas, bloqueo del juego, puntero del ratón | `dll/src/entrada.cpp` |
| La conversación con el juego (variables, comandos, respuestas) | `dll/src/motor.cpp` (legado), `dll/src/motor_dev20.cpp` (DEV20) |
| El panel por defecto y la lectura de `painel.txt` | `dll/src/painel.cpp` |
| La configuración por defecto y el registro | `dll/src/registro.cpp` |
| Control de cuenta para el overlay | Legado: `CONTAS_DA_EQUIPE` en `dll/src/comum.h`; DEV20: validación de build/hash en el proxy y autorización de `admin_cmd` en el Masterserver |
| Versiones de consola | `dll/src/versao.h` (V1), `dll/src/versao_dev20.h` (DEV20) |
| Builds soportadas y versión del paquete | `instalador/alvos.json` |
| La descripción y los ejemplos de un comando | Legado: `servidor/emulador/scripts/admin_ajuda.js`; DEV20: `XmppServer/Masterserver/modules/admin_cmd.js` |
| Las respuestas de los comandos del emulador | Legado: `TROCAS_CMD`, en `servidor/instalar_ponte.py`; DEV20: `XmppServer/Masterserver/modules/admin_cmd.js` |
| Un comando de partida nuevo | [SERVIDOR.md](SERVIDOR.md), sección "Añadir un comando de partida" |
| Las listas de objetos, cajas y logros | Legado: `servidor/ferramentas/gerar_lista_de_itens.py`; DEV20: `ferramentas/gerar_dados_dev20.py` |
| Instalar y quitar la consola | `instalador/Instalar-Console.ps1` |

Cómo encajan las piezas está explicado en [ARQUITETURA.md](ARQUITETURA.md).

## Destinos de cliente

- `dll/compilar.bat` compila el cliente V1 x86. `dll/compilar-dev20.bat` compila DEV20 x64 y acepta la ruta del workspace; detecta uno junto al checkout.
- `ferramentas/empacotar.ps1` crea un paquete universal V1/DEV20; excluye los PAK y `imagens.bin`.
- `proxy.cpp` y `motor.cpp` siguen siendo solo para la build antigua. El destino actual usa `proxy_dev20.cpp`, `proxy64_thunks.asm` y `motor_dev20.cpp`.
- La identidad DEV20, sus hashes, tamaños de imagen, RVA y slots confirmados están en `dll/src/dev20_build.h`. No copies direcciones de la build x86.
- Los datos DEV20 del panel se generan desde `<workspace>/XmppServer/Masterserver/cache_json/items.json`, los XML DEV20 y `Portuguese.pak`; no reutilices `dll/dados/dados.txt` del cliente heredado.
- El dispatcher activo es `XmppServer/Masterserver/modules/admin_cmd.js`. `pausar` y `soltar` requieren un puente validado en el servidor dedicado; no los describas como ejecutables hasta que exista.

## Cómo comprobar un cambio

```
powershell -File dll\testes\rodar_teste.ps1                   compila la DLL y prueba fuera del juego
.\dll\compilar-dev20.bat "<workspace>"                     compila y empaqueta el destino DEV20 x64
powershell -File herramientas\empacotar.ps1                    genera el paquete universal y su SHA-256
powershell -File instalador\testes\testar_instalador.ps1      instala y quita en una carpeta falsa
python servidor\testes\teste_instalador.py --kit "<kit>" los comandos, en una copia de los archivos del kit
python servidor\testes\teste_ponte.py                         el puente con el servidor dedicado
python ferramentas\conferir.py                                datos personales, secretos y codificación
python ferramentas\idiomas.py                                 las traducciones siguen a los originales
```

Todas terminan con `RESULTADO: tudo certo` o dicen qué falló. Ejecuta las que toca tu cambio, y
`conferir.py` siempre. Qué comprueba cada una, y cómo probar dentro del juego, está en [TESTES.md](TESTES.md).

## Reglas que no se negocian

1. **Ningún dato personal en el repositorio.** Nombre de persona, usuario del equipo, nombre de la máquina,
   ruta dentro de la carpeta de usuario, correo electrónico. Vale para código, comentarios, documentación,
   imágenes y mensajes de commit. `conferir.py` lo busca.
2. **Ningún secreto.** Contraseña, token, clave, dirección de servidor. Nunca muestres la línea de comandos
   del juego ni el contenido de los archivos de inicio de sesión del kit: llevan la contraseña de la cuenta.
3. **Nada se da por terminado sin comprobarlo.** Di qué se probó, dónde y qué no. Una prueba fuera del
   juego no es una prueba en el juego.
4. **La consola no modifica ningún archivo del juego.** La DLL sigue tablas de funciones y cambia una
   dirección guardada en un objeto. No escribas en código del juego.
5. **Tocar el kit solo con una simulación antes, una copia de seguridad y una desinstalación que devuelva lo
   que había.** Los dos instaladores ya lo hacen así: mantenlo.
6. **Fiel al juego original.** No cambies probabilidades, precios ni reglas del juego sin una petición
   explícita de quien administra el servidor.
7. **La consola es del equipo.** `d3d9.dll` y la carpeta `ConsoleWarOne` nunca van a los jugadores.

## Escritura

- Portugués de Brasil **con acentos**, en todo: código, comentarios, mensajes y documentación original.
- **Sin rayas ni guiones largos.** Usa coma, paréntesis o dos puntos.
- Di qué es la cosa y por qué. Nada de diario de obra en la documentación: lo que cambió va en
  `CHANGELOG.md`.
- Números medidos en lugar de adjetivos.

## La documentación en cinco idiomas

El original de cada documento está en portugués de Brasil y sigue donde siempre estuvo. Las traducciones
al inglés, español, ruso y chino simplificado están en `docs/idiomas/`:

```
docs/idiomas/README.en.md, README.es.md, README.ru.md, README.zh.md    el README
docs/idiomas/en/, es/, ru/, zh/                                         los demás documentos, con el mismo nombre en los cuatro
```

- **Si cambias un documento, cambia los cinco, en el mismo commit.** Una traducción desactualizada es peor
  que ninguna: cada lector confía en la que lee.
- `python ferramentas\idiomas.py` comprueba que cada traducción tiene la estructura del original (títulos,
  bloques de código, tablas, listas) y que los enlaces existen. Con `--atualizar` vuelve a escribir la fila
  de banderas de cada documento y la tabla de documentos de los README: esas dos no se escriben a mano.
- Escribe como lo haría un hablante nativo, no palabra por palabra. La regla de la raya vale en los cinco
  idiomas.
- Los nombres de comandos, archivos y carpetas no se traducen. Explica qué significan.
- `docs/ITENS.md` y `docs/WARBOX.md` son catálogos generados que conservan en portugués los nombres y datos del juego. Las guías localizadas en `docs/idiomas/<idioma>/` traducen las instrucciones y enlazan la lista completa; no traduzcas nombres internos ni ID.
- Las plantillas de issue y de pull request de `.github/` existen solo en portugués: GitHub usa una sola.
- **El texto de la pantalla también existe en los cinco idiomas.** Todo lo que la DLL escribe en la
  ventana pasa por `T("texto em português")` y tiene su línea en la tabla de `dll/src/idiomas.cpp`, con las
  cinco versiones. Un texto nuevo sin línea en la tabla aparece en portugués en los otros idiomas. Las
  banderas del selector están en `dll/src/bandeiras.h`, que no se edita a mano: lo genera
  `python ferramentas\gerar_bandeiras.py`.

## Trampas en las que ya caímos

| Trampa | Qué hacer |
|---|---|
| En un `heredoc` de bash la barra invertida desaparece (`\n`, `\r`, `\\`, rutas de Windows) | Escribe el archivo con una herramienta de archivos, o arma la barra con `chr(92)` |
| Un `.ps1` con acentos y sin la marca de UTF-8 | Windows PowerShell 5.1 lo lee como ANSI y estropea los acentos. `conferir.py --corrigir` pone la marca |
| Un `.bat` con una letra acentuada | `cmd` la estropea. Un archivo `.bat` queda en ASCII: elige palabras sin acento |
| Los guiones del kit (`_scripts\*.ps1`) son ASCII, sin marca y con CRLF | Lo que entra en ellos sigue igual. Los instaladores escriben byte por byte |
| El chat del juego no descodifica el apóstrofo ni las comillas | El texto que va al chat no usa esos signos y no pasa de 110 letras |
| La biblioteca de la interfaz redondea hacia abajo el tamaño del puntero del ratón al aplicar la escala | Con la escala menor que 1 se queda en cero y el puntero desaparece. `interface.cpp` fija el mínimo; no lo quites |
| Poner la fuente del título antes de abrir la ventana y quitarla después de abrirla | El texto se convierte en rectángulos llenos. Cada ventana tiene su propia pila de fuentes |
| Copiar la tabla de funciones de Direct3D con solo las 119 entradas públicas | El juego se cae en la primera presentación. Son 320 |
| El juego pregunta "There is already an application running" cuando los servidores dedicados están en la misma máquina | Es del propio juego. La respuesta es Sí |
| Un servidor dedicado puede no volver a registrarse después de reiniciar los Masterservers | Reinicia también los servidores dedicados |
| La máquina de desarrollo tiene poca memoria | No compiles ni ejecutes análisis pesados con una partida abierta |

## Qué queda fuera del repositorio

- `dll/saida/`: todo lo que genera la compilación, incluida la DLL. Sale en los paquetes de versión.
- `pacotes/`: los paquetes armados por `ferramentas/empacotar.ps1`.
- Cualquier archivo del juego, del emulador o del kit.

## Commits

El título en la forma `[categoría] descripción`, en portugués, sin firma de herramienta. Las categorías y
un ejemplo están en [CONTRIBUTING.md](CONTRIBUTING.md).
