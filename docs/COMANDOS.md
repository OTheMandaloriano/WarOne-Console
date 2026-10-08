<!-- idiomas -->
<p align="right">
<a href="COMANDOS.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="idiomas/en/COMANDOS.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="idiomas/es/COMANDOS.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="idiomas/ru/COMANDOS.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="idiomas/zh/COMANDOS.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Comandos de administrador

São 17 comandos. Valem de três jeitos, e o resultado é o mesmo:

| Onde | Como escrever |
|---|---|
| No chat do jogo | `/remote pausar` |
| Na aba Console | `pausar` ou `/remote pausar` |
| Na aba Painel | No botão correspondente |

Só as contas de administrador do servidor (logins 1 e 2) podem usar. Qualquer outra conta que tente é
desconectada pelo servidor.

Dentro do jogo, `/remote ajuda` lista todos e `/remote ajuda nome` explica um, com exemplos.

<img src="imagens/pt/console-administrador.jpg" alt="A lista de comandos na aba Console" width="900" />

## Resumo

| Comando | Como escrever | O que faz |
|---|---|---|
| [`ajuda`](#ajuda) | `/remote ajuda [comando]` | Lista os comandos, ou explica um só |
| [`pausar`](#pausar-e-soltar) | `/remote pausar` | Para os inimigos da partida da sua sala |
| [`soltar`](#pausar-e-soltar) | `/remote soltar` | Solta os inimigos que foram pausados |
| [`item`](#item) | `/remote item texto` | Procura um item pelo nome e mostra como entregar |
| [`giveitem`](#giveitem) | `/remote giveitem apelido item tipo valor` | Entrega um item a um jogador |
| [`caixas`](#caixas) | `/remote caixas [apelido]` | Mostra a contagem da garantia das caixas de um jogador |
| [`premios`](#premios) | `/remote premios caixa` | Mostra os prêmios de uma caixa e a chance de cada um |
| [`chances`](#chances) | `/remote chances caixa` | Mostra e ajusta a chance de cada prêmio de uma caixa |
| [`findachievements`](#conquistas) | `/remote findachievements texto` | Lista o número e o nome das conquistas com esse texto |
| [`giveachievement`](#conquistas) | `/remote giveachievement apelido número` | Entrega uma conquista |
| [`online`](#online) | `/remote online` | Mostra quantos jogadores estão conectados |
| [`kick`](#kick-e-ban) | `/remote kick apelido` | Desconecta o jogador do servidor |
| [`ban`](#kick-e-ban) | `/remote ban apelido` | Bloqueia a conta do jogador e desconecta |
| [`king`](#king) | `/remote king` | Passa o comando da sala para você |
| [`observer`](#observer) | `/remote observer apelido` | Troca um jogador da sua sala entre jogador e observador |
| [`funmap`](#funmap) | `/remote funmap [número]` | Lista as missões PvE, ou troca a missão da sua sala |
| [`screen`](#screen) | `/remote screen apelido escalaL escalaA` | Pede duas capturas da tela de um jogador |

Também valem `help` e `comandos` no lugar de `ajuda`, `itens` no lugar de `item`, `caixa` no lugar de
`caixas` e `premio` no lugar de `premios`.

## ajuda

```
/remote ajuda
/remote ajuda giveitem
```

Sem nada, lista os 17 comandos, uma linha para cada. Com o nome de um comando, explica só aquele e
mostra exemplos prontos, com o seu apelido no lugar certo.

## pausar e soltar

```
/remote pausar
/remote soltar
```

Você precisa estar na sala, com a partida em andamento. Os inimigos ficam parados onde estão até o
`soltar`. Quando a partida acaba, ou outra missão carrega, eles voltam sozinhos: a pausa vale só para a
partida em que foi pedida.

A resposta só aparece depois que o servidor de partida confirma. Se ele não confirmar em 3 segundos, a
resposta é `[Sem resposta]`: quase sempre o servidor de partida não foi reiniciado depois da instalação.

## item

```
/remote item gold
/remote item m249 para
/remote item colete
```

Procura no nome em português e no nome interno, sem ligar para acento nem maiúscula. Cada linha traz o
nome interno, o nome no jogo, o que o item é e a forma de entregar. Mostra até 8 por vez: se vier muita
coisa, escreva mais letras ou mais uma palavra.

No painel você não precisa disso: as listas de escolha já procuram pelo nome.

## giveitem

```
/remote giveitem apelido item tipo valor
```

São sempre quatro partes.

| Parte | O que escrever |
|---|---|
| `apelido` | O apelido do jogador. `@online` entrega a quem está conectado e `@all` a todas as contas |
| `item` | O nome interno do item. Para achar: `/remote item texto`, ou a lista em [ITENS.md](ITENS.md) |
| `tipo` e `valor` | A forma da entrega, na tabela a seguir |

| Tipo | O jogador recebe | Valor |
|---|---|---|
| `d` | O item definitivo, com desgaste: gasta com o uso e conserta na oficina | `0` |
| `u` | O item definitivo, sem desgaste | `0` |
| `e` | O item por um prazo | `12h`, `7d` ou `1m` (horas, dias, meses) |
| `q` | Uma quantidade de um item que se gasta | a quantidade |

```
/remote giveitem Fulano mg07_gold01_shop d 0            M249 Para Gold definitiva
/remote giveitem Fulano ar01_shop e 7d                  Tavor TAR-21 por 7 dias
/remote giveitem Fulano coin_01 q 5                     5 moedas de ressurreição
/remote giveitem Fulano exp_item_01 q 5000              5.000 de experiência
/remote giveitem @online game_money_item_01 q 10000     10.000 GP a quem está conectado
```

O item chega em até 10 segundos se o jogador estiver conectado. Se ele estiver fora, fica guardado e
chega quando ele entrar.

> [!NOTE]
> Repetir `d` para quem já tem o item soma durabilidade ao mesmo item, e repetir `e` soma prazo. Repetir
> `u` cria um item repetido no inventário: use uma vez só por jogador.

O emulador não entrega Cash por item, nem chave de caixa: para esses o comando responde que o item não
se entrega por comando, em vez de dizer que entregou.

## caixas

```
/remote caixas
/remote caixas Fulano
```

Sem apelido, mostra a sua contagem. Só as caixas com arma Gold têm garantia: a arma Gold é garantida na
caixa 1000 do mesmo tipo, e a contagem volta a zero quando ela sai. As outras caixas não têm contagem.

## premios

```
/remote premios m249
/remote premios random_box_30
```

Procura a caixa pelo nome em português ou pelo nome interno e lista os prêmios do mais raro ao mais comum,
com a chance de cada um, calculada pelos pesos que o sorteio do emulador usa. Vale para todas as caixas.

Cada caixa entrega um prêmio de cada grupo. Ganhar de novo uma arma definitiva que o jogador já tem soma
durabilidade na mesma arma: não aparece arma nova no inventário, e isso costuma parecer que não saiu nada.

A tabela de todas as caixas está em [WARBOX.md](WARBOX.md).

## chances

```
/remote chances random_box_30
/remote chances restaurar random_box_30
```

Mostra a chance de cada prêmio de uma caixa, com o peso original e o de agora, e deixa a equipe ajustar. É o
comando que a tela **Chances das caixas** do painel usa: lá se escolhe a caixa, muda-se a chance de um prêmio
(os outros do grupo se ajustam na mesma proporção) e aperta-se **Aplicar no servidor**.

- O ajuste vale para os próximos sorteios, sem reiniciar o servidor.
- Os arquivos do emulador não mudam: o ajuste mora em `admin_chances.json`, ao lado dos scripts, com quem
  mudou e quando. `chances restaurar caixa` devolve a caixa ao que o jogo traz.
- O padrão continua sendo o do jogo original. Só as contas de administrador podem usar.

## conquistas

```
/remote findachievements dano
/remote giveachievement Fulano 51
```

`findachievements` acha o número de uma conquista pelo nome, sem ligar para acento nem maiúscula, e mostra
até 12 por vez. `giveachievement` entrega pelo número. No lugar do apelido valem `@online` e `@all`.

## online

```
/remote online
```

## kick e ban

```
/remote kick Fulano
/remote ban Fulano
```

Com o `kick` o jogador pode entrar de novo.

> [!WARNING]
> O `ban` dura cerca de 10 anos e não existe comando para desfazer: só mexendo no banco de dados.

## king

```
/remote king
```

Você vira o dono da sala em que está.

## observer

```
/remote observer Fulano
```

Você e o jogador precisam estar na mesma sala. Repetir o comando desfaz a troca.

## funmap

```
/remote funmap
/remote funmap 3
```

Sem número, lista as missões PvE com o número de cada uma, na ordem em que o comando conta. Com o número,
troca a missão da sala em que você está. Use antes de iniciar a partida.

As missões mudam no servidor de tempos em tempos, e o número de cada uma muda junto. No painel, a lista de
missões é pedida ao servidor na hora em que você abre a lista.

## screen

```
/remote screen Fulano 1 1
```

A partida precisa estar em andamento, e o jogador tem de estar na sua sala. Os dois números são a escala
da largura e da altura.

> [!NOTE]
> Este emulador só faz o pedido. Ele não recebe nem guarda a imagem.

## O que não vale no chat

O chat do jogo não desfaz o código do apóstrofo nem o das aspas, e corta o que passa de 110 letras. Por
isso nenhuma resposta dos comandos usa esses sinais nem passa desse tamanho. Os testes conferem as duas
coisas em todas as respostas.
