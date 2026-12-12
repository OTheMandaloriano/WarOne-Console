<!-- idiomas -->
<p align="right">
<a href="../../../servidor/README.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../en/SERVIDOR.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/SERVIDOR.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="SERVIDOR.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/SERVIDOR.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# servidor

Команды администратора: то, что устанавливается в эмулятор и в выделенный сервер.

| Папка или файл | Что это |
|---|---|
| `instalar_ponte.py` | Устанавливает и удаляет в наборе, указанном через `--kit` или `WARONE_LEGACY_KIT` |
| `emulador/scripts/` | Новые файлы эмулятора: справка (`admin_ajuda.js`), португальские названия (`admin_nomes.js` и `admin_nomes.json`) и сторона эмулятора в мосте (`admin_ponte.js`) |
| `jogo/Scripts/admin_ponte.lua` | Скрипт, который работает внутри выделенного сервера и выполняет `pausar` и `soltar` |
| `dados/` | Предметы, достижения и предложения магазина в том виде, в каком их знает эмулятор, выгруженные из набора |
| `ferramentas/` | Создают списки и руководства, перезапускают серверы |
| `testes/` | Сухие тесты, без игры и без сервера |

## Использование

```
python instalar_ponte.py --kit "<набор>"             пробная установка
python instalar_ponte.py --kit "<набор>" --aplicar установка с обратимой копией
python instalar_ponte.py --kit "<набор>" --remover --aplicar отменяет установку
Задайте `WARONE_LEGACY_KIT`, чтобы не повторять `--kit`.
```

После установки или удаления перезапустите Masterservers и выделенные серверы:

```
powershell -File ferramentas\reiniciar_masterservers.ps1 -Kit "<kit>" -Aplicar
powershell -File ferramentas\reiniciar_servidores_de_partida.ps1 -Aplicar
```

Пошаговая инструкция находится в [INSTALACAO.md](INSTALACAO.md), команды в [COMANDOS.md](COMANDOS.md), а
устройство моста в [ARQUITETURA.md](ARQUITETURA.md).

## Как заново создать списки

После изменения предметов или магазина в наборе:

```
node ferramentas\exportar_dados_do_kit.js
python ferramentas\gerar_lista_de_itens.py
```

Первый шаг только читает набор и записывает в `dados`. Второй собирает `admin_nomes.json`, файл
`dados.txt` для DLL и руководства `ITENS.md`, `itens.csv` и `WARBOX.md` в `docs/`. Тексты игры берутся из
папки, указанной в `--textos`.

## Как добавить команду для матча

1. `emulador/scripts/admin_ponte.js`, таблица `COMANDOS`: имя команды и строки консоли.
2. `jogo/Scripts/admin_ponte.lua`, таблица `PERMITIDAS`: переменная должна быть там, иначе строка
   отклоняется.
3. `emulador/scripts/admin_ajuda.js`: описание и примеры на португальском.
4. `instalar_ponte.py`, в `CMD_CASE_NOVO`: ветка `case` для новой команды.
5. `dll/src/motor.cpp`, в `COMANDOS_DE_ADMINISTRADOR`: чтобы консоль принимала имя без `/remote`.

Чат игры не раскодирует апостроф и кавычки: ни в одном тексте, который уходит в чат, этих знаков быть не
должно, и ни одна строка не длиннее 110 символов. Тесты это проверяют.
