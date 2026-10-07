<!-- idiomas -->
<p align="right">
<a href="../../../dll/README.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/DLL.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/DLL.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="DLL.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/DLL.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# dll

Консоль: DLL, которая работает внутри игры и рисует на экране консоль и панель.

| Папка или файл | Что это |
|---|---|
| `src/` | Код, по одному файлу на тему. Карта приведена в [ARQUITETURA.md](ARQUITETURA.md) |
| `dados/dados.txt` | Предметы, коробки и достижения для списков выбора. Создаётся сценарием `servidor/ferramentas/gerar_lista_de_itens.py` |
| `dados/painel.txt`, `dados/config.txt` | Стандартные панель и настройки, в точности такие, какими их создаёт DLL. Обновляются тестом |
| `terceiros/imgui/` | Dear ImGui 1.89.9 без изменений |
| `testes/` | Программа, имитирующая игру, тестовый сценарий и проверка снимков |
| `compilar.bat` | Собирает проект установленной Visual Studio |
| `saida/` | То, что создаёт сборка. В репозиторий не попадает |

## Сборка и тестирование

Нужна Visual Studio с рабочей нагрузкой C++ для настольных приложений и 32-битными инструментами.

```
compilar.bat                                  собирает saida\d3d9.dll
powershell -File testes\rodar_teste.ps1       собирает, запускает вне игры и проверяет
```

Что проверяет тест, описано в [TESTES.md](TESTES.md).

## Как сменить версию

Версия записана в одном месте, `src/versao.h`, в двух строках (текст и числа). Она видна на экране, в
журнале и в свойствах файла `d3d9.dll`, откуда её читают установщик и упаковщик. Меняя её, добавьте
запись в `CHANGELOG.md` в корне.

## Как изменить стандартную панель или настройки

Стандартная панель записана в `src/painel.cpp`, а стандартные настройки в `src/registro.cpp`. После
изменения запустите тест: он скопирует в `dados/` файлы, которые создаёт новая DLL.
