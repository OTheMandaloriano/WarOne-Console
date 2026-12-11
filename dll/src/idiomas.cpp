// Os textos da interface nos cinco idiomas: português (o original), inglês, espanhol, russo e chinês.
//
// O código escreve cada texto em português e pede a tradução por T("texto em português"). Texto que não está na
// tabela aparece em português: é o caso de um rótulo que a equipe escreveu no painel.txt. Os nomes dos comandos
// (pausar, soltar, giveitem), os nomes dos itens e as respostas do servidor não são traduzidos.
//
// Regras para mexer na tabela: a coluna do português é a chave e tem de ser igual, letra por letra, ao texto
// usado no código; os marcadores (%s, %d) ficam na mesma ordem em todas as colunas; sem travessão.
#include "comum.h"

#include <cstring>
#include <map>

int g_idioma = IDIOMA_PT;

static const char* const NOMES[IDIOMAS] = { "Português", "English", "Español", "Русский", "中文" };
static const char* const CODIGOS[IDIOMAS] = { "pt", "en", "es", "ru", "zh" };

struct Texto {
    const char* pt;
    const char* en;
    const char* es;
    const char* ru;
    const char* zh;
};

static const Texto TEXTOS[] = {
    // ---- abas, título e avisos
    { "Console", "Console", "Consola", "Консоль", "控制台" },
    { "Painel", "Panel", "Panel", "Панель", "面板" },
    { "Cheats", "Cheats", "Trucos", "Читы", "Читы" },
    { "Variáveis", "Variables", "Variables", "Переменные", "变量" },
    { "Ação", "Action", "Acción", "Действие", "操作" },
    { "Árvore do console", "Console tree", "Árbol de la consola", "Дерево консоли", "控制台命令树" },
    { "Ajuda", "Help", "Ayuda", "Справка", "帮助" },
    { "Idioma", "Language", "Idioma", "Язык", "语言" },
    { "Aperte %s para abrir", "Press %s to open", "Pulsa %s para abrir", "Нажмите %s, чтобы открыть", "按 %s 打开" },
    { "aspas", "the quote key", "comillas", "клавишу кавычки", "引号键" },
    { " ou ", " or ", " o ", " или ", " 或 " },
    { "tecla %d", "key %d", "tecla %d", "клавишу %d", "按键 %d" },
    { "Não reconheci este jogo. O console serve ao cliente 1.11700.452.21500.",
      "I did not recognize this game. The console is for client 1.11700.452.21500.",
      "No reconocí este juego. La consola sirve para el cliente 1.11700.452.21500.",
      "Игра не распознана. Консоль рассчитана на клиент 1.11700.452.21500.",
      "无法识别这个游戏。控制台适用于 1.11700.452.21500 客户端。" },
    { "Não reconheci este jogo. O console serve ao cliente DEV20 1.22400.5519.45100.",
      "I did not recognize this game. The console targets DEV20 client 1.22400.5519.45100.",
      "No reconocí este juego. La consola sirve para el cliente DEV20 1.22400.5519.45100.",
      "Игра не распознана. Консоль рассчитана на клиент DEV20 1.22400.5519.45100.",
      "无法识别这个游戏。控制台面向 DEV20 客户端 1.22400.5519.45100。" },

    // ---- aba Console
    { "Digite o nome de uma variável para ver o valor, ou nome e valor para mudar. Exemplo: cl_fov 80",
      "Type the name of a variable to see its value, or name and value to change it. Example: cl_fov 80",
      "Escribe el nombre de una variable para ver su valor, o nombre y valor para cambiarla. Ejemplo: cl_fov 80",
      "Введите имя переменной, чтобы увидеть значение, или имя и значение, чтобы изменить. Пример: cl_fov 80",
      "输入变量名查看它的值，或输入变量名和值来修改。示例：cl_fov 80" },
    { "Comandos administrativos vão ao servidor. ?help e ?hack mostram ajuda local, sem abrir a console nativa.",
      "Admin commands go to the server. ?help and ?hack show local help without opening the native console.",
      "Los comandos de administrador van al servidor. ?help y ?hack muestran ayuda local sin abrir la consola nativa.",
      "Команды администратора отправляются на сервер. ?help и ?hack показывают локальную справку без открытия нативной консоли.",
      "管理员命令发送到服务器。?help 和 ?hack 在 WarOne 中显示本地帮助，不打开原生控制台。" },
    { "Tab completa o nome. Seta para cima repete o que já foi digitado. Esc ou %s fecha.",
      "Tab completes the name. The up arrow repeats what was typed before. Esc or %s closes.",
      "Tab completa el nombre. La flecha arriba repite lo ya escrito. Esc o %s cierra.",
      "Tab дополняет имя. Стрелка вверх повторяет введённое раньше. Esc или %s закрывает.",
      "Tab 补全名称。上方向键重复之前输入的内容。Esc 或 %s 关闭。" },
    { "Ajuda local do Console WarOne", "WarOne Console local help", "Ayuda local de la consola WarOne", "Локальная справка консоли WarOne", "WarOne 控制台本地帮助" },
    { "Digite ?texto para pesquisar nomes de CVars e comandos nativos do IConsole.",
      "Type ?text to search native CVar and command names in IConsole.",
      "Escribe ?texto para buscar nombres de CVar y comandos nativos en IConsole.",
      "Введите ?текст, чтобы найти имена CVar и нативных команд в IConsole.",
      "输入 ?文本可搜索 IConsole 中的原生 CVar 和命令名称。" },
    { "Digite nome ? para pedir a ajuda nativa desse CVar ou comando.",
      "Type name ? to request native help for that CVar or command.",
      "Escribe nombre ? para pedir la ayuda nativa de esa CVar o comando.",
      "Введите имя ?, чтобы запросить справку движка для CVar или команды.",
      "输入名称 ? 可查看该 CVar 或命令的原生帮助。" },
    { "A aba Variáveis lista todas as CVars; Árvore do console lista os nomes registrados.",
      "Variables lists all CVars; Console tree lists registered names.",
      "Variables muestra todas las CVars; Árbol del console muestra los nombres registrados.",
      "На вкладке Variables показаны все CVar, а в дереве консоли зарегистрированные имена.",
      "“变量”页列出全部 CVar；控制台树列出已注册名称。" },
    { "A aba Cheats reúne ações conhecidas e CVars marcadas CHEAT.",
      "The Cheats tab groups known actions and CVars marked CHEAT.",
      "La pestaña Cheats reúne acciones conocidas y CVars marcadas CHEAT.",
      "Вкладка Cheats объединяет известные действия и CVar с флагом CHEAT.",
      "Cheats 页汇总已知操作和带 CHEAT 标记的 CVar。" },
    { "Variáveis > Árvore do console pesquisa todos os nomes registrados no IConsole.",
      "Variables > Console tree searches all names registered in IConsole.",
      "Variables > Árbol de la consola busca todos los nombres registrados en IConsole.",
      "Variables > Дерево консоли позволяет искать имена из IConsole.",
      "变量 > 控制台树可搜索 IConsole 中注册的名称。" },
    { "Comandos administrativos do servidor: /remote help.",
      "Server admin commands: /remote help.",
      "Comandos de administrador del servidor: /remote help.",
      "Команды администратора сервера: /remote help.",
      "服务器管理员命令：/remote help。" },
    { "Digite o nome de uma variável para ver o valor, nome e valor para mudar, ou ?texto para pesquisar nativos.",
      "Type a variable name to read it, a name and value to change it, or ?text to search native names.",
      "Escribe el nombre de una variable para ver su valor, nombre y valor para cambiarla, o ?texto para buscar nombres nativos.",
      "Введите имя переменной, чтобы узнать значение, имя и значение для изменения или ?текст для поиска нативных имён.",
      "输入变量名查看值，输入名称和值进行修改，或输入 ?文本搜索原生名称。" },
    { "Ajuda nativa", "Native help", "Ayuda nativa", "Справка движка", "原生帮助" },
    { "A IConsole não retornou texto para este comando.", "IConsole returned no text for this command.",
      "IConsole no devolvió texto para este comando.", "IConsole не вернул текст для этой команды.",
      "IConsole 未为此命令返回文本。" },
    { "Executar no WarOne", "Run through WarOne", "Ejecutar en WarOne", "Выполнить через WarOne", "通过 WarOne 执行" },
    { "CVar, comando nativo, ?texto ou comando de administrador", "CVar, native command, ?text, or admin command",
      "CVar, comando nativo, ?texto o comando de administrador", "CVar, нативная команда, ?текст или команда администратора",
      "CVar、原生命令、?文本或管理员命令" },
    { "Pesquisa nativa do WarOne", "WarOne native search", "Búsqueda nativa de WarOne", "Поиск нативных команд WarOne", "WarOne 原生命令搜索" },
    { "Uso: ?texto. Exemplo: ?hack, ?help ou ?camera.", "Usage: ?text. Examples: ?hack, ?help, or ?camera.",
      "Uso: ?texto. Ejemplos: ?hack, ?help o ?camera.", "Использование: ?текст. Примеры: ?hack, ?help или ?camera.",
      "用法：?文本。例如：?hack、?help 或 ?camera。" },
    { "A aba Variáveis e a Árvore do console contêm a lista completa desta sessão.",
      "Variables and Console tree contain the full list for this session.",
      "Variables y Árbol del console contienen la lista completa de esta sesión.",
      "Полный список этой сессии находится на вкладках Variables и Console tree.",
      "“变量”和“控制台树”包含本会话的完整列表。" },
    { "Para a ajuda do WarOne, digite warone help.", "For WarOne help, type warone help.",
      "Para ver la ayuda de WarOne, escribe warone help.", "Чтобы открыть справку WarOne, введите warone help.",
      "输入 warone help 查看 WarOne 帮助。" },
    { "Resultados nativos do IConsole; os nomes sem dica não têm efeito presumido:",
      "Native IConsole results; names without a hint have no assumed effect:",
      "Resultados nativos de IConsole; no se atribuye un efecto a los nombres sin descripción:",
      "Результаты IConsole; для имён без описания эффект не предполагается:",
      "IConsole 原生结果；没有提示的名称不推测其效果：" },
    { "Nenhum CVar ou comando contém esse texto nesta sessão.", "No CVar or command contains that text in this session.",
      "Ninguna CVar o comando contiene ese texto en esta sesión.", "В этой сессии нет CVar или команды с таким текстом.",
      "本会话没有名称包含该文本的 CVar 或命令。" },
    { "Mostrei %d de %d resultados; a Árvore do console mantém a lista completa.",
      "Showing %d of %d results; Console tree keeps the complete list.",
      "Mostré %d de %d resultados; Árbol del console conserva la lista completa.",
      "Показано %d из %d результатов; полный список доступен в Console tree.",
      "显示 %d/%d 项；完整列表可在控制台树中查看。" },
    { "%d resultado(s). Use a Árvore do console para selecionar e executar comandos nativos.",
      "%d result(s). Use Console tree to select and run native commands.",
      "%d resultado(s). Usa Árbol del console para seleccionar y ejecutar comandos nativos.",
      "%d результат(а). Выберите и запустите нативную команду в Console tree.",
      "%d 项结果。请在控制台树中选择并运行原生命令。" },
    { "Comando nativo executado pela IConsole do WarOne.", "Native command executed through WarOne's IConsole.",
      "Comando nativo ejecutado por IConsole de WarOne.", "Нативная команда выполнена через IConsole WarOne.",
      "原生命令已通过 WarOne IConsole 执行。" },
    { "A saída textual do motor ainda não é capturada nesta build.", "This build does not capture the engine's text output yet.",
      "Esta compilación todavía no captura la salida de texto del motor.", "Эта сборка пока не перехватывает текстовый вывод движка.",
      "此版本尚未捕获引擎文本输出。" },
    { "CVar processada pela IConsole do WarOne; não consegui reler o valor.",
      "CVar processed through WarOne's IConsole; its value could not be read back.",
      "CVar procesada por IConsole de WarOne; no se pudo volver a leer el valor.",
      "CVar обработана через IConsole WarOne; не удалось повторно прочитать значение.",
      "CVar 已通过 WarOne IConsole 处理；无法重新读取其值。" },
    { "Digite ?texto para pesquisar qualquer CVar ou comando nativo pelo nome. Exemplo: ?hack. A lista fica dentro do WarOne.",
      "Type ?text to search any native CVar or command by name. Example: ?hack. Results stay inside WarOne.",
      "Escribe ?texto para buscar cualquier CVar o comando nativo por nombre. Ejemplo: ?hack. Los resultados aparecen en WarOne.",
      "Введите ?текст для поиска CVar или нативной команды по имени. Например: ?hack. Результаты остаются в WarOne.",
      "输入 ?文本可按名称搜索原生 CVar 或命令，例如 ?hack。结果显示在 WarOne 内。" },
    { "Digite warone help para esta ajuda. As linhas começadas por /remote continuam indo para o servidor.",
      "Type warone help for this guide. Lines beginning with /remote still go to the server.",
      "Escribe warone help para ver esta ayuda. Las líneas que comienzan con /remote siguen enviándose al servidor.",
      "Введите warone help, чтобы открыть эту справку. Строки с /remote по-прежнему отправляются серверу.",
      "输入 warone help 查看此帮助。以 /remote 开头的命令仍发送到服务器。" },
    { "Nomes nativos relacionados a hack/cheat, sem descrição presumida:",
      "Native names related to hack/cheat, with no assumed description:",
      "Nombres nativos relacionados con hack/cheat, sin atribuirles una descripción:",
      "Нативные имена, связанные с hack/cheat; описание не предполагается:",
      "与 hack/cheat 相关的原生名称，不推测其用途：" },
    { "A lista do IConsole ainda não foi carregada.", "The IConsole list has not loaded yet.", "La lista de IConsole todavía no se ha cargado.", "Список IConsole ещё не загружен.", "IConsole 列表尚未加载。" },
    { "CVar %s = %s%s", "CVar %s = %s%s", "CVar %s = %s%s", "CVar %s = %s%s", "CVar %s = %s%s" },
    { "Comando %s", "Command %s", "Comando %s", "Команда %s", "命令 %s" },
    { "   (protegida pelo jogo)", "   (protected by the game)", "   (protegida por el juego)", "   (защищена игрой)", "（受游戏保护）" },
    { "Nenhum nome relacionado a hack/cheat foi encontrado no IConsole desta sessão.",
      "No hack/cheat-related names were found in this session's IConsole tree.",
      "No se encontraron nombres relacionados con hack/cheat en el árbol IConsole de esta sesión.",
      "В дереве IConsole этой сессии не найдены имена, связанные с hack/cheat.",
      "本会话的 IConsole 树中未找到与 hack/cheat 相关的名称。" },
    { "Use a aba Cheats para as descrições conhecidas; nomes sem descrição continuam sem efeito atribuído.",
      "Use the Cheats tab for known descriptions; names without descriptions remain unclassified.",
      "Usa la pestaña Cheats para ver descripciones conocidas; los nombres sin descripción siguen sin clasificar.",
      "Известные описания есть на вкладке Cheats; остальным именам эффект не приписывается.",
      "已知说明请查看 Cheats 页；没有说明的名称不会被擅自归类。" },
    { "Uso: procurar texto. Exemplo: procurar fov", "Usage: procurar text. Example: procurar fov", "Uso: procurar texto. Ejemplo: procurar fov",
      "Использование: procurar текст. Пример: procurar fov", "用法：procurar 文字。示例：procurar fov" },
    { "   (protegida)", "   (protected)", "   (protegida)", "   (защищена)", "   （受保护）" },
    { "Nenhuma variável do jogo tem %s no nome.", "No game variable has %s in its name.", "Ninguna variable del juego tiene %s en el nombre.",
      "Ни одна переменная игры не содержит %s в имени.", "没有名称中包含 %s 的游戏变量。" },
    { "%d variáveis têm %s no nome; mostrei 40. A aba Variáveis mostra todas.",
      "%d variables have %s in their name; I showed 40. The Variables tab shows all of them.",
      "%d variables tienen %s en el nombre; mostré 40. La pestaña Variables las muestra todas.",
      "%d переменных содержат %s в имени; показано 40. Все есть на вкладке «Переменные».",
      "有 %d 个变量的名称中包含 %s；只显示了 40 个。“变量”标签页会显示全部。" },
    { "Enviar", "Send", "Enviar", "Отправить", "发送" },
    { "Variável, comando do jogo ou comando de administrador", "Variable, game command or admin command",
      "Variable, comando del juego o comando de administrador", "Переменная, команда игры или команда администратора", "变量、游戏命令或管理员命令" },
    { "Protegida", "Protected", "Protegida", "Защищена", "受保护" },
    { "Comando de administrador", "Admin command", "Comando de administrador", "Команда администратора", "管理员命令" },
    { "Comando do jogo", "Game command", "Comando del juego", "Команда игры", "游戏命令" },

    // ---- listas de escolha
    { "Atualizar a lista", "Refresh the list", "Actualizar la lista", "Обновить список", "刷新列表" },
    { "Missões de agora, vindas do servidor", "Current missions, from the server", "Misiones actuales, enviadas por el servidor",
      "Текущие миссии, полученные с сервера", "来自服务器的当前任务" },
    { "Pedindo a lista ao servidor...", "Asking the server for the list...", "Pidiendo la lista al servidor...", "Запрашиваю список у сервера...", "正在向服务器请求列表..." },
    { "O servidor não mandou a lista. É preciso estar no saguão do jogo com a conta de administrador.",
      "The server did not send the list. You need to be in the game lobby with the admin account.",
      "El servidor no envió la lista. Hay que estar en la sala principal del juego con la cuenta de administrador.",
      "Сервер не прислал список. Нужно находиться в лобби игры под учётной записью администратора.",
      "服务器没有发来列表。需要用管理员账号处于游戏大厅中。" },
    { "Lista vazia: falta o arquivo dados.txt na pasta ConsoleWarOne. Reinstale o console.",
      "Empty list: the file dados.txt is missing from the ConsoleWarOne folder. Reinstall the console.",
      "Lista vacía: falta el archivo dados.txt en la carpeta ConsoleWarOne. Reinstala la consola.",
      "Список пуст: в папке ConsoleWarOne нет файла dados.txt. Переустановите консоль.",
      "列表为空：ConsoleWarOne 文件夹中缺少 dados.txt 文件。请重新安装控制台。" },
    { "Digite para procurar", "Type to search", "Escribe para buscar", "Введите текст для поиска", "输入文字进行搜索" },
    { "%d de %d", "%d of %d", "%d de %d", "%d из %d", "%d / %d" },

    // ---- painel: botões, confirmação e apoio
    { "Desconectar", "Disconnect", "Desconectar", "Отключить", "断开连接" },
    { "Banir", "Ban", "Bloquear", "Забанить", "封禁" },
    { "Trocar", "Switch", "Cambiar", "Переключить", "切换" },
    { "Trocar missão", "Change mission", "Cambiar misión", "Сменить миссию", "更换任务" },
    { "Ver prêmios", "See prizes", "Ver premios", "Показать призы", "查看奖品" },
    { "Ver contagem", "See count", "Ver conteo", "Показать счётчик", "查看计数" },
    { "Entregar", "Deliver", "Entregar", "Выдать", "发放" },
    { "Abrir caixa", "Open box", "Abrir caja", "Открыть коробку", "打开箱子" },
    { "Dar", "Give", "Dar", "Выдать", "给予" },
    { "Procurar", "Search", "Buscar", "Найти", "查找" },
    { "Aplicar", "Apply", "Aplicar", "Применить", "应用" },
    { "Cancelar", "Cancel", "Cancelar", "Отмена", "取消" },
    { "Banir %s por cerca de 10 anos? Não existe comando para desfazer.",
      "Ban %s for about 10 years? There is no command to undo it.",
      "¿Bloquear a %s por unos 10 años? No existe un comando para deshacerlo.",
      "Забанить %s примерно на 10 лет? Команды для отмены нет.",
      "封禁 %s 大约 10 年？没有撤销的命令。" },
    { "Isto vale para TODAS as contas do servidor. Enviar mesmo assim?",
      "This applies to ALL accounts on the server. Send anyway?",
      "Esto vale para TODAS las cuentas del servidor. ¿Enviar de todos modos?",
      "Это коснётся ВСЕХ учётных записей сервера. Всё равно отправить?",
      "这会作用于服务器上的所有账号。仍然发送吗？" },
    { "Banir %s", "Ban %s", "Bloquear a %s", "Забанить %s", "封禁 %s" },
    { "Enviar a todos", "Send to everyone", "Enviar a todos", "Отправить всем", "发送给所有人" },
    { "Prazo: 7d, 12h, 1m", "Term: 7d, 12h, 1m", "Plazo: 7d, 12h, 1m", "Срок: 7d, 12h, 1m", "期限：7d、12h、1m" },
    { "Quantidade", "Amount", "Cantidad", "Количество", "数量" },
    { "Vai enviar: %s", "Will send: %s", "Va a enviar: %s", "Будет отправлено: %s", "将要发送：%s" },
    { "Falta preencher: %s.", "Still missing: %s.", "Falta rellenar: %s.", "Осталось заполнить: %s.", "还需要填写：%s。" },
    { "o apelido (ou @online, ou @all)", "the nickname (or @online, or @all)", "el apodo (o @online, o @all)", "ник (или @online, или @all)", "昵称（或 @online、@all）" },
    { "o apelido", "the nickname", "el apodo", "ник игрока", "玩家昵称" },
    { "o item", "the item", "el objeto", "предмет", "物品" },
    { "a forma da entrega", "the delivery form", "la forma de entrega", "способ выдачи", "发放形式" },
    { "o prazo", "the term", "el plazo", "срок", "期限" },
    { "a quantidade", "the amount", "la cantidad", "количество", "数量" },
    { "Preencha os campos", "Fill in the fields", "Rellena los campos", "Заполните поля", "请填写各个字段" },
    { "O jogo não tem a variável %s", "The game has no variable %s", "El juego no tiene la variable %s", "В игре нет переменной %s", "游戏中没有变量 %s" },
    { "%s  (jogo não reconhecido)", "%s  (game not recognized)", "%s  (juego no reconocido)", "%s  (игра не распознана)", "%s  （无法识别游戏）" },
    { "Protegida pelo jogo", "Protected by the game", "Protegida por el juego", "Защищена игрой", "受游戏保护" },
    { "Ligado", "On", "Activado", "Включено", "开启" },
    { "Desligado", "Off", "Desactivado", "Выключено", "关闭" },
    { "Outro valor: %s", "Other value: %s", "Otro valor: %s", "Другое значение: %s", "其他值：%s" },
    { "Variável protegida (CHEAT): o jogo só deixa mudar em modo de desenvolvimento. Variável: %s",
      "Protected variable (CHEAT): the game only lets it change in development mode. Variable: %s",
      "Variable protegida (CHEAT): el juego solo deja cambiarla en modo de desarrollo. Variable: %s",
      "Защищённая переменная (CHEAT): игра позволяет менять её только в режиме разработки. Переменная: %s",
      "受保护的变量（CHEAT）：游戏只允许在开发模式下修改。变量：%s" },
    { "Variável do jogo: %s", "Game variable: %s", "Variable del juego: %s", "Переменная игры: %s", "游戏变量：%s" },
    { "EQUIPE", "TEAM", "EQUIPO", "КОМАНДА", "团队" },
    { "MEU JOGO", "MY GAME", "MI JUEGO", "МОЯ ИГРА", "我的游戏" },
    { "Recarregar", "Reload", "Recargar", "Перезагрузить", "重新加载" },
    { "Recarregar: lê de novo o painel.txt, os dados das listas e as variáveis do jogo. O arquivo fica em %s",
      "Reload: reads painel.txt, the list data and the game variables again. The file is at %s",
      "Recargar: vuelve a leer painel.txt, los datos de las listas y las variables del juego. El archivo está en %s",
      "Перезагрузить: заново читает painel.txt, данные списков и переменные игры. Файл находится в %s",
      "重新加载：重新读取 painel.txt、列表数据和游戏变量。文件位于 %s" },
    { "Não entendi a %s do painel.txt", "I did not understand %s of painel.txt", "No entendí la %s de painel.txt", "Не понял %s файла painel.txt", "无法理解 painel.txt 的%s" },

    // ---- aba Variáveis
    { "Inteiro", "Integer", "Entero", "Целое", "整数" },
    { "Número", "Number", "Número", "Число", "数字" },
    { "Texto", "Text", "Texto", "Текст", "文本" },
    { "Grupo", "Group", "Grupo", "Группа", "组" },
    { "Nome", "Name", "Nombre", "Имя", "名称" },
    { "Valor", "Value", "Valor", "Значение", "值" },
    { "Formato", "Format", "Formato", "Формат", "格式" },
    { "Proteção", "Restriction", "Restricción", "Ограничение", "限制" },
    { "Todas as classes", "All classes", "Todas las clases", "Все классы", "所有职业" },
    { "Todas as categorias", "All categories", "Todas las categorías", "Все категории", "所有类别" },
    { "Todos os slots", "All slots", "Todas las ranuras", "Все слоты", "所有插槽" },
    { "Fuzileiro", "Rifleman", "Fusilero", "Штурмовик", "步枪手" },
    { "Médico", "Medic", "Médico", "Медик", "医疗兵" },
    { "Engenheiro", "Engineer", "Ingeniero", "Инженер", "工程兵" },
    { "Sniper", "Sniper", "Francotirador", "Снайпер", "狙击手" },
    { "Código %c, nome não validado", "Code %c, label not verified", "Código %c, nombre sin validar", "Код %c, название не подтверждено", "代码 %c，名称未验证" },
    { "Códigos sem classe validada", "Class codes without verified labels", "Códigos de clase sin nombre validado", "Коды без подтверждённого названия класса", "类别代码名称尚未验证" },
    { "Classe não informada", "Class not specified", "Clase no especificada", "Класс не указан", "未指定职业" },
    { "Sem slot declarado", "No slot declared", "Sin ranura declarada", "Слот не указан", "未声明插槽" },
    { "Metadados do item", "Item metadata", "Metadatos del objeto", "Метаданные предмета", "物品元数据" },
    { "Compatibilidade", "Compatibility", "Compatibilidad", "Совместимость", "兼容性" },
    { "Com relação XML", "XML relationship found", "Relación XML encontrada", "Связь XML найдена", "已找到 XML 关系" },
    { "Sem relação conhecida", "No known relationship", "Sin relación conocida", "Связь не известна", "没有已知关系" },
    { "Filtrar por ID da arma base", "Filter by base weapon ID", "Filtrar por ID del arma base", "Фильтр по ID базового оружия", "按基础武器 ID 筛选" },
    { "Filtrar skin pela oferta de arma", "Filter skin by weapon offer", "Filtrar skin por oferta de arma", "Фильтр скина по предложению оружия", "按武器商品筛选外观" },
    { "Capacete", "Helmet", "Casco", "Шлем", "头盔" },
    { "Colete", "Vest", "Chaleco", "Жилет", "护甲背心" },
    { "Botas", "Boots", "Botas", "Ботинки", "靴子" },
    { "Luvas", "Gloves", "Guantes", "Перчатки", "手套" },
    { "Fuzil de assalto", "Assault rifle", "Rifle de asalto", "Штурмовая винтовка", "突击步枪" },
    { "Metralhadora", "Machine gun", "Ametralladora", "Пулемёт", "机枪" },
    { "Escopeta", "Shotgun", "Escopeta", "Дробовик", "霰弹枪" },
    { "Submetralhadora", "Submachine gun", "Subfusil", "Пистолет-пулемёт", "冲锋枪" },
    { "Fuzil de precisão", "Sniper rifle", "Rifle de precisión", "Снайперская винтовка", "狙击步枪" },
    { "Pistola", "Pistol", "Pistola", "Пистолет", "手枪" },
    { "Corpo a corpo", "Melee", "Cuerpo a cuerpo", "Ближний бой", "近战" },
    { "Granada e explosivo", "Grenade and explosive", "Granada y explosivo", "Гранаты и взрывчатка", "手雷与爆炸物" },
    { "Arma especial de missão", "Special mission weapon", "Arma especial de misión", "Специальное оружие миссии", "特殊任务武器" },
    { "Calçados", "Footwear", "Calzado", "Обувь", "靴子" },
    { "Traje", "Outfit", "Traje", "Костюм", "服装" },
    { "Pacote de munição", "Ammo pack", "Paquete de munición", "Пакет патронов", "弹药包" },
    { "Medkit", "Medkit", "Botiquín", "Медпакет", "医疗包" },
    { "Kit de colete", "Armor kit", "Kit de chaleco", "Комплект брони", "护甲套件" },
    { "Desfibrilador", "Defibrillator", "Desfibrilador", "Дефибриллятор", "除颤器" },
    { "Pacote", "Bundle", "Paquete", "Набор", "礼包" },
    { "Booster", "Booster", "Potenciador", "Бустер", "加成道具" },
    { "Contrato", "Contract", "Contrato", "Контракт", "合同" },
    { "Experiência e moedas", "Experience and currency", "Experiencia y monedas", "Опыт и валюта", "经验与货币" },
    { "Conquista liberada por item", "Achievement unlocked by item", "Logro desbloqueado por objeto", "Достижение, открываемое предметом", "物品解锁成就" },
    { "Chave de caixa", "Box key", "Llave de caja", "Ключ от коробки", "箱子钥匙" },
    { "Moeda de ressurreição", "Resurrection coin", "Moneda de resurrección", "Монета воскрешения", "复活币" },
    { "Acesso a missão", "Mission access", "Acceso a misión", "Доступ к миссии", "任务通行证" },
    { "Criação de clã", "Clan creation", "Creación de clan", "Создание клана", "创建战队" },
    { "Ficha de Warbox", "Warbox token", "Ficha de Warbox", "Жетон Warbox", "Warbox 代币" },
    { "Acessório de arma", "Weapon attachment", "Accesorio de arma", "Модуль оружия", "武器配件" },
    { "Rosto do personagem", "Character face", "Rostro del personaje", "Лицо персонажа", "角色面部" },
    { "Emblema", "Emblem", "Emblema", "Эмблема", "徽章" },
    { "Visual de arma", "Weapon skin", "Apariencia de arma", "Скин оружия", "武器皮肤" },
    { "Procurar pelo nome", "Search by name", "Buscar por nombre", "Поиск по имени", "按名称搜索" },
    { "Ocultar as marcadas CHEAT", "Hide CHEAT-flagged", "Ocultar las marcadas CHEAT", "Скрыть переменные с флагом CHEAT", "隐藏带 CHEAT 标记的变量" },
    { "CHEAT · Protegida", "CHEAT · Protected", "CHEAT · Protegida", "CHEAT · Защищена", "CHEAT · 受保护" },
    { "Sem flag CHEAT", "No CHEAT flag", "Sin flag CHEAT", "Без флага CHEAT", "无 CHEAT 标记" },
    { "Reler do jogo", "Read from the game again", "Volver a leer del juego", "Перечитать из игры", "从游戏重新读取" },
    { "%d de %d variáveis", "%d of %d variables", "%d de %d variables", "%d из %d переменных", "%d / %d 个变量" },
    { "Formato observado: %s; valor atual: %s", "Observed format: %s; current value: %s", "Formato observado: %s; valor actual: %s", "Наблюдаемый формат: %s; текущее значение: %s", "观察到的格式：%s；当前值：%s" },
    { "O formato é inferido do valor atual recebido; não é uma declaração de tipo do motor.", "The format is inferred from the current value; it is not a type declaration from the engine.", "El formato se infiere del valor actual recibido; no es una declaración de tipo del motor.", "Формат выведен из текущего значения; это не объявленный тип движка.", "格式根据当前值推断，并非引擎声明的类型。" },
    { "O Game marcou esta variável com a flag CHEAT; o WarOne não afirma que ela pode ser alterada.", "The Game marks this variable with the CHEAT flag; WarOne does not claim it can be changed.", "El Game marcó esta variable con la flag CHEAT; WarOne no afirma que se pueda cambiar.", "Game пометил переменную флагом CHEAT; WarOne не утверждает, что её можно менять.", "Game 将此变量标记为 CHEAT；WarOne 不会声称它可以修改。" },
    { "Isto descreve apenas a flag CHEAT. O jogo ainda pode recusar a alteração por outra regra.", "This only describes the CHEAT flag. The game may still reject a change for another rule.", "Esto solo describe la flag CHEAT. El juego aún puede rechazar el cambio por otra regla.", "Это только описание флага CHEAT. Игра может отклонить изменение по другой причине.", "这里只说明 CHEAT 标记。游戏仍可能因其他规则拒绝修改。" },
    { "Valor novo", "New value", "Valor nuevo", "Новое значение", "新值" },
    { "Variável protegida (CHEAT): o jogo só deixa mudar em modo de desenvolvimento.",
      "Protected variable (CHEAT): the game only lets it change in development mode.",
      "Variable protegida (CHEAT): el juego solo deja cambiarla en modo de desarrollo.",
      "Защищённая переменная (CHEAT): игра позволяет менять её только в режиме разработки.",
      "受保护的变量（CHEAT）：游戏只允许在开发模式下修改。" },
    { "O resultado aparece na aba Console.", "The result shows in the Console tab.", "El resultado aparece en la pestaña Consola.",
      "Результат виден на вкладке «Консоль».", "结果显示在“控制台”标签页中。" },

    // ---- aba Ajuda
    { "Abrir e fechar", "Opening and closing", "Abrir y cerrar", "Открытие и закрытие", "打开和关闭" },
    { "Para abrir e fechar: %s (aspas é a tecla embaixo do Esc). Esc também fecha. Com o console aberto, Shift mais a tecla das aspas escreve as aspas em vez de fechar. O WarOne consome mensagens de janela e WM_INPUT; leituras diretas por GetAsyncKeyState ou DirectInput ainda podem chegar ao jogo.",
      "To open and close: %s (the quote key is the one below Esc). Esc also closes. With the console open, Shift plus the quote key types the quote instead of closing. WarOne consumes window messages and WM_INPUT; direct GetAsyncKeyState or DirectInput polling may still reach the game.",
      "Para abrir y cerrar: %s (comillas es la tecla debajo de Esc). Esc también cierra. Con la consola abierta, Shift más la tecla de comillas escribe las comillas en vez de cerrar. WarOne consume mensajes de ventana y WM_INPUT; la lectura directa con GetAsyncKeyState o DirectInput aún puede llegar al juego.",
      "Чтобы открыть и закрыть: %s (клавиша кавычки находится под Esc). Esc тоже закрывает. При открытой консоли Shift вместе с клавишей кавычки вводит кавычку, а не закрывает. WarOne перехватывает оконные сообщения и WM_INPUT; прямой опрос через GetAsyncKeyState или DirectInput всё ещё может передать ввод игре.",
      "打开和关闭：%s（引号键是 Esc 下方的按键）。Esc 也可以关闭。控制台打开时，Shift 加引号键会输入引号，而不是关闭。WarOne 会拦截窗口消息和 WM_INPUT；游戏仍可能通过 GetAsyncKeyState 或 DirectInput 直接读取输入。" },
    { "A seta do mouse: no saguão é a do próprio Windows. Dentro da partida, onde o jogo esconde a seta para o mouse girar a câmera, o console desenha a dele. Para usar sempre a do console, escreva seta_do_mouse = console no arquivo config.txt da pasta ConsoleWarOne.",
      "The mouse pointer: in the lobby it is the Windows one. Inside a match, where the game hides the pointer so the mouse turns the camera, the console draws its own. To always use the console pointer, write seta_do_mouse = console in the config.txt file of the ConsoleWarOne folder.",
      "El puntero del ratón: en la sala principal es el de Windows. Dentro de la partida, donde el juego esconde el puntero para que el ratón gire la cámara, la consola dibuja el suyo. Para usar siempre el de la consola, escribe seta_do_mouse = console en el archivo config.txt de la carpeta ConsoleWarOne.",
      "Указатель мыши: в лобби это указатель Windows. В матче, где игра скрывает указатель, чтобы мышь вращала камеру, консоль рисует свой. Чтобы всегда использовать указатель консоли, напишите seta_do_mouse = console в файле config.txt из папки ConsoleWarOne.",
      "鼠标指针：在大厅中使用 Windows 的指针。在对局中，游戏会隐藏指针以便用鼠标转动视角，这时控制台会绘制自己的指针。如果想始终使用控制台的指针，请在 ConsoleWarOne 文件夹的 config.txt 中写入 seta_do_mouse = console。" },
    { "Aba Console", "Console tab", "Pestaña Consola", "Вкладка «Консоль»", "“控制台”标签页" },
    { "Nome de uma variável mostra o valor. Exemplo: cl_fov", "A variable name shows its value. Example: cl_fov",
      "El nombre de una variable muestra su valor. Ejemplo: cl_fov", "Имя переменной показывает её значение. Пример: cl_fov", "输入变量名会显示它的值。示例：cl_fov" },
    { "Nome e valor muda a variável. Exemplo: cl_fov 80", "Name and value changes the variable. Example: cl_fov 80",
      "Nombre y valor cambia la variable. Ejemplo: cl_fov 80", "Имя и значение меняют переменную. Пример: cl_fov 80", "输入变量名和值会修改变量。示例：cl_fov 80" },
    { "Tab completa o nome. Seta para cima e para baixo repetem o que já foi digitado.",
      "Tab completes the name. The up and down arrows repeat what was typed before.",
      "Tab completa el nombre. Las flechas arriba y abajo repiten lo ya escrito.",
      "Tab дополняет имя. Стрелки вверх и вниз повторяют введённое раньше.",
      "Tab 补全名称。上、下方向键重复之前输入的内容。" },
    { "procurar texto lista as variáveis que têm o texto no nome. limpar apaga a tela. fechar fecha o console.",
      "procurar text lists the variables with that text in the name. limpar clears the screen. fechar closes the console.",
      "procurar texto lista las variables que tienen ese texto en el nombre. limpar borra la pantalla. fechar cierra la consola.",
      "procurar текст выводит переменные с этим текстом в имени. limpar очищает экран. fechar закрывает консоль.",
      "procurar 文字：列出名称中包含该文字的变量。limpar：清空屏幕。fechar：关闭控制台。" },
    { "Variável protegida o jogo não deixa mudar: o console avisa e o valor fica como estava.",
      "The game does not let a protected variable change: the console says so and the value stays as it was.",
      "El juego no deja cambiar una variable protegida: la consola avisa y el valor queda como estaba.",
      "Защищённую переменную игра менять не даёт: консоль сообщает об этом, а значение остаётся прежним.",
      "受保护的变量游戏不允许修改：控制台会给出提示，变量值保持不变。" },
    { "Comandos de administrador", "Admin commands", "Comandos de administrador", "Команды администратора", "管理员命令" },
    { "Vão para o servidor pelo mesmo caminho do chat, e a resposta aparece aqui e no chat. Pode escrever só o nome (pausar) ou do jeito do chat (/remote pausar). Só as contas de administrador podem usar: em outra conta o servidor desconecta quem tentar.",
      "They go to the server the same way chat does, and the reply shows here and in chat. You can type just the name (pausar) or the chat form (/remote pausar). Only admin accounts can use them: on any other account the server disconnects whoever tries.",
      "Van al servidor por el mismo camino del chat, y la respuesta aparece aquí y en el chat. Puedes escribir solo el nombre (pausar) o al modo del chat (/remote pausar). Solo las cuentas de administrador pueden usarlos: en otra cuenta el servidor desconecta a quien lo intente.",
      "Они уходят на сервер тем же путём, что и чат, а ответ виден здесь и в чате. Можно писать только имя (pausar) или как в чате (/remote pausar). Пользоваться ими могут только учётные записи администраторов: любую другую сервер отключает.",
      "它们走与聊天相同的通道发往服务器，回复会显示在这里和聊天中。可以只写名称（pausar），也可以按聊天的写法（/remote pausar）。只有管理员账号可以使用：其他账号一旦尝试就会被服务器断开。" },
    { "ajuda lista todos; ajuda nome explica um e mostra exemplos.", "ajuda lists them all; ajuda name explains one and shows examples.",
      "ajuda los lista todos; ajuda nombre explica uno y muestra ejemplos.", "ajuda выводит все команды; ajuda имя объясняет одну и даёт примеры.",
      "ajuda：列出全部命令；ajuda 名称：解释其中一条并给出示例。" },
    { "pausar e soltar: param e soltam os inimigos da partida da sua sala.", "pausar and soltar: stop and release the enemies in your room's match.",
      "pausar y soltar: detienen y sueltan a los enemigos de la partida de tu sala.", "pausar и soltar: останавливают и отпускают противников в матче вашей комнаты.",
      "pausar 和 soltar：让你所在房间对局中的敌人停下和恢复行动。" },
    { "item texto: procura um item pelo nome. giveitem apelido item tipo valor: entrega.",
      "item text: finds an item by name. giveitem nickname item type value: delivers it.",
      "item texto: busca un objeto por nombre. giveitem apodo objeto tipo valor: lo entrega.",
      "item текст: ищет предмет по названию. giveitem ник предмет тип значение: выдаёт его.",
      "item 文字：按名称查找物品。giveitem 昵称 物品 类型 值：发放物品。" },
    { "premios caixa: os prêmios de uma caixa e a chance de cada um. caixas apelido: a contagem da garantia.",
      "premios box: the prizes of a box and the chance of each one. caixas nickname: the guarantee count.",
      "premios caja: los premios de una caja y la probabilidad de cada uno. caixas apodo: el conteo de la garantía.",
      "premios коробка: призы коробки и шанс каждого. caixas ник: счётчик гарантии.",
      "premios 箱子：某种箱子的奖品以及每件奖品的概率。caixas 昵称：保底计数。" },
    { "Aba Painel", "Panel tab", "Pestaña Panel", "Вкладка «Панель»", "“面板”标签页" },
    { "Botões, caixas de marcar, barras e listas prontos para usar. Missão, arma, equipamento, caixa e conquista se escolhem numa lista com busca, pelo nome: só o apelido do jogador e os valores (quantidade, prazo) são digitados. Os controles vêm do arquivo abaixo, que você pode editar no Bloco de Notas: as instruções estão no começo dele. Depois de salvar, aperte Recarregar na aba Painel.",
      "Buttons, checkboxes, sliders and lists ready to use. Mission, weapon, gear, box and achievement are picked from a searchable list, by name: only the player's nickname and the values (amount, term) are typed. The controls come from the file below, which you can edit in Notepad: the instructions are at the top of it. After saving, press Reload in the Panel tab.",
      "Botones, casillas, barras y listas listos para usar. Misión, arma, equipo, caja y logro se eligen en una lista con búsqueda, por nombre: solo se escriben el apodo del jugador y los valores (cantidad, plazo). Los controles vienen del archivo de abajo, que puedes editar con el Bloc de notas: las instrucciones están al principio. Después de guardar, pulsa Recargar en la pestaña Panel.",
      "Кнопки, флажки, ползунки и списки, готовые к работе. Миссия, оружие, снаряжение, коробка и достижение выбираются по названию в списке с поиском: набирать нужно только ник игрока и значения (количество, срок). Элементы берутся из файла ниже, который можно править в Блокноте: инструкция находится в его начале. После сохранения нажмите «Перезагрузить» на вкладке «Панель».",
      "按钮、复选框、滑块和列表都可以直接使用。任务、武器、装备、箱子和成就都在带搜索的列表中按名称选择：只需要输入玩家昵称和数值（数量、期限）。控件来自下面这个文件，可以用记事本编辑：说明写在文件开头。保存之后，在“面板”标签页中点击“重新加载”。" },
    { "Com o arquivo imagens.bin na pasta ConsoleWarOne, a lista mostra a imagem do item, da caixa ou da conquista quando o mouse passa pela linha.",
      "With the imagens.bin file in the ConsoleWarOne folder, the list shows the picture of the item, box or achievement when the mouse is over its line.",
      "Con el archivo imagens.bin en la carpeta ConsoleWarOne, la lista muestra la imagen del objeto, de la caja o del logro cuando el ratón pasa por la línea.",
      "Если в папке ConsoleWarOne лежит файл imagens.bin, список показывает изображение предмета, коробки или достижения, когда на строку наведена мышь.",
      "ConsoleWarOne 文件夹中有 imagens.bin 文件时，鼠标移到列表的某一行上，就会显示该物品、箱子或成就的图片。" },
    { "%d imagens prontas para as listas do painel", "%d pictures ready for the panel lists", "%d imágenes listas para las listas del panel",
      "Изображений для списков панели: %d", "面板列表可用的图片：%d 张" },
    { "abre com", "opens with", "se abre con", "открывается клавишей", "打开方式：按" },
    { "Limpar", "Clear", "Limpiar", "Очистить", "清空" },
    { "Apaga as linhas do console. O que você digitou antes continua na seta para cima.", "Erases the console lines. What you typed before is still on the up arrow.", "Borra las líneas de la consola. Lo que escribiste antes sigue en la flecha hacia arriba.", "Стирает строки консоли. То, что вы вводили раньше, остаётся по стрелке вверх.", "清除控制台中的所有行。之前输入的内容仍可用上箭头找回。" },
    { "Vale para a sala em que você está", "Applies to the room you are in", "Vale para la sala en la que estás", "Действует для комнаты, в которой вы находитесь", "对你所在的房间生效" },
    { "O item chega em até 10 segundos", "The item arrives within 10 seconds", "El objeto llega en hasta 10 segundos", "Предмет приходит в течение 10 секунд", "物品最多 10 秒到达" },
    { "Mexe na conta de outra pessoa", "Acts on someone else's account", "Actúa sobre la cuenta de otra persona", "Действует на чужую учётную запись", "会影响其他人的账号" },
    { "Nenhum controle corresponde à busca.", "No controls match this search.", "Ningún control coincide con esta búsqueda.", "Нет элементов, соответствующих запросу.", "没有匹配此搜索的控件。" },
    { "Nenhum nome corresponde à busca.", "No names match this search.", "Ningún nombre coincide con esta búsqueda.", "Нет имён, соответствующих запросу.", "没有匹配此搜索的名称。" },
    { "Aguardando a lista da árvore IConsole.", "Waiting for the IConsole tree list.", "Esperando la lista del árbol IConsole.", "Ожидается список дерева IConsole.", "正在等待 IConsole 树列表。" },
    { "Aguardando a lista de variáveis do jogo.", "Waiting for the game's variable list.", "Esperando la lista de variables del juego.", "Ожидается список переменных игры.", "正在等待游戏变量列表。" },
    { "Atalhos relatados e CVars com flag CHEAT nesta sessão. O jogo ainda decide se aceita cada alteração.",
      "Reported shortcuts and CVars with the CHEAT flag in this session. The game still decides whether to accept each change.",
      "Atajos reportados y CVars con la marca CHEAT en esta sesión. El juego decide si acepta cada cambio.",
      "Заявленные команды и CVar с флагом CHEAT в этой сессии. Игра сама решает, принимать ли изменение.",
      "本会话中报告的快捷命令和带 CHEAT 标记的 CVar。游戏仍会决定是否接受更改。" },
    { "CVars protegidas pelo jogo", "CVars protected by the game", "CVars protegidas por el juego", "CVar, защищённые игрой", "受游戏保护的 CVar" },
    { "%d de %d CVars com flag CHEAT", "%d of %d CVars with the CHEAT flag", "%d de %d CVars con la marca CHEAT", "%d из %d CVar с флагом CHEAT", "%d / %d 个 CVar 带有 CHEAT 标记" },
    { "Nenhuma CVar protegida corresponde à busca.", "No protected CVars match this search.", "Ninguna CVar protegida coincide con esta búsqueda.", "Нет защищённых CVar, соответствующих запросу.", "没有受保护的 CVar 与搜索匹配。" },
    { "Proteção", "Protection", "Protección", "Защита", "保护" },
    { "Clique no nome para abrir a CVar na aba Variáveis. O jogo pode recusar a alteração.",
      "Click the name to open this CVar in Variables. The game may reject the change.",
      "Haz clic en el nombre para abrir esta CVar en Variables. El juego puede rechazar el cambio.",
      "Нажмите на имя, чтобы открыть CVar на вкладке Variables. Игра может отклонить изменение.",
      "点击名称可在“变量”页打开该 CVar。游戏可能拒绝更改。" },
    { "Atalhos do painel", "Panel shortcuts", "Accesos directos del panel", "Команды панели", "面板快捷项" },
    { "Nenhum atalho corresponde à busca.", "No shortcuts match this search.", "Ningún acceso directo coincide con esta búsqueda.", "Нет команд панели, соответствующих запросу.", "没有与搜索匹配的面板快捷项。" },
    { "Pedido na fila do servidor", "Request queued for the server", "Solicitud en la cola del servidor", "Запрос поставлен в очередь сервера", "请求已排入服务器队列" },
    { "Comando na fila do WarOne", "Command queued by WarOne", "Comando en la cola de WarOne", "Команда в очереди WarOne", "WarOne 命令已排队" },
    { "Alteração na fila do WarOne", "Change queued by WarOne", "Cambio en la cola de WarOne", "Изменение в очереди WarOne", "WarOne 更改已排队" },
    { "Pedido enviado", "Request sent", "Solicitud enviada", "Запрос отправлен", "请求已发送" },
    { "Concluído, confira o Console", "Completed, check Console", "Completado, revisa Console", "Выполнено, см. Console", "已完成，请查看 Console" },
    { "Concluído parcialmente, confira o Console", "Partially completed, check Console", "Completado parcialmente, revisa Console", "Выполнено частично, см. Console", "部分完成，请查看 Console" },
    { "Solicitação recusada, confira o Console", "Request rejected, check Console", "Solicitud rechazada, revisa Console", "Запрос отклонён, см. Console", "请求被拒绝，请查看 Console" },
    { "Falha local, confira o Console", "Local failure, check Console", "Error local, revisa Console", "Локальная ошибка, см. Console", "本地失败，请查看 Console" },
    { "Sem resposta do servidor, confira o Console", "No server reply, check Console", "Sin respuesta del servidor, revisa Console", "Нет ответа сервера, см. Console", "服务器无响应，请查看 Console" },
    { "Dados recebidos, confira o Console", "Data received, check Console", "Datos recibidos, revisa Console", "Данные получены, см. Console", "数据已收到，请查看 Console" },
    { "Alteração aplicada", "Change applied", "Cambio aplicado", "Изменение применено", "更改已应用" },
    { "Solicitado: %s", "Requested: %s", "Solicitado: %s", "Запрошено: %s", "已请求：%s" },
    { "Aplicado: %s", "Applied: %s", "Aplicado: %s", "Применено: %s", "已应用：%s" },
    { "Não confirmado: %s", "Not confirmed: %s", "No confirmado: %s", "Не подтверждено: %s", "未确认：%s" },
    { "Não enviado: %s", "Not sent: %s", "No enviado: %s", "Не отправлено: %s", "未发送：%s" },
    { "Ativação solicitada: %s", "Activation requested: %s", "Activación solicitada: %s", "Запрошено включение: %s", "已请求启用：%s" },
    { "Desativação solicitada: %s", "Deactivation requested: %s", "Desactivación solicitada: %s", "Запрошено отключение: %s", "已请求停用：%s" },
    { "Ativado: %s", "Enabled: %s", "Activado: %s", "Включено: %s", "已启用：%s" },
    { "Desativado: %s", "Disabled: %s", "Desactivado: %s", "Отключено: %s", "已停用：%s" },
    { "Logs do jogo", "Game logs", "Registros del juego", "Журнал игры", "游戏日志" },
    { "GameClient\\Game.log · novas linhas", "GameClient\\Game.log · new lines", "GameClient\\Game.log · líneas nuevas", "GameClient\\Game.log · новые строки", "GameClient\\Game.log · 新日志" },
    { "Todos os níveis", "All levels", "Todos los niveles", "Все уровни", "所有级别" },
    { "Informação e acima", "Information and above", "Información y superior", "Информация и выше", "信息及以上" },
    { "Avisos e erros", "Warnings and errors", "Avisos y errores", "Предупреждения и ошибки", "警告和错误" },
    { "Somente erros", "Errors only", "Solo errores", "Только ошибки", "仅错误" },
    { "Filtrar mensagens do jogo", "Filter game messages", "Filtrar mensajes del juego", "Фильтр сообщений игры", "筛选游戏消息" },
    { "Aguardando novas mensagens de Game.log.", "Waiting for new messages in Game.log.", "Esperando mensajes nuevos de Game.log.", "Ожидание новых сообщений Game.log.", "正在等待 Game.log 中的新消息。" },
    { "Categoria não informada", "Category not provided", "Categoría no informada", "Категория не указана", "未提供类别" },
    { "Informação", "Information", "Información", "Информация", "信息" },
    { "Depuração", "Debug", "Depuración", "Отладка", "调试" },
    { "Chances carregadas: %d", "%d odds loaded", "%d probabilidades cargadas", "Загружено шансов: %d", "已载入 %d 条概率" },
    { "Recebendo chances: %d de %d", "Receiving odds: %d of %d", "Recibiendo probabilidades: %d de %d", "Получено шансов: %d из %d", "正在接收概率：%d / %d" },
    { "Aguardando resposta do Masterserver...", "Waiting for the Masterserver...", "Esperando respuesta del Masterserver...", "Ожидание ответа Masterserver...", "正在等待 Masterserver 响应..." },
    { "A consulta não recebeu todos os dados. Confira o Masterserver e tente novamente.",
      "The query did not receive all data. Check the Masterserver and try again.",
      "La consulta no recibió todos los datos. Revisa el Masterserver e inténtalo de nuevo.",
      "Запрос получил не все данные. Проверьте Masterserver и повторите попытку.",
      "查询未收到全部数据。请检查 Masterserver 后重试。" },
    { "O servidor não concluiu a consulta. Confira a aba Console e tente novamente.",
      "The server did not complete the query. Check Console and try again.",
      "El servidor no completó la consulta. Revisa Console e inténtalo de nuevo.",
      "Сервер не завершил запрос. Проверьте Console и повторите попытку.",
      "服务器未完成查询。请检查 Console 后重试。" },
    { "O Masterserver ainda não devolve o ID da consulta de chances para %s.",
      "The Masterserver is not returning the odds query ID for %s yet.",
      "El Masterserver aún no devuelve el ID de consulta de probabilidades de %s.",
      "Masterserver пока не возвращает ID запроса шансов для %s.",
      "Masterserver 尚未为 %s 返回概率查询 ID。" },
    { "A resposta de chances não corresponde à caixa escolhida.",
      "The odds response does not match the selected box.",
      "La respuesta de probabilidades no coincide con la caja seleccionada.",
      "Ответ о шансах не соответствует выбранному ящику.",
      "概率回复与所选箱子不匹配。" },
    { "O servidor enviou uma linha de chances inválida.",
      "The server sent an invalid odds row.",
      "El servidor envió una fila de probabilidades no válida.",
      "Сервер отправил неверную строку шансов.",
      "服务器发送了无效的概率行。" },
    { "O servidor enviou mais prêmios do que informou.",
      "The server sent more prizes than reported.",
      "El servidor envió más premios de los indicados.",
      "Сервер отправил больше призов, чем указал.",
      "服务器发送的奖品数量超过了声明值。" },
    { "O servidor enviou dados de chances incompletos.",
      "The server sent incomplete odds data.",
      "El servidor envió datos de probabilidades incompletos.",
      "Сервер отправил неполные данные о шансах.",
      "服务器发送的概率数据不完整。" },
    { "Aguarde a consulta atual de chances terminar antes de pedir outra pelo Console.",
      "Wait for the current odds query to finish before requesting another from Console.",
      "Espera a que termine la consulta actual antes de pedir otra desde Console.",
      "Дождитесь завершения текущего запроса шансов перед новым запросом из Console.",
      "请等待当前概率查询完成，再从 Console 发起新查询。" },
    { "Ainda não há uma resposta completa para esta caixa.",
      "There is no complete response for this box yet.",
      "Aún no hay una respuesta completa para esta caja.",
      "Для этого ящика пока нет полного ответа.",
      "此箱子尚无完整回复。" },
    { "A consulta de chances de %s expirou antes de receber todos os dados.",
      "The odds query for %s expired before all data arrived.",
      "La consulta de probabilidades de %s expiró antes de recibir todos los datos.",
      "Запрос шансов для %s истёк до получения всех данных.",
      "%s 的概率查询在收到全部数据前超期。" },
    { "O cliente não conseguiu enviar o pedido. Confira a aba Console e o registro.",
      "The client could not send the request. Check the Console tab and the log.",
      "El cliente no pudo enviar la solicitud. Revisa la pestaña Console y el registro.",
      "Клиент не смог отправить запрос. Проверьте вкладку Console и журнал.",
      "客户端无法发送请求。请检查 Console 页面和日志。" },
    { "Nenhuma resposta chegou em 4 segundos. Confira a conexão e o comando chances no Masterserver.",
      "No reply arrived within 4 seconds. Check the connection and the chances command on the Masterserver.",
      "No llegó respuesta en 4 segundos. Revisa la conexión y el comando chances en el Masterserver.",
      "Ответ не пришёл за 4 секунды. Проверьте соединение и команду chances на Masterserver.",
      "4 秒内没有收到回复。请检查连接以及 Masterserver 上的 chances 命令。" },
    { "Não enviei: o dispatcher admin_cmd do cliente não está pronto.",
      "Not sent: the client's admin_cmd dispatcher is not ready.",
      "No se envió: el dispatcher admin_cmd del cliente no está listo.",
      "Не отправлено: диспетчер admin_cmd клиента не готов.",
      "未发送：客户端的 admin_cmd 分发器尚未就绪。" },
    { "O pedido de chances não entrou na fila do cliente.",
      "The odds request was not added to the client queue.",
      "La solicitud de probabilidades no entró en la cola del cliente.",
      "Запрос шансов не попал в очередь клиента.",
      "概率请求未进入客户端队列。" },
    { "%d de %d nomes", "%d of %d names", "%d de %d nombres", "%d из %d имён", "%d / %d 个名称" },
    { "A lista mostra nomes da árvore do IConsole; pode incluir variáveis. Argumentos e efeitos dependem do jogo.",
      "This list shows names in the IConsole tree and may include variables. Arguments and effects depend on the game.",
      "La lista muestra nombres del árbol de IConsole y puede incluir variables. Los argumentos y efectos dependen del juego.",
      "Список содержит имена из дерева IConsole и может включать переменные. Аргументы и действия зависят от игры.",
      "此列表显示 IConsole 树中的名称，也可能包含变量。参数和效果取决于游戏。" },
    { "Nome selecionado", "Selected name", "Nombre seleccionado", "Выбранное имя", "已选名称" },
    { "Argumentos, se necessário", "Arguments, if needed", "Argumentos, si hacen falta", "Аргументы, если нужны", "参数（如需要）" },
    { "Executar no jogo", "Run in game", "Ejecutar en el juego", "Выполнить в игре", "在游戏中执行" },
    { "Selecionar", "Select", "Seleccionar", "Выбрать", "选择" },
    { "O cliente precisa montar o dispatcher admin_cmd; o Masterserver valida a autorização da conta.",
      "The client must initialize the admin_cmd dispatcher; the Masterserver checks account authorization.",
      "El cliente debe inicializar el dispatcher admin_cmd; el Masterserver valida la autorización de la cuenta.",
      "Клиент должен инициализировать диспетчер admin_cmd; Masterserver проверяет права учётной записи.",
      "客户端需要初始化 admin_cmd 分发器；Masterserver 验证账号权限。" },
    { "Vai enviar:", "Will send:", "Va a enviar:", "Будет отправлено:", "将要发送：" },
    { "Enviado, esperando o servidor", "Sent, waiting for the server", "Enviado, esperando al servidor", "Отправлено, ждём сервер", "已发送，等待服务器" },
    { "Sem resposta em 15 segundos", "No reply in 15 seconds", "Sin respuesta en 15 segundos", "Нет ответа за 15 секунд", "15 秒内没有响应" },
    { "Fechar o console", "Close the console", "Cerrar la consola", "Закрыть консоль", "关闭控制台" },
    { "Chances das caixas", "Box odds", "Probabilidades de las cajas", "Шансы коробок", "箱子概率" },
    { "Vale para os próximos sorteios, sem reiniciar o servidor", "Applies to the next draws, with no server restart", "Vale para los próximos sorteos, sin reiniciar el servidor", "Действует для следующих розыгрышей, без перезапуска сервера", "对之后的抽取生效，无需重启服务器" },
    { "Escolha uma caixa para ver e ajustar a chance de cada prêmio.", "Pick a box to see and adjust the odds of each prize.", "Elige una caja para ver y ajustar la probabilidad de cada premio.", "Выберите коробку, чтобы увидеть и изменить шанс каждого приза.", "选择一个箱子，查看并调整每个奖品的概率。" },
    { "Pedindo as chances ao servidor...", "Asking the server for the odds...", "Pidiendo las probabilidades al servidor...", "Запрашиваем шансы у сервера...", "正在向服务器请求概率..." },
    { "O servidor não mandou as chances. É preciso estar no saguão com a conta de administrador, e o servidor precisa ter o comando chances.", "The server did not send the odds. You need to be in the lobby with an admin account, and the server needs the chances command.", "El servidor no envió las probabilidades. Hay que estar en el vestíbulo con la cuenta de administrador, y el servidor necesita el comando chances.", "Сервер не прислал шансы. Нужно быть в лобби с учётной записью администратора, а на сервере должна быть команда chances.", "服务器没有发来概率。需要用管理员账号进入大厅，并且服务器要有 chances 命令。" },
    { "Tentar de novo", "Try again", "Intentar de nuevo", "Повторить", "重试" },
    { "Esta caixa está diferente do jogo original. Alterada por %s em %s.", "This box differs from the original game. Changed by %s on %s.", "Esta caja está diferente del juego original. Cambiada por %s el %s.", "Эта коробка отличается от оригинальной игры. Изменил %s, %s.", "这个箱子与原版游戏不同。由 %s 于 %s 修改。" },
    { "Restaurar o original", "Restore the original", "Restaurar el original", "Вернуть оригинал", "恢复原版" },
    { "Prêmio do grupo %d", "Prize of group %d", "Premio del grupo %d", "Приз группы %d", "第 %d 组奖品" },
    { "Original", "Original", "Original", "Оригинал", "原版" },
    { "Agora", "Now", "Ahora", "Сейчас", "现在" },
    { "Em média", "On average", "De media", "В среднем", "平均" },
    { "1 em %s", "1 in %s", "1 de cada %s", "1 из %s", "%s 次出 1 次" },
    { "Definitiva", "Permanent", "Definitiva", "Навсегда", "永久" },
    { "Por %d dia", "For %d day", "Por %d día", "На %d дн.", "%d 天" },
    { "Por %d dias", "For %d days", "Por %d días", "На %d дн.", "%d 天" },
    { "Por %d hora", "For %d hour", "Por %d hora", "На %d ч", "%d 小时" },
    { "Por %d horas", "For %d hours", "Por %d horas", "На %d ч", "%d 小时" },
    { "Por %d mês", "For %d month", "Por %d mes", "На %d мес.", "%d 个月" },
    { "Por %d meses", "For %d months", "Por %d meses", "На %d мес.", "%d 个月" },
    { "%d unidades", "%d units", "%d unidades", "%d шт.", "%d 个" },
    { "Garantia na caixa", "Guaranteed at box", "Garantía en la caja", "Гарантия на коробке", "保底箱数" },
    { "Soma do grupo: 100%. Os outros prêmios se ajustam na mesma proporção.", "Group total: 100%. The other prizes adjust in the same proportion.", "Suma del grupo: 100%. Los otros premios se ajustan en la misma proporción.", "Сумма группы: 100%. Остальные призы меняются в той же пропорции.", "本组合计：100%。其他奖品按相同比例调整。" },
    { "Descartar", "Discard", "Descartar", "Отменить", "放弃" },
    { "Aplicar no servidor", "Apply on the server", "Aplicar en el servidor", "Применить на сервере", "应用到服务器" },
    { "Comando do console", "Console command", "Comando de la consola", "Команда консоли", "控制台命令" },
    { "Cooperativa fácil", "Co-op, easy", "Cooperativa fácil", "Кооператив, лёгкая", "合作 简单" },
    { "Cooperativa normal", "Co-op, normal", "Cooperativa normal", "Кооператив, обычная", "合作 普通" },
    { "Cooperativa difícil", "Co-op, hard", "Cooperativa difícil", "Кооператив, сложная", "合作 困难" },
    { "Sobrevivência", "Survival", "Supervivencia", "Выживание", "生存" },
    { "Treino", "Training", "Entrenamiento", "Тренировка", "训练" },
    { "Cyber Horde fácil", "Cyber Horde, easy", "Cyber Horde fácil", "Cyber Horde, лёгкая", "Cyber Horde 简单" },
    { "Cyber Horde normal", "Cyber Horde, normal", "Cyber Horde normal", "Cyber Horde, обычная", "Cyber Horde 普通" },
    { "Cyber Horde difícil", "Cyber Horde, hard", "Cyber Horde difícil", "Cyber Horde, сложная", "Cyber Horde 困难" },
    { "Aba Variáveis", "Variables tab", "Pestaña Variables", "Вкладка «Переменные»", "“变量”标签页" },
    { "Todas as variáveis do console do jogo, com o valor de agora. Clique em uma para mudar. As protegidas aparecem apagadas.",
      "All the variables of the game console, with their current value. Click one to change it. Protected ones are dimmed.",
      "Todas las variables de la consola del juego, con su valor actual. Haz clic en una para cambiarla. Las protegidas aparecen atenuadas.",
      "Все переменные консоли игры с текущим значением. Щёлкните по переменной, чтобы изменить её. Защищённые показаны бледнее.",
      "游戏控制台的全部变量及其当前值。点击某个变量即可修改。受保护的变量显示为灰色。" },
    { "O idioma da interface se troca no botão com a bandeira, no alto à direita. As respostas do servidor e os nomes dos itens continuam em português.",
      "The interface language is switched with the flag button, at the top right. The server replies and the item names stay in Portuguese.",
      "El idioma de la interfaz se cambia con el botón de la bandera, arriba a la derecha. Las respuestas del servidor y los nombres de los objetos siguen en portugués.",
      "Язык интерфейса меняется кнопкой с флагом справа вверху. Ответы сервера и названия предметов остаются на португальском.",
      "界面语言通过右上角带国旗的按钮切换。服务器的回复和物品名称仍然是葡萄牙语。" },
    { "Estado", "Status", "Estado", "Состояние", "状态" },
    { "%d variáveis lidas do jogo, %d protegidas, %d comandos do jogo", "%d variables read from the game, %d protected, %d game commands",
      "%d variables leídas del juego, %d protegidas, %d comandos del juego", "Из игры прочитано %d переменных, %d защищённых, %d команд игры",
      "从游戏读取到 %d 个变量，其中 %d 个受保护，以及 %d 条游戏命令" },
    { "Mensagens de janela e WM_INPUT são consumidas; polling direto por GetAsyncKeyState ou DirectInput não é garantido como bloqueado.",
      "Window messages and WM_INPUT are consumed; direct GetAsyncKeyState or DirectInput polling is not guaranteed to be blocked.",
      "Se consumen mensajes de ventana y WM_INPUT; no se garantiza el bloqueo de GetAsyncKeyState o DirectInput directo.",
      "Оконные сообщения и WM_INPUT перехватываются; блокировка прямого опроса GetAsyncKeyState или DirectInput не гарантируется.",
      "窗口消息和 WM_INPUT 会被拦截；不保证能阻止游戏直接轮询 GetAsyncKeyState 或 DirectInput。" },
    { "Configuração, painel, dados e registro ficam na pasta ConsoleWarOne, ao lado do executável do jogo",
      "Settings, panel, data and log are in the ConsoleWarOne folder, next to the game executable",
      "Configuración, panel, datos y registro están en la carpeta ConsoleWarOne, junto al ejecutable del juego",
      "Настройки, панель, данные и журнал лежат в папке ConsoleWarOne рядом с исполняемым файлом игры",
      "配置、面板、数据和日志都在游戏可执行文件旁边的 ConsoleWarOne 文件夹中" },
    { "Console WarOne %s. Ferramenta da equipe: este arquivo não vai para os jogadores.",
      "Console WarOne %s. A team tool: this file does not go to players.",
      "Console WarOne %s. Herramienta del equipo: este archivo no va a los jugadores.",
      "Console WarOne %s. Инструмент команды: этот файл не передаётся игрокам.",
      "Console WarOne %s。团队工具：这个文件不发给玩家。" },

    // ---- rodapé de estado
    { "Jogo reconhecido", "Game recognized", "Juego reconocido", "Игра распознана", "已识别游戏" },
    { "Jogo não reconhecido", "Game not recognized", "Juego no reconocido", "Игра не распознана", "无法识别游戏" },
    { "O console reconheceu esta versão do jogo e lê as variáveis dele.", "The console recognized this game version and reads its variables.",
      "La consola reconoció esta versión del juego y lee sus variables.", "Консоль распознала эту версию игры и читает её переменные.", "控制台已识别这个游戏版本，并能读取它的变量。" },
    { "Este console serve ao cliente 1.11700.452.21500. Nada é enviado a um jogo que ele não reconhece.",
      "This console is for client 1.11700.452.21500. Nothing is sent to a game it does not recognize.",
      "Esta consola sirve para el cliente 1.11700.452.21500. No se envía nada a un juego que no reconoce.",
      "Эта консоль рассчитана на клиент 1.11700.452.21500. В нераспознанную игру ничего не отправляется.",
      "这个控制台适用于 1.11700.452.21500 客户端。不会向无法识别的游戏发送任何内容。" },
    { "Este console serve ao cliente DEV20 1.22400.5519.45100. Nada é enviado a uma versão que ele não reconhece.",
      "This console targets DEV20 client 1.22400.5519.45100. Nothing is sent to a version it does not recognize.",
      "Esta consola sirve para el cliente DEV20 1.22400.5519.45100. No se envía nada a una versión que no reconoce.",
      "Эта консоль рассчитана на клиент DEV20 1.22400.5519.45100. В нераспознанную версию ничего не отправляется.",
      "此控制台面向 DEV20 客户端 1.22400.5519.45100。不会向无法识别的版本发送内容。" },
    { "Comandos de administrador prontos", "Admin commands ready", "Comandos de administrador listos", "Команды администратора готовы", "管理员命令就绪" },
    { "Comandos de administrador indisponíveis", "Admin commands unavailable", "Comandos de administrador no disponibles", "Команды администратора недоступны", "管理员命令不可用" },
    { "Os comandos vão para o servidor pelo mesmo caminho do chat. Só as contas de administrador podem usar.",
      "The commands go to the server the same way chat does. Only admin accounts can use them.",
      "Los comandos van al servidor por el mismo camino del chat. Solo las cuentas de administrador pueden usarlos.",
      "Команды уходят на сервер тем же путём, что и чат. Пользоваться ими могут только учётные записи администраторов.",
      "命令走与聊天相同的通道发往服务器。只有管理员账号可以使用。" },
    { "RAM livre: %d,%d GB", "Free RAM: %d.%d GB", "RAM libre: %d,%d GB", "Свободная RAM: %d,%d ГБ", "可用 RAM：%d.%d GB" },
    { "RAM física disponível agora: %d MB. O alerta usa a margem para novas reservas do Windows: %d MB. São métricas diferentes; o nome técnico da segunda é commit.",
      "Physical RAM available now: %d MB. The alert uses the Windows reservation headroom: %d MB. They are different metrics; the technical name for the second is commit.",
      "RAM física disponible ahora: %d MB. La alerta usa el margen para nuevas reservas de Windows: %d MB. Son métricas distintas; el nombre técnico de la segunda es commit.",
      "Сейчас доступно физической RAM: %d МБ. Предупреждение использует запас памяти, который Windows ещё может зарезервировать: %d МБ. Это разные показатели; техническое название второго — commit.",
      "当前可用物理 RAM：%d MB。警告使用 Windows 尚可预留的内存余量：%d MB。这是两个不同指标；第二项的技术名称是 commit。" },
    { "Painel: %d grupos, %d controles", "Panel: %d groups, %d controls", "Panel: %d grupos, %d controles", "Панель: групп %d, элементов %d", "面板：%d 个分组，%d 个控件" },
    { "Lido de %s", "Read from %s", "Leído de %s", "Прочитано из %s", "读取自 %s" },

    // ---- o que o motor diz no console
    { "jogo reconhecido: console do motor e comandos de administrador", "game recognized: engine console and admin commands",
      "juego reconocido: consola del motor y comandos de administrador", "игра распознана: консоль движка и команды администратора", "已识别游戏：引擎控制台和管理员命令" },
    { "jogo reconhecido em parte: só o console do motor", "game partly recognized: only the engine console",
      "juego reconocido en parte: solo la consola del motor", "игра распознана частично: только консоль движка", "部分识别游戏：只有引擎控制台" },
    { "jogo não reconhecido: esta DLL é para o cliente 1.11700.452.21500", "game not recognized: this DLL is for client 1.11700.452.21500",
      "juego no reconocido: esta DLL es para el cliente 1.11700.452.21500", "игра не распознана: эта DLL рассчитана на клиент 1.11700.452.21500",
      "无法识别游戏：这个 DLL 适用于 1.11700.452.21500 客户端" },
    { "o jogo ainda não foi conferido", "the game has not been checked yet", "el juego aún no fue comprobado", "игра ещё не проверена", "尚未检查游戏" },
    { "Não consegui ler a lista de variáveis do jogo.", "I could not read the list of game variables.", "No pude leer la lista de variables del juego.",
      "Не удалось прочитать список переменных игры.", "无法读取游戏变量列表。" },
    { "Esta build não foi reconhecida para os comandos de administrador. Use o chat do jogo.",
      "This build was not recognized for admin commands. Use the game chat.",
      "Esta versión no fue reconocida para los comandos de administrador. Usa el chat del juego.",
      "Эта сборка не распознана для команд администратора. Пользуйтесь чатом игры.",
      "这个版本无法用于管理员命令。请使用游戏聊天。" },
    { "O jogo ainda não montou o chat. Entre no jogo com a sua conta e tente de novo.",
      "The game has not set up chat yet. Log in with your account and try again.",
      "El juego aún no montó el chat. Entra al juego con tu cuenta e inténtalo de nuevo.",
      "Игра ещё не подготовила чат. Войдите в игру под своей учётной записью и попробуйте снова.",
      "游戏还没有准备好聊天。请用你的账号进入游戏后再试。" },
    { "O jogo deu erro ao enviar o comando. Nada foi enviado.", "The game raised an error while sending the command. Nothing was sent.",
      "El juego dio un error al enviar el comando. No se envió nada.", "Игра выдала ошибку при отправке команды. Ничего не отправлено.", "游戏在发送命令时出错。没有发送任何内容。" },
    { "Comando %s enviado ao jogo.", "Command %s sent to the game.", "Comando %s enviado al juego.", "Команда %s отправлена в игру.", "命令 %s 已发送到游戏。" },
    { "O jogo deu erro ao executar %s.", "The game raised an error running %s.", "El juego dio un error al ejecutar %s.", "Игра выдала ошибку при выполнении %s.", "游戏在执行 %s 时出错。" },
    { "O jogo não tem variável nem comando chamado %s. Procure na aba Variáveis.",
      "The game has no variable or command called %s. Look in the Variables tab.",
      "El juego no tiene variable ni comando llamado %s. Busca en la pestaña Variables.",
      "В игре нет переменной или команды с именем %s. Поищите на вкладке «Переменные».",
      "游戏中没有名为 %s 的变量或命令。请在“变量”标签页中查找。" },
    { "%s existe, mas não consegui ler o valor.", "%s exists, but I could not read its value.", "%s existe, pero no pude leer el valor.",
      "%s существует, но прочитать значение не удалось.", "%s 存在，但无法读取它的值。" },
    { "O jogo deu erro ao executar a linha.", "The game raised an error running the line.", "El juego dio un error al ejecutar la línea.",
      "Игра выдала ошибку при выполнении строки.", "游戏在执行这一行时出错。" },
    { "Linha enviada ao jogo.", "Line sent to the game.", "Línea enviada al juego.", "Строка отправлена в игру.", "这一行已发送到游戏。" },
    { "%s = %s   (era %s)", "%s = %s   (was %s)", "%s = %s   (era %s)", "%s = %s   (было %s)", "%s = %s   （原为 %s）" },
    { "%s já estava em %s.", "%s was already %s.", "%s ya estaba en %s.", "%s уже равна %s.", "%s 已经是 %s。" },
    { "%s continua em %s. É variável protegida: o jogo só deixa mudar em modo de desenvolvimento.",
      "%s is still %s. It is a protected variable: the game only lets it change in development mode.",
      "%s sigue en %s. Es una variable protegida: el juego solo deja cambiarla en modo de desarrollo.",
      "%s по-прежнему равна %s. Это защищённая переменная: игра позволяет менять её только в режиме разработки.",
      "%s 仍然是 %s。这是受保护的变量：游戏只允许在开发模式下修改。" },
    { "%s continua em %s. O jogo não aceitou o valor pedido.", "%s is still %s. The game did not accept the requested value.",
      "%s sigue en %s. El juego no aceptó el valor pedido.", "%s по-прежнему равна %s. Игра не приняла запрошенное значение.", "%s 仍然是 %s。游戏没有接受请求的值。" },
    { "Não executei: %s.", "Not run: %s.", "No ejecutado: %s.", "Не выполнено: %s.", "未执行：%s。" },
    { "Sem resposta do servidor em 15 segundos. Confira se você está conectado e se a conta é de administrador.",
      "No reply from the server in 15 seconds. Check that you are connected and that the account is an admin one.",
      "Sin respuesta del servidor en 15 segundos. Comprueba que estás conectado y que la cuenta es de administrador.",
      "Сервер не ответил за 15 секунд. Проверьте, что вы подключены и что учётная запись принадлежит администратору.",
      "服务器在 15 秒内没有回复。请确认你已连接，并且账号是管理员账号。" },
    { "O dispatcher de comandos ainda não está pronto. Veja Registro.txt para o motivo.",
      "The command dispatcher is not ready yet. Check Registro.txt for the reason.",
      "El dispatcher de comandos todavía no está listo. Consulta Registro.txt para ver el motivo.",
      "Диспетчер команд ещё не готов. Причина записана в Registro.txt.",
      "命令分发器尚未就绪。请查看 Registro.txt 中的原因。" },
    { "Já existe uma resposta pendente para este comando.",
      "A reply for this command is already pending.",
      "Ya hay una respuesta pendiente para este comando.",
      "Для этой команды уже ожидается ответ.",
      "此命令已有待处理的回复。" },
    { "A linha passou do limite de 4096 caracteres.", "The line exceeds the 4096-character limit.",
      "La línea supera el límite de 4096 caracteres.", "Строка превышает предел в 4096 символов.", "命令行超过 4096 个字符的限制。" },
    { "A fila do console está cheia.", "The console queue is full.", "La cola de la consola está llena.",
      "Очередь консоли заполнена.", "控制台队列已满。" },
    { "jogo não reconhecido: esta DLL é para o cliente DEV20 1.22400.5519.45100",
      "game not recognized: this DLL targets DEV20 client 1.22400.5519.45100",
      "juego no reconocido: esta DLL es para el cliente DEV20 1.22400.5519.45100",
      "игра не распознана: эта DLL предназначена для клиента DEV20 1.22400.5519.45100",
      "无法识别游戏：此 DLL 面向 DEV20 客户端 1.22400.5519.45100" },

    // ---- avisos de memória
    { "O espaço virtual do Game está baixo (%d MB). RAM física livre: %d MB; Windows ainda pode reservar %d MB.",
      "The Game virtual address space is low (%d MB). Physical RAM free: %d MB; Windows can still reserve %d MB.",
      "El espacio virtual de Game es bajo (%d MB). RAM física libre: %d MB; Windows aún puede reservar %d MB.",
      "Виртуальное адресное пространство Game мало (%d МБ). Физически свободно RAM: %d МБ; Windows ещё может зарезервировать %d МБ.",
      "Game 虚拟地址空间偏低（%d MB）。物理可用 RAM：%d MB；Windows 仍可预留 %d MB。" },
    { "O Windows está perto do limite de memória que pode reservar: %d,%d GB; RAM física livre: %d MB. Feche programas pesados.",
      "Windows is near its memory reservation limit: %d.%d GB; physical RAM free: %d MB. Close heavy applications.",
      "Windows está cerca del límite de memoria que puede reservar: %d,%d GB; RAM física libre: %d MB. Cierra programas pesados.",
      "Windows близок к пределу памяти, которую может зарезервировать: %d,%d ГБ; физически свободно RAM: %d МБ. Закройте тяжёлые программы.",
      "Windows 可预留的内存接近上限：%d.%d GB；物理可用 RAM：%d MB。请关闭占用较多的程序。" },
    { "O Windows está perto do limite de memória que pode reservar: %d MB; RAM física livre: %d MB. Feche programas pesados.",
      "Windows is near its memory reservation limit: %d MB; physical RAM free: %d MB. Close heavy applications.",
      "Windows está cerca del límite de memoria que puede reservar: %d MB; RAM física libre: %d MB. Cierra programas pesados.",
      "Windows близок к пределу памяти, которую может зарезервировать: %d МБ; физически свободно RAM: %d МБ. Закройте тяжёлые программы.",
      "Windows 可预留的内存接近上限：%d MB；物理可用 RAM：%d MB。请关闭占用较多的程序。" },

    // ---- erros de leitura do painel.txt
    { "linha %d: %s", "line %d: %s", "línea %d: %s", "строку %d: %s", "第 %d 行：%s" },
    { "falta fechar uma chave na linha de comando", "a brace is not closed in the command line", "falta cerrar una llave en la línea de comando",
      "в командной строке не закрыта фигурная скобка", "命令行中有花括号没有闭合" },
    { "não conheço a lista %s (as prontas são armas, equipamentos, itens, caixas, conquistas e missoes)",
      "I do not know the list %s (the ready ones are armas, equipamentos, itens, caixas, conquistas and missoes)",
      "no conozco la lista %s (las listas son armas, equipamentos, itens, caixas, conquistas y missoes)",
      "неизвестный список %s (готовые списки: armas, equipamentos, itens, caixas, conquistas и missoes)",
      "不认识列表 %s（现成的列表有 armas、equipamentos、itens、caixas、conquistas 和 missoes）" },
    { "a entrega precisa de um rótulo", "the delivery needs a label", "la entrega necesita una etiqueta", "для выдачи нужна подпись", "发放行需要一个标签" },
    { "a lista da entrega é armas, equipamentos ou itens", "the delivery list is armas, equipamentos or itens",
      "la lista de la entrega es armas, equipamentos o itens", "список для выдачи: armas, equipamentos или itens", "发放行的列表是 armas、equipamentos 或 itens" },
    { "faltam partes (tipo | rótulo | variável ou comando)", "parts are missing (type | label | variable or command)",
      "faltan partes (tipo | etiqueta | variable o comando)", "не хватает частей (тип | подпись | переменная или команда)", "缺少部分（类型 | 标签 | 变量或命令）" },
    { "o nome da variável não pode ter espaço", "the variable name cannot contain a space", "el nombre de la variable no puede tener espacios",
      "в имени переменной не должно быть пробела", "变量名不能包含空格" },
    { "a barra precisa de mínimo e máximo em número, com o máximo maior", "the slider needs a numeric minimum and maximum, with the maximum larger",
      "la barra necesita mínimo y máximo numéricos, con el máximo mayor", "ползунку нужны числовые минимум и максимум, причём максимум больше",
      "滑块需要数字形式的最小值和最大值，并且最大值更大" },
    { "cada opção da lista é Nome=valor", "each option of the list is Name=value", "cada opción de la lista es Nombre=valor",
      "каждый вариант списка записывается как Имя=значение", "列表的每个选项写成 名称=值" },
    { "a lista precisa de pelo menos duas opções", "the list needs at least two options", "la lista necesita al menos dos opciones",
      "в списке должно быть не меньше двух вариантов", "列表至少需要两个选项" },
    { "tipo de controle desconhecido: %s", "unknown control type: %s", "tipo de control desconocido: %s", "неизвестный тип элемента: %s", "未知的控件类型：%s" },

    // ---- o painel padrão: grupos
    { "Partida", "Match", "Partida", "Матч", "对局" },
    { "Itens", "Items", "Objetos", "Предметы", "物品" },
    { "Combate", "Combat", "Combate", "Бой", "战斗" },
    { "Bots", "Bots", "Bots", "Боты", "机器人" },
    { "Tela", "Display", "Pantalla", "Экран", "画面" },
    { "Testes", "Tests", "Pruebas", "Тесты", "测试" },
    { "Em observação", "Under review", "En observación", "На проверке", "待确认" },
    { "Warbox", "Warbox", "Warbox", "Warbox", "Warbox" },
    { "Conquistas", "Achievements", "Logros", "Достижения", "成就" },
    { "Jogadores", "Players", "Jugadores", "Игроки", "玩家" },
    { "Imagem", "Display", "Imagen", "Изображение", "画面" },
    { "Som", "Sound", "Sonido", "Звук", "声音" },
    { "Mouse e controles", "Mouse and controls", "Ratón y controles", "Мышь и управление", "鼠标和操作" },
    { "Capturas", "Screenshots", "Capturas", "Снимки экрана", "截图" },

    // ---- o painel padrão: rótulos e dicas
    { "Pausar inimigos", "Pause enemies", "Pausar enemigos", "Остановить противников", "暂停敌人" },
    { "Para os inimigos da partida da sua sala", "Stops the enemies in your room's match", "Detiene a los enemigos de la partida de tu sala",
      "Останавливает противников в матче вашей комнаты", "让你所在房间对局中的敌人停下" },
    { "Soltar inimigos", "Release enemies", "Soltar enemigos", "Отпустить противников", "放开敌人" },
    { "Solta os inimigos que foram pausados", "Releases the enemies that were paused", "Suelta a los enemigos que fueron pausados",
      "Отпускает остановленных противников", "放开被暂停的敌人" },
    { "Virar dono da sala", "Become room owner", "Ser dueño de la sala", "Стать владельцем комнаты", "成为房主" },
    { "Jogadores conectados", "Players online", "Jugadores conectados", "Игроки в сети", "在线玩家" },
    { "Trocar a missão da sala", "Change the room mission", "Cambiar la misión de la sala", "Сменить миссию комнаты", "更换房间的任务" },
    { "Escolha a missão pelo nome. Use antes de iniciar a partida", "Pick the mission by name. Use it before starting the match",
      "Elige la misión por nombre. Úsalo antes de iniciar la partida", "Выберите миссию по названию. Используйте до начала матча", "按名称选择任务。请在开始对局之前使用" },
    { "Entregar arma", "Deliver weapon", "Entregar arma", "Выдать оружие", "发放武器" },
    { "Entregar equipamento", "Deliver gear", "Entregar equipo", "Выдать снаряжение", "发放装备" },
    { "Entregar qualquer item", "Deliver any item", "Entregar cualquier objeto", "Выдать любой предмет", "发放任意物品" },
    { "Dar experiência", "Give experience", "Dar experiencia", "Выдать опыт", "给予经验" },
    { "Dar GP", "Give GP", "Dar GP", "Выдать GP", "给予 GP" },
    { "Dar Crown", "Give Crown", "Dar Crown", "Выдать Crown", "给予 Crown" },
    { "Ver os prêmios e as chances", "See prizes and chances", "Ver los premios y las probabilidades", "Показать призы и шансы", "查看奖品和概率" },
    { "Lista os prêmios da caixa, do mais raro ao mais comum", "Lists the prizes of the box, from rarest to most common",
      "Lista los premios de la caja, del más raro al más común", "Выводит призы коробки от самого редкого к самому частому", "从最稀有到最常见列出箱子的奖品" },
    { "Abrir uma caixa para o jogador", "Open a box for the player", "Abrir una caja para el jugador", "Открыть коробку для игрока", "为玩家打开一个箱子" },
    { "A caixa é aberta na hora e o jogador recebe os prêmios sorteados", "The box is opened right away and the player gets the prizes drawn",
      "La caja se abre al momento y el jugador recibe los premios sorteados", "Коробка открывается сразу, и игрок получает выпавшие призы", "箱子会立即打开，玩家得到抽中的奖品" },
    { "Contagem da garantia do jogador", "Player's guarantee count", "Conteo de la garantía del jugador", "Счётчик гарантии игрока", "玩家的保底计数" },
    { "Só as caixas com arma Gold têm garantia", "Only boxes with a Gold weapon have a guarantee", "Solo las cajas con arma Gold tienen garantía",
      "Гарантия есть только у коробок с оружием Gold", "只有含 Gold 武器的箱子才有保底" },
    { "Entregar conquista", "Deliver achievement", "Entregar logro", "Выдать достижение", "发放成就" },
    { "Desconectar jogador", "Disconnect player", "Desconectar jugador", "Отключить игрока", "断开玩家连接" },
    { "Jogador para observador", "Player to observer", "Jugador a observador", "Игрок в наблюдатели", "玩家转为观察者" },
    { "Repetir o comando desfaz a troca", "Repeating the command undoes the switch", "Repetir el comando deshace el cambio",
      "Повторная команда отменяет переключение", "再执行一次命令即可撤销切换" },
    { "Bloquear conta", "Block account", "Bloquear cuenta", "Заблокировать учётную запись", "封禁账号" },
    { "Dura cerca de 10 anos e não tem comando para desfazer", "Lasts about 10 years and there is no command to undo it",
      "Dura unos 10 años y no hay comando para deshacerlo", "Длится около 10 лет, команды для отмены нет", "时长约 10 年，并且没有撤销的命令" },
    { "Qualidade geral", "Overall quality", "Calidad general", "Общее качество", "总体画质" },
    { "Baixa", "Low", "Baja", "Низкое", "低" },
    { "Média", "Medium", "Media", "Среднее", "中" },
    { "Alta", "High", "Alta", "Высокое", "高" },
    { "Muito alta", "Very high", "Muy alta", "Очень высокое", "非常高" },
    { "Sincronia vertical", "Vertical sync", "Sincronización vertical", "Вертикальная синхронизация", "垂直同步" },
    { "Limite de quadros por segundo (0 = sem limite)", "Frames per second limit (0 = no limit)", "Límite de cuadros por segundo (0 = sin límite)",
      "Ограничение кадров в секунду (0 = без ограничения)", "每秒帧数上限（0 = 不限制）" },
    { "Campo de visão", "Field of view", "Campo de visión", "Поле зрения", "视野" },
    { "Gama", "Gamma", "Gama", "Гамма", "伽马" },
    { "Brilho", "Brightness", "Brillo", "Яркость", "亮度" },
    { "Contraste", "Contrast", "Contraste", "Контраст", "对比度" },
    { "Filtro anisotrópico", "Anisotropic filter", "Filtro anisotrópico", "Анизотропная фильтрация", "各向异性过滤" },
    { "Sombras", "Shadows", "Sombras", "Тени", "阴影" },
    { "Distância de visão", "View distance", "Distancia de visión", "Дальность видимости", "可视距离" },
    { "Volume geral", "Master volume", "Volumen general", "Общая громкость", "总音量" },
    { "Volume da música", "Music volume", "Volumen de la música", "Громкость музыки", "音乐音量" },
    { "Volume dos efeitos", "Effects volume", "Volumen de los efectos", "Громкость эффектов", "音效音量" },
    { "Volume das falas", "Voice volume", "Volumen de las voces", "Громкость речи", "语音音量" },
    { "Sensibilidade do mouse", "Mouse sensitivity", "Sensibilidad del ratón", "Чувствительность мыши", "鼠标灵敏度" },
    { "Inverter o eixo vertical", "Invert the vertical axis", "Invertir el eje vertical", "Инвертировать вертикальную ось", "反转垂直轴" },
    { "Agachar alternando", "Toggle crouch", "Agacharse alternando", "Приседание переключателем", "切换式下蹲" },
    { "Mira alternando", "Toggle aim", "Mira alternando", "Прицел переключателем", "切换式瞄准" },
    { "Capturar a tela", "Take a screenshot", "Capturar la pantalla", "Сделать снимок экрана", "截取屏幕" },
    { "Grava uma imagem na pasta de capturas do jogo", "Saves an image to the game's screenshot folder", "Guarda una imagen en la carpeta de capturas del juego",
      "Сохраняет изображение в папку снимков игры", "在游戏的截图文件夹中保存一张图片" },

    // ---- o painel padrão: nomes dos campos e formas da entrega
    { "Apelido", "Nickname", "Apodo", "Ник", "昵称" },
    { "Item", "Item", "Objeto", "Предмет", "物品" },
    { "Forma", "Form", "Forma", "Способ", "形式" },
    { "Missão", "Mission", "Misión", "Миссия", "任务" },
    { "Caixa", "Box", "Caja", "Коробка", "箱子" },
    { "Conquista", "Achievement", "Logro", "Достижение", "成就" },
    { "Definitivo com desgaste", "Permanent, with wear", "Permanente con desgaste", "Навсегда, с износом", "永久，有磨损" },
    { "Definitivo sem desgaste", "Permanent, no wear", "Permanente sin desgaste", "Навсегда, без износа", "永久，无磨损" },
    { "Por prazo", "For a term", "Por plazo", "На срок", "限时" },
};

static std::map<std::string, const Texto*> g_porTexto;
static std::map<const void*, const char*> g_porEndereco[IDIOMAS];      // textos fixos do código: achados uma vez por idioma

static void MontarIndice() {
    if (!g_porTexto.empty()) {
        return;
    }
    for (size_t i = 0; i < sizeof(TEXTOS) / sizeof(TEXTOS[0]); i++) {
        g_porTexto[TEXTOS[i].pt] = &TEXTOS[i];
    }
}

static const char* NoIdioma(const Texto* texto, int idioma) {
    switch (idioma) {
        case IDIOMA_EN: return texto->en;
        case IDIOMA_ES: return texto->es;
        case IDIOMA_RU: return texto->ru;
        case IDIOMA_ZH: return texto->zh;
        default: return texto->pt;
    }
}

// Para os textos fixos do código. O endereço do texto serve de chave rápida: só a primeira vez procura na tabela.
const char* T(const char* pt) {
    if (g_idioma == IDIOMA_PT || !pt) {
        return pt;
    }
    std::map<const void*, const char*>& achados = g_porEndereco[g_idioma];
    std::map<const void*, const char*>::const_iterator ja = achados.find(pt);
    if (ja != achados.end()) {
        return ja->second;
    }
    MontarIndice();
    std::map<std::string, const Texto*>::const_iterator achado = g_porTexto.find(pt);
    const char* traduzido = achado == g_porTexto.end() ? pt : NoIdioma(achado->second, g_idioma);
    achados[pt] = traduzido;
    return traduzido;
}

// Para os textos que vêm de arquivo (rótulos do painel.txt): procura pelo conteúdo. O que a equipe escreveu e não
// está na tabela volta como está.
std::string Tr(const std::string& pt) {
    if (g_idioma == IDIOMA_PT || pt.empty()) {
        return pt;
    }
    MontarIndice();
    std::map<std::string, const Texto*>::const_iterator achado = g_porTexto.find(pt);
    return achado == g_porTexto.end() ? pt : std::string(NoIdioma(achado->second, g_idioma));
}

const char* Idioma_Nome(int idioma) {
    return idioma >= 0 && idioma < IDIOMAS ? NOMES[idioma] : NOMES[0];
}

const char* Idioma_Codigo(int idioma) {
    return idioma >= 0 && idioma < IDIOMAS ? CODIGOS[idioma] : CODIGOS[0];
}

int Idioma_PeloCodigo(const std::string& codigo) {
    for (int i = 0; i < IDIOMAS; i++) {
        if (codigo == CODIGOS[i]) {
            return i;
        }
    }
    return -1;
}

// ---- as respostas do servidor ----------------------------------------------------------------------------------------
// Os comandos de administrador respondem em português, de dentro do emulador. O console traduz a resposta na hora
// de mostrar: cada linha desta tabela é uma resposta conhecida, e "{}" vale por qualquer trecho (um apelido, um
// número, o nome de um item), que volta no mesmo lugar. Resposta que não está aqui aparece como veio.
static const Texto RESPOSTAS[] = {
    { "[Executado] {}", "[Done] {}", "[Hecho] {}", "[Выполнено] {}", "[已执行] {}" },
    { "[Não executado] {}", "[Not done] {}", "[No hecho] {}", "[Не выполнено] {}", "[未执行] {}" },
    { "[Sem resposta] {}", "[No reply] {}", "[Sin respuesta] {}", "[Нет ответа] {}", "[无响应] {}" },
    { "Chances de {}: {} prêmios, ajustadas pela equipe", "Odds of {}: {} prizes, adjusted by the staff", "Probabilidades de {}: {} premios, ajustadas por el equipo", "Шансы {}: призов {}, изменены командой", "{} 的概率：{} 个奖品，已由团队调整" },
    { "Chances de {}: {} prêmios, as originais do jogo", "Odds of {}: {} prizes, the game's original ones", "Probabilidades de {}: {} premios, las originales del juego", "Шансы {}: призов {}, оригинальные", "{} 的概率：{} 个奖品，游戏原版" },
    { "Chances de {} ajustadas. Valem para os próximos sorteios", "Odds of {} adjusted. They apply to the next draws", "Probabilidades de {} ajustadas. Valen para los próximos sorteos", "Шансы {} изменены. Действуют для следующих розыгрышей", "{} 的概率已调整。对之后的抽取生效" },
    { "{} voltou às chances originais do jogo", "{} is back to the game's original odds", "{} volvió a las probabilidades originales del juego", "{}: возвращены оригинальные шансы игры", "{} 已恢复游戏原版概率" },
    { "{} já estava com as chances originais do jogo", "{} already had the game's original odds", "{} ya tenía las probabilidades originales del juego", "{}: шансы уже были оригинальными", "{} 本来就是游戏原版概率" },
    { "Faltou o nome interno da caixa. Para achar: /remote premios texto", "The internal name of the box is missing. To find it: /remote premios text", "Falta el nombre interno de la caja. Para hallarlo: /remote premios texto", "Не указано внутреннее имя коробки. Чтобы найти: /remote premios текст", "缺少箱子的内部名称。查找方法：/remote premios 文字" },
    { "Nenhuma caixa com esse nome interno. Para achar: /remote premios texto", "No box with that internal name. To find it: /remote premios text", "Ninguna caja con ese nombre interno. Para hallarlo: /remote premios texto", "Нет коробки с таким внутренним именем. Чтобы найти: /remote premios текст", "没有这个内部名称的箱子。查找方法：/remote premios 文字" },
    { "Grupo não encontrado nessa caixa", "Group not found in that box", "Grupo no encontrado en esa caja", "В этой коробке нет такой группы", "这个箱子里没有该分组" },
    { "Os pesos não conferem com os prêmios do grupo", "The weights do not match the prizes of the group", "Los pesos no coinciden con los premios del grupo", "Веса не соответствуют призам группы", "权重与该组的奖品不一致" },
    { "Garantia inválida", "Invalid guarantee", "Garantía no válida", "Неверная гарантия", "保底数值无效" },
    { "Conquista entregue", "Achievement delivered", "Logro entregado", "Достижение выдано", "成就已发放" },
    { "Conquista entregue a {} jogadores", "Achievement delivered to {} players", "Logro entregado a {} jugadores", "Достижение выдано игрокам: {}", "成就已发放给 {} 名玩家" },
    { "{} a caminho de {}. Chega em até 10 segundos", "{} on its way to {}. It arrives within 10 seconds", "{} en camino a {}. Llega en hasta 10 segundos", "{} отправлено игроку {}. Придёт в течение 10 секунд", "{} 正在发给 {}。最多 10 秒到达" },
    { "{} entregue a {} jogadores", "{} delivered to {} players", "{} entregado a {} jugadores", "{} выдано игрокам: {}", "{} 已发放给 {} 名玩家" },
    { "Capturas de tela pedidas", "Screenshots requested", "Capturas de pantalla solicitadas", "Снимки экрана запрошены", "已请求截图" },
    { "Jogador {} bloqueado", "Player {} banned", "Jugador {} bloqueado", "Игрок {} заблокирован", "玩家 {} 已封禁" },
    { "Jogador {} desconectado do servidor", "Player {} disconnected from the server", "Jugador {} desconectado del servidor", "Игрок {} отключён от сервера", "玩家 {} 已从服务器断开" },
    { "Jogador {} já estava bloqueado", "Player {} was already banned", "El jugador {} ya estaba bloqueado", "Игрок {} уже был заблокирован", "玩家 {} 之前已被封禁" },
    { "Jogador {} virou observador", "Player {} is now a spectator", "El jugador {} ahora es observador", "Игрок {} стал наблюдателем", "玩家 {} 已成为观察者" },
    { "Jogador {} voltou a ser jogador", "Player {} is a player again", "El jugador {} vuelve a ser jugador", "Игрок {} снова стал игроком", "玩家 {} 已恢复为普通玩家" },
    { "Jogadores conectados: {}", "Players online: {}", "Jugadores conectados: {}", "Игроков в сети: {}", "在线玩家：{}" },
    { "Missão da sala trocada", "Room mission changed", "Misión de la sala cambiada", "Миссия комнаты изменена", "房间任务已更换" },
    { "Você agora comanda a sala", "You now own the room", "Ahora mandas en la sala", "Теперь вы владелец комнаты", "你现在是房主" },
    { "{} missões. Para trocar a da sua sala: /remote funmap número", "{} missions. To change your room's mission: /remote funmap number", "{} misiones. Para cambiar la de tu sala: /remote funmap número", "Миссий: {}. Чтобы сменить миссию своей комнаты: /remote funmap номер", "{} 个任务。更换你房间的任务：/remote funmap 编号" },
    { "Prêmios da {}, do mais raro ao mais comum:", "Prizes of {}, from rarest to most common:", "Premios de {}, del más raro al más común:", "Призы из {}, от самого редкого к самому частому:", "{} 的奖品，从最稀有到最常见：" },
    { "Caixas de {} com arma Gold:", "Boxes of {} with a Gold weapon:", "Cajas de {} con arma Gold:", "Коробки игрока {} с оружием Gold:", "{} 的含 Gold 武器的箱子：" },
    { "{} não tem caixa com arma Gold na contagem", "{} has no box with a Gold weapon in the count", "{} no tiene cajas con arma Gold en el recuento", "У игрока {} нет коробок с оружием Gold в счётчике", "{} 的计数中没有含 Gold 武器的箱子" },
    { "A partida desta sala não está em andamento", "This room's match is not running", "La partida de esta sala no está en curso", "Матч этой комнаты не идёт", "这个房间的对局没有在进行" },
    { "A partida não está em andamento", "The match is not running", "La partida no está en curso", "Матч не идёт", "对局没有在进行" },
    { "Conquista não encontrada. Para achar o número: /remote findachievements texto", "Achievement not found. To find the number: /remote findachievements text", "Logro no encontrado. Para hallar el número: /remote findachievements texto", "Достижение не найдено. Чтобы найти номер: /remote findachievements текст", "未找到成就。查找编号：/remote findachievements 文字" },
    { "Este canal não tem lista de missões PvE", "This channel has no PvE mission list", "Este canal no tiene lista de misiones PvE", "В этом канале нет списка PvE-миссий", "这个频道没有 PvE 任务列表" },
    { "Este item não se entrega por comando: {}", "This item cannot be delivered by command: {}", "Este objeto no se entrega por comando: {}", "Этот предмет нельзя выдать командой: {}", "这个物品不能用命令发放：{}" },
    { "Faltou o apelido do jogador", "The player's nickname is missing", "Falta el apodo del jugador", "Не указан ник игрока", "缺少玩家昵称" },
    { "Faltou o nome da caixa. Exemplo: /remote premios m249", "The box name is missing. Example: /remote premios m249", "Falta el nombre de la caja. Ejemplo: /remote premios m249", "Не указано название коробки. Пример: /remote premios m249", "缺少箱子名称。示例：/remote premios m249" },
    { "Faltou o texto. Exemplo: /remote findachievements dano", "The text is missing. Example: /remote findachievements dano", "Falta el texto. Ejemplo: /remote findachievements dano", "Не указан текст. Пример: /remote findachievements dano", "缺少文字。示例：/remote findachievements dano" },
    { "Faltou o texto. Exemplo: /remote item gold", "The text is missing. Example: /remote item gold", "Falta el texto. Ejemplo: /remote item gold", "Не указан текст. Пример: /remote item gold", "缺少文字。示例：/remote item gold" },
    { "Item não encontrado. Para procurar pelo nome: /remote item texto", "Item not found. To search by name: /remote item text", "Objeto no encontrado. Para buscar por nombre: /remote item texto", "Предмет не найден. Поиск по названию: /remote item текст", "未找到物品。按名称查找：/remote item 文字" },
    { "Jogador {} não encontrado", "Player {} not found", "Jugador {} no encontrado", "Игрок {} не найден", "未找到玩家 {}" },
    { "Jogador {} não está na sua sala", "Player {} is not in your room", "El jugador {} no está en tu sala", "Игрок {} не в вашей комнате", "玩家 {} 不在你的房间" },
    { "Jogador não encontrado", "Player not found", "Jugador no encontrado", "Игрок не найден", "未找到玩家" },
    { "Missão não encontrada. Digite /remote funmap para ver a lista", "Mission not found. Type /remote funmap to see the list", "Misión no encontrada. Escribe /remote funmap para ver la lista", "Миссия не найдена. Введите /remote funmap, чтобы увидеть список", "未找到任务。输入 /remote funmap 查看列表" },
    { "Nenhum item com esse texto. Tente um pedaço menor do nome", "No item with that text. Try a shorter piece of the name", "Ningún objeto con ese texto. Prueba con un trozo más corto del nombre", "Нет предметов с таким текстом. Попробуйте более короткую часть названия", "没有包含该文字的物品。请尝试更短的名称片段" },
    { "Nenhuma caixa com esse texto. Tente um pedaço menor do nome", "No box with that text. Try a shorter piece of the name", "Ninguna caja con ese texto. Prueba con un trozo más corto del nombre", "Нет коробок с таким текстом. Попробуйте более короткую часть названия", "没有包含该文字的箱子。请尝试更短的名称片段" },
    { "Nenhuma conquista com esse texto", "No achievement with that text", "Ningún logro con ese texto", "Нет достижений с таким текстом", "没有包含该文字的成就" },
    { "O banco de dados devolveu um erro", "The database returned an error", "La base de datos devolvió un error", "База данных вернула ошибку", "数据库返回了错误" },
    { "O comando deu erro dentro do emulador. O erro está no registro do Masterserver", "The command failed inside the emulator. The error is in the Masterserver log", "El comando falló dentro del emulador. El error está en el registro del Masterserver", "Команда завершилась с ошибкой внутри эмулятора. Ошибка записана в журнале Masterserver", "命令在模拟器内部出错。错误记录在 Masterserver 的日志中" },
    { "O emulador não tem os prêmios dessa caixa", "The emulator does not have the prizes of that box", "El emulador no tiene los premios de esa caja", "В эмуляторе нет призов этой коробки", "模拟器没有这个箱子的奖品" },
    { "O jogador não está na sua sala", "The player is not in your room", "El jugador no está en tu sala", "Игрок не в вашей комнате", "该玩家不在你的房间" },
    { "O servidor de partida desta sala não está registrado", "This room's match server is not registered", "El servidor de partida de esta sala no está registrado", "Сервер матча этой комнаты не зарегистрирован", "这个房间的对局服务器未注册" },
    { "Prazo inválido. Exemplos: 7d, 12h, 1m", "Invalid duration. Examples: 7d, 12h, 1m", "Plazo no válido. Ejemplos: 7d, 12h, 1m", "Неверный срок. Примеры: 7d, 12h, 1m", "期限无效。示例：7d、12h、1m" },
    { "Quantidade inválida", "Invalid amount", "Cantidad no válida", "Неверное количество", "数量无效" },
    { "Tipo desconhecido. Use d, e, q ou u. Exemplos em /remote ajuda giveitem", "Unknown type. Use d, e, q or u. Examples in /remote ajuda giveitem", "Tipo desconocido. Usa d, e, q o u. Ejemplos en /remote ajuda giveitem", "Неизвестный тип. Используйте d, e, q или u. Примеры: /remote ajuda giveitem", "未知类型。请使用 d、e、q 或 u。示例见 /remote ajuda giveitem" },
    { "Unidade de prazo inválida. Use d (dias), h (horas) ou m (meses)", "Invalid duration unit. Use d (days), h (hours) or m (months)", "Unidad de plazo no válida. Usa d (días), h (horas) o m (meses)", "Неверная единица срока. Используйте d (дни), h (часы) или m (месяцы)", "期限单位无效。请使用 d（天）、h（小时）或 m（月）" },
    { "Uso: /remote giveachievement apelido número. Exemplo: /remote giveachievement Fulano 51", "Usage: /remote giveachievement nickname number. Example: /remote giveachievement Fulano 51", "Uso: /remote giveachievement apodo número. Ejemplo: /remote giveachievement Fulano 51", "Использование: /remote giveachievement ник номер. Пример: /remote giveachievement Fulano 51", "用法：/remote giveachievement 昵称 编号。示例：/remote giveachievement Fulano 51" },
    { "Uso: /remote giveitem apelido item tipo valor. Exemplos em /remote ajuda giveitem", "Usage: /remote giveitem nickname item type value. Examples in /remote ajuda giveitem", "Uso: /remote giveitem apodo objeto tipo valor. Ejemplos en /remote ajuda giveitem", "Использование: /remote giveitem ник предмет тип значение. Примеры: /remote ajuda giveitem", "用法：/remote giveitem 昵称 物品 类型 数值。示例见 /remote ajuda giveitem" },
    { "Uso: /remote screen apelido escalaL escalaA. Exemplo: /remote screen Fulano 1 1", "Usage: /remote screen nickname scaleW scaleH. Example: /remote screen Fulano 1 1", "Uso: /remote screen apodo escalaAncho escalaAlto. Ejemplo: /remote screen Fulano 1 1", "Использование: /remote screen ник масштабШ масштабВ. Пример: /remote screen Fulano 1 1", "用法：/remote screen 昵称 宽比例 高比例。示例：/remote screen Fulano 1 1" },
    { "Você não está em um canal", "You are not in a channel", "No estás en un canal", "Вы не в канале", "你不在任何频道中" },
    { "Você não está em uma sala", "You are not in a room", "No estás en una sala", "Вы не в комнате", "你不在任何房间中" },
    { "O servidor de partida não confirmou o pedido. Ele foi reiniciado depois da instalação da ponte?", "The match server did not confirm the request. Was it restarted after the bridge was installed?", "El servidor de partida no confirmó la petición. ¿Se reinició después de instalar el puente?", "Сервер матча не подтвердил запрос. Его перезапускали после установки моста?", "对局服务器没有确认请求。安装桥接之后重启过它吗？" },
    { "Comando não encontrado. Digite /remote ajuda para ver a lista", "Command not found. Type /remote ajuda to see the list", "Comando no encontrado. Escribe /remote ajuda para ver la lista", "Команда не найдена. Введите /remote ajuda, чтобы увидеть список", "未找到命令。输入 /remote ajuda 查看列表" },
    { "Não existe o comando {}. Digite /remote ajuda para ver a lista", "There is no command {}. Type /remote ajuda to see the list", "No existe el comando {}. Escribe /remote ajuda para ver la lista", "Команды {} не существует. Введите /remote ajuda, чтобы увидеть список", "没有 {} 这个命令。输入 /remote ajuda 查看列表" },
    { "{} comandos. Para os detalhes e os exemplos de um deles: /remote ajuda nome", "{} commands. For the details and the examples of one of them: /remote ajuda name", "{} comandos. Para los detalles y los ejemplos de uno de ellos: /remote ajuda nombre", "Команд: {}. Подробности и примеры по одной из них: /remote ajuda имя", "{} 个命令。查看其中一个的详情和示例：/remote ajuda 名称" },
    { "{} itens, mostrando 8. Escreva mais letras para afinar", "{} items, showing 8. Type more letters to narrow it down", "{} objetos, mostrando 8. Escribe más letras para afinar", "Предметов: {}, показано 8. Введите больше букв, чтобы уточнить", "{} 个物品，显示 8 个。多输入几个字母以缩小范围" },
    { "{} itens", "{} items", "{} objetos", "Предметов: {}", "{} 个物品" },
    { "{} item", "{} item", "{} objeto", "Предметов: {}", "{} 个物品" },
    { "{} conquistas, mostrando 12. Escreva mais letras para afinar", "{} achievements, showing 12. Type more letters to narrow it down", "{} logros, mostrando 12. Escribe más letras para afinar", "Достижений: {}, показано 12. Введите больше букв, чтобы уточнить", "{} 个成就，显示 12 个。多输入几个字母以缩小范围" },
    { "{} conquistas", "{} achievements", "{} logros", "Достижений: {}", "{} 个成就" },
    { "{} conquista", "{} achievement", "{} logro", "Достижений: {}", "{} 个成就" },
    { "{} caixas com esse texto, mostrando 8. Repita com o nome interno de uma delas", "{} boxes with that text, showing 8. Repeat with the internal name of one of them", "{} cajas con ese texto, mostrando 8. Repite con el nombre interno de una de ellas", "Коробок с таким текстом: {}, показано 8. Повторите с внутренним именем одной из них", "{} 个箱子包含该文字，显示 8 个。请用其中一个的内部名称重试" },
    { "{} caixas com esse texto. Repita com o nome interno de uma delas", "{} boxes with that text. Repeat with the internal name of one of them", "{} cajas con ese texto. Repite con el nombre interno de una de ellas", "Коробок с таким текстом: {}. Повторите с внутренним именем одной из них", "{} 个箱子包含该文字。请用其中一个的内部名称重试" },
};

// O texto casa com o molde? Os trechos que ficaram no lugar de cada "{}" saem em "trechos".
static bool Casa(const char* molde, const std::string& texto, std::vector<std::string>& trechos) {
    trechos.clear();
    size_t noTexto = 0;
    const char* p = molde;
    bool depoisDeUmTrecho = false;
    for (;;) {
        const char* marca = strstr(p, "{}");
        std::string fixo = marca ? std::string(p, (size_t)(marca - p)) : std::string(p);
        if (!depoisDeUmTrecho) {
            if (texto.compare(0, fixo.size(), fixo) != 0) {
                return false;
            }
            noTexto = fixo.size();
        } else if (!marca) {
            // a última parte fixa tem de ser o fim do texto
            if (texto.size() < noTexto + fixo.size() || texto.compare(texto.size() - fixo.size(), fixo.size(), fixo) != 0) {
                return false;
            }
            trechos.push_back(texto.substr(noTexto, texto.size() - fixo.size() - noTexto));
            noTexto = texto.size();
        } else {
            size_t onde = fixo.empty() ? std::string::npos : texto.find(fixo, noTexto);
            if (onde == std::string::npos) {
                return false;
            }
            trechos.push_back(texto.substr(noTexto, onde - noTexto));
            noTexto = onde + fixo.size();
        }
        if (!marca) {
            break;
        }
        depoisDeUmTrecho = true;
        p = marca + 2;
    }
    return noTexto == texto.size();
}

static std::string EmNoFundo(const char* texto, int idioma, int fundo) {
    if (!texto || !*texto || idioma < 0 || idioma >= IDIOMAS) {
        return texto ? texto : "";
    }
    // um texto inteiro da tabela, escrito em qualquer um dos idiomas
    for (size_t i = 0; i < sizeof(TEXTOS) / sizeof(TEXTOS[0]); i++) {
        for (int origem = 0; origem < IDIOMAS; origem++) {
            if (strcmp(NoIdioma(&TEXTOS[i], origem), texto) == 0) {
                return NoIdioma(&TEXTOS[i], idioma);
            }
        }
    }
    // uma resposta do servidor
    std::string inteiro = texto;
    std::vector<std::string> trechos;
    for (size_t i = 0; i < sizeof(RESPOSTAS) / sizeof(RESPOSTAS[0]); i++) {
        for (int origem = 0; origem < IDIOMAS; origem++) {
            if (!Casa(NoIdioma(&RESPOSTAS[i], origem), inteiro, trechos)) {
                continue;
            }
            std::string saida;
            size_t usado = 0;
            for (const char* p = NoIdioma(&RESPOSTAS[i], idioma); *p; p++) {
                if (p[0] == '{' && p[1] == '}' && usado < trechos.size()) {
                    // o trecho pode ser, ele mesmo, uma resposta conhecida: "[Executado] Conquista entregue"
                    saida += fundo < 2 ? EmNoFundo(trechos[usado].c_str(), idioma, fundo + 1) : trechos[usado];
                    usado++;
                    p++;
                } else {
                    saida += *p;
                }
            }
            return saida;
        }
    }
    return inteiro;
}

// O mesmo texto em outro idioma. Serve para texto da tabela e para resposta do servidor; o que não é conhecido
// volta como veio. É com isto que o console reescreve as linhas que já estão na tela quando o idioma muda.
std::string Idioma_Em(const char* texto, int idioma) {
    return EmNoFundo(texto, idioma, 0);
}

// Todas as letras que a tabela usa num idioma, numa cadeia só: é com ela que a folha de letras sabe quais
// caracteres chineses carregar, em vez de carregar os milhares que a fonte tem.
std::string Idioma_Letras(int idioma) {
    std::string todas;
    for (size_t i = 0; i < sizeof(TEXTOS) / sizeof(TEXTOS[0]); i++) {
        todas += NoIdioma(&TEXTOS[i], idioma);
    }
    for (size_t i = 0; i < sizeof(RESPOSTAS) / sizeof(RESPOSTAS[0]); i++) {
        todas += NoIdioma(&RESPOSTAS[i], idioma);
    }
    for (int i = 0; i < IDIOMAS; i++) {
        todas += NOMES[i];
    }
    return todas;
}
