// Painel: os controles (botão, caixa de marcar, barra, lista, entrega) vêm de um arquivo de texto na pasta
// do console, para a equipe montar o próprio painel sem recompilar nada.
#include "comum.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

#if defined(WARONE_DEV20)
static const char* const PAINEL_PADRAO = R"PAINEL(# Console WarOne DEV20
# As CVars disponíveis na sessão atual aparecem integralmente na aba Variáveis.
# A subaba Árvore do console mostra os nomes registrados no IConsole em runtime.
# Este painel reúne comandos candidatos. As dicas distinguem o que foi observado do que ainda precisa ser validado no DEV20.
# alternar | Rótulo | comando ligado | comando desligado | CVar ou - | valor ligado ou - | valor desligado ou - | dica
# Em alternar, a CVar de leitura é opcional; sem readback, o WarOne mostra apenas o último pedido, nunca confirma o estado.

[Partida]
botao | Comandos administrativos | /remote help
botao | Pausar inimigos | /remote pausar
botao | Soltar inimigos | /remote soltar
botao | Virar dono da sala | /remote king
botao | Jogadores conectados | /remote online
botao | Trocar a missão da sala | /remote funmap {missão:missoes}
botao | Jogador para observador | /remote observer {apelido}
botao | Capturar tela | /remote screen {jogador} | Usa 800x600 padrão; o servidor não devolve a imagem ao WarOne.

[Itens]
botao | Buscar item | /remote item {nome ou ID} | Pesquisa o catálogo remoto pelo nome interno, nome localizado ou tipo.
entrega | Enviar arma | armas
entrega | Enviar equipamento | equipamentos
entrega | Enviar item | itens
botao | Enviar XP | /remote giveitem {apelido} exp_item_01 q {quantidade}
botao | Enviar GP | /remote giveitem {apelido} game_money_item_01 q {quantidade}
botao | Enviar Crown | /remote giveitem {apelido} crown_money_item_01 q {quantidade}
botao | Abrir caixa | /remote giveitem {apelido} {caixa:caixas} u 0 | A caixa é aberta e os prêmios são entregues na hora

[Warbox]
botao | Ver prêmios | /remote premios {caixa:caixas}
botao | Ver garantia | /remote caixas {apelido}

[Conquistas]
botao | Buscar conquista | /remote findachievements {texto}
botao | Enviar conquista | /remote giveachievement {apelido} {conquista:conquistas}

[Jogadores]
botao | Desconectar | /remote kick {apelido}
botao | Banir jogador | /remote ban {apelido} | Duração definida pelo backend

[Combate]
nota | Comandos candidatos. cl_ds_command aparece em presets de testmode do PAK; disponibilidade no cliente de produção ainda não foi confirmada.
alternar | Cheats da sessão local | cl_ds_command g_cheats 1 | cl_ds_command g_cheats 0 | - | - | - | Em validação: comando remoto do servidor local; não desliga anti-cheat. O estado só é mostrado como pedido, pois não há readback autoritativo no cliente.
alternar | Imortalidade | cl_ds_command g_godMode 1 | cl_ds_command g_godMode 0 | - | - | - | Em validação: comando remoto do servidor local; o cliente não fornece readback autoritativo.
caixa | Stamina ilimitada | g_unlimitedstamina | 0 | 1 | Em validação: nesta sessão a ativação não foi confirmada; o toggle exige readback.
caixa | Dispersão | cl_hack_spread | 0 | 1 | Em validação: Relato de teste; efeito não confirmado independentemente; o estado aparece após leitura da CVar.
caixa | Recuo | cl_hack_recoil | 0 | 2 | Em validação: Relato de teste; efeito não confirmado independentemente; o valor ativo informado foi 2.
caixa | Recarga instantânea | cl_hack_drop_shoots | 0 | 2 | Em validação: Relato de teste; efeito não confirmado independentemente; o valor ativo informado foi 2.
botao | Spread manual em zero | cl_hack_spread_value 0 | Em validação: valor observado em teste; efeito ainda sem descrição independente.
botao | Oscilação horizontal em zero | cl_hack_sway 0 | Em validação: a captura lista cl_hack_sway em 0, mas o efeito não foi confirmado.
botao | Câmera, eixo X em zero | hack_camera_shift_x 0 | Em validação: valor observado em teste; experimental.
botao | Câmera, eixo Y em zero | hack_camera_shift_y 0 | Em validação: valor observado em teste; experimental.
botao | Câmera, eixo Z em zero | hack_camera_shift_z 0 | Em validação: valor observado em teste; experimental.
botao | Multiplicador de hit radius em 1 | hack_hit_radius_mult 1 | Em validação: efeito sem documentação independente.
botao | Salvar posição e direção | hack_pos_dir_save | Teste observado.
botao | Limpar posição e direção | hack_pos_dir_clear | Teste observado.
botao | Buscar nomes de hack | ?hack | Pesquisa local do WarOne por nomes runtime relacionados a hack; não executa o help nativo.
botao | Buscar ajuda por nome | ?help | Pesquisa local do WarOne por nomes runtime relacionados a help; não executa um help nativo.
nota | Munição infinita: o apóstrofo simples foi relatado como atalho; os presets testmode contêm i_unlimitedAmmo 1/2. O valor de desligamento não foi confirmado.

[Bots]
nota | Comandos candidatos. cl_ds_command aparece em presets de testmode; os demais são tentativas locais e dependem do registro da CVar no build.
caixa | Magnet | g_hack_magnet | 0 | 1 | O estado acompanha a leitura da CVar nesta sessão.
barra | Magnet · distância dos bots | g_hack_magnet_offset | 0 | 10 | 0.1 | Em validação: Faixa visual 0–10 baseada em valores observados; não é o limite máximo declarado pelo motor.
caixa | Wallshot | cl_hack_wallshot | 0 | 2 | Em validação: Relato de teste; efeito não confirmado independentemente; depende de CVar registrada e sessão compatível.
caixa | Raycast de projéteis | g_ray_bullet_hack | 0 | 1 | Em validação: comando relatado; efeito não identificado.
botao | Teste de position hack | g_position_hack_test | Em validação: comando observado; efeito sem documentação.
alternar | Posição de tiro dos bots | cl_ds_command ai_draw_fire_pos 1 | cl_ds_command ai_draw_fire_pos 0 | - | - | - | Em validação: diagnóstico remoto da IA; o cliente não fornece readback autoritativo.
alternar | Goal pipe dos bots | cl_ds_command ai_draw_goalpipe 1 | cl_ds_command ai_draw_goalpipe 0 | - | - | - | Em validação: diagnóstico remoto; o cliente não fornece readback autoritativo.
alternar | Alvo de atenção dos bots | cl_ds_command ai_draw_attention_target 1 | cl_ds_command ai_draw_attention_target 0 | - | - | - | Em validação: diagnóstico remoto; o cliente não fornece readback autoritativo.
alternar | Bots ignoram o jogador | cl_ds_command ai_ignoreplayer 1 | cl_ds_command ai_ignoreplayer 0 | - | - | - | Em validação: comando remoto; o cliente não fornece readback autoritativo.
alternar | Bots ignoram estímulo visual | cl_ds_command ai_ignoreVisualStimulus 1 | cl_ds_command ai_ignoreVisualStimulus 0 | - | - | - | Em validação: comando remoto; o cliente não fornece readback autoritativo.
alternar | Atualização da IA | cl_ds_command ai_systemupdate 1 | cl_ds_command ai_systemupdate 0 | - | - | - | Em validação: comando remoto; o cliente não fornece readback autoritativo.

[Tela]
caixa | Informações de desempenho | r_DisplayInfo | 0 | 1 | Exibe o HUD de desempenho do jogo.
caixa | Últimas mensagens do console | con_display_last_messages | 0 | 1 | Alterna a exibição das mensagens nativas recentes.

[Testes]
caixa | Congelar o tempo | t_scale | 1 | 0 | Relato de teste; efeito não confirmado independentemente; ligado = 0, desligado = 1.
botao | Munição · background 2 | cl_background_server_command i_unlimitedAmmo 2 | Em validação: `i_unlimitedAmmo 2` aparece em preset testmodehud20; não foi validado em runtime.
botao | Munição · dedicado 2 | cl_ds_command i_unlimitedAmmo 2 | Em validação: `i_unlimitedAmmo 2` aparece em preset testmodehud20; não foi validado em runtime.
botao | Munição · background 1 | cl_background_server_command i_unlimitedAmmo 1 | Em validação: `i_unlimitedAmmo 1` aparece em preset testmodever1; não há semântica de desligamento confirmada.
botao | Munição · dedicado 1 | cl_ds_command i_unlimitedAmmo 1 | Em validação: `i_unlimitedAmmo 1` aparece em preset testmodever1; não há semântica de desligamento confirmada.
botao | Megadano, modo 2 | cl_hack_megadamage 2 | Relato de teste: killbar apresenta corpo a corpo.
botao | Megadano, modo 1 | cl_hack_megadamage 1 | Relato de teste: uma bala elimina, bots também.
botao | Desativar megadano | cl_hack_megadamage 0
caixa | Simular atraso de rede | net_packetextralag | 0 | 1 | Em validação: Teste relatado; o valor 0 restaura o padrão.
caixa | Simular perda de pacotes | net_packetlossrate | 0 | 1 | Em validação: Teste relatado; o valor 0 restaura o padrão.

[Testes do servidor]
nota | Comandos legados do dispatcher Masterserver que não apareciam na ajuda anterior.
botao | Entrega de teste ao perfil admin | /remote test1 | O handler envia rg01_shop e rg01_zsd01_shop, mas responde antes da confirmação da notificação.
botao | Marcar admin como não pronto | /remote tu | Exige estar em uma sala; define o status do perfil admin para não pronto.

[Em observação]
botao | Limite de moedas em 0 | g_coins_usage_limit_enabled 0 | Em validação: Um teste indicou que não produziu moedas infinitas.
texto | Limite de uso de moedas | g_coins_usage_limit_enabled | Em validação: Um teste indicou que 0 não produziu moedas infinitas.
botao | Tentar coleta automática | cl_hack_pickup_items | Em validação: Um teste indicou que não funciona.
barra | Velocidade do jogador | g_speed_hack | 0 | 10 | 0.1 | Em validação: faixa visual baseada no valor 10 relatado; máximo real não confirmado e houve retorno para trás.
barra | Salto no ar | g_air_jump_hack | 0 | 2 | 0.1 | Em validação: faixa visual baseada no valor 2 relatado; o efeito de voo não foi confirmado.
botao | Testar headshot automático em 2 | cl_hack_headshot 2 | Em validação: Valor relatado sem efeito.
texto | Headshot automático | cl_hack_headshot | Em validação: Valor 2 foi relatado sem efeito.
barra | Distância do salto | g_jump_distance_hack | 0 | 10 | 0.1 | Em validação: faixa visual baseada no valor 10 relatado; máximo real não confirmado e houve retorno para trás.
barra | Altura do salto | g_jump_hack | 0 | 10 | 0.1 | Em validação: faixa visual baseada no valor 10 relatado; máximo real não confirmado e houve queda para baixo.
botao | Teste de hit actor | hack_hit_actor | Em validação: Sem sintaxe de argumentos conhecida.
botao | Verificação de hack físico em 1 | p_checkPhysicalHack 1 | Em validação: Uso relatado sem efeito identificado.
texto | Verificação de hack físico | p_checkPhysicalHack | Em validação: Um teste indicou que o uso não está claro.
texto | God mode, ignorar convoy | g_godMode_IgnoreConvoy | Em validação: Um teste indicou que não funciona; a edição só vale se o motor aceitar o valor.
texto | Oscilação horizontal, nome antigo | cl_hack_sway_h | Em validação: Nome informado antes; não aparece no ?hack da captura.
texto | Tempo de coma | g_comaTime | Em validação: Uso relatado sem parâmetros confirmados.
texto | Tempo limite de AFK | g_ingame_afk_timeout | Em validação: Uso relatado sem unidade confirmada.
texto | Encerrar PvP sem inimigos | g_pvp_end_when_enemy_team_empty | Em validação: Um teste indicou que não funciona.
texto | Limite de frags | g_fraglimit | Em validação: Uso relatado sem valor confirmado.

[Imagem]
lista | Qualidade geral | sys_spec | Baixa=1 | Média=2 | Alta=3 | Muito alta=4
caixa | Sincronia vertical | r_VSync | 0 | 1
barra | Limite de quadros por segundo | sys_MaxFPS | 0 | 240 | 5
barra | Gama | r_Gamma | 0.5 | 2 | 0.05
barra | Brilho | r_Brightness | 0 | 1 | 0.05
barra | Contraste | r_Contrast | 0 | 1 | 0.05
lista | Filtro anisotrópico | r_TexMaxAnisotropy | Desligado=1 | 2x=2 | 4x=4 | 8x=8 | 16x=16
botao | Captura local candidata | r_GetScreenShot 1 | Nome encontrado em GameScriptsC_x64.pak; registro no IConsole DEV20 ainda não confirmado.

[Som]
barra | Volume geral | s_GameMasterVolume | 0 | 1 | 0.05
barra | Volume da música | s_MusicVolume | 0 | 1 | 0.05
barra | Volume dos efeitos | s_SFXVolume | 0 | 1 | 0.05
barra | Volume das falas | s_DialogVolume | 0 | 1 | 0.05
)PAINEL";
#else
static const char* const PAINEL_PADRAO =
    "# Painel do Console WarOne\r\n"
    "#\r\n"
    "# Cada linha vira um controle na aba Painel. Depois de mudar este arquivo, aperte Recarregar na aba Painel.\r\n"
    "# As partes de uma linha são separadas por uma barra vertical. A última parte, quando sobra, é a dica.\r\n"
    "#\r\n"
    "#   [Título]                                        começa um grupo de controles\r\n"
    "#   botao | Rótulo | linha de comando | dica        executa a linha ao clicar\r\n"
    "#   entrega | Rótulo | lista                        entrega um item a um jogador (lista: armas, equipamentos, itens)\r\n"
    "#   caixa | Rótulo | variável | desligado | ligado  caixa de marcar; os dois valores são o que vai para a variável\r\n"
    "#   barra | Rótulo | variável | mínimo | máximo | passo\r\n"
    "#   lista | Rótulo | variável | Nome=valor | Nome=valor | ...\r\n"
    "#   texto | Rótulo | variável                       campo para digitar o valor\r\n"
    "#   nota  | Um texto qualquer\r\n"
    "#\r\n"
    "# Na linha de comando do botão, o que estiver entre chaves vira um campo para preencher antes de enviar:\r\n"
    "#   {apelido}                 campo de digitar; o nome entre as chaves é a dica que aparece nele\r\n"
    "#   {caixa:caixas}            lista de escolha com busca. Listas prontas: armas, equipamentos, itens, caixas,\r\n"
    "#                             conquistas e missoes (a de missões vem do servidor quando a lista é aberta)\r\n"
    "#   {modo:a=Fácil,b=Difícil}  lista de escolha com as opções escritas aqui mesmo (valor=nome que aparece)\r\n"
    "#\r\n"
    "# Linha que começa com /remote vai para o servidor, como no chat. As outras vão para o console do jogo.\r\n"
    "# Variável protegida (CHEAT) o jogo não deixa mudar; o painel mostra o controle apagado.\r\n"
    "\r\n"
    "[Partida]\r\n"
    "botao | Pausar inimigos | /remote pausar | Para os inimigos da partida da sua sala\r\n"
    "botao | Soltar inimigos | /remote soltar | Solta os inimigos que foram pausados\r\n"
    "botao | Virar dono da sala | /remote king\r\n"
    "botao | Jogadores conectados | /remote online\r\n"
    "botao | Trocar a missão da sala | /remote funmap {missão:missoes} | Escolha a missão pelo nome. Use antes de iniciar a partida\r\n"
    "\r\n"
    "[Itens]\r\n"
    "entrega | Entregar arma | armas\r\n"
    "entrega | Entregar equipamento | equipamentos\r\n"
    "entrega | Entregar qualquer item | itens\r\n"
    "botao | Dar experiência | /remote giveitem {apelido} exp_item_01 q {quantidade}\r\n"
    "botao | Dar GP | /remote giveitem {apelido} game_money_item_01 q {quantidade}\r\n"
    "botao | Dar Crown | /remote giveitem {apelido} crown_money_item_01 q {quantidade}\r\n"
    "\r\n"
    "[Warbox]\r\n"
    "botao | Ver os prêmios e as chances | /remote premios {caixa:caixas} | Lista os prêmios da caixa, do mais raro ao mais comum\r\n"
    "botao | Abrir uma caixa para o jogador | /remote giveitem {apelido} {caixa:caixas} u 0 | A caixa é aberta na hora e o jogador recebe os prêmios sorteados\r\n"
    "botao | Contagem da garantia do jogador | /remote caixas {apelido} | Só as caixas com arma Gold têm garantia\r\n"
    "\r\n"
    "[Conquistas]\r\n"
    "botao | Entregar conquista | /remote giveachievement {apelido} {conquista:conquistas}\r\n"
    "\r\n"
    "[Jogadores]\r\n"
    "botao | Desconectar jogador | /remote kick {apelido}\r\n"
    "botao | Jogador para observador | /remote observer {apelido} | Repetir o comando desfaz a troca\r\n"
    "botao | Bloquear conta | /remote ban {apelido} | Dura cerca de 10 anos e não tem comando para desfazer\r\n"
    "\r\n"
    "[Imagem]\r\n"
    "lista | Qualidade geral | sys_spec | Baixa=1 | Média=2 | Alta=3 | Muito alta=4\r\n"
    "caixa | Sincronia vertical | r_VSync | 0 | 1\r\n"
    "barra | Limite de quadros por segundo (0 = sem limite) | sys_MaxFPS | 0 | 240 | 5\r\n"
    "barra | Campo de visão | cl_fov | 50 | 100 | 1\r\n"
    "barra | Gama | r_Gamma | 0.5 | 2 | 0.05\r\n"
    "barra | Brilho | r_Brightness | 0 | 1 | 0.05\r\n"
    "barra | Contraste | r_Contrast | 0 | 1 | 0.05\r\n"
    "lista | Filtro anisotrópico | r_TexMaxAnisotropy | Desligado=1 | 2x=2 | 4x=4 | 8x=8 | 16x=16\r\n"
    "caixa | Sombras | e_Shadows | 0 | 1\r\n"
    "barra | Distância de visão | e_ViewDistRatio | 20 | 100 | 5\r\n"
    "\r\n"
    "[Som]\r\n"
    "barra | Volume geral | s_GameMasterVolume | 0 | 1 | 0.05\r\n"
    "barra | Volume da música | s_MusicVolume | 0 | 1 | 0.05\r\n"
    "barra | Volume dos efeitos | s_SFXVolume | 0 | 1 | 0.05\r\n"
    "barra | Volume das falas | s_DialogVolume | 0 | 1 | 0.05\r\n"
    "\r\n"
    "[Mouse e controles]\r\n"
    "barra | Sensibilidade do mouse | cl_sensitivity | 1 | 100 | 1\r\n"
    "caixa | Inverter o eixo vertical | cl_invertMouse | 0 | 1\r\n"
    "caixa | Agachar alternando | cl_crouchToggle | 0 | 1\r\n"
    "caixa | Mira alternando | cl_zoomToggle | 0 | 1\r\n"
    "\r\n"
    "[Capturas]\r\n"
    "botao | Capturar a tela | r_GetScreenShot 1 | Grava uma imagem na pasta de capturas do jogo\r\n";
#endif

std::string Painel_Caminho() {
    return PastaDoConsole() + "painel.txt";
}

static std::vector<std::string> Partes(const std::string& linha) {
    std::vector<std::string> partes;
    size_t inicio = 0;
    while (true) {
        size_t barra = linha.find('|', inicio);
        if (barra == std::string::npos) {
            partes.push_back(Aparar(linha.substr(inicio)));
            break;
        }
        partes.push_back(Aparar(linha.substr(inicio, barra - inicio)));
        inicio = barra + 1;
    }
    return partes;
}

// Número com ponto ou vírgula. Devolve false se o texto não é número.
static bool Numero(const std::string& texto, double* valor) {
    std::string limpo = Aparar(texto);
    for (size_t i = 0; i < limpo.size(); i++) {
        if (limpo[i] == ',') {
            limpo[i] = '.';
        }
    }
    if (limpo.empty()) {
        return false;
    }
    char* fim = nullptr;
    double numero = strtod(limpo.c_str(), &fim);
    if (!fim || *fim != 0) {
        return false;
    }
    *valor = numero;
    return true;
}

static Campo NovoCampo(const std::string& marca, const std::string& rotulo, TipoDeCampo tipo, ListaDeDados lista) {
    Campo campo;
    campo.marca = marca;
    campo.rotulo = Minusculas(SemAcento(Aparar(rotulo))) == "apelido" ? "Jogador" : rotulo;
    campo.tipo = tipo;
    campo.lista = lista;
    campo.filtro[0] = 0;
    campo.filtrosXmlCarregados = false;
    campo.filtrosDependentesXmlCarregados = false;
    return campo;
}

// "valor=Nome,valor=Nome" -> opções. Devolve false se alguma parte não tem o sinal de igual.
static bool LerOpcoes(const std::string& texto, std::vector<Opcao>& opcoes) {
    size_t inicio = 0;
    while (inicio <= texto.size()) {
        size_t virgula = texto.find(',', inicio);
        if (virgula == std::string::npos) {
            virgula = texto.size();
        }
        std::string parte = Aparar(texto.substr(inicio, virgula - inicio));
        inicio = virgula + 1;
        if (parte.empty()) {
            continue;
        }
        size_t igual = parte.find('=');
        if (igual == std::string::npos) {
            return false;
        }
        Opcao opcao;
        opcao.valor = Aparar(parte.substr(0, igual));
        opcao.rotulo = Aparar(parte.substr(igual + 1));
        opcoes.push_back(opcao);
    }
    return opcoes.size() >= 2;
}

// Acha os campos entre chaves da linha de comando de um botão.
static bool AcharCampos(Controle& controle, std::string& erro) {
    size_t posicao = 0;
    while (true) {
        size_t abre = controle.alvo.find('{', posicao);
        if (abre == std::string::npos) {
            break;
        }
        size_t fecha = controle.alvo.find('}', abre);
        if (fecha == std::string::npos) {
            erro = T("falta fechar uma chave na linha de comando");
            return false;
        }
        std::string dentro = controle.alvo.substr(abre + 1, fecha - abre - 1);
        std::string marca = "{" + dentro + "}";
        size_t doisPontos = dentro.find(':');
        if (doisPontos == std::string::npos) {
            controle.campos.push_back(NovoCampo(marca, Aparar(dentro), CAMPO_TEXTO, LISTA_NENHUMA));
        } else {
            std::string rotulo = Aparar(dentro.substr(0, doisPontos));
            std::string tipo = Aparar(dentro.substr(doisPontos + 1));
            ListaDeDados lista = Dados_PeloNome(tipo);
            if (lista != LISTA_NENHUMA) {
                controle.campos.push_back(NovoCampo(marca, rotulo, CAMPO_DADOS, lista));
            } else {
                Campo campo = NovoCampo(marca, rotulo, CAMPO_OPCOES, LISTA_NENHUMA);
                if (!LerOpcoes(tipo, campo.opcoes)) {
                    char aviso[360];
                    _snprintf_s(aviso, sizeof(aviso), _TRUNCATE, T("não conheço a lista %s (as prontas são armas, equipamentos, itens, caixas, conquistas e missoes)"), tipo.c_str());
                    erro = aviso;
                    return false;
                }
                controle.campos.push_back(campo);
            }
        }
        posicao = fecha + 1;
    }
    return true;
}

static bool Interpretar(const std::vector<std::string>& p, Controle& c, std::string& erro) {
    std::string tipo = SemAcento(p[0]);
    c.minimo = 0;
    c.maximo = 1;
    c.passo = 0;
    c.valorDesligado = "0";
    c.valorLigado = "1";
    if (tipo == "nota") {
        c.tipo = CTL_NOTA;
        c.rotulo = p.size() > 1 ? p[1] : "";
        return true;
    }
    if (tipo == "entrega") {
        if (p.size() < 2 || p[1].empty()) {
            erro = T("a entrega precisa de um rótulo");
            return false;
        }
        ListaDeDados lista = p.size() > 2 && !p[2].empty() ? Dados_PeloNome(p[2]) : LISTA_ITENS;
        if (lista != LISTA_ITENS && lista != LISTA_ARMAS && lista != LISTA_EQUIPAMENTOS) {
            erro = T("a lista da entrega é armas, equipamentos ou itens");
            return false;
        }
        c.tipo = CTL_ENTREGA;
        c.rotulo = p[1];
        c.alvo = "/remote giveitem";
        c.dica = p.size() > 3 ? p[3] : "";
        c.campos.push_back(NovoCampo("", "apelido", CAMPO_TEXTO, LISTA_NENHUMA));
        c.campos.push_back(NovoCampo("", "item", CAMPO_DADOS, lista));
        Campo forma = NovoCampo("", "forma", CAMPO_OPCOES, LISTA_NENHUMA);
        LerOpcoes("d=Definitivo com desgaste,u=Definitivo sem desgaste,e=Por prazo,q=Quantidade", forma.opcoes);
        c.campos.push_back(forma);
        c.campos.push_back(NovoCampo("", "valor", CAMPO_TEXTO, LISTA_NENHUMA));
        return true;
    }
    if (p.size() < 3 || p[1].empty() || p[2].empty()) {
        erro = T("faltam partes (tipo | rótulo | variável ou comando)");
        return false;
    }
    c.rotulo = p[1];
    c.alvo = p[2];
    if (tipo == "botao") {
        c.tipo = CTL_BOTAO;
        c.dica = p.size() > 3 ? p[3] : "";
        return AcharCampos(c, erro);
    }
    if (tipo == "alternar") {
        if (p.size() < 8 || p[3].empty()) {
            erro = T("alternar precisa de comandos ligado/desligado, CVar opcional e valores de readback");
            return false;
        }
        c.tipo = CTL_ALTERNAR_COMANDO;
        c.comandoDesligado = p[3];
        c.cvarEstado = p[4] == "-" ? "" : p[4];
        c.valorLigado = p[5] == "-" ? "1" : p[5];
        c.valorDesligado = p[6] == "-" ? "0" : p[6];
        c.dica = p[7];
        return true;
    }
    if (c.alvo.find(' ') != std::string::npos) {
        erro = T("o nome da variável não pode ter espaço");
        return false;
    }
    if (tipo == "caixa") {
        c.tipo = CTL_CAIXA;
        if (p.size() > 3 && !p[3].empty()) c.valorDesligado = p[3];
        if (p.size() > 4 && !p[4].empty()) c.valorLigado = p[4];
        c.dica = p.size() > 5 ? p[5] : "";
        return true;
    }
    if (tipo == "barra") {
        c.tipo = CTL_BARRA;
        if (p.size() < 5 || !Numero(p[3], &c.minimo) || !Numero(p[4], &c.maximo) || c.maximo <= c.minimo) {
            erro = T("a barra precisa de mínimo e máximo em número, com o máximo maior");
            return false;
        }
        size_t proxima = 5;
        if (p.size() > proxima && Numero(p[proxima], &c.passo)) {
            proxima++;
        }
        if (c.passo < 0) {
            c.passo = 0;
        }
        c.dica = p.size() > proxima ? p[proxima] : "";
        return true;
    }
    if (tipo == "lista") {
        c.tipo = CTL_LISTA;
        for (size_t i = 3; i < p.size(); i++) {
            size_t igual = p[i].rfind('=');
            if (igual == std::string::npos) {
                if (i == p.size() - 1 && !c.opcoes.empty()) {
                    c.dica = p[i];
                    break;
                }
                erro = T("cada opção da lista é Nome=valor");
                return false;
            }
            Opcao opcao;
            opcao.rotulo = Aparar(p[i].substr(0, igual));
            opcao.valor = Aparar(p[i].substr(igual + 1));
            c.opcoes.push_back(opcao);
        }
        if (c.opcoes.size() < 2) {
            erro = T("a lista precisa de pelo menos duas opções");
            return false;
        }
        return true;
    }
    if (tipo == "texto") {
        c.tipo = CTL_TEXTO;
        c.dica = p.size() > 3 ? p[3] : "";
        c.campos.push_back(NovoCampo("", "valor novo", CAMPO_TEXTO, LISTA_NENHUMA));
        return true;
    }
    char aviso[200];
    _snprintf_s(aviso, sizeof(aviso), _TRUNCATE, T("tipo de controle desconhecido: %s"), p[0].c_str());
    erro = aviso;
    return false;
}

void Painel_Carregar(Painel& painel) {
    painel.secoes.clear();
    painel.erros.clear();
    painel.caminho = Painel_Caminho();

    if (!ArquivoExiste(painel.caminho)) {
        FILE* novo = nullptr;
        if (fopen_s(&novo, painel.caminho.c_str(), "wb") == 0 && novo) {
            fputs(PAINEL_PADRAO, novo);
            fclose(novo);
            Registrar("painel: arquivo criado com o painel padrao");
        }
    }

    std::string conteudo;
    if (!LerArquivo(painel.caminho, conteudo)) {
        conteudo = PAINEL_PADRAO;       // pasta sem permissão de escrita: o painel padrão vale mesmo assim
    }

    int numero = 0;
    size_t inicio = 0;
    while (inicio <= conteudo.size()) {
        size_t fim = conteudo.find('\n', inicio);
        if (fim == std::string::npos) {
            fim = conteudo.size();
        }
        std::string linha = Aparar(conteudo.substr(inicio, fim - inicio));
        inicio = fim + 1;
        numero++;
        if (linha.empty() || linha[0] == '#') {
            continue;
        }
        if (linha[0] == '[' && linha[linha.size() - 1] == ']') {
            Secao secao;
            secao.titulo = Aparar(linha.substr(1, linha.size() - 2));
            painel.secoes.push_back(secao);
            continue;
        }
        Controle controle;
        std::string erro;
        controle.linhaDoArquivo = numero;
        if (!Interpretar(Partes(linha), controle, erro)) {
            char aviso[500];
            sprintf_s(aviso, T("linha %d: %s"), numero, erro.c_str());
            painel.erros.push_back(aviso);
            continue;
        }
        if (painel.secoes.empty()) {
            Secao secao;
            secao.titulo = "Geral";
            painel.secoes.push_back(secao);
        }
        painel.secoes.back().controles.push_back(controle);
    }
    int total = 0;
    for (size_t i = 0; i < painel.secoes.size(); i++) {
        total += (int)painel.secoes[i].controles.size();
    }
    Registrar("painel: %d grupos, %d controles, %d linhas com erro", (int)painel.secoes.size(), total, (int)painel.erros.size());
}
