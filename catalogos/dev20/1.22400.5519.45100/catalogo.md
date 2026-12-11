# Catálogo de comandos e funções Warface DEV20

Build documentada: `1.22400.5519.45100`. Gerado em 2026-12-11 por `ferramentas/gerar_catalogo_comandos_dev20.py`.

> Este catálogo separa nomes registrados em runtime, nomes encontrados em PAKs e comandos administrativos. A ocorrência de um nome em um PAK não prova que esteja registrado, permitido ou ativo na sessão atual.

## Como consultar a console nativa pelo WarOne

| Entrada | O que faz | Evidência/limite |
|---|---|---|
| `?texto` | Pesquisa por substring os nomes de CVars e comandos da sessão, dentro do WarOne. `?hack` e `?help` são filtros de nome. | Usa as listas dinâmicas do `IConsole`; mostra até 160 resultados por consulta. |
| `nome` | Lê e mostra o valor atual de uma CVar. | O valor é lido do `ICVar` em runtime. |
| `nome valor` | Pede a alteração de uma CVar registrada. | O motor valida flags, tipo e autoridade; o WarOne mostra readback. |
| `comando argumentos` | Executa um comando que consta na árvore do `IConsole`. | Nomes não registrados são recusados; a saída síncrona é capturada pelo sink. |
| `comando ?` | Pede a ajuda nativa do comando ou CVar selecionado. | A resposta só existe se a build tiver registrado texto de ajuda. |
| `warone help` | Mostra ajuda da interface WarOne. | Comando local, não enviado ao jogo. |
| `/remote comando` | Envia um comando administrativo ao Masterserver via XMPP. | Não é comando da console nativa nem do DedicatedServer. |

A aba **Variáveis → Árvore do console** enumera nomes atuais; a aba **Cheats** e o painel mostram funções curadas com estado de validação. O WarOne usa `IConsole::VisitVariables`, a árvore de comandos e `IConsole::ExecuteString`; a saída de `comando ?` usa `IConsole::AddOutputPrintSink`.

A API documenta comandos, CVars, `comando ?` e o sink de saída na [referência IConsole do CRYENGINE](https://www.cryengine.com/docs/static/engines/cryengine-3/categories/17399809/pages/17074726) e na [referência IOutputPrintSink](https://www.cryengine.com/docs/static/engines/cryengine-3/categories/17399809/pages/17074907). A assinatura e os slots usados pelo WarOne foram conferidos na CrySystem.dll DEV20 com IDA.

### Funções do IConsole usadas pelo WarOne

| Função | Para que serve no WarOne |
|---|---|
| `VisitVariables` | Enumera CVars registradas na sessão, com valor e flags atuais. |
| `GetCVar` | Resolve uma CVar pelo nome para readback. |
| `LookupCommand` e árvore interna | Confirma nomes de comando registrados antes de executar; a travessia atual lê a árvore RB. |
| `ExecuteString` | Executa CVar/comando dentro do motor, em modo silencioso para não ecoar na UI nativa. |
| `AddOutputPrintSink` / `RemoveOutputPrintSink` | Captura e solta o callback que entrega texto do motor ao histórico WarOne. |

## Comandos internos do WarOne

| Nome | Função |
|---|---|
| `?texto` | Busca local nomes de CVars/comandos. |
| `warone`, `warone help`, `ajuda-warone`, `ajuda-console` | Ajuda local do WarOne. |
| `limpar`, `clear` | Limpa o histórico visível, preservando o histórico de entrada. |
| `procurar texto` | Busca CVars pelo nome. `?texto` também procura comandos. |
| `fechar`, `Esc` | Fecha o overlay. |
| `Tab`, `↑`, `↓` | Completa o primeiro nome e percorre o histórico de entrada. |

## Nomes observados em capturas de runtime

Estes nomes aparecem nas capturas `?hack`/`?help` fornecidas en una prueba. Valores são os vistos na captura, não defaults universais.

| Nome | Tipo observado | Valor visto | Descrição confirmada |
|---|---|---:|---|
| `cl_hack_sway` | CVar | `0` | Captura de runtime |
| `g_hack_magnet_offset` | CVar | `10` | Captura de runtime |
| `dumpSMHelpersInfo` | Comando | `n/a` | Captura de runtime; efeito não documentado |
| `es_helpers` | CVar | `0` | Captura de runtime; efeito não documentado |
| `p_draw_helpers` | CVar | `0` | Captura de runtime; efeito não documentado |
| `p_draw_helpers_num` | CVar | `0` | Captura de runtime; efeito não documentado |
| `p_draw_helpers_opacity` | CVar | `0` | Captura de runtime; efeito não documentado |
| `r_BeamHelpers` | CVar | `0` | Captura de runtime; confirmar grafia/registro runtime |
| `theme_help_mode` | CVar | `0` | Captura de runtime; efeito não documentado |
| `ui_weapon_helpers` | CVar | `0` | Captura de runtime; efeito não documentado |
| `validateHelpers` | Comando | `n/a` | Captura de runtime; efeito não documentado |
| `g_position_hack_test` | Comando | `n/a` | Captura de runtime; efeito não documentado |
| `hack_hit_actor` | Comando | `n/a` | Captura de runtime; sintaxe não documentada |
| `hack_pos_dir_clear` | Comando | `n/a` | Captura de runtime; efeito não documentado |
| `hack_pos_dir_save` | Comando | `n/a` | Captura de runtime; efeito não documentado |

## Ações e controles do painel WarOne

O painel tem 13 grupos e 118 controles. As descrições abaixo preservam o texto e o estado de evidência do arquivo-fonte `dll/dados/painel-dev20.txt`.

### Partida

| Tipo | Ação | Comando/CVar | Descrição e estado |
|---|---|---|---|
| `botao` | Ajuda dos comandos administrativos | `/remote help` | Sem descrição adicional na fonte do painel. |
| `botao` | Pausar inimigos | `/remote pausar` | Sem descrição adicional na fonte do painel. |
| `botao` | Soltar inimigos | `/remote soltar` | Sem descrição adicional na fonte do painel. |
| `botao` | Virar dono da sala | `/remote king` | Sem descrição adicional na fonte do painel. |
| `botao` | Jogadores conectados | `/remote online` | Sem descrição adicional na fonte do painel. |
| `botao` | Trocar a missão da sala | `/remote funmap {missão:missoes}` | Sem descrição adicional na fonte do painel. |
| `botao` | Jogador para observador | `/remote observer {apelido}` | Sem descrição adicional na fonte do painel. |
| `botao` | Capturar a tela | `/remote screen {apelido} {escalaL} {escalaA}` | Sem descrição adicional na fonte do painel. |

### Itens

| Tipo | Ação | Comando/CVar | Descrição e estado |
|---|---|---|---|
| `entrega` | Entregar arma | `armas` | Sem descrição adicional na fonte do painel. |
| `entrega` | Entregar equipamento | `equipamentos` | Sem descrição adicional na fonte do painel. |
| `entrega` | Entregar qualquer item | `itens` | Sem descrição adicional na fonte do painel. |
| `botao` | Dar experiência | `/remote giveitem {apelido} exp_item_01 q {quantidade}` | Sem descrição adicional na fonte do painel. |
| `botao` | Dar GP | `/remote giveitem {apelido} game_money_item_01 q {quantidade}` | Sem descrição adicional na fonte do painel. |
| `botao` | Dar Crown | `/remote giveitem {apelido} crown_money_item_01 q {quantidade}` | Sem descrição adicional na fonte do painel. |
| `botao` | Abrir caixa | `/remote giveitem {apelido} {caixa:caixas} u 0` | A caixa é aberta e os prêmios são entregues na hora |

### Warbox

| Tipo | Ação | Comando/CVar | Descrição e estado |
|---|---|---|---|
| `botao` | Ver prêmios | `/remote premios {caixa:caixas}` | Sem descrição adicional na fonte do painel. |
| `botao` | Contagem da garantia do jogador | `/remote caixas {apelido}` | Sem descrição adicional na fonte do painel. |

### Conquistas

| Tipo | Ação | Comando/CVar | Descrição e estado |
|---|---|---|---|
| `botao` | Procurar conquista | `/remote findachievements {texto}` | Sem descrição adicional na fonte do painel. |
| `botao` | Entregar conquista | `/remote giveachievement {apelido} {conquista:conquistas}` | Sem descrição adicional na fonte do painel. |

### Jogadores

| Tipo | Ação | Comando/CVar | Descrição e estado |
|---|---|---|---|
| `botao` | Desconectar | `/remote kick {apelido}` | Sem descrição adicional na fonte do painel. |
| `botao` | Bloquear conta | `/remote ban {apelido}` | Duração definida pelo backend |

### Combate

| Tipo | Ação | Comando/CVar | Descrição e estado |
|---|---|---|---|
| `nota` | Nota | `` | Comandos candidatos. cl_ds_command aparece em presets de testmode do PAK; disponibilidade no cliente de produção ainda não foi confirmada. |
| `botao` | Ativar cheats da sessão local | `cl_ds_command g_cheats 1` | Pode habilitar CVars de desenvolvimento se o servidor aceitar; não desativa o anti-cheat nem evita alertas como CHEAT: library_location. |
| `botao` | Desativar cheats da sessão local | `cl_ds_command g_cheats 0` | Envia 0 ao servidor local; não interfere no anti-cheat. |
| `botao` | Ativar imortalidade | `cl_ds_command g_godMode 1` | Relato de teste em sessão local; efeito não confirmado independentemente. |
| `botao` | Desativar imortalidade | `cl_ds_command g_godMode 0` | Sem descrição adicional na fonte do painel. |
| `botao` | Stamina ilimitada | `g_unlimitedstamina 1` | Relato de teste; efeito não confirmado independentemente; redefina para 0 ao terminar. |
| `botao` | Stamina normal | `g_unlimitedstamina 0` | Sem descrição adicional na fonte do painel. |
| `botao` | Remover dispersão | `cl_hack_spread 1` | Relato de teste; efeito não confirmado independentemente. |
| `botao` | Restaurar dispersão | `cl_hack_spread 0` | Sem descrição adicional na fonte do painel. |
| `botao` | Remover recuo | `cl_hack_recoil 2` | Relato de teste; efeito não confirmado independentemente. |
| `botao` | Restaurar recuo | `cl_hack_recoil 0` | Sem descrição adicional na fonte do painel. |
| `botao` | Recarga instantânea | `cl_hack_drop_shoots 2` | Relato de teste; efeito não confirmado independentemente. |
| `botao` | Restaurar recarga | `cl_hack_drop_shoots 0` | Sem descrição adicional na fonte do painel. |
| `botao` | Spread manual em zero | `cl_hack_spread_value 0` | Valor relato de teste; efeito ainda sem descrição independente. |
| `botao` | Oscilação horizontal em zero | `cl_hack_sway 0` | Captura DEV20 lista cl_hack_sway em 0. |
| `botao` | Câmera, eixo X em zero | `hack_camera_shift_x 0` | Valor relato de teste; experimental. |
| `botao` | Câmera, eixo Y em zero | `hack_camera_shift_y 0` | Valor relato de teste; experimental. |
| `botao` | Câmera, eixo Z em zero | `hack_camera_shift_z 0` | Valor relato de teste; experimental. |
| `botao` | Multiplicador de hit radius em 1 | `hack_hit_radius_mult 1` | Valor relato de teste; efeito sem documentação independente. |
| `botao` | Salvar posição e direção | `hack_pos_dir_save` | Teste observado. |
| `botao` | Limpar posição e direção | `hack_pos_dir_clear` | Teste observado. |
| `nota` | Nota | `` | Munição infinita: Um teste indicou que o atalho/comando é um apóstrofo simples ('), sem nome de CVar nem forma de desativar. Não envio uma sintaxe presumida. |

### Bots

| Tipo | Ação | Comando/CVar | Descrição e estado |
|---|---|---|---|
| `nota` | Nota | `` | Comandos candidatos. cl_ds_command aparece em presets de testmode; os demais são tentativas locais e dependem do registro da CVar no build. |
| `botao` | Atrair bots, ligar | `g_hack_magnet 1` | Relato de teste; efeito não confirmado independentemente contra bots. |
| `botao` | Atrair bots, desligar | `g_hack_magnet 0` | Sem descrição adicional na fonte do painel. |
| `botao` | Distância dos bots atraídos, valor 4 | `g_hack_magnet_offset 4` | Valor relato de teste. |
| `botao` | Distância dos bots atraídos, valor atual 10 | `g_hack_magnet_offset 10` | Captura DEV20 mostra o valor atual 10. |
| `botao` | Ajustar distância dos bots atraídos | `g_hack_magnet_offset {valor}` | Campo livre para ajuste. |
| `botao` | Wallshot, ligar | `cl_hack_wallshot 2` | Relato de teste; efeito não confirmado independentemente contra inimigos. |
| `botao` | Wallshot, desligar | `cl_hack_wallshot 0` | Sem descrição adicional na fonte do painel. |
| `botao` | Raycast de projéteis, ligar | `g_ray_bullet_hack 1` | Comando relatado; efeito não identificado. |
| `botao` | Raycast de projéteis, desligar | `g_ray_bullet_hack 0` | Sem descrição adicional na fonte do painel. |
| `botao` | Teste de position hack | `g_position_hack_test` | Comando relato de teste; sem efeito documentado. |
| `botao` | Desenhar posição de tiro dos bots | `cl_ds_command ai_draw_fire_pos 1` | Diagnóstico visual relato de teste. |
| `botao` | Ocultar posição de tiro dos bots | `cl_ds_command ai_draw_fire_pos 0` | Sem descrição adicional na fonte do painel. |
| `botao` | Desenhar goal pipe dos bots | `cl_ds_command ai_draw_goalpipe 1` | Diagnóstico visual relato de teste. |
| `botao` | Ocultar goal pipe dos bots | `cl_ds_command ai_draw_goalpipe 0` | Sem descrição adicional na fonte do painel. |
| `botao` | Desenhar alvo de atenção dos bots | `cl_ds_command ai_draw_attention_target 1` | Diagnóstico visual relato de teste. |
| `botao` | Ocultar alvo de atenção dos bots | `cl_ds_command ai_draw_attention_target 0` | Sem descrição adicional na fonte do painel. |
| `botao` | Bots ignoram o jogador | `cl_ds_command ai_ignoreplayer 1` | Relato de teste; efeito não confirmado independentemente. |
| `botao` | Bots voltam a ver o jogador | `cl_ds_command ai_ignoreplayer 0` | Sem descrição adicional na fonte do painel. |
| `botao` | Bots não atiram no jogador | `cl_ds_command ai_ignoreVisualStimulus 1` | Relato de teste; efeito não confirmado independentemente. |
| `botao` | Restaurar reação visual dos bots | `cl_ds_command ai_ignoreVisualStimulus 0` | Sem descrição adicional na fonte do painel. |
| `botao` | Parar atualização dos bots | `cl_ds_command ai_systemupdate 0` | Relato de teste; efeito não confirmado independentemente. |
| `botao` | Retomar atualização dos bots | `cl_ds_command ai_systemupdate 1` | Sem descrição adicional na fonte do painel. |

### Tela

| Tipo | Ação | Comando/CVar | Descrição e estado |
|---|---|---|---|
| `botao` | Mostrar informações de desempenho | `r_DisplayInfo 1` | FPS e outros dados, conforme o HUD do build. |
| `botao` | Ocultar informações de desempenho | `r_DisplayInfo 0` | Sem descrição adicional na fonte do painel. |
| `botao` | Mostrar últimas mensagens | `con_display_last_messages 1` | Relato de teste; efeito não confirmado independentemente. |
| `botao` | Ocultar últimas mensagens | `con_display_last_messages 0` | Sem descrição adicional na fonte do painel. |
| `botao` | Ajuda de comandos no console | `?hack` | Captura DEV20 mostra a lista retornada pelo console nativo. |

### Testes

| Tipo | Ação | Comando/CVar | Descrição e estado |
|---|---|---|---|
| `botao` | Congelar o tempo | `t_scale 0` | Relato de teste; efeito não confirmado independentemente. O valor 1 restaura a velocidade normal. |
| `botao` | Restaurar o tempo normal | `t_scale 1` | Sem descrição adicional na fonte do painel. |
| `botao` | Megadano, modo 2 | `cl_hack_megadamage 2` | Relato de teste: killbar apresenta corpo a corpo. |
| `botao` | Megadano, modo 1 | `cl_hack_megadamage 1` | Relato de teste: uma bala elimina, bots também. |
| `botao` | Desativar megadano | `cl_hack_megadamage 0` | Sem descrição adicional na fonte do painel. |
| `botao` | Simular atraso de rede | `net_packetextralag 1` | Teste observado; 0 restaura o padrão. |
| `botao` | Remover atraso simulado | `net_packetextralag 0` | Sem descrição adicional na fonte do painel. |
| `botao` | Simular perda de pacotes | `net_packetlossrate 1` | Teste observado; 0 restaura o padrão. |
| `botao` | Remover perda simulada | `net_packetlossrate 0` | Sem descrição adicional na fonte do painel. |

### Testes do servidor

| Tipo | Ação | Comando/CVar | Descrição e estado |
|---|---|---|---|
| `nota` | Nota | `` | Comandos legados do dispatcher Masterserver que não apareciam na ajuda anterior. |
| `botao` | Entrega de teste ao perfil admin | `/remote test1` | O handler envia rg01_shop e rg01_zsd01_shop, mas responde antes da confirmação da notificação. |
| `botao` | Marcar admin como não pronto | `/remote tu` | Exige estar em uma sala; define o status do perfil admin para não pronto. |

### Em observação

| Tipo | Ação | Comando/CVar | Descrição e estado |
|---|---|---|---|
| `botao` | Limite de moedas em 0 | `g_coins_usage_limit_enabled 0` | Um teste indicou que não produziu moedas infinitas. |
| `texto` | Limite de uso de moedas | `g_coins_usage_limit_enabled` | Um teste indicou que 0 não produziu moedas infinitas. |
| `botao` | Tentar coleta automática | `cl_hack_pickup_items` | Um teste indicou que não funciona. |
| `botao` | Testar velocidade em 10 | `g_speed_hack 10` | Valor relatado com retorno do jogador para trás. |
| `texto` | Ajuste de velocidade | `g_speed_hack` | Valor 10 foi relatado com retorno do jogador para trás. |
| `botao` | Testar salto no ar em 2 | `g_air_jump_hack 2` | Valor relatado sem voo. |
| `texto` | Salto no ar | `g_air_jump_hack` | Valor 2 foi relatado sem voo. |
| `botao` | Testar headshot automático em 2 | `cl_hack_headshot 2` | Valor relatado sem efeito. |
| `texto` | Headshot automático | `cl_hack_headshot` | Valor 2 foi relatado sem efeito. |
| `botao` | Testar distância do salto em 10 | `g_jump_distance_hack 10` | Valor relatado com retorno do jogador para trás. |
| `texto` | Distância do salto | `g_jump_distance_hack` | Valor 10 foi relatado com retorno do jogador para trás. |
| `botao` | Testar altura do salto em 10 | `g_jump_hack 10` | Valor relatado com queda para baixo. |
| `texto` | Altura do salto | `g_jump_hack` | Valor 10 foi relatado com queda para baixo. |
| `botao` | Teste de hit actor | `hack_hit_actor` | Sem sintaxe de argumentos conhecida. |
| `botao` | Verificação de hack físico em 1 | `p_checkPhysicalHack 1` | Uso relatado sem efeito identificado. |
| `texto` | Verificação de hack físico | `p_checkPhysicalHack` | Um teste indicou que o uso não está claro. |
| `botao` | God mode, ignorar convoy | `g_godMode_IgnoreConvoy` | Um teste indicou que não funciona. |
| `texto` | Ignorar god mode no convoy | `g_godMode_IgnoreConvoy` | Um teste indicou que não funciona. |
| `texto` | Oscilação horizontal, nome antigo | `cl_hack_sway_h` | Nome informado antes; não aparece no ?hack da captura. |
| `texto` | Tempo de coma | `g_comaTime` | Uso relatado sem parâmetros confirmados. |
| `texto` | Tempo limite de AFK | `g_ingame_afk_timeout` | Uso relatado sem unidade confirmada. |
| `texto` | Encerrar PvP sem inimigos | `g_pvp_end_when_enemy_team_empty` | Um teste indicou que não funciona. |
| `texto` | Limite de frags | `g_fraglimit` | Uso relatado sem valor confirmado. |

### Imagem

| Tipo | Ação | Comando/CVar | Descrição e estado |
|---|---|---|---|
| `lista` | Qualidade geral | `sys_spec` | Baixa=1 \| Média=2 \| Alta=3 \| Muito alta=4 |
| `caixa` | Sincronia vertical | `r_VSync` | 0 \| 1 |
| `barra` | Limite de quadros por segundo | `sys_MaxFPS` | 0 \| 240 \| 5 |
| `barra` | Gama | `r_Gamma` | 0.5 \| 2 \| 0.05 |
| `barra` | Brilho | `r_Brightness` | 0 \| 1 \| 0.05 |
| `barra` | Contraste | `r_Contrast` | 0 \| 1 \| 0.05 |
| `lista` | Filtro anisotrópico | `r_TexMaxAnisotropy` | Desligado=1 \| 2x=2 \| 4x=4 \| 8x=8 \| 16x=16 |
| `botao` | Captura local candidata | `r_GetScreenShot 1` | Nome encontrado em GameScriptsC_x64.pak; registro no IConsole DEV20 ainda não confirmado. |

### Som

| Tipo | Ação | Comando/CVar | Descrição e estado |
|---|---|---|---|
| `barra` | Volume geral | `s_GameMasterVolume` | 0 \| 1 \| 0.05 |
| `barra` | Volume da música | `s_MusicVolume` | 0 \| 1 \| 0.05 |
| `barra` | Volume dos efeitos | `s_SFXVolume` | 0 \| 1 \| 0.05 |
| `barra` | Volume das falas | `s_DialogVolume` | 0 \| 1 \| 0.05 |

## Comandos do Masterserver (`/remote`)

O dispatcher é `<workspace>/XmppServer/Masterserver/modules/admin_cmd.js`. O módulo atual tem 19 nomes canônicos na ajuda e 5 aliases de despacho. O gate de autorização é aplicado no Masterserver; o código atual compara `profileObject.username` com `1`. Descrições extraídas do objeto `handlerCommandHelp`; quando o código diverge da ajuda, a observação abaixo prevalece.

| Comando canônico | Alias | Sintaxe/efeito descrito no código | Estado e limites |
|---|---|---|---|
| `help` | `ajuda` | Lista os comandos administrativos disponíveis | Sem argumento lista os comandos e descrições atuais; `help nome` detalha uma entrada. |
| `item` | `itens` | Pesquisa itens pelo nome interno: /remote item ar42 | Pesquisa nome interno, nome localizado ou tipo; retorna até 8 resultados e pede refinamento se houver mais. |
| `giveitem` | sem alias | Entrega um item: /remote giveitem apelido ar42_shop d 0 (tipos d, e, q, u) | Formas: `d` oferta permanente com desgaste, `e` duração em h/d/m, `q` quantidade, `u` item-meta/caixa. Quantidade de caixa/pacote: 1 a 100; `u` usa valor 0. |
| `caixas` | `caixa` | Mostra a contagem de prêmio principal: /remote caixas apelido | Sem apelido usa o perfil admin. Mostra até 50 fichas com contagem positiva e prêmio mapeado. |
| `premios` | `premio` | Lista os prêmios e chances de uma caixa: /remote premios box_ar42 | Nome interno exato ou busca; lista até 8 sugestões de caixas quando a busca é parcial. |
| `chances` | sem alias | Consulta, ajusta ou restaura as chances: /remote chances box_ar42 | Consulta, aplica ou restaura ajustes. Grupo é índice zero-based; pesos inteiros entre 0 e 10.000.000, quantidade igual ao número de prêmios e soma maior que zero. Garantia opcional de 0 a 100.000. |
| `findachievements` | `procurarconquista` | Busca conquistas: /remote findachievements destroyer | Pesquisa por nome ou ID e devolve até 12 resultados. |
| `giveachievement` | sem alias | Entrega uma conquista pelo ID: /remote giveachievement apelido 51 | ID precisa ser inteiro não negativo presente nos recursos DEV20; aplica progresso completo e salva o perfil. |
| `online` | sem alias | Conta os perfis conectados | Retorna apenas a contagem de perfis conectados, não a lista de apelidos. |
| `kick` | sem alias | Desconecta um perfil: /remote kick apelido | Busca o apelido exato no Mongo e envia `xmpp_kick`; a resposta é escrita antes de confirmar a desconexão. |
| `ban` | sem alias | Bloqueia um perfil: /remote ban apelido | Busca o apelido exato, grava expiração em 315.360.000 segundos (10 anos), `cause: 20`, e solicita kick. |
| `king` | sem alias | Transfere a liderança da sala para a conta admin | Exige sala atual; define o perfil admin como líder e incrementa a revisão. O handler não verifica o estado da partida. |
| `observer` | sem alias | Alterna jogador/observador antes da partida: /remote observer apelido | Reutiliza `gameroom_set_observer`; exige admin líder, sala tipo 2 ou 4, partida parada e alvo ativo na mesma sala. |
| `funmap` | sem alias | Lista ou seleciona missão PvE: /remote funmap 0 | Sem argumento lista PvE; aceita índice zero-based ou UID. Troca só em sala tipo 1/2/4, admin líder e não pronto, partida parada e missão disponível. |
| `screen` | sem alias | Pede uma captura: /remote screen apelido [escalaL escalaA], padrão 800x600 | Exige sala e dedicado atribuído; escala opcional positiva, padrão 800x600. Envia pedido `remote_screenshot`; não há handler de retorno/armazenamento da imagem no código auditado. |
| `test1` | sem alias | Comando de teste: tenta enviar rg01_shop e rg01_zsd01_shop ao perfil administrador; a resposta não aguarda a confirmação da notificação | Tenta enviar `rg01_shop` e `rg01_zsd01_shop` ao perfil admin. Responde antes da notificação; o código auditado não confirma persistência do perfil. |
| `tu` | sem alias | Marca o perfil administrador como não pronto na sala atual: /remote tu | Exige sala; define o status do admin como não pronto e incrementa revisão. Argumentos são ignorados; não valida liderança ou estado da partida. |
| `pausar` | sem alias | Pausa a IA da missão pela ponte dedicada (`sys_AI 0`). | Envia `sys_AI 0` pela ponte Lua carregada no dedicado; exige sala e dedicado registrado. Aguarda confirmação de arquivo por até 3 s. |
| `soltar` | sem alias | Retoma a IA da missão pela ponte dedicada (`sys_AI 1`). | Envia `sys_AI 1` pela ponte Lua carregada no dedicado; exige sala e dedicado registrado. Aguarda confirmação de arquivo por até 3 s. A Lua também libera IA quando muda a missão. |

Aliases encontrados no despacho: `ajuda` → `help`, `itens` → `item`, `caixa` → `caixas`, `premio` → `premios`, `procurarconquista` → `findachievements`.

### Comandos da ponte dedicada

| Comando | Linha fixa no servidor de partida | Limite |
|---|---|---|
| `/remote pausar` | `sys_AI 0` | Sala com dedicado registrado e ponte Lua carregada; confirmação por arquivo em até 3 s; a ponte só aceita `sys_AI`. |
| `/remote soltar` | `sys_AI 1` | Mesmas validações; a Lua também libera IA quando muda a missão. |

A ponte Masterserver está em `XmppServer/Masterserver/scripts/admin_ponte.js`; a ponta Lua está em `servidor/jogo/Scripts/admin_ponte.lua`. Ela executa apenas as duas linhas fixas acima. Os outros comandos `/remote` são handlers do Masterserver, não comandos livres do DedicatedServer.

## DedicatedServer

`<workspace>/GameClient/Bin64/DedicatedServer.exe` é o loader do servidor de partida no build DEV20, não um arquivo que contenha sozinho a lista de comandos. A console do servidor usa o `IConsole` do motor carregado pelo processo; os nomes de `server_cvars.txt` abaixo são candidatos estáticos. A enumeração runtime do processo dedicado não foi coletada nesta geração.

Versão observada: `1.22400.5519.45100`; o binário auditado tem 133,712 bytes e SHA-256 `1BFBF83D71E2FC6C37D8751BE71D584F654150EDCF3436BCD16B5997CACE0701`.

`cl_ds_command` e `cl_background_server_command` são linhas de comunicação com o servidor local encontradas em presets de testmode. `g_cheats` pode habilitar a CVar de desenvolvimento quando aceita pela sessão; não desliga a verificação anti-cheat do cliente.

## Presets de testmode encontrados em `Engine.pak`

Estes trechos são presets de testmode do PAK. São evidência de linhas configuradas nesses presets, não prova de que cada nome esteja registrado no cliente de produção nem de que desative anti-cheat.

### `config/testmode.cfg`

```text
cl_ds_command g_cheats 1
cl_ds_command g_godMode 1
cl_ds_command i_unlimitedAmmo 2
g_autoplay_onFail = "cl_ds_command exec end_game"
```

### `config/testmodehud20.cfg`

```text
cl_background_server_command g_cheats 1
cl_background_server_command g_godMode 1
cl_background_server_command i_unlimitedAmmo 2
cl_ds_command g_cheats 1
cl_ds_command g_godMode 1
cl_ds_command i_unlimitedAmmo 2
cl_ds_command ui_theme hud20
```

### `config/testmodepvp.cfg`

```text
g_autoplay_onFail = "cl_ds_command exec end_game"
```

### `config/testmodever1.cfg`

```text
cl_background_server_command g_cheats 1
cl_background_server_command g_godMode 1
cl_background_server_command i_unlimitedAmmo 1
cl_ds_command g_cheats 1
cl_ds_command g_godMode 1
cl_ds_command i_unlimitedAmmo 1
```

## Listas de CVars em `GameScriptsC_x64.pak`

Os arquivos seguintes são listas de rede/configuração. O gerador registra nomes e omite valores padrão; nenhum deles traz descrição de ajuda. As cópias x86 consultadas têm o mesmo conteúdo. São candidatos estáticos, não prova de registro runtime.

| Membro do PAK | Nomes únicos | Conteúdo |
|---|---:|---|
| `scripts/network/cvars.txt` | 1473 | Nomes de CVars. |
| `scripts/network/client_cvars.txt` | 375 | Nomes de CVars com defaults omitidos. |
| `scripts/network/release_client_cvars.txt` | 148 | Nomes de CVars com defaults omitidos. |
| `scripts/network/server_cvars.txt` | 17 | Nomes de CVars de servidor. |
| União | 1823 | Nomes únicos entre os quatro membros. |

### `scripts/network/cvars.txt`

```text
ag_AnimGraphEditModel
ai_acdebug
ai_adjustpathsarounddynamicobstacles
ai_agentstatsdist
ai_allowaccuracydecrease
ai_allowaccuracyincrease
ai_allowedtohit
ai_allowedtohitplayer
ai_alltime
ai_ambientfireenable
ai_ambientfirequota
ai_ambientfireupdateinterval
ai_attemptstraightpath
ai_bannednavsotime
ai_beautifypath
ai_behaviorstatstarget
ai_bigbrushchecklimitsize
ai_btdebug
ai_burstwhilemovingdestinationrange
ai_checkwalkabilityoptimalsectionlength
ai_cloakincrementmod
ai_cloakmaxdist
ai_cloakmindist
ai_codecoveragemode
ai_collisionavoidanceagentextrafat
ai_collisionavoidanceagenttimehorizon
ai_collisionavoidanceobstacletimehorizon
ai_collisionavoidancepathendcutoffrange
ai_collisionavoidancerange
ai_collisionavoidancesmartobjectcutoffrange
ai_collisionavoidancetargetcutoffrange
ai_collisionavoidancetimestep
ai_compatibilitymode
ai_coolmissesboxheight
ai_coolmissesboxsize
ai_coolmissescooldown
ai_coolmissesmaxlightweightentitymass
ai_coolmissesminmissdistance
ai_coolmissesprobability
ai_coverexactpositioning
ai_covermaxeyecount
ai_coverpredicttarget
ai_coverspacing
ai_coversystem
ai_crouchvisiblerange
ai_crowdcontrolinpathfind
ai_debugbehaviorselection
ai_debugcheckwalkability
ai_debugcheckwalkabilityradius
ai_debugcollisionavoidanceforcespeed
ai_debugcollisionavoidanceupdatevelocities
ai_debugdraw
ai_debugdrawadaptiveurgency
ai_debugdrawambientfire
ai_debugdrawarrowlabelsvisibilitydistance
ai_debugdrawastaropenlist
ai_debugdrawastaropenlisttime
ai_debugdrawbannednavsos
ai_debugdrawcollisionavoidance
ai_debugdrawcollisionavoidanceagentname
ai_debugdrawcommunication
ai_debugdrawcommunicationhistorydepth
ai_debugdrawcoolmisses
ai_debugdrawcoopreadabilities
ai_debugdrawcoordination
ai_debugdrawcover
ai_debugdrawcoverlocations
ai_debugdrawcoverplanes
ai_debugdrawcoversampler
ai_debugdrawcrowdcontrol
ai_debugdrawdamagecontrol
ai_debugdrawdamageparts
ai_debugdrawdeadbodies
ai_debugdrawdynamiccoversampler
ai_debugdrawdynamichideobjectsrange
ai_debugdrawenabledactors
ai_debugdrawenabledplayers
ai_debugdrawexpensiveaccessoryquota
ai_debugdrawfirecommand
ai_debugdrawflight2
ai_debugdrawgroups
ai_debugdrawhashspacearound
ai_debugdrawhidespotrange
ai_debugdrawhidespotsearchrays
ai_debugdrawlightlevel
ai_debugdrawnavigation
ai_debugdrawphysicsaccess
ai_debugdrawplayeractions
ai_debugdrawreinforcements
ai_debugdrawstancesize
ai_debugdrawvegetationcollisiondist
ai_debugdrawvisionmap
ai_debugdrawvolumevoxels
ai_debuggroupcoordinationselection
ai_debughidespotname
ai_debuginterestsystem
ai_debugpathfinding
ai_debugperceptionmanager
ai_debugtacticalpoints
ai_debugtacticalpointsblocked
ai_debugtargetsilhouette
ai_debugtargettracksagent
ai_debugtargettracksconfig
ai_debugtargettracksconfig_filter
ai_debugtargettrackstarget
ai_debugwalkabilitycache
ai_drawagentfov
ai_drawagentstats
ai_drawagentstatsgroupfilter
ai_drawareas
ai_drawattentiontargetpositions
ai_drawbadanchors
ai_drawbulletevents
ai_drawcollisionevents
ai_drawdistancelut
ai_drawexplosions
ai_drawfakedamageind
ai_drawfakehiteffects
ai_drawfaketracers
ai_drawfireeffectdecayrange
ai_drawfireeffectenabled
ai_drawfireeffectmaxangle
ai_drawfireeffectmindistance
ai_drawfireeffectmintargetfov
ai_drawfireeffecttimescale
ai_drawformations
ai_drawgetenclosingfailures
ai_drawgoals
ai_drawgrenadeevents
ai_drawgrouptactic
ai_drawhidespots
ai_drawmodifiers
ai_drawnode
ai_drawnodelinkcutoff
ai_drawnodelinktype
ai_drawoffset
ai_drawpath
ai_drawpathadjustment
ai_drawpathfollower
ai_drawpatterns
ai_drawperceptiondebugging
ai_drawperceptionhandlermodifiers
ai_drawperceptionindicators
ai_drawperceptionmodifiers
ai_drawplayerranges
ai_drawprobabletarget
ai_drawradar
ai_drawradardist
ai_drawreadibilities
ai_drawrefpoints
ai_drawshooting
ai_drawsmartobjects
ai_drawsoundevents
ai_drawstats
ai_drawtargets
ai_drawtrajectory
ai_drawtype
ai_drawupdate
ai_dynamichidespotsenabled
ai_dynamicvolumeupdatetime
ai_dynamicwaypointupdatetime
ai_emo
ai_enable_occlusion_trigger
ai_enablecoolmisses
ai_enablegrouptargets
ai_enableorca
ai_enableperceptionstancevisiblerange
ai_enablewarningserrors
ai_enablewaterocclusion
ai_extraforbiddenradiusduringbeautification
ai_extraradiusduringbeautification
ai_extravehicleavoidanceradiusbig
ai_extravehicleavoidanceradiussmall
ai_forceagaction
ai_forceagsignal
ai_forceallowstrafing
ai_forcelookaimtarget
ai_forceposture
ai_forceserializeallobjects
ai_forcestance
ai_ignorebulletrainstimulus
ai_ignoredeadbodies
ai_ignoreplayer
ai_ignoresoundstimulus
ai_ignorevisibilitychecks
ai_ignorevisualstimulus
ai_includenoncolentitiesinnavigation
ai_interestsystem
ai_interestsystemcastrays
ai_intersectiontesterquota
ai_layerswitchdynamiclinkbump
ai_layerswitchdynamiclinkbumpduration
ai_lnmdebugdraw
ai_lnmdrawagenttype
ai_lnmdynamics
ai_lnmgetenclosingextrarange
ai_locate
ai_logconsoleverbosity
ai_logfileverbosity
ai_mnmdebugaccessibility
ai_mnmeditorbackgroundupdate
ai_mnmpathfinderconcurrentrequests
ai_mnmpathfinderdebug
ai_mnmpathfindermt
ai_mnmpathfinderpositionintrianglepredictiontype
ai_mnmpathfinderquota
ai_mnmprofilememory
ai_movementspeeddarkillummod
ai_movementspeedmediumillummod
ai_movementspeedsuperdarkillummod
ai_navgenthreadjobs
ai_navigationsystemmt
ai_networkdebug
ai_obstaclesizethreshold
ai_overlaymessageduration
ai_pathfinderavoidancecostforgroupmates
ai_pathfinderdangercostforattentiontarget
ai_pathfinderdangercostforexplosives
ai_pathfinderexplosivedangermaxthreatdistance
ai_pathfinderexplosivedangerradius
ai_pathfindergroupmatesavoidanceradius
ai_pathfinderupdatetime
ai_pathfindtimelimit
ai_pathstringpullingiterations
ai_perception_handler_target_agro_timeout
ai_perception_handler_target_agro_treshold
ai_perception_handler_target_distance_treshold
ai_playeraffectedbylight
ai_predictivepathfollowing
ai_profilegoals
ai_pronevisiblerange
ai_puppetdirspeedcontrol
ai_radiusforautoforbidden
ai_raycasterquota
ai_reaction_audio_range_aggressive
ai_reaction_audio_range_interesting
ai_reaction_audio_range_threatening
ai_reaction_audio_time_aggressive
ai_reaction_audio_time_interesting
ai_reaction_audio_time_threatening
ai_reaction_visual_time_aggressive
ai_reaction_visual_time_interesting
ai_reaction_visual_time_near_react
ai_reaction_visual_time_threatening
ai_recordcommunicationstats
ai_recorder
ai_recorder_auto
ai_recorder_buffer
ai_recordlog
ai_rodalivetime
ai_rodambientfireinc
ai_rodcombatrangemod
ai_rodcoverfiretimemod
ai_roddirinc
ai_rodfakehitchance
ai_rodkillrangemod
ai_rodkillzoneinc
ai_rodlowhealthmercytime
ai_rodmoveinc
ai_rodreactiondarkilluminc
ai_rodreactiondirinc
ai_rodreactiondistinc
ai_rodreactionleaninc
ai_rodreactionmediumilluminc
ai_rodreactionsuperdarkilluminc
ai_rodreactiontime
ai_rodstanceinc
ai_showbehaviorcalls
ai_sightrangedarkillummod
ai_sightrangemediumillummod
ai_sightrangesuperdarkillummod
ai_simplewayptpassability
ai_smartobjectupdatetime
ai_somspeedcombat
ai_somspeedrelaxed
ai_soundperception
ai_startupmode
ai_statsdisplaymode
ai_statstarget
ai_steepslopeacrossvalue
ai_steepslopeupvalue
ai_systemupdate
ai_tacticalpointsdebugdrawmode
ai_tacticalpointsdebugfademode
ai_tacticalpointsdebugscaling
ai_tacticalpointsdebugtime
ai_tacticalpointswarnings
ai_tacticalpointupdatetime
ai_tacticsdebug
ai_targettracking
ai_targettracks_deadforgettime
ai_targettracks_globaltargetlimit
ai_threadedvolumenavpreprocess
ai_tpsdisabled
ai_updateallalways
ai_updateinterval
ai_updateproxy
ai_usealternativereadability
ai_usecalculationstoppercounter
ai_usesimplepathfindingheuristic
ai_usesmartpathfollower
ai_usesmartpathfollower_aabb_based
ai_usesmartpathfollower_lookaheaddistance
ai_warn_signal_duration
ai_waterocclusion
ai_wipcode
aqs_debug
aqs_enable
aqs_gpuBoundThreshold
aqs_historyLength
aqs_switchTimeout
aqs_targetFPS
aqs_targetFPSToleranceMax
aqs_targetFPSToleranceMin
aqs_testMode
ats_exit
ats_log
ats_loop
ats_show_report
ats_window
avd_enable
avd_frameBufferDeltaDown
avd_frameBufferDeltaUp
avd_frameBufferMinScale
avd_useLowSpecGuard
ban_timeout
ca_animStats_BlendThreshold
ca_AttachmentCullingRation
ca_DrawCGAAsSkin
ca_DrawFaceAttachments
ca_EnableHitReactions
ca_eyes_procedural
ca_FacialAnimationRadius
ca_useDecals
capture_file_format
capture_file_name
capture_file_prefix
capture_folder
capture_frame_once
capture_frames
capture_image_scale
capture_use_scale
cc_breast_gravity
cc_breast_lowerDamper
cc_breast_lowerRestRatio
cc_breast_maxDist
cc_breast_minDist
cc_breast_simulation
cc_breast_upperDamper
cc_breast_upperRestRatio
cc_cache
cc_cache_checkSumType
cc_cache_jobmaxdeltatime
cc_cache_jobmaxdeltatime_loading
cc_cache_protect
cc_cachedecals
cc_GroinMaxWeightAngle
cc_GroinMinWeightAngle
cc_groinSimulation
cc_lod1GenMaxAngle
cc_lod1GenSkinning
cc_lod1GenTexSplits
cc_lod2GenMaxAngle
cc_lod2GenSkinning
cc_lod2GenTexSplits
cc_lod3GenMaxAngle
cc_lod3GenSkinning
cc_lod3GenTexSplits
cc_lod4GenMaxAngle
cc_lod4GenSkinning
cc_lod4GenTexSplits
cc_lod5GenMaxAngle
cc_lod5GenSkinning
cc_lod5GenTexSplits
cc_lodBias
cc_lodBiasNonPlayer
cc_lodGenNumLods
cc_lodGenTexSplitsFromPrevLod
cc_maxcachesize
cc_maxcachesize_heads
cc_mergerDisableAtlas
cc_mergerTexAtlasDownscaleWarning
cc_mergerUseDiffuseAtlas
cc_neck_lowerDamper
cc_neck_maxDist
cc_neck_minDist
cc_neck_upperDamper
cc_neckAngleBias
cc_neckAngleMultiplier
cc_neckAngleMultiplier_LR
cc_neckSimulation
cc_perf_graph
cc_perf_graph_job_count
cc_perf_graph_timing_upper_limit
cc_profile
cc_profile_filter
cc_verbose
cl_aimbot
cl_AISystem
cl_autostart_pve_room
cl_autostart_room
cl_bandwidth_show
cl_booster_debug
cl_coop_mode_switch_delay
cl_crouch_to_prone_delay
cl_crouch_to_stand_delay
cl_crouchToggle
cl_debug_actors
cl_enable_personalized_offers
cl_enableBanners
cl_etcoloroverrideb
cl_etcoloroverrideenable
cl_etcoloroverrideg
cl_etcoloroverrider
cl_etfontsizemultiplier
cl_ethideaidebug
cl_ethideall
cl_ethidebehaviour
cl_ethideflowgraph
cl_ethidereadability
cl_ethidescriptbind
cl_etlog
cl_etmaxdisplaydistance
cl_feedback_system_debug
cl_first_start_sys_spec
cl_flashlightAnimationSpeed
cl_flashlightFov
cl_flashlightIntensity
cl_flashlightLowCharge
cl_flashlightLowChargeStyle
cl_flashlightOffsetX
cl_flashlightOffsetY
cl_flashlightOffsetZ
cl_flashlightProjectorNearPlane
cl_flashlightRadius
cl_flashlightRotation
cl_flashlightSpecular
cl_force_memory_limited_mode
cl_gameroom_server_uid
cl_hack_drop_shoots
cl_hack_headshot
cl_hack_megadamage
cl_hack_recoil
cl_hack_spread
cl_hack_spread_value
cl_hack_wallshot
cl_hasteToggle
cl_hl_loglevel
cl_hud
cl_invertController
cl_invertMouse
cl_latency
cl_MotionBlur
cl_nickname
cl_packetRate
cl_payment_enabled
cl_player_status_afk_timeout
cl_profanity_dictionary
cl_profile
cl_prone_to_crouch_delay
cl_prone_to_stand_delay
cl_quickplay_channel_switching
cl_quickplay_gamemode_based
cl_reconnect_info
cl_room
cl_sensitivity
cl_serveraddr
cl_serverport
cl_shop_debug
cl_shop_skin_validation_enabled
cl_stand_to_crouch_delay
cl_stand_to_prone_delay
cl_statistic_flush_period
cl_tokenid
cl_updateBanners
cl_useLoginScreen
cl_user
cl_visualLog
cl_visualLogFolder
cl_visualLogImageFormat
cl_visualLogImageScale
cl_voice_volume
cl_zoomToggle
con_filter
cvGameName
d3d9_ClipPlanes
d3d9_debugruntime
d3d9_IBPools
d3d9_IBPoolSize
d3d9_nullrefdevice
d3d9_NVPerfHUD
d3d9_rb_Tris
d3d9_rb_Verts
d3d9_ResetDeviceAfterLoading
d3d9_SafeDeviceLost
d3d9_TextureFilter
d3d9_TripleBuffering
d3d9_VBPools
d3d9_VBPoolSize
demo_ai
demo_file
demo_finish_memreplay_sizer
demo_finish_memreplay_stop
demo_fixed_timestep
demo_game_state
demo_max_frames
demo_noinfo
demo_num_runs
demo_panoramic
demo_profile
demo_quit
demo_restart_level
demo_save_every_frame
demo_savestats
demo_screenshot_frame
demo_screenshot_frames
demo_scroll_pause
demo_time_of_day
demo_vtune
e_AutoViewDistRatio
e_brushes
e_camerafreeze
e_CgfLoadDebug
e_Clouds
e_CoverageBuffer
e_CoverageBufferCullIndividualBrushesMaxNodeSize
e_CoverageBufferResolution
e_CoverageBufferVersion
e_CullVegActivation
e_Decals
e_DecalsAllowGameDecals
e_DecalsDefferedDynamicMinSize
e_DecalsLifeTimeScale
e_DecalsMaxValidFrames
e_DecalsOverlapping
e_Dissolve
e_DynamicLightsMaxEntityLights
e_entities
e_FoliageWindActivationDist
e_GI
e_GIAmount
e_GIMaxDistance
e_GsmCache
e_GsmCacheLodOffset
e_GsmCastFromTerrain
e_GsmLodsNum
e_GsmRange
e_GsmRangeStep
e_LodMin
e_LodMinTtris
e_LodMinTtrisInLod0
e_LodMinTtrisInLodWarningRatio
e_LodMinTtrisInMergedLodRatio
e_LodRatio
e_Lods
e_MaxViewDistSpecLerp
e_ObjQuality
e_OcclusionCullingViewDistRatio
e_Particles
e_ParticlesDebug
e_ParticlesEmitterPoolSize
e_ParticlesForceAnimBlend
e_ParticlesForceGI
e_ParticlesLights
e_ParticlesLightsViewDistRatio
e_ParticlesLod
e_ParticlesMaxScreenFill
e_ParticlesMinDrawPixels
e_ParticlesObjectCollisions
e_ParticlesPoolSize
e_ParticlesQuality
e_ParticlesThread
e_PhysFoliage
e_PhysOceanCell
e_ProcVegetation
e_Render
e_roads
e_ScreenShot
e_ScreenShotFileFormat
e_ScreenShotHeight
e_ScreenShotMap
e_ScreenShotMapCamHeight
e_ScreenShotMapCenterX
e_ScreenShotMapCenterY
e_ScreenShotMapOrientation
e_ScreenShotMapSizeX
e_ScreenShotMapSizeY
e_ScreenShotQuality
e_ScreenShotWidth
e_Shadows
e_ShadowsCascadesDebug
e_ShadowsCastViewDistRatio
e_ShadowsConstBias
e_ShadowsLodBiasFixed
e_ShadowsMaxTexRes
e_ShadowsOnAlphaBlend
e_ShadowsResScale
e_ShadowsStaticMapUpdate
e_ShadowsStaticObjectLod
e_skybox
e_SkyType
e_SkyUpdateRate
e_StatoscopeAllowFpsOverride
e_StatoscopeCreateLogFilePerLevel
e_StatoscopeDataGroups
e_StatoscopeDumpAll
e_StatoscopeDumpManual
e_StatoscopeEnabled
e_StatoscopeFilenameUseBuildInfo
e_StatoscopeFilenameUseDateTime
e_StatoscopeFilenameUseMap
e_StatoscopeFilenameUseTag
e_StatoscopeFilenameUseTime
e_StatoscopeLogDestination
e_StatoscopeMaxNumFuncsPerFrame
e_StatoscopeMinFuncLengthMs
e_StatoscopeScreenCapWhenGPULimited
e_StatoscopeScreenshotCapturePeriod
e_StatoscopeSocketAddress
e_StatoscopeWriteTimeout
e_StreamCgf
e_sun
e_terrain
e_TerrainAo
e_TerrainDetailMaterialsViewDistXY
e_TerrainDetailMaterialsViewDistZ
e_TerrainLodRatio
e_TerrainNormalMap
e_TerrainOcclusionCullingMaxDist
e_TimeOfDay
e_TimeOfDayDebug
e_TimeOfDaySpeed
e_vegetation
e_VegetationBending
e_VegetationMinSize
e_VegetationSpritesDistanceCustomRatioMin
e_VegetationSpritesDistanceRatio
e_VegetationUseTerrainColor
e_ViewDistRatio
e_ViewDistRatioDetail
e_ViewDistRatioVegetation
e_WaterOceanFFT
e_WaterTesselationAmount
e_WaterTesselationSwathWidth
es_bboxesPlayer
es_DebrisLifetimeScale
es_MaxPhysDist
es_MaxPhysDistInvisible
ExitOnQuit
g_adaptive_quality_settings_enable
g_adaptive_quality_settings_max_fps
g_adaptive_quality_settings_min_fps
g_adaptive_quality_settings_timeout
g_air_jump_hack
g_anti_cheat_attack_pos_shoots_number
g_anti_cheat_by_distance
g_anti_cheat_debug_report_to_client
g_anti_cheat_entity_pos_time_period
g_anti_cheat_hit_pos_hits_number
g_anti_cheat_is_exe_valid
g_anti_cheat_is_library_rom_modified
g_anti_cheat_is_valid_library_location
g_anti_cheat_is_valid_protected_rom
g_anti_cheat_library_rom_modified_signature
g_anti_cheat_log_server_mode
g_anti_cheat_memscan_dump_patterns
g_anti_cheat_memscan_log
g_anti_cheat_memscan_thread_delay
g_anti_cheat_periodic_validation_debug
g_anti_cheat_position_history_debug
g_anti_cheat_process_protection_delay_min
g_anti_cheat_process_protection_delay_range
g_anti_cheat_rpm_debug
g_anti_cheat_server_log
g_anti_cheat_shoot_hit_ping_compensation
g_anti_cheat_simulate_client_no_response
g_anti_cheat_simulate_starforce
g_anti_cheat_vtable
g_attack_pos_validation
g_autoplay_active
g_autoplay_aim_players
g_autoplay_enable
g_autoplay_enable_knockback
g_autoplay_exectime
g_autoplay_ignoreLinkName
g_autoplay_knockback_killzone
g_autoplay_log
g_autoplay_minspeed
g_autoplay_onFail
g_autoplay_onStart
g_autoplay_onSuccess
g_autoplay_pause
g_autoplay_quit
g_autoplay_randomization
g_autoplay_randomization_angle
g_autoplay_randomization_ignore_first
g_autoplay_randomization_ignore_last
g_autoplay_randomization_movement
g_autoplay_reload_on_respawn
g_autoplay_repeat
g_autoplay_respawn
g_autoplay_separate_client_stats
g_autoplay_set_closest_path
g_autoplay_set_path
g_autoplay_shoot
g_autoplay_shoot_if_visible
g_autoplay_start_waypoint
g_autoplay_stuck_move_time
g_autoplay_stuck_teleport_time
g_autoplay_turn_speed
g_autoplay_use_zoom
g_background_server_hint
g_blood
g_breakage_particles_limit
g_cache_actorcc
g_cache_itemcc
g_cache_warn_memlimit
g_character_manager_early_preload
g_chat_language_separated
g_chat_level_threshold
g_chat_timeout_ingame
g_chat_timeout_public_high_level
g_chat_timeout_public_low_level
g_comfortFPS
g_comfortFPSInterval
g_contracts_default_gameroom_filter
g_contracts_set_size
g_controllable_projectile_debug
g_debug_external_nickname
g_debug_ingame_currencies
g_debug_quickuse
g_debughardwaremouse
g_default_profile
g_demo_playback_rotation_smooth
g_distanceForceNoIk
g_drawcall_classification
g_easyanticheat_logging
g_easyanticheat_timeout
g_enable_rpm_validation
g_file_transfer_bandwidth_limit
g_file_transfer_filesize_limit
g_file_transfer_memory_limit_receiver
g_file_transfer_memory_limit_sender
g_file_transfer_packet_size
g_gameplayAnalyst
g_hack_magnet
g_hack_magnet_offset
g_hardwarestats_debug_client
g_hardwarestats_screen_on_peaks
g_hardwarestats_screen_timeout
g_heavy_class_enabled
g_joint_breaking
g_jump_distance_hack
g_jump_hack
g_language
g_lobbyFOV
g_lobbyLevel
g_material_effects_early_preload
g_movement_anticheat_jump_time
g_movement_anticheat_log
g_movement_anticheat_resync_2D_thr
g_movement_anticheat_resync_Z_thr
g_movement_anticheat_validation
g_notifications_clan_invite_ttl_seconds
g_observer_detection_radius
g_observer_freecam_fly_speed
g_observer_freecam_max_speed;
g_observer_freecam_min_speed;
g_observer_freecam_speed_step;
g_observer_freecam_vertical_speed
g_patch_head_pos
g_patch_head_pos_max_offset
g_patch_head_pos_max_pitch
g_perf_stat_attackpos_validation_per_ping
g_perf_stat_climb_resync_time_threshold
g_perf_stat_climb_resyncs_per_ping
g_perf_stat_climb_resyncs_per_update_time
g_perf_stat_hitpos_validation_per_ping
g_perf_stat_resyncs_per_ping
g_perf_stat_resyncs_per_update_time
g_physicsserialization
g_player_dresscode
g_precache_weapons_ingame
g_precache_weapons_profile
g_preinvite_pve_group_size
g_preinvite_pvp_group_size
g_preinvite_pvp_rating_group_size
g_process_hits_instantly
g_projectile_trajectory_debug
g_ragdoll_collision_group
g_ragdoll_effect_enabled
g_ray_bullet_debug
g_ray_bullet_debug_fade_time
g_ray_bullet_hack
g_remote_screenshot_scale
g_reportDedicatedStats
g_ricochetlogenable
g_rwiBackfaceValidationRatio
g_rwiSwapScoreMultiplier
g_rwiValidationForceFail
g_rwiValidationRatio
g_show_actor_names
g_showUpdateState
g_skipIntro
g_SM_PlLowHealth_DamageOfTotalHPPercent
g_SM_PlLowHealth_LowHealth
g_SM_PlLowHealth_TimeBetweenActivations
g_smDebugCapsule_Offset
g_smDebugCapsule_Position
g_smDebugCapsule_Stance
g_smDebugClient
g_smDebugX
g_smDebugY
g_smGeometryCollisionWarnings
g_spectator_camera_dist
g_spectator_camera_hor_sens
g_spectator_camera_interpolation_speed
g_spectator_camera_thirdperson_interpolation_speed
g_spectator_camera_vert_ang_max
g_spectator_camera_vert_ang_min
g_spectator_camera_vert_sens
g_speed_hack
g_startFirstTime
g_teambalance_enabled
g_teambalance_new_version
g_telemetry_enabled
g_telemetry_port
g_telemetry_server
g_telemetry_upload_in_progress
g_telemetryDisplaySessionId
g_testbot_move
g_testbot_suicide_time
g_treasure_groups_name
g_tree_cut_reuse_dist
g_use_ai_spawn_presets_on_export_debug
g_validInternalProtocols
g_voip_max_mic_level
g_voip_max_speaker_volume
g_weapon_resistance_enabled
g_weapon_system_preload
g_weapon_system_verbose
gface_refreshRate
gpu_particle_physics
gt_show
hack_camera_shift_x
hack_camera_shift_y
hack_camera_shift_z
hack_hit_radius_mult
hud_combat_log_flash
hud_crosshair
hud_hit_indicator_mult_h
hud_hit_indicator_mult_r
hud_hit_indicator_mult_w
hud_hit_indicator_threshold_angle
i_bufferedkeys
i_debug
i_debug_animations
i_debug_ikpose
i_inventoryDebug
i_lighteffects
i_mouse_accel
i_mouse_accel_max
i_mouse_buffered
i_mouse_inertia
i_mouse_smooth
i_ps3input_deadzone_handling
i_rejecteffects
i_shootsDebug
i_statsDebugTarget
i_xinput
i_xinput_deadzone_handling
i_xinput_poll_time
log_unified_enabled
log_unified_format
lua_debugger
lua_profiler
MemInfo
mfx_Enable
mfx_EnableFGEffects
net_backofftimeout
net_cet_dump_tasks
net_df_enable
net_enable_voice_chat
net_graph
net_icmp_detect
net_inspector
net_meminfo
net_message_queue_debug
net_message_queue_debug_calc_percentage
net_message_queue_debug_collect_interval
net_message_queue_debug_dead_offset
net_message_queue_debug_filter_collect
net_message_queue_debug_filter_show
net_message_queue_debug_num_samples
net_message_queue_debug_show_cutoff_value_max
net_message_queue_debug_show_cutoff_value_min
net_message_queue_debug_show_mode
net_message_queue_debug_use_sorting
net_packet_rate_calculator_debug
net_packet_rate_calculator_debug_num_samples
net_packetextralag
net_packetextrarandomlag
net_packetlossrate
net_packetlossstreak
net_packetsendrate
net_persistent_channel_stats_draw
net_random_packet_corruption
net_showdatabits
net_stats_login
net_stats_pass
online_advertise
online_channel_type
online_channel_type_filter
online_dedicated_autoshutdown_data_sent_wait_timeout
online_dedicated_autoshutdown_memory_limit
online_dedicated_autoshutdown_wait_timeout
online_dedicated_host_name
online_dedicated_id
online_dedicated_load_average
online_dedicated_perf_idx_cpu
online_dedicated_perf_idx_memory
online_dedicated_pwd
online_dedicated_resource
online_enable_clan_broadcast
online_enable_friend_broadcast
online_enable_global_loadbalancing
online_enable_reconnect
online_enable_telemetry_ms
online_enable_telemetry_sls
online_ignore_forced_reconnect
online_masterserver_resouce_filter
online_masterserver_resource
online_masterserver_rotate
online_newbie_rank
online_pvp_priority_channel
online_pvp_rank
online_reconnect_timeout
online_send_delay
online_survival_lb_enabled
online_telemetry_streaming
online_thread_mode
online_use_protect
online_use_tls
online_verbose
p_cull_distance
p_draw_helpers
p_draw_helpers_opacity
p_joint_damage_accum
p_joint_damage_accum_threshold
p_jump_to_profile_ent
p_max_MC_iters
p_max_object_splashes
p_max_substeps_large_group
p_num_bodies_large_group
p_proxy_highlight_range
p_proxy_highlight_threshold
p_ray_fadein
p_ray_peak_time
p_splash_dist0
p_splash_dist1
p_splash_force0
p_splash_force1
p_splash_vel0
p_splash_vel1
p_wireframe_distance
pl_debugInterpolation
pp_LoadOnlineAttributes
process_telemetry_update_rate
profile
profile_callstack
profile_log
profile_threads
q_Renderer
q_ShaderFX
q_ShaderGeneral
q_ShaderGlass
q_ShaderHDR
q_ShaderIce
q_ShaderMetal
q_ShaderPostProcess
q_ShaderShadow
q_ShaderSky
q_ShaderTerrain
q_ShaderVegetation
q_ShaderWater
r_ATOC
r_auxGeom
r_Beams
r_BeamsDistFactor
r_BeamsMaxSlices
r_Brightness
r_clear_zbuffer
r_CloudsUpdateAlways
r_ColorBits
r_ColorGrading
r_ColorGrading_lowspec
r_ColorGradingCharts
r_ColorGradingFilters
r_ColorGradingMultiTarget
r_ColorGradingVignetting
r_Contrast
r_Coronas
r_debug_renderer_window_height
r_debug_renderer_window_width
r_deferredShadingFloatLBuffersFmt
r_deferredShadingLBufferOptimizationSupported
r_DepthBits
r_DepthOfField
r_DetailDistance
r_DetailNumLayers
r_DetailTextures
r_DisplayInfo
r_Driver
r_DynTexAtlasCloudsMaxSize
r_DynTexAtlasSpritesMaxSize
r_DynTexMaxSize
r_enableauxgeom
r_EnvCMResolution
r_EnvCMShading
r_EnvTexMaxAdvanceFlash
r_EnvTexMipCamDistMult
r_EnvTexResolution
r_EnvTexUpdateInterval
r_EyeAdaptationBase
r_EyeAdaptationFactor
r_FlareHqShafts
r_Flares
r_FlaresChromaShift
r_FlaresIrisShaftMaxPolyNum
r_FlaresTargetScale
r_FlaresTessellationRatio
r_FogColorGradientEnforced
r_FSAA
r_FSAA_quality
r_FSAA_samples
r_Fullscreen
r_Gamma
r_GeomInstancing
r_getscreenshot
r_Glow
r_GlowAnamorphicFlares
r_GPUFrameProfiler
r_GPUFrameProfilerDebug
r_HDRBloomMul
r_HDRBlueShift
r_HDRBrightLevel
r_HDRBrightness
r_HDRBrightOffset
r_HDRBrightThreshold
r_HDREyeAdaptationMode
r_HDREyeAdaptionCache
r_HDRGrainAmount
r_HDRLevel
r_HDROffset
r_HDRRendering
r_HDRSaturation
r_HDRSCurveMax
r_HDRSCurveMin
r_Height
r_HideSunInCubemaps
r_ImposterRatio
r_LightsSinglePass
r_MeasureOverdraw
r_mergeshadowdrawcalls
r_MotionBlur
r_MotionBlurMaxViewDist
r_MotionBlurShutterSpeed
r_MultiGPU
r_MultiThreaded
r_PostMSAA
r_PostMSAAEdgeFilterNV
r_PostprocessEffects
r_PostProcessHUD3D
r_PostProcessHUD3DCache
r_PostProcessHUD3DDebugView
r_PostProcessHUD3DGlowAmount
r_PostProcessHUD3DShadowAmount
r_PostProcessHUD3DStencilClear
r_PredicatedTiling
r_PS3AllocFailureRate
r_PS3AllocFailureResource
r_rain
r_RainMaxViewDist_Deferred
r_refraction
r_RefreshRate
r_RenderAuxGeomDisable
r_RenderTargetsDeferredAllocation
r_shadercompilerport
r_shadercompilerserver
r_ShadersAsyncCompiling
r_ShadersDurango
r_ShadersKeepBetweenLevels
r_ShadersOrbis
r_ShadersPreactivate
r_ShadersRemoteCompiler
r_ShadowBlur
r_ShadowJittering
r_ShadowsBias
r_ShadowsMaskResolution
r_ShadowsStaticMap
r_ShadowsStaticMapResolution
r_ShadowTexFormat
r_silhouette_hires
r_SSAO
r_SSAODownscale
r_SSAOQuality
r_SSAORadius
r_SSReflCutoff
r_SSReflections
r_SSReflectionsForceDisabled
r_SSReflExp
r_SSReflHalfRes
r_Stats
r_StencilBits
r_stereodevice
r_StereoEyeDist
r_StereoFlipEyes
r_StereoGammaAdjustment
r_StereoHudScreenDist
r_StereoMode
r_StereoNearGeoScale
r_StereoOutput
r_StereoScreenDist
r_StereoStrength
r_stereosupportamd
r_sunshafts
r_TexAsyncPreloading
r_TexAsyncPreloading_Debug
r_TexAsyncPreloading_UseResourceList
r_TexAtlasSize
r_TexBumpResolution
r_TexelsPerMeter
r_TexMaxAnisotropy
r_TexMinAnisotropy
r_TexResolution
r_TexSkyResolution
r_TexturesFilteringQuality
r_TexturesStreaming
r_TexturesStreamingMipFading
r_UseEdgeAA
r_UseGSParticles
r_UseParticlesGlow
r_UseParticlesHalfRes
r_UseParticlesRefraction
r_UsePOM
r_UseSoftParticles
r_UseSRGB
r_VegetationSpritesTexRes
r_Vsync
r_WaterCaustics
r_WaterGodRays
r_WaterReflections
r_WaterReflectionsMinVisiblePixelsUpdate
r_WaterReflectionsQuality
r_WaterUpdateDistance
r_WaterUpdateFactor
r_Width
s_ADPCMDecoders
s_AllowNotCachedAccess
s_AudioPreloadsFile
s_BlockAlignSize
s_CompressedDialog
s_Compression
s_CullingByCache
s_debugmusic
s_debugsound
s_DialogVolume
s_Doppler
s_DopplerScale
s_drawobstruction
s_drawsounds
s_DummySound
s_dumpeventstructure
s_ErrorSound
s_FileAccess
s_filecachemanagerdebugfilter
s_filecachemanagerenable
s_FileCacheManagerSize
s_FileOpenHandleMax
s_FindLostEvents
s_FormatResampler
s_FormatSampleRate
s_FormatType
s_GameDialogVolume
s_GameMasterVolume
s_GameMusicVolume
s_GameReverbManagerPause
s_GameSFXVolume
s_HDR
s_HDRDebug
s_HDRFade
s_HDRFalloff
s_HDRLoudnessFalloff
s_HDRLoudnessMaxFalloff
s_HDRRange
s_HRTF_DSP
s_hwchannels
s_InactiveSoundIterationTimeout
s_LanguagesConversion
s_LoadNonBlocking
s_loadrequestsdisplaytime
s_MaxActiveSounds
s_MaxChannels
s_MemoryPoolSoundPrimary
s_MemoryPoolSoundPrimaryRatio
s_MemoryPoolSoundSecondary
s_MemoryPoolSystem
s_MinRepeatSoundTimeout
s_MPEGDecoders
s_MusicCategory
s_MusicEnable
s_MusicFormat
s_MusicMaxPatterns
s_MusicProfiling
s_MusicSpeakerBackVolume
s_MusicSpeakerCenterVolume
s_MusicSpeakerFrontVolume
s_MusicSpeakerLFEVolume
s_MusicSpeakerSideVolume
s_MusicStopAfterLoading
s_MusicStreaming
s_MusicVolume
s_NetworkAudition
s_NoFocusVolume
s_numloadingthreadstouse
s_Obstruction
s_ObstructionAccuracy
s_ObstructionMaxPierecability
s_ObstructionMaxRadius
s_ObstructionMaxValue
s_ObstructionUpdate
s_ObstructionVisArea
s_OffscreenEnable
s_OGGStreaming
s_OGGStreamingDelay
s_OutputConfig
s_PlaybackFilter
s_PrecacheData
s_PrecacheDuration
s_PreloadWeaponProjects
s_PriorityThreshold
s_Profiling
s_RecordConfig
s_ReverbDebugDraw
s_ReverbDelay
s_ReverbDynamic
s_ReverbEchoDSP
s_ReverbInstances
s_ReverbReflectionDelay
s_ReverbType
s_SFXVolume
s_SoftwareChannels
s_SoundEnable
s_soundinfo
s_SoundInfoLogFile
s_SoundMoods
s_SoundMoodsDSP
s_SpamFilterTimeout
s_SpeakerConfig
s_StopSoundsImmediately
s_StreamBufferSize
s_StreamDialogIntoMemory
s_StreamProjectFiles
s_UnloadData
s_UnloadProjects
s_UnusedSoundCount
s_UseRandomDelay
s_VariationLimiter
s_VisAreasPropagation
s_Vol0TurnsVirtual
s_VORBISDecoders
s_VUMeter
s_XMADecoders
show_hit_latency
spy
stats_fpsbuckets
stats_particles
stats_renderbatchstats
stats_rendersummary
stats_warnings
steam_shop_url_live
steam_shop_url_stage
steam_shop_url_test
sv_ai_hit_dist_thr_mult
sv_ai_hit_height_thr_mult
sv_AISystem
sv_anticheat_memscan_enabled
sv_attack_pos_validation
sv_attack_pos_validator_use_buffer
sv_autokick_latency
sv_autokick_latency_duration_max
sv_bind
sv_boost_rates
sv_check_remote_time
sv_game_stats_logging
sv_gamerules
sv_gamestats_streaming
sv_hit_dist_thr
sv_hit_dist_thr_move_mult
sv_hit_dist_thr_platform_mult
sv_hit_pos_validation
sv_hit_validation
sv_lanonly
sv_levelrotation
sv_maxmemoryusage
sv_maxplayers
sv_maxspectators
sv_password
sv_pellets_count_validation
sv_player_snaps_to_tsdb_debug
sv_port
sv_profanity_dictionary
sv_profanity_enabled
sv_random_item_drop_system
sv_scheduling
sv_SchedulingAffinity
sv_schedulingBucket
sv_schedulingClientTimeout
sv_schedulingServerTimeout
sv_servername
sv_shoot_dist_thr
sv_shoot_dist_thr_move_mult
sv_shoot_dist_thr_platform_mult
sv_sliceLoadBudget
sv_sliceLoadEnable
sv_sliceLoadLogging
sv_spectator_iterator
sv_telemetry_memory_limit
sv_telemetry_memory_log
sv_use_pos_prediction_in_shoot_pos_validation
sys_affinity
sys_build_version
sys_crash_force_send
sys_crashserver_project
sys_crashserver_url
sys_daemon_mode
sys_enable_budgetmonitoring
sys_FileAccessLog
sys_flash_amp_enable
sys_flash_check_filemodtime
sys_flash_curve_tess_error
sys_flash_debugdraw
sys_flash_debuglog
sys_flash_edgeaa
sys_flash_info
sys_flash_info_histo_scale
sys_flash_info_peak_exclude
sys_flash_info_peak_tolerance
sys_flash_log_options
sys_flash_newstencilclear
sys_flash_shared_font_path
sys_flash_static_pool_size
sys_flash_stereo_maxparallax
sys_flash_video_buffertime
sys_flash_video_buffertime_loading
sys_flash_video_buffertime_startup
sys_flash_video_soundvolume
sys_flash_warning_level
sys_float_exceptions
sys_localization_debug
sys_localization_test
sys_LocalMemoryDiagramAlpha
sys_LocalMemoryDiagramDistance
sys_LocalMemoryDiagramRadius
sys_LocalMemoryDiagramStreamingSpeedDistance
sys_LocalMemoryDiagramStreamingSpeedRadius
sys_LocalMemoryDiagramWidth
sys_LocalMemoryDrawText
sys_LocalMemoryGeometryLimit
sys_LocalMemoryGeometryStreamingSpeedLimit
sys_LocalMemoryInnerViewDistance
sys_LocalMemoryLogText
sys_LocalMemoryMaxMSecBetweenCalls
sys_LocalMemoryObjectAlpha
sys_LocalMemoryObjectHeight
sys_LocalMemoryObjectWidth
sys_LocalMemoryOptimalMSecPerSec
sys_LocalMemoryOuterViewDistance
sys_LocalMemoryStreamingSpeedObjectLength
sys_LocalMemoryStreamingSpeedObjectWidth
sys_LocalMemoryTextureLimit
sys_LocalMemoryTextureStreamingSpeedLimit
sys_LocalMemoryWarningRatio
sys_osversion
sys_PakPriority
sys_pdb_show_debug_info
sys_pdb_symbol_server_path
sys_pdb_symbol_temp_storage_path
sys_perfhud
sys_perfhud_fpsbucketsexclusive
sys_perfhud_pause
sys_physics_CPU
sys_root
sys_spec
sys_spec_AntiAliasing
sys_spec_Full
sys_spec_GameEffects
sys_spec_K01
sys_spec_max
sys_spec_MotionBlur
sys_spec_ObjectDetail
sys_spec_Particles
sys_spec_Physics
sys_spec_PostProcessing
sys_spec_Quality
sys_spec_Shading
sys_spec_Shadows
sys_spec_Sound
sys_spec_Texture
sys_spec_VolumetricEffects
sys_spec_Water
sys_streaming_loading_slicing
sys_streaming_pause_on_level_load
sys_user_folder
test_debug_history_data_aligned_scope_extents
test_debug_history_draw_legend
test_debug_history_inner_scope_max
test_debug_history_inner_scope_min
test_debug_history_num_x_grid_lines
test_debug_history_num_y_grid_lines
test_debug_history_outer_scope_max
test_debug_history_outer_scope_min
test_debug_history_time_depth
test_debug_history_update_when_invisible
theme_clouds
theme_contract_progress_visibility
theme_debug_paths
theme_gameroom_equip_character
theme_help_mode
theme_lobby_chat_show_always
theme_lobby_chat_whisper_enabled
theme_options_submenu
theme_promo_bar
theme_random_box_equip_character
theme_room_creation_show_primary_menu
theme_room_leave_confirmation_message
theme_shop_boosters_confirmation_message
theme_status_bar
theme_status_bar_lock_config
ui_area_name_enabled
ui_area_name_fade_delay
ui_crown_reward_close_timeout
ui_damageinfo_delay
ui_dump_silhouettes
ui_dump_state
ui_editor_enable
ui_flowchart_mode
ui_lightPreset
ui_lobby_rating_tab_min_rank
ui_lobby_services_tab_enabled
ui_lobby_survival_tab_enabled
ui_mailbox_enabled
ui_mipmaps
ui_money_refill_enable
ui_money_refill_min_rank
ui_money_refill_min_repair_percent
ui_offer_name_game_money
ui_offer_name_resurrection_coin
ui_randombox_choice_limitation_enabled
ui_reward_close_timeout
ui_reward_data_timeout
ui_reward_max_visible_players
ui_reward_support_multiplier
ui_show_average_searching_time
ui_show_explosives_hit_indicator
ui_surrender_vote_enabled
ui_theme
ui_tutorial_mandatory
ui_voip_enabled
ui_wpanels_inactive_alpha
VisualConsoleSubStr
weapon_cache_debug
weapon_cache_debug_filter
```

### `scripts/network/client_cvars.txt`

```text
capture_misc_render_buffers
cl_gameroom_debug
demo_ai
demo_file
demo_finish_memreplay_sizer
demo_finish_memreplay_stop
demo_fixed_timestep
demo_game_state
demo_max_frames
demo_noinfo
demo_num_runs
demo_panoramic
demo_profile
demo_quit
demo_restart_level
demo_save_every_frame
demo_savestats
demo_screenshot_frame
demo_scroll_pause
demo_time_of_day
demo_vtune
e_ParticlesPreload
g_achievement_backend_debug
g_telemetry_compress_gamelog
g_telemetry_compression_level
g_telemetry_compression_mem_level
g_telemetry_compression_window_bits
g_telemetry_drawcall_budget
g_telemetry_logging
g_telemetry_onlyInGame
g_telemetry_polygon_budget
g_telemetry_port
g_telemetry_server
g_telemetry_transaction_recording
g_telemetry_upload_errorlogs
g_telemetry_upload_gamelogs
g_telemetry_upload_in_progress
g_telemetryDisplaySessionId
g_telemetrySampleRateBandwidth
g_telemetrySampleRateMemory
g_telemetrySampleRatePerformance
g_telemetrySampleRateSound
g_telemetryStreamGameLog
g_telemetryTags
net_input_dump
net_input_trace
net_input_type
p_draw_helpers
pp_rsfdebugwrite
pp_rsfdebugwriteonload
profilestreaming
r_anisoblendweight
r_anisoforce
r_anisomax
r_anisomin
r_anisopasses
r_anisorefdistance
r_anisoscale
r_armourpulsespeedmultiplier
r_batching
r_batchtype
r_beamshelpers
r_beamssoftclip
r_cbstatic
r_cbstaticdebug
r_character_nodeform
r_charactereditorhotfix
r_cloakfadebydist
r_cloakfadelightscale
r_cloakfademaxdistsq
r_cloakfademindistsq
r_cloakfademinvalue
r_cloakheatscale
r_cloaklightscale
r_cloakminlightvalue
r_cloakrefractionfadebydist
r_cloakrefractionfademaxdistsq
r_cloakrefractionfademindistsq
r_cloakrefractionfademinvalue
r_cloakrenderinthermalvision
r_cloaktransitionlightscale
r_cloudsdebug
r_colorgradingchartscache
r_colorgradinglevels
r_colorgradingselectivecolor
r_conditionalrendering
r_consolebackbufferheight
r_consolebackbufferwidth
r_coronacolorscale
r_coronafade
r_coronasizescale
r_cullbyclipplanes
r_customvisions
r_debugfontrendering
r_debuglayereffect
r_debuglights
r_debuglightvolumes
r_debugrefraction
r_debugrendermode
r_debugvoxterrainx
r_debugvoxterrainy
r_deferreddecals
r_deferreddecalsdebug
r_deferredshadingcubemaps
r_deferredshadingdebug
r_deferredshadingdepthboundstest
r_deferredshadingheightbasedambient
r_deferredshadinglightlodratio
r_deferredshadinglightstencilratio
r_deferredshadinglightvolumes
r_deferredshadingscissor
r_deferredshadingsortlights
r_deferredshadingstencilprepass
r_deferredshadingtiled
r_deferredshadingtiledratio
r_deferredshadingtilesx
r_deferredshadingtilesy
r_depthoffieldbokeh
r_depthoffieldbokehquality
r_depthoffieldstencilprepass
r_detailscale
r_dofminz
r_dofminzblendmult
r_dofminzscale
r_drawnearfarplane
r_drawnearfov
r_drawnearzrange
r_dyntexatlasdyntexsrcsize
r_dyntexatlasvoxterrainmaxsize
r_dyntexsourcesharedrtheight
r_dyntexsourcesharedrtwidth
r_enablealttab
r_envcmupdateinterval
r_envlcmupdateinterval
r_excludemesh
r_excludeshader
r_eyeadaptationspeed
r_flashmattexresquality
r_flush
r_fogdepthtest
r_fogglassbackbuffermaxresolves
r_fogglassbackbufferresolvedebug
r_fogglassbackbufferresolvedepththreshold
r_fur
r_geominstancingthreshold
r_graphstyle
r_hdrdebug
r_hdreyeadaptioncache
r_hdrforceupdatetextures
r_hdrrangeadapt
r_hdrrangeadaptationspeed
r_hdrrangeadaptlbuffermax
r_hdrrangeadaptlbuffermaxrange
r_hdrrangeadaptmax
r_hdrrangeadaptmaxrange
r_hdrtexformat
r_hdrvignetting
r_hudhiteffect
r_impostersdraw
r_impostersupdateperframe
r_internal_flag_unified_preview
r_irradiancevolumes
r_log
r_logshaders
r_logtexstreaming
r_logvbuffers
r_logvidmem
r_materialsbatching
r_maxsuitpulsespeedmultiplier
r_measureoverdrawscale
r_mergerenderchunks
r_meshpoolsize
r_meshprecache
r_meshvolatilepoolsize
r_motionbluradaptivesampling
r_motionblurframetimescale
r_nightvision
r_nightvisionambientmul
r_nightvisionbrightlevel
r_nightvisioncammovnoiseamount
r_nightvisioncammovnoiseblendspeed
r_nightvisionfinalmul
r_nightvisionsonarlifetime
r_nightvisionsonarmultiplier
r_nightvisionsonarradius
r_nightvisionviewdist
r_nodrawnear
r_nodrawshaders
r_nohwgamma
r_normalslength
r_optimisedlightsetup
r_pointslightshafts
r_postmsaaineditingmode
r_postmsaamode
r_postprocessfilters
r_postprocessgamefx
r_postprocessnanoglassdebugview
r_postprocessparamsblending
r_postprocessparamsblendingtimescale
r_postprocessreset
r_printmemoryleaks
r_profilegpu
r_profileshaders
r_profileshadersgroupbyname
r_profileshaderssmooth
r_rainamount
r_raindistmultiplier
r_raindropseffect
r_rainignorenearest
r_rainlayersperframe
r_rainmaxviewdist
r_rainoccludersizetreshold
r_rc_autoinvoke
r_reflections
r_reflectionsoffset
r_reflectionsquality
r_refractionpartialresolves
r_releaseallresourcesonexit
r_reloadshaders
r_rendermeshhashgridunitsize
r_rendertargetpoolsize
r_scissor
r_scratches
r_shadercompilerdontcache
r_shadersasyncactivation
r_shadersasyncmaxthreads
r_shaderscacheoptimiselog
r_shaderscompileautoactivate
r_shadersdebug
r_shadersdx11
r_shadersdx9
r_shadersediting
r_shadersignoreincludeschanging
r_shadersintcompiler
r_shaderslazyunload
r_shaderslogcachemisses
r_shadersnocompile
r_shaderspreactivate
r_shadersprecachealllights
r_shadersps3
r_shaderssubmitrequestline
r_shadersuseinstancelookuptable
r_shadersxenon
r_shadowbluriness
r_shadowgen
r_shadowgengs
r_shadowgenmode
r_shadowpass
r_shadowsdeferredmode
r_shadowsdepthboundnv
r_shadowsforwardpass
r_shadowsgridaligned
r_shadowsmaskdownscale
r_shadowsstencilprepass
r_shadowsuseclipvolume
r_showbufferusage
r_showdyntextures
r_showdyntexturesfilter
r_showdyntexturesmaxcount
r_showgammareference
r_showlightbounds
r_showlines
r_showmt
r_shownormals
r_showonlyshader
r_showrendertarget
r_showrendertarget_filtered
r_showrendertarget_fullscreen
r_showtangents
r_showtexture
r_showtimegraph
r_showvideomemorystats
r_softalphatest
r_sonarvision
r_splitscreenactive
r_ssaoamount
r_ssaocontrast
r_ssaotemporalconvergence
r_ssgi
r_ssgiamount
r_ssgiblur
r_ssgiquality
r_ssgiradius
r_terrainao
r_terrainao_fadedist
r_testsplitscreen
r_texbindmode
r_texgrid
r_texlog
r_texmaxsize
r_texminsize
r_texnoaniso
r_texnoload
r_texpostponeloading
r_texpreallocateatlases
r_texture_anisotropic_level
r_texturecompressor
r_textureloddistanceratio
r_texturesskiplowermips
r_texturesstreamingdebug
r_texturesstreamingdebugdumpintolog
r_texturesstreamingdebugfilter
r_texturesstreamingdebugminmip
r_texturesstreamingdebugminsize
r_texturesstreamingmaxrequestedjobs
r_texturesstreamingmaxrequestedmb
r_texturesstreamingminreadsizekb
r_texturesstreamingmipbias
r_texturesstreamingmipclampdvd
r_texturesstreamingnoupload
r_texturesstreamingonlyvideo
r_texturesstreamingpostponemips
r_texturesstreamingpostponethresholdkb
r_texturesstreamingpostponethresholdmip
r_texturesstreamingresidencyenabled
r_texturesstreamingresidencythrottle
r_texturesstreamingresidencytime
r_texturesstreamingresidencytimetestlimit
r_texturesstreamingsync
r_texturesstreampooldefragmentation
r_texturesstreampoolfragmentationcount
r_texturesstreampoolsize
r_thermalvision
r_thermalvisionviewcloakflickermaxintensity
r_thermalvisionviewcloakflickerminintensity
r_thermalvisionviewcloakfrequencyprimary
r_thermalvisionviewcloakfrequencysecondary
r_thermalvisionviewdistance
r_usealphablend
r_usehwskinning
r_usemateriallayers
r_usemergedposts
r_useparticles_giamount
r_useparticleshalfres_mincount
r_useparticleshalfresdebug
r_useparticleshalfresforce
r_useparticlesmerging
r_useshadowspool
r_usezpass
r_validatedraw
r_varianceshadowmapbluramount
r_vegetationalphatestonly
r_vegetationspritesdebug
r_vegetationspritesgenalways
r_vegetationspritesnogen
r_watercausticsdeferred
r_watercausticsdistance
r_waterreflectionsmgpu
r_waterreflectionsminvisupdatedistancemul
r_waterreflectionsminvisupdatefactormul
r_waterreflectionsuseminoffset
r_waterupdatethread
r_wireframe
r_zfightingdepthscale
r_zfightingextrude
r_zpassdepthsorting
r_zpassonly
stats_fpsbuckets
stats_particles
stats_renderbatchstats
stats_rendersummary
stats_warnings
sys_budget_frametime
sys_budget_numdrawcalls
sys_budget_soundchannels
sys_budget_soundcpu
sys_budget_soundmem
sys_budget_streamingthroughput
sys_budget_sysmem
sys_budget_videomem
sys_budget_xenon_estimation
sys_flash
sys_perfhud_fpsbucketsexclusive
sys_perfhud_pause
VisualConsole
```

### `scripts/network/release_client_cvars.txt`

```text
r_anisoblendweight
r_anisomax
r_anisomin
r_anisopasses
r_anisorefdistance
r_anisoscale
r_armourpulsespeedmultiplier
r_batchtype
r_beamshelpers
r_beamssoftclip
r_cbstatic
r_charactereditorhotfix
r_cloakfadebydist
r_cloakfadelightscale
r_cloakfademaxdistsq
r_cloakfademindistsq
r_cloakfademinvalue
r_cloakheatscale
r_cloaklightscale
r_cloakminlightvalue
r_cloakrefractionfadebydist
r_cloakrefractionfademaxdistsq
r_cloakrefractionfademindistsq
r_cloakrefractionfademinvalue
r_cloakrenderinthermalvision
r_cloaktransitionlightscale
r_colorgradingchartscache
r_colorgradingselectivecolor
r_conditionalrendering
r_consolebackbufferheight
r_consolebackbufferwidth
r_coronacolorscale
r_coronafade
r_coronasizescale
r_deferredshadingheightbasedambient
r_deferredshadinglightlodratio
r_deferredshadinglightstencilratio
r_deferredshadingsortlights
r_deferredshadingstencilprepass
r_deferredshadingtiledratio
r_deferredshadingtilesx
r_deferredshadingtilesy
r_detailscale
r_dofminz
r_dofminzblendmult
r_dofminzscale
r_drawnearfarplane
r_drawnearfov
r_drawnearzrange
r_dyntexatlasdyntexsrcsize
r_dyntexatlasvoxterrainmaxsize
r_dyntexsourcesharedrtheight
r_dyntexsourcesharedrtwidth
r_enablealttab
r_envcmupdateinterval
r_envlcmupdateinterval
r_excludemesh
r_excludeshader
r_eyeadaptationspeed
r_flashmattexresquality
r_flush
r_fogdepthtest
r_fogglassbackbufferresolvedepththreshold
r_geominstancingthreshold
r_hdreyeadaptioncache
r_hdrrangeadaptationspeed
r_hdrrangeadaptlbuffermax
r_hdrrangeadaptlbuffermaxrange
r_hdrrangeadaptmax
r_hdrrangeadaptmaxrange
r_impostersupdateperframe
r_maxsuitpulsespeedmultiplier
r_meshpoolsize
r_meshvolatilepoolsize
r_nightvisionambientmul
r_nightvisionbrightlevel
r_nightvisioncammovnoiseamount
r_nightvisioncammovnoiseblendspeed
r_nightvisionfinalmul
r_nightvisionsonarlifetime
r_nightvisionsonarmultiplier
r_nightvisionsonarradius
r_nightvisionviewdist
r_normalslength
r_postmsaamode
r_postprocessparamsblendingtimescale
r_postprocessreset
r_rainamount
r_raindistmultiplier
r_rainlayersperframe
r_rainmaxviewdist
r_rainoccludersizetreshold
r_rc_autoinvoke
r_reflectionsoffset
r_rendermeshhashgridunitsize
r_rendertargetpoolsize
r_scissor
r_shadercompilerdontcache
r_shadersasyncactivation
r_shadersasyncmaxthreads
r_shaderscacheoptimiselog
r_shadersdx11
r_shadersdx9
r_shadersintcompiler
r_shaderslogcachemisses
r_shaderspreactivate
r_shadersps3
r_shaderssubmitrequestline
r_shadersuseinstancelookuptable
r_shadersxenon
r_shadowbluriness
r_shadowsdepthboundnv
r_showdyntexturesfilter
r_showdyntexturesmaxcount
r_showonlyshader
r_ssaoamount
r_ssaocontrast
r_ssaotemporalconvergence
r_ssgiamount
r_ssgiradius
r_textureloddistanceratio
r_texturesskiplowermips
r_texturesstreamingmaxrequestedjobs
r_texturesstreamingmaxrequestedmb
r_texturesstreamingmipbias
r_texturesstreamingmipclampdvd
r_texturesstreamingresidencythrottle
r_texturesstreamingresidencytime
r_texturesstreamingresidencytimetestlimit
r_texturesstreamingsync
r_texturesstreampooldefragmentation
r_texturesstreampoolfragmentationcount
r_texturesstreampoolsize
r_thermalvisionviewcloakflickermaxintensity
r_thermalvisionviewcloakflickerminintensity
r_thermalvisionviewdistance
r_usemergedposts
r_useparticles_giamount
r_usezpass
r_varianceshadowmapbluramount
r_watercausticsdeferred
r_watercausticsdistance
r_waterreflectionsminvisupdatedistancemul
r_waterreflectionsminvisupdatefactormul
r_waterupdatethread
r_zfightingdepthscale
r_zfightingextrude
sys_flash
```

### `scripts/network/server_cvars.txt`

```text
ban_timeout
g_friendlyfireratio
hud_new_hit_indicator
net_enable_voice_chat
online_verbose
sv_gamerules
sv_lanonly
sv_levelrotation
sv_maxplayers
sv_maxspectators
sv_password
sv_port
sv_requireinputdevice
sv_servername
sv_timeofdayenable
sv_timeofdaylength
sv_timeofdaystart
```

## Limites da auditoria

- A lista runtime completa do `IConsole` não foi exportada durante esta geração porque `Game.exe` estava fechado. A enumeração do WarOne mostra todos os nomes que a sessão atual registrar quando o jogo estiver aberto; ela não infere argumentos, efeitos ou ajuda ausente.
- A auditoria dos 372 PAKs encontrou os quatro arquivos de CVar listados acima. O PAK `GameData.pak` contém `libs/ui/cvartune.xml` com oito CVars de presets de interface, não outra lista completa. `fonts/console.xml` é um recurso visual.
- `DedicatedServer.exe` é um loader do build CryEngine; seu binário sozinho não contém um catálogo textual completo. Os 17 nomes de `server_cvars.txt` são candidatos estáticos. Comandos adicionais registrados em runtime no processo dedicado exigem uma coleta IConsole nesse processo.
- A ocorrência de `g_cheats` em preset habilita a CVar de cheats da sessão quando aceita pelo servidor. Não desliga a verificação de biblioteca nem evita o alerta `CHEAT: library_location` da proxy `d3d9.dll`.

### Como atualizar

```powershell
python .\ferramentas\gerar_catalogo_comandos_dev20.py --workspace <workspace>
```
