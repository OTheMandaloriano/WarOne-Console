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
    { "Variáveis", "Variables", "Variables", "Переменные", "变量" },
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

    // ---- aba Console
    { "Digite o nome de uma variável para ver o valor, ou nome e valor para mudar. Exemplo: cl_fov 80",
      "Type the name of a variable to see its value, or name and value to change it. Example: cl_fov 80",
      "Escribe el nombre de una variable para ver su valor, o nombre y valor para cambiarla. Ejemplo: cl_fov 80",
      "Введите имя переменной, чтобы увидеть значение, или имя и значение, чтобы изменить. Пример: cl_fov 80",
      "输入变量名查看它的值，或输入变量名和值来修改。示例：cl_fov 80" },
    { "Comandos de administrador vão para o servidor. Exemplos: pausar, soltar, item gold, ajuda",
      "Admin commands go to the server. Examples: pausar, soltar, item gold, ajuda",
      "Los comandos de administrador van al servidor. Ejemplos: pausar, soltar, item gold, ajuda",
      "Команды администратора уходят на сервер. Примеры: pausar, soltar, item gold, ajuda",
      "管理员命令会发往服务器。示例：pausar、soltar、item gold、ajuda" },
    { "Tab completa o nome. Seta para cima repete o que já foi digitado. Esc ou %s fecha.",
      "Tab completes the name. The up arrow repeats what was typed before. Esc or %s closes.",
      "Tab completa el nombre. La flecha arriba repite lo ya escrito. Esc o %s cierra.",
      "Tab дополняет имя. Стрелка вверх повторяет введённое раньше. Esc или %s закрывает.",
      "Tab 补全名称。上方向键重复之前输入的内容。Esc 或 %s 关闭。" },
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
    { "Tipo", "Type", "Tipo", "Тип", "类型" },
    { "Procurar pelo nome", "Search by name", "Buscar por nombre", "Поиск по имени", "按名称搜索" },
    { "Só as que dá para mudar", "Only the ones that can be changed", "Solo las que se pueden cambiar", "Только те, что можно менять", "只显示可以修改的" },
    { "Reler do jogo", "Read from the game again", "Volver a leer del juego", "Перечитать из игры", "从游戏重新读取" },
    { "%d de %d variáveis", "%d of %d variables", "%d de %d variables", "%d из %d переменных", "%d / %d 个变量" },
    { "%s, agora em %s", "%s, currently %s", "%s, ahora en %s", "%s, сейчас %s", "%s，当前为 %s" },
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
    { "Para abrir e fechar: %s (aspas é a tecla embaixo do Esc). Esc também fecha. Com o console aberto, Shift mais a tecla das aspas escreve as aspas em vez de fechar. Enquanto ele está aberto o jogo não recebe teclado nem mouse.",
      "To open and close: %s (the quote key is the one below Esc). Esc also closes. With the console open, Shift plus the quote key types the quote instead of closing. While it is open the game gets no keyboard or mouse.",
      "Para abrir y cerrar: %s (comillas es la tecla debajo de Esc). Esc también cierra. Con la consola abierta, Shift más la tecla de comillas escribe las comillas en vez de cerrar. Mientras está abierta el juego no recibe teclado ni ratón.",
      "Чтобы открыть и закрыть: %s (клавиша кавычки находится под Esc). Esc тоже закрывает. При открытой консоли Shift вместе с клавишей кавычки вводит кавычку, а не закрывает. Пока консоль открыта, игра не получает клавиатуру и мышь.",
      "打开和关闭：%s（引号键是 Esc 下方的按键）。Esc 也可以关闭。控制台打开时，Shift 加引号键会输入引号，而不是关闭。控制台打开期间，游戏收不到键盘和鼠标输入。" },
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
    { "Teclado e mouse do jogo seguros enquanto o console está aberto", "Game keyboard and mouse are held while the console is open",
      "Teclado y ratón del juego retenidos mientras la consola está abierta", "Клавиатура и мышь игры удерживаются, пока консоль открыта",
      "控制台打开期间，游戏的键盘和鼠标输入被拦截" },
    { "Ainda não vi o jogo ler o teclado pelo DirectInput: pode ser que ele receba o que você digita",
      "I have not seen the game read the keyboard through DirectInput yet: it may receive what you type",
      "Aún no vi al juego leer el teclado por DirectInput: puede que reciba lo que escribes",
      "Я ещё не видел, чтобы игра читала клавиатуру через DirectInput: возможно, она получает то, что вы набираете",
      "还没有看到游戏通过 DirectInput 读取键盘：它可能会收到你输入的内容" },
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
    { "Comandos de administrador prontos", "Admin commands ready", "Comandos de administrador listos", "Команды администратора готовы", "管理员命令就绪" },
    { "Comandos de administrador indisponíveis", "Admin commands unavailable", "Comandos de administrador no disponibles", "Команды администратора недоступны", "管理员命令不可用" },
    { "Os comandos vão para o servidor pelo mesmo caminho do chat. Só as contas de administrador podem usar.",
      "The commands go to the server the same way chat does. Only admin accounts can use them.",
      "Los comandos van al servidor por el mismo camino del chat. Solo las cuentas de administrador pueden usarlos.",
      "Команды уходят на сервер тем же путём, что и чат. Пользоваться ими могут только учётные записи администраторов.",
      "命令走与聊天相同的通道发往服务器。只有管理员账号可以使用。" },
    { "Memória livre: %d,%d GB", "Free memory: %d.%d GB", "Memoria libre: %d,%d GB", "Свободно памяти: %d,%d ГБ", "可用内存：%d.%d GB" },
    { "Memória que o Windows ainda tem para entregar. Quando ela acaba, o jogo fecha sozinho: o console avisa antes.",
      "Memory Windows still has to hand out. When it runs out the game closes by itself: the console warns before that.",
      "Memoria que Windows aún puede entregar. Cuando se acaba, el juego se cierra solo: la consola avisa antes.",
      "Память, которую Windows ещё может выделить. Когда она заканчивается, игра закрывается сама: консоль предупреждает заранее.",
      "Windows 还能分配的内存。内存耗尽时游戏会自行关闭：控制台会提前给出提示。" },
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
    { "Sem resposta do servidor em 4 segundos. Confira se você está conectado e se a conta é de administrador.",
      "No reply from the server in 4 seconds. Check that you are connected and that the account is an admin one.",
      "Sin respuesta del servidor en 4 segundos. Comprueba que estás conectado y que la cuenta es de administrador.",
      "Сервер не ответил за 4 секунды. Проверьте, что вы подключены и что учётная запись принадлежит администратору.",
      "服务器在 4 秒内没有回复。请确认你已连接，并且账号是管理员账号。" },

    // ---- avisos de memória
    { "O jogo está quase sem espaço de memória (%d MB livres). Reinicie o jogo quando puder.",
      "The game is almost out of memory space (%d MB free). Restart the game when you can.",
      "El juego está casi sin espacio de memoria (%d MB libres). Reinicia el juego cuando puedas.",
      "У игры почти не осталось адресного пространства (свободно %d МБ). Перезапустите игру, когда сможете.",
      "游戏的内存空间快用完了（剩余 %d MB）。请在方便时重启游戏。" },
    { "Memória do Windows quase no fim: %d,%d GB livres. Feche programas pesados, ou o jogo pode fechar sozinho.",
      "Windows is almost out of memory: %d.%d GB free. Close heavy programs, or the game may close by itself.",
      "La memoria de Windows está casi agotada: %d,%d GB libres. Cierra programas pesados, o el juego puede cerrarse solo.",
      "Память Windows почти закончилась: свободно %d,%d ГБ. Закройте тяжёлые программы, иначе игра может закрыться сама.",
      "Windows 的内存快用完了：剩余 %d.%d GB。请关闭占用内存多的程序，否则游戏可能会自行关闭。" },
    { "Memória do Windows quase no fim: %d MB livres. Feche programas pesados, ou o jogo pode fechar sozinho.",
      "Windows is almost out of memory: %d MB free. Close heavy programs, or the game may close by itself.",
      "La memoria de Windows está casi agotada: %d MB libres. Cierra programas pesados, o el juego puede cerrarse solo.",
      "Память Windows почти закончилась: свободно %d МБ. Закройте тяжёлые программы, иначе игра может закрыться сама.",
      "Windows 的内存快用完了：剩余 %d MB。请关闭占用内存多的程序，否则游戏可能会自行关闭。" },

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

// Todas as letras que a tabela usa num idioma, numa cadeia só: é com ela que a folha de letras sabe quais
// caracteres chineses carregar, em vez de carregar os milhares que a fonte tem.
std::string Idioma_Letras(int idioma) {
    std::string todas;
    for (size_t i = 0; i < sizeof(TEXTOS) / sizeof(TEXTOS[0]); i++) {
        todas += NoIdioma(&TEXTOS[i], idioma);
    }
    for (int i = 0; i < IDIOMAS; i++) {
        todas += NOMES[i];
    }
    return todas;
}
