<!-- idiomas -->
<p align="right">
<a href="../../../.github/CONTRIBUTING.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/CONTRIBUTING.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/CONTRIBUTING.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="CONTRIBUTING.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/CONTRIBUTING.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Как внести вклад

## Прежде чем что-то менять

Прочитайте [AGENTS.md](AGENTS.md): там собраны правила репозитория, которые действуют и для людей, и для
ИИ-агентов. Три самых важных:

1. **Никаких личных данных и секретов** в репозитории. Имя человека, имя пользователя компьютера, путь
   внутри папки пользователя, адрес электронной почты, пароль, токен.
2. **Непроверенное не считается готовым.** Скажите, что было проверено, а что нет.
3. **Консоль не изменяет ни одного файла игры.** Установщики работают с набором так: сначала пробный
   запуск, затем резервная копия, а удаление возвращает то, что было.

## Цикл одного изменения

```
1. измените код
2. powershell -File dll\testes\rodar_teste.ps1                   если затронута DLL
   powershell -File instalador\testes\testar_instalador.ps1      если затронут установщик
   python servidor\testes\teste_instalador.py                    если затронуты команды
   python servidor\testes\teste_ponte.py                         если затронут мост
3. python ferramentas\conferir.py                                всегда
4. обновите документацию на пяти языках и CHANGELOG.md
5. python ferramentas\idiomas.py                                 если затронута документация
6. коммит
```

Если изменение меняет то, что видит пользователь, заново сделайте снимки тестовым сценарием внутри игры
([TESTES.md](TESTES.md)) и замените те, что лежат в `docs/imagens`.

Документация существует на пяти языках: оригиналы на португальском и переводы в `docs/idiomas/`. Изменение
документа вносится во все пять в одном коммите, а `python ferramentas\idiomas.py` проверяет, что ни один
не отстал.

## Стиль текста

- Бразильский португальский с диакритикой в коде (комментарии, имена, сообщения) и в исходной
  документации.
- Без длинного и среднего тире. Используйте запятую, скобки или двоеточие.
- Короткие фразы. Пишите, что делает вещь и зачем, а не как вы к этому пришли.
- Файлы `.bat` остаются в ASCII: выбирайте слова без диакритики.
- В тексте, который уходит в чат игры, не должно быть апострофа и кавычек, и он не длиннее 110 символов.

## Коммиты

Один коммит на одно изменение, заголовок в виде `[категория] описание`, на португальском:

| Категория | Для чего |
|---|---|
| `feat` | новая возможность |
| `fix` | исправление ошибки |
| `docs` | документация |
| `test` | тесты |
| `infra` | сборка, упаковка, установщики и инструменты |
| `refactor` | переработка без изменения поведения |
| `security` | безопасность |
| `chore` | обслуживание, которое не подходит под остальное |

Это те же категории, что и в основном репозитории WarOne.

Заголовок говорит, что изменилось. Тело, если оно есть, говорит почему: неочевидная причина, путь, который
не сработал, что было измерено. Без подписи инструмента.

```
[fix] A seta do mouse aparece com a tela abaixo de 1000 pontos de altura

O tamanho da seta desenhada pelo console acompanha a escala da interface, e
a biblioteca arredonda esse tamanho para baixo. Com a escala menor que 1 ele
virava zero: a seta era desenhada, mas com tamanho nenhum.
```

## Версия

Версия записана в `dll/src/versao.h`. Закрывая версию, исправьте там две строки, закройте её раздел в
`CHANGELOG.md`, запустите все тесты и соберите пакет командой `ferramentas\empacotar.ps1`.
