<!-- idiomas -->
<p align="right">
<a href="../../../.github/CONTRIBUTING.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/CONTRIBUTING.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="CONTRIBUTING.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/CONTRIBUTING.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/CONTRIBUTING.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Cómo contribuir

## Antes de tocar nada

Lee [AGENTS.md](AGENTS.md): trae las reglas del repositorio, que valen para personas y para agentes de IA.
Las tres que más importan:

1. **Ningún dato personal y ningún secreto** en el repositorio. Nombre de persona, usuario del equipo, ruta
   dentro de la carpeta de usuario, correo electrónico, contraseña, token.
2. **Nada que no se haya probado se da por terminado.** Di qué se comprobó y qué no.
3. **La consola no modifica ningún archivo del juego.** Los instaladores tocan el kit con una simulación
   antes, una copia de seguridad y una desinstalación que devuelve lo que había.

## El ciclo de un cambio

```
1. cambia el código
2. powershell -File dll\testes\rodar_teste.ps1                   si tocaste la DLL
   powershell -File instalador\testes\testar_instalador.ps1      si tocaste el instalador
   python servidor\testes\teste_instalador.py                    si tocaste los comandos
   python servidor\testes\teste_ponte.py                         si tocaste el puente
3. python ferramentas\conferir.py                                siempre
4. actualiza la documentación, en los cinco idiomas, y CHANGELOG.md
5. python ferramentas\idiomas.py                                 si tocaste documentación
6. commit
```

Si el cambio altera lo que ve el usuario, vuelve a tomar las capturas con el guion de pruebas, dentro del
juego ([TESTES.md](TESTES.md)), y cambia las de `docs/imagens`.

La documentación existe en cinco idiomas: los originales en portugués y las traducciones en
`docs/idiomas/`. Un cambio en un documento entra en los cinco, en el mismo commit, y
`python ferramentas\idiomas.py` comprueba que ninguno se quedó atrás.

## Escritura

- Portugués de Brasil, con acentos, en el código (comentarios, nombres, mensajes) y en la documentación
  original.
- Sin rayas ni guiones largos. Usa coma, paréntesis o dos puntos.
- Frases cortas. Di qué hace la cosa y por qué, no cómo llegaste hasta ahí.
- Los archivos `.bat` quedan en ASCII: elige palabras que no lleven acento.
- El texto que va al chat del juego no puede tener apóstrofo ni comillas, y no pasa de 110 letras.

## Commits

Un commit por cambio, con el título en la forma `[categoría] descripción`, escrito en portugués:

| Categoría | Para |
|---|---|
| `feat` | una funcionalidad nueva |
| `fix` | la corrección de un defecto |
| `docs` | documentación |
| `test` | pruebas |
| `infra` | compilación, empaquetado, instaladores y herramientas |
| `refactor` | reorganización sin cambio de comportamiento |
| `security` | seguridad |
| `chore` | mantenimiento que no encaja en lo anterior |

Son las mismas categorías del repositorio principal de WarOne.

El título dice qué cambió. El cuerpo, cuando existe, dice por qué: la causa que no era evidente, el camino
que no funcionó, lo que se midió. Sin firma de herramienta.

```
[fix] A seta do mouse aparece com a tela abaixo de 1000 pontos de altura

O tamanho da seta desenhada pelo console acompanha a escala da interface, e
a biblioteca arredonda esse tamanho para baixo. Com a escala menor que 1 ele
virava zero: a seta era desenhada, mas com tamanho nenhum.
```

## Versión

La versión está en `dll/src/versao.h`. Al cerrar una versión: ajusta las dos líneas de ahí, cierra su
sección en `CHANGELOG.md`, ejecuta todas las pruebas y arma el paquete con `ferramentas\empacotar.ps1`.
