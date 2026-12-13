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

**Консоль и панель управления прямо в игре для команды частного сервера Warface**

> **Две цели:** универсальный установщик определяет сборку по `Game.exe` и ставит совместимую DLL. V1: x86, DEV20: x64. Для обеих версий запускайте установщик отдельно для каждой папки игры. См. [DEV20](ru/DEV20.md) и [Установка](ru/INSTALACAO.md).

[![C++](https://img.shields.io/badge/C%2B%2B-MSVC_x86_%2B_x64-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](../../dll/)
[![Dear ImGui](https://img.shields.io/badge/Dear_ImGui-1.89.9-1F6FEB?style=for-the-badge)](ru/NOTICE.md)
[![Direct3D 9](https://img.shields.io/badge/Direct3D-9-0078D6?style=for-the-badge&logo=windows11&logoColor=white)](ru/ARQUITETURA.md)
[![Node.js](https://img.shields.io/badge/Node.js-%D1%8D%D0%BC%D1%83%D0%BB%D1%8F%D1%82%D0%BE%D1%80-339933?style=for-the-badge&logo=nodedotjs&logoColor=white)](../../servidor/)
[![Python](https://img.shields.io/badge/Python-%D0%B8%D0%BD%D1%81%D1%82%D1%80%D1%83%D0%BC%D0%B5%D0%BD%D1%82%D1%8B-3776AB?style=for-the-badge&logo=python&logoColor=white)](../../servidor/ferramentas/)
[![PowerShell](https://img.shields.io/badge/PowerShell-%D1%83%D1%81%D1%82%D0%B0%D0%BD%D0%BE%D0%B2%D1%89%D0%B8%D0%BA-5391FE?style=for-the-badge&logo=powershell&logoColor=white)](../../instalador/)

[![Пакет](https://img.shields.io/badge/%D0%BF%D0%B0%D0%BA%D0%B5%D1%82-2.0.0--rc.3-00D96A?style=flat-square)](ru/CHANGELOG.md)
[![Игра](https://img.shields.io/badge/%D0%B8%D0%B3%D1%80%D0%B0-V1_x86_%7C_DEV20_x64-F97316?style=flat-square)](#game-version)
[![Платформа](https://img.shields.io/badge/%D0%BF%D0%BB%D0%B0%D1%82%D1%84%D0%BE%D1%80%D0%BC%D0%B0-Windows_10_%7C_11-0078D6?style=flat-square)](ru/INSTALACAO.md)
[![Тесты](https://img.shields.io/badge/%D1%82%D0%B5%D1%81%D1%82%D1%8B-DLL_%7C_%D1%83%D1%81%D1%82%D0%B0%D0%BD%D0%BE%D0%B2%D1%89%D0%B8%D0%BA_%7C_%D1%81%D0%B5%D1%80%D0%B2%D0%B5%D1%80-22C55E?style=flat-square)](ru/TESTES.md)
[![Языки](https://img.shields.io/badge/%D1%8F%D0%B7%D1%8B%D0%BA%D0%B8-PT_%7C_EN_%7C_ES_%7C_RU_%7C_ZH-8B5CF6?style=flat-square)](./)
[![Лицензия](https://img.shields.io/badge/%D0%BB%D0%B8%D1%86%D0%B5%D0%BD%D0%B7%D0%B8%D1%8F-MIT-EAB308?style=flat-square)](../../LICENSE)

<br>

<img src="../imagens/ru/painel.jpg" alt="Вкладка Painel в Console WarOne, открытая поверх лобби игры" width="900" />

</div>

---

Console WarOne открывается поверх поддерживаемых сборок Warface назначенной клавишей или F1. В нём есть
**консоль** для чтения переменных и отправки команд администратора и **панель** с кнопками, списками и
ползунками для тех же действий.

Проект состоит из двух частей, которые работают вместе:

| Часть | Где работает | Что это |
|---|---|---|
| **Консоль V1** ([dll/](../../dll/)) | Устаревший клиент Warface x86 | `d3d9.dll` 1.1.0 для `1.11700.452.21500` |
| **Консоль DEV20** ([ru/DEV20.md](ru/DEV20.md)) | Warface DEV20 x64 | `d3d9.dll` 2.0.0 для `1.22400.5519.45100` |
| **Команды** ([servidor/](../../servidor/)) | В эмуляторе и на выделенном сервере | Набор команд администратора зависит от сборки сервера; есть справка и примеры |

> [!NOTE]
> Интерфейс консоли есть на пяти языках: язык выбирается кнопкой с флагом вверху окна. Ответы команд консоль
> тоже показывает на выбранном языке. Текст справки по командам и названия предметов остаются на бразильском
> португальском, как и названия команд: `ajuda` значит «справка»,
> `pausar` «пауза», `soltar` «отпустить», `premios` «призы». Руководства доступны на
> [пяти языках](#docs).

**[Скриншоты](#screenshots) · [Возможности](#features) · [Версия игры](#game-version) · [Установка и удаление](#install) · [Как пользоваться](#usage) · [У кого есть доступ](#access) · [Ограничения](#limitations) · [Структура](#layout) · [Разработка](#development) · [Документация](#docs) · [Планы](#roadmap)**

---

<a name="screenshots"></a>

<h2><img src="https://api.iconify.design/solar/gallery-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Скриншоты</h2>

Скриншоты сделаны внутри игры, в лобби, тестовым сценарием самой консоли.

| Консоль: команды администратора | Консоль: переменные игры |
|---|---|
| <img src="../imagens/ru/console-administrador.jpg" alt="Консоль: команды администратора" /> | <img src="../imagens/ru/console-variaveis.jpg" alt="Консоль: переменные игры" /> |

| Панель | Шансы коробок |
|---|---|
| <img src="../imagens/ru/painel.jpg" alt="Панель" /> | <img src="../imagens/ru/painel-chances.jpg" alt="Шансы коробок" /> |

| Оружие с изображением | Другое оружие |
|---|---|
| <img src="../imagens/ru/painel-arma-1.jpg" alt="Оружие с изображением" /> | <img src="../imagens/ru/painel-arma-2.jpg" alt="Другое оружие" /> |

| Снаряжение с изображением | Другое снаряжение |
|---|---|
| <img src="../imagens/ru/painel-equipamento-1.jpg" alt="Снаряжение с изображением" /> | <img src="../imagens/ru/painel-equipamento-2.jpg" alt="Другое снаряжение" /> |

| Коробки | Достижения |
|---|---|
| <img src="../imagens/ru/painel-caixa.jpg" alt="Коробки" /> | <img src="../imagens/ru/painel-conquista.jpg" alt="Достижения" /> |

| Миссии с сервера | Смена языка |
|---|---|
| <img src="../imagens/ru/painel-missoes.jpg" alt="Миссии с сервера" /> | <img src="../imagens/ru/idiomas.jpg" alt="Смена языка" /> |

<details>
<summary><b>Ещё снимки: настройки, переменные, справка и стартовая подсказка</b></summary>

<br>

| Настройки игры | Переменные |
|---|---|
| <img src="../imagens/ru/painel-ajustes.jpg" alt="Настройки игры" /> | <img src="../imagens/ru/variaveis.jpg" alt="Переменные" /> |

<img src="../imagens/ru/ajuda.jpg" alt="Справка" width="900" />

Подсказка о клавишах появляется вверху экрана при запуске игры и сама исчезает через 5 секунд:

<img src="../imagens/ru/aviso-de-abertura.jpg" alt="Подсказка о клавишах вверху экрана" width="600" />

</details>

---

<a name="features"></a>

<h2><img src="https://api.iconify.design/solar/widget-5-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Возможности</h2>

<table>
<tr>
<td width="50%" valign="top">

**Консоль**

- Показывает и меняет **1749 переменных** консоли игры: `cl_fov` показывает значение, `cl_fov 80` меняет
- Tab дополняет имя, стрелка вверх повторяет уже введённое
- Отправляет команды администратора на сервер: `pausar` работает так же, как `/remote pausar` в чате
- Показывает ответ сервера прямо в консоли

</td>
<td width="50%" valign="top">

**Панель**

- Кнопки, флажки, ползунки и списки описаны в текстовом файле, который редактирует команда
- **Не нужно запоминать внутренние имена**: 350 видов оружия, 171 предмет снаряжения, 27 коробок и 432
  достижения выбираются в списке с поиском; миссии приходят с сервера
- Набирать нужно только ник игрока и значения (количество, срок)
- При выдаче предмета наведение на кнопку показывает точную строку, которая будет отправлена
- При наведении мыши на строку списка показывается изображение оружия, предмета, коробки или достижения
- Шансы каждой коробки настраиваются на экране панели: рядом показано оригинальное значение, и есть кнопка возврата к тому, что задано игрой

</td>
</tr>
<tr>
<td width="50%" valign="top">

**Команды администратора**

- V1: 17 команд. DEV20: 20 канонических пунктов справки и 5 псевдонимов диспетчера.
- `pausar` и `soltar` останавливают и отпускают противников в матче
- `item` ищет предмет по названию; `giveitem` выдаёт его
- `premios` показывает призы любой коробки и шанс каждого из них

</td>
<td width="50%" valign="top">

**Незаметна и легко удаляется**

- Подсказка о клавишах исчезает сама; закрытая консоль ничего не рисует
- Включается только на учётных записях команды; на любой другой остаётся выключенной
- Устанавливается и удаляется в два клика, а после удаления папка игры снова такая же, как была, байт
  в байт
- Ни один файл игры не изменяется

</td>
</tr>
</table>

---

<a name="game-version"></a>

<h2><img src="https://api.iconify.design/solar/target-bold.svg?color=%23F97316&width=26" align="top" /> &nbsp;Версия игры</h2>

| Цель | Сборка игры | Архитектура | Папка исполняемого файла |
|---|---|---|---|
| Консоль V1 1.1.0 | `1.11700.452.21500` | x86 | `Bin32Release` |
| Консоль DEV20 2.0.0 | `1.22400.5519.45100` | x64 | `GameClient/Bin64` |

Таблица ниже подробно описывает V1.

### Сведения о старом клиенте V1

| | |
|---|---|
| **Игра** | Warface, клиент 2015 года, выпущенный в Бразилии |
| **Версия** | `1.11700.452.21500` |
| **Исполняемый файл** | `Bin32Release\Game.exe`, 32 бита |
| **Сервер** | IgEmulator, эмулятор и выделенный сервер на одной машине |

> [!IMPORTANT]
> Каждая DLL проверяет идентичность своей сборки до использования адресов игры. Установщик сверяет архитектуру PE и SHA-256 файла `Game.exe`; неизвестные сборки он отклоняет до записи файлов.

---

<a name="install"></a>

<h2><img src="https://api.iconify.design/solar/download-minimalistic-bold.svg?color=%2322C55E&width=26" align="top" /> &nbsp;Установка и удаление</h2>

### Консоль, в игре у каждого члена команды

1. Скачайте пакет версии в разделе [Releases](https://github.com/OTheMandaloriano/WarOne-Console/releases)
   и распакуйте его в любую папку.
2. Закройте игру.
3. Дважды щёлкните **`INSTALAR.bat`**. Он ищет папку игры (если не находит, открывает окно выбора),
   показывает, что собирается сделать, и просит подтверждения.

Чтобы удалить, дважды щёлкните **`REMOVER.bat`**. Папка игры снова станет точно такой, какой была.

Установщик определяет V1 x86 или DEV20 x64 по выбранной папке игры. Чтобы использовать обе сборки, запускайте его для каждой папки отдельно. Также можно указать `-Alvo Legado` или `-Alvo DEV20`; архитектура и хеши всё равно должны совпадать.

> [!NOTE]
> Установщик говорит по-португальски. Когда он попросит подтверждения, введите `S` (sim, «да») или `Y` и
> нажмите Enter.

Примеры явного выбора цели:

```text
INSTALAR.bat -Alvo Legado -Jogo "<папка Bin32Release>"
INSTALAR.bat -Alvo DEV20 -Jogo "<папка Bin64>"
```

В папку игры попадает только это. Пример показывает V1; для DEV20 базовая папка: `Bin64`:

```
Bin32Release\
  d3d9.dll                    DLL консоли
  ConsoleWarOne\
    dados.txt                 предметы, коробки и достижения для списков выбора
    painel.txt                панель (можно редактировать)
    config.txt                клавиши, размер, прозрачность, указатель мыши (можно редактировать)
    instalacao.json           что было установлено, чтобы удаление отменило именно это
    registro.log              журнал, который консоль создаёт при запуске игры
```

### Команды, на сервере

Нужен Python 3. В папке `servidor`:

```
python instalar_ponte.py --kit "<набор>"             пробный запуск: показывает изменения
python instalar_ponte.py --kit "<набор>" --aplicar устанавливает с обратимой резервной копией

Задайте `WARONE_LEGACY_KIT` или передайте `--kit`, чтобы указать серверный набор.
```

После этого нужно перезапустить Masterservers, а затем выделенные серверы.

Полная пошаговая инструкция, установка вручную и то, что проверяет каждый установщик, описаны в
[INSTALACAO.md](ru/INSTALACAO.md).

---

<a name="usage"></a>

<h2><img src="https://api.iconify.design/solar/keyboard-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Как пользоваться</h2>

| Клавиша | Что делает |
|---|---|
| Клавиша под Esc или F1 | Открывает и закрывает консоль |
| Esc | Закрывает |
| Tab | Дополняет имя переменной или команды |
| Стрелки вверх и вниз | Повторяют уже введённое |
| Shift + клавиша под Esc при открытой консоли | Вводит символ вместо закрытия |

На вкладке **Console**:

```
cl_fov                          показывает значение переменной
cl_fov 80                       меняет переменную
ajuda                           список команд администратора
ajuda giveitem                  объясняет одну команду и показывает примеры
pausar                          останавливает противников в матче вашей комнаты
item m249                       ищет предметы с таким названием
giveitem Fulano ar01_shop e 7d  выдаёт оружие игроку Fulano на 7 дней
premios m249                    показывает призы коробки и шанс каждого из них
```

На вкладке **Painel** всё то же самое сделано кнопками. Панель описана в текстовом файле `painel.txt`,
который редактируется в Блокноте: в [PAINEL.md](ru/PAINEL.md) объяснён каждый вид элемента.

Все команды администратора с примерами описаны в [COMANDOS.md](ru/COMANDOS.md). Список предметов
находится в [docs/ITENS.md](../ITENS.md), а коробки с шансом каждого приза в [docs/WARBOX.md](../WARBOX.md).
В этих двух списках сохранены названия, которые показывает игра, на португальском.

---

<a name="access"></a>

<h2><img src="https://api.iconify.design/solar/shield-keyhole-bold.svg?color=%23F97316&width=26" align="top" /> &nbsp;У кого есть доступ</h2>

Консоль предназначена для команды сервера. Три вещи, не зависящие друг от друга, не дают ей стать
преимуществом для игрока:

| Преграда | Как работает |
|---|---|
| **Файл не распространяется** | Установщик добавляет `d3d9.dll` и папку `ConsoleWarOne` в список того, что никогда не попадает ни в манифест, ни в пакет для игроков |
| **DLL включается только на учётных записях команды** | Она читает, с какой учётной записью запущена игра. Вне учётных записей 1 и 2 она только передаёт вызовы Direct3D: не рисует, не читает клавиатуру и не записывает файлы |
| **Решает сервер** | Каждая команда администратора проверяется на сервере по учётной записи, под которой выполнен вход. Учётная запись без прав администратора отключается, с консолью или без неё |

> [!WARNING]
> Вторая преграда нужна для удобства, а не для безопасности: человек с техническими знаниями может
> изменить DLL. Сервер защищает третья. Консоль не даёт никому прав, которых сервер уже не дал учётной
> записи: защищённые переменные игры остаются защищёнными, а команды по-прежнему отклоняются для всех,
> кто не входит в команду.

Подробности и порядок действий при утечке файла описаны в [SECURITY.md](ru/SECURITY.md).

---

<a name="limitations"></a>

<h2><img src="https://api.iconify.design/solar/danger-triangle-bold.svg?color=%23F97316&width=26" align="top" /> &nbsp;Известные ограничения</h2>

| Ограничение | Почему |
|---|---|
| Только сборки из `instalador/alvos.json` | Установщик проверяет архитектуру и SHA-256, неизвестные сборки отклоняются |
| 231 из 1749 переменных изменить нельзя | Это защищённые переменные игры: она разрешает менять их только в режиме разработки. Консоль сообщает об этом, и значение остаётся прежним |
| Для `pausar` и `soltar` эмулятор и выделенный сервер должны быть на одной машине | Они обмениваются данными через файл |
| Справка сервера и исходные названия предметов остаются на португальском | Руководства по предметам и Warbox доступны на пяти языках; интерфейс и переведённые ответы показываются на выбранном языке |
| `screen` только отправляет запрос | Эмулятор не получает и не сохраняет изображение |
| Файл `d3d9.dll` не подписан | Антивирус может насторожиться из-за DLL с таким именем. В свойствах файла она называет себя Console WarOne |
| Не уживается с другим `d3d9.dll` в папке | Места хватает только для одного. Установщик сохраняет прежний файл и возвращает его при удалении |
| Список миссий приходит только в лобби | Он приходит с сервера, а до лобби учётная запись ещё не подключена |
| Изображения для списков не поставляются с консолью | Они принадлежат игре: каждая установка создаёт свой `imagens.bin` с помощью `ferramentas\gerar_imagens.py`. Без файла панель работает так же, только без изображений |

---

<a name="layout"></a>

<h2><img src="https://api.iconify.design/solar/folder-with-files-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Структура репозитория</h2>

```
INSTALAR.bat, REMOVER.bat   устанавливают и удаляют консоль в папке игры
dll/                        консоль: DLL, которая работает внутри игры
  src/                      код (по одному файлу на тему: окно и мышь, игра, панель, интерфейс)
  dados/                    то, что попадает в папку игры: списки, панель и настройки по умолчанию
  terceiros/imgui/          Dear ImGui 1.89.9 без изменений
  testes/                   программа, имитирующая игру, и сценарий, который снимает каждую вкладку
compilar.bat              собирает клиент V1 x86
  compilar-dev20.bat        собирает клиент DEV20 x64
compilar-dev20.bat        собирает клиент DEV20 x64
servidor/                   команды администратора
  emulador/scripts/         новые файлы эмулятора (справка, названия, мост)
  jogo/Scripts/             скрипт, который работает внутри выделенного сервера
  instalar_ponte.py         устанавливает и удаляет в серверном наборе, с резервной копией
  ferramentas/              создают списки и руководства, перезапускают серверы
  testes/                   сухие тесты, без игры и без сервера
instalador/                 универсальный установщик, манифест целей alvos.json и тест
ferramentas/                проверка гигиены, проверка переводов и сборка пакета версии
docs/                       руководства, архитектура, тесты и скриншоты
  idiomas/                  README и руководства на английском, испанском, русском и китайском
```

Названия папок и файлов даны на португальском: `servidor` значит «сервер», `instalador` «установщик»,
`ferramentas` «инструменты», `testes` «тесты», `dados` «данные», `terceiros` «сторонние», `idiomas` «языки».

---

<a name="development"></a>

<h2><img src="https://api.iconify.design/solar/code-square-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Разработка</h2>

Нужны Visual Studio с C++ x86/x64, MASM и Python 3 для данных DEV20.

```
dll\compilar.bat                                         собирает цель V1 x86
dll\compilar-dev20.bat "<workspace>"                    собирает цель DEV20 x64
dll\compilar-dev20.bat "<workspace>"                    собирает цель DEV20 x64
powershell -File dll\testes\rodar_teste.ps1              собирает и тестирует вне игры
powershell -File instalador\testes\testar_instalador.ps1 тестирует установку и удаление в поддельной папке игры
python servidor\testes\teste_instalador.py --kit "<kit>" тестирует команды на копии набора
python ferramentas\conferir.py                           ищет личные данные, секреты и проблемы кодировки
python ferramentas\idiomas.py                            проверяет, что переводы не отстают от оригиналов
powershell -File ferramentas\empacotar.ps1               собирает универсальный пакет и его SHA-256
```

| Документ | Для чего |
|---|---|
| [ARQUITETURA.md](ru/ARQUITETURA.md) | Как консоль попадает в игру и как команды доходят до выделенного сервера |
| [TESTES.md](ru/TESTES.md) | Что проверяет каждый тест и что было проверено внутри игры |
| [AGENTS.md](ru/AGENTS.md) | Правила репозитория для ИИ-агентов и для новичков |
| [CONTRIBUTING.md](ru/CONTRIBUTING.md) | Как предложить изменение и как оформить коммит |
| [CHANGELOG.md](ru/CHANGELOG.md) | Что изменилось в каждой версии |

---

<a name="docs"></a>

<h2><img src="https://api.iconify.design/solar/book-2-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Документация</h2>

Каждый документ существует на пяти языках. Оригинал написан на португальском.

<!-- documentos -->
| Документ | <img src="https://api.iconify.design/flag/br-4x3.svg?width=20" alt="Português" title="Português" /> | <img src="https://api.iconify.design/flag/us-4x3.svg?width=20" alt="English" title="English" /> | <img src="https://api.iconify.design/flag/es-4x3.svg?width=20" alt="Español" title="Español" /> | <img src="https://api.iconify.design/flag/ru-4x3.svg?width=20" alt="Русский" title="Русский" /> | <img src="https://api.iconify.design/flag/cn-4x3.svg?width=20" alt="中文" title="中文" /> |
|---|:-:|:-:|:-:|:-:|:-:|
| Установка | [pt](../INSTALACAO.md) | [en](en/INSTALACAO.md) | [es](es/INSTALACAO.md) | [ru](ru/INSTALACAO.md) | [zh](zh/INSTALACAO.md) |
| Панель | [pt](../PAINEL.md) | [en](en/PAINEL.md) | [es](es/PAINEL.md) | [ru](ru/PAINEL.md) | [zh](zh/PAINEL.md) |
| Команды администратора | [pt](../COMANDOS.md) | [en](en/COMANDOS.md) | [es](es/COMANDOS.md) | [ru](ru/COMANDOS.md) | [zh](zh/COMANDOS.md) |
| Архитектура | [pt](../ARQUITETURA.md) | [en](en/ARQUITETURA.md) | [es](es/ARQUITETURA.md) | [ru](ru/ARQUITETURA.md) | [zh](zh/ARQUITETURA.md) |
| Тесты | [pt](../TESTES.md) | [en](en/TESTES.md) | [es](es/TESTES.md) | [ru](ru/TESTES.md) | [zh](zh/TESTES.md) |
| Состояние и следующие шаги | [pt](../ESTADO.md) | [en](en/ESTADO.md) | [es](es/ESTADO.md) | [ru](ru/ESTADO.md) | [zh](zh/ESTADO.md) |
| Безопасность | [pt](../../.github/SECURITY.md) | [en](en/SECURITY.md) | [es](es/SECURITY.md) | [ru](ru/SECURITY.md) | [zh](zh/SECURITY.md) |
| Как внести вклад | [pt](../../.github/CONTRIBUTING.md) | [en](en/CONTRIBUTING.md) | [es](es/CONTRIBUTING.md) | [ru](ru/CONTRIBUTING.md) | [zh](zh/CONTRIBUTING.md) |
| Правила поведения | [pt](../../.github/CODE_OF_CONDUCT.md) | [en](en/CODE_OF_CONDUCT.md) | [es](es/CODE_OF_CONDUCT.md) | [ru](ru/CODE_OF_CONDUCT.md) | [zh](zh/CODE_OF_CONDUCT.md) |
| Лицензия MIT | [pt](../LICENCA.md) | [en](en/LICENCA.md) | [es](es/LICENCA.md) | [ru](ru/LICENCA.md) | [zh](zh/LICENCA.md) |
| История изменений | [pt](../../CHANGELOG.md) | [en](en/CHANGELOG.md) | [es](es/CHANGELOG.md) | [ru](ru/CHANGELOG.md) | [zh](zh/CHANGELOG.md) |
| Сведения о сторонних компонентах | [pt](../../NOTICE.md) | [en](en/NOTICE.md) | [es](es/NOTICE.md) | [ru](ru/NOTICE.md) | [zh](zh/NOTICE.md) |
| Руководство для ИИ-агентов | [pt](../../AGENTS.md) | [en](en/AGENTS.md) | [es](es/AGENTS.md) | [ru](ru/AGENTS.md) | [zh](zh/AGENTS.md) |
| Папка dll | [pt](../../dll/README.md) | [en](en/DLL.md) | [es](es/DLL.md) | [ru](ru/DLL.md) | [zh](zh/DLL.md) |
| Папка servidor | [pt](../../servidor/README.md) | [en](en/SERVIDOR.md) | [es](es/SERVIDOR.md) | [ru](ru/SERVIDOR.md) | [zh](zh/SERVIDOR.md) |
| Каталог предметов (переведённое руководство; названия игры в каталоге остаются на португальском) | [pt](../ITENS.md) | [en](en/ITENS.md) | [es](es/ITENS.md) | [ru](ru/ITENS.md) | [zh](zh/ITENS.md) |
| Коробки и шансы (переведённое руководство; названия игры в каталоге остаются на португальском) | [pt](../WARBOX.md) | [en](en/WARBOX.md) | [es](es/WARBOX.md) | [ru](ru/WARBOX.md) | [zh](zh/WARBOX.md) |
<!-- /documentos -->

---

<a name="roadmap"></a>

<h2><img src="https://api.iconify.design/solar/map-arrow-right-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Планы</h2>

| Что | Состояние |
|---|---|
| Выбор миссии и запуск из панели, с кооперативными миссиями и изображением каждой миссии | Запланировано |
| Удаление предметов по игроку, по событию и по кампании | Запланировано |
| Тестовые функции для команды (без урона, завершить миссию) | Изучается |

Подробности по каждому пункту и остальное, чего не хватает, описаны в документе [Состояние и следующие шаги](ru/ESTADO.md).

---

<a name="license"></a>

<h2><img src="https://api.iconify.design/solar/document-text-bold.svg?color=%233B82F6&width=26" align="top" /> &nbsp;Лицензия и благодарности</h2>

Код WarOne распространяется по лицензии MIT. См. [краткое описание на русском](ru/LICENCA.md) и официальный
юридический текст в [LICENSE](../../LICENSE). Интерфейс использует [Dear ImGui](https://github.com/ocornut/imgui),
тоже под MIT. Игра, эмулятор и названия из игровых текстов принадлежат их владельцам; атрибуции указаны в
[NOTICE.md](ru/NOTICE.md).
