<!-- idiomas -->
<p align="right">
<a href="../../../dll/README.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/DLL.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="DLL.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/DLL.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/DLL.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# dll

La consola: la DLL que se ejecuta dentro del juego y dibuja la consola y el panel en pantalla.

| Carpeta o archivo | Qué es |
|---|---|
| `src/` | El código, un archivo por tema. El mapa está en [ARQUITETURA.md](ARQUITETURA.md) |
| `dados/dados.txt` | Objetos, cajas y logros de las listas de selección. Generado por `servidor/ferramentas/gerar_lista_de_itens.py` |
| `dados/painel.txt`, `dados/config.txt` | El panel y la configuración por defecto, exactamente como los crea la DLL. Los actualiza la prueba |
| `terceiros/imgui/` | Dear ImGui 1.89.9, sin cambios |
| `testes/` | El programa que imita al juego, el guion de pruebas y la comprobación de las capturas |
| `compilar.bat` | Compila con el Visual Studio instalado |
| `saida/` | Lo que genera la compilación. No entra en el repositorio |

## Compilar y probar

Requiere Visual Studio con la carga de trabajo de C++ para escritorio y las herramientas de 32 bits.

```
compilar.bat                                  genera saida\d3d9.dll
powershell -File testes\rodar_teste.ps1       compila, ejecuta fuera del juego y comprueba
```

Lo que comprueba la prueba está en [TESTES.md](TESTES.md).

## Cambiar de versión

La versión está en un solo lugar, `src/versao.h`, en dos líneas (el texto y los números). Aparece en
pantalla, en el registro y en las propiedades de `d3d9.dll`, de donde la leen el instalador y el
empaquetador. Al cambiarla, añade la entrada en el `CHANGELOG.md` de la raíz.

## Cambiar el panel o la configuración por defecto

El panel por defecto está escrito en `src/painel.cpp` y la configuración por defecto en `src/registro.cpp`.
Después de cambiarlos, ejecuta la prueba: copia a `dados/` los archivos que crea la DLL nueva.
