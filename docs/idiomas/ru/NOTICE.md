<!-- idiomas -->
<p align="right">
<a href="../../../NOTICE.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/NOTICE.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/NOTICE.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="NOTICE.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/NOTICE.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Сведения о сторонних компонентах

Код в этом репозитории принадлежит проекту WarOne и распространяется по лицензии MIT (файл
[LICENSE](../../../LICENSE)). Он использует и упоминает сторонние материалы, перечисленные здесь.

## Dear ImGui

Интерфейс консоли нарисован с помощью [Dear ImGui](https://github.com/ocornut/imgui) версии 1.89.9,
авторы Омар Корню и участники проекта, лицензия MIT. Файлы лежат в `dll/terceiros/imgui` без изменений, а
исходная лицензия находится в `dll/terceiros/imgui/LICENSE.txt`.

## Шрифты

Консоль не распространяет никаких шрифтов. Она загружает Segoe UI и Consolas из папки шрифтов Windows у
пользователя; они принадлежат Microsoft и уже входят в систему. Если их нет, используется шрифт,
встроенный в Dear ImGui.

## Значки и флаги

В папке `dll/terceiros/` лежат три набора материалов для следующей версии консоли. DLL версии 1.1.0
не использует ни один из них.

| Материал | Версия | Лицензия | Где |
|---|---|---|---|
| [Font Awesome Free](https://fontawesome.com), шрифт значков Solid | 6.7.2 | SIL OFL 1.1 для шрифта, CC BY 4.0 для значков | `dll/terceiros/fontawesome/` |
| [IconFontCppHeaders](https://github.com/juliettef/IconFontCppHeaders), коды значков | commit `8a381189ecfe` | zlib | `dll/terceiros/iconfontcppheaders/` |
| [flag-icons](https://github.com/lipis/flag-icons), пять флагов | 7.5.0 | MIT | `dll/terceiros/flag-icons/` |

## Игра и эмулятор

В этом репозитории нет ни одного файла игры или эмулятора.

- **Warface** принадлежит Crytek и её издателям. Консоль создана для команды частного сервера и рассчитана
  на клиент 2015 года (версия `1.11700.452.21500`).
- **IgEmulator** служит эмулятором сервера, в который устанавливаются команды администратора. Установщик
  из `servidor/` меняет его файлы там, где они уже лежат: здесь хранятся только изменения (новый текст и
  отпечаток старой строки), но не сами файлы.
- **Изображения для списков панели** принадлежат игре. В репозитории есть только инструмент, который их
  вырезает (`ferramentas/gerar_imagens.py`): файл `imagens.bin` создаётся при каждой установке из файлов
  самой игры и не публикуется.

## Названия, взятые из текстов игры

Списки выбора и документация используют названия, которые игра даёт каждому предмету, коробке, достижению
и миссии. Эти названия взяты из текстов самой игры и принадлежат её владельцам. Они находятся в файлах:

| Файл | Что в нём |
|---|---|
| `dll/dados/dados.txt` | предметы, коробки и достижения для списков панели |
| `servidor/emulador/scripts/admin_nomes.json` | те же названия, для команд чата |
| `servidor/dados/*.json` | предметы, достижения и предложения магазина в том виде, в каком их знает эмулятор |
| `docs/ITENS.md`, `docs/itens.csv`, `docs/WARBOX.md` | руководства, созданные на их основе |

> [!IMPORTANT]
> Указанные выше игровые названия и данные взяты из текстов Warface и не распространяются по лицензии MIT
> на код. Публикация репозитория не заявляет прав на игру и не предоставляет лицензию на эти материалы;
> Warface принадлежит правообладателям.
