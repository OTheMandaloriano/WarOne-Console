<!-- idiomas -->
<p align="right">
<a href="PAINEL.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="idiomas/en/PAINEL.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="idiomas/es/PAINEL.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="idiomas/ru/PAINEL.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="idiomas/zh/PAINEL.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# O painel

A aba **Painel** é montada a partir de um arquivo de texto: `ConsoleWarOne\painel.txt`, na pasta do
executável do jogo. Você edita no Bloco de Notas, salva e aperta **Recarregar** na aba Painel. Não
precisa fechar o jogo.

O painel padrão está em [dll/dados/painel.txt](../dll/dados/painel.txt).

<img src="imagens/pt/painel.jpg" alt="A aba Painel" width="900" />

## Como o arquivo funciona

Cada linha vira um controle. As partes da linha são separadas por uma barra vertical (`|`). Linha que
começa com `#` é comentário.

| Linha | O que vira |
|---|---|
| `[Título]` | Começa um grupo de controles |
| `botao \| Rótulo \| linha de comando \| dica` | Um botão que executa a linha |
| `entrega \| Rótulo \| lista` | A entrega de um item a um jogador. A lista é `armas`, `equipamentos` ou `itens` |
| `caixa \| Rótulo \| variável \| desligado \| ligado` | Uma caixa de marcar. Os dois valores são o que vai para a variável |
| `barra \| Rótulo \| variável \| mínimo \| máximo \| passo` | Uma barra de arrastar |
| `lista \| Rótulo \| variável \| Nome=valor \| Nome=valor ...` | Uma lista de escolha para uma variável |
| `texto \| Rótulo \| variável` | Um campo para digitar o valor |
| `nota \| Um texto qualquer` | Uma linha de texto |

A última parte de uma linha, quando sobra, é a dica que aparece ao passar o mouse.

Linha de comando que começa com `/remote` vai para o servidor, como no chat. As outras vão para o
console do jogo.

## Campos de um botão

O que estiver entre chaves na linha de comando vira um campo para preencher antes de enviar:

| Na linha | Vira | Exemplo |
|---|---|---|
| `{apelido}` | Um campo de digitar. O nome entre as chaves é a dica que aparece nele | `/remote kick {apelido}` |
| `{caixa:caixas}` | Uma lista de escolha com busca, tirada de uma lista pronta | `/remote premios {caixa:caixas}` |
| `{prazo:1d=1 dia,7d=7 dias}` | Uma lista de escolha com as opções escritas ali mesmo, no formato valor=nome | `/remote giveitem {apelido} booster_03 e {prazo:1d=1 dia,7d=7 dias,1m=1 mês}` |

As listas prontas:

| Lista | O que traz | Quantos |
|---|---|---|
| `armas` | As armas, pelo nome no jogo | 350 |
| `equipamentos` | Capacetes, coletes, luvas, calçados e trajes | 171 |
| `itens` | Tudo o que dá para entregar por comando | 922 |
| `caixas` | As caixas à venda na loja, com o resumo das chances | 27 |
| `conquistas` | As conquistas, pelo nome | 432 |
| `missoes` | As missões PvE que o servidor tem na hora | vem do servidor |

Na lista aberta, digite um pedaço do nome para filtrar. Não precisa acento nem maiúscula, e duas
palavras filtram pelas duas.

<img src="imagens/pt/painel-equipamento-1.jpg" alt="Lista de equipamentos filtrada pela palavra colete" width="900" />

A lista de missões é pedida ao servidor quando você abre a lista, sem escrever nada no chat. Ela só chega
com o jogo no saguão e a conta de administrador.

<img src="imagens/pt/painel-missoes.jpg" alt="Lista de missões" width="900" />

## A entrega de item

A linha `entrega` monta sozinha os quatro campos do comando `giveitem`: o apelido, o item, a forma e o
valor.

```
entrega | Entregar arma | armas
```

Ao escolher o item, a forma já vem preenchida com a que a loja do jogo usa para ele. O valor só é
pedido quando a forma precisa de um:

| Forma | O jogador recebe | Valor |
|---|---|---|
| Definitivo com desgaste | O item para sempre, que gasta com o uso e conserta na oficina | não tem |
| Definitivo sem desgaste | O item para sempre | não tem |
| Por prazo | O item por um tempo | `12h`, `7d` ou `1m` |
| Quantidade | Tantas unidades de um item que se gasta | o número |

Passar o mouse no botão **Entregar** mostra a linha que vai ser enviada.

## Controles de variável

`caixa`, `barra`, `lista` e `texto` mostram o valor que a variável tem no jogo agora e mudam a variável
quando você mexe. O nome da variável aparece ao lado.

<img src="imagens/pt/painel-ajustes.jpg" alt="Barras, caixas de marcar e listas de variáveis" width="900" />

Variável protegida o jogo não deixa mudar: o painel mostra o controle apagado. A aba **Variáveis** lista
todas e diz quais são protegidas.

## Exemplos

Um botão que manda a mesma arma a todos os conectados, por um dia:

```
botao | Tavor para todos por 1 dia | /remote giveitem @online ar01_shop e 1d
```

Um botão que pede o apelido e a quantidade:

```
botao | Dar moedas de ressurreição | /remote giveitem {apelido} coin_01 q {quantidade}
```

Um grupo de ajustes de imagem:

```
[Imagem]
barra | Campo de visão | cl_fov | 50 | 100 | 1
caixa | Sincronia vertical | r_VSync | 0 | 1
lista | Qualidade geral | sys_spec | Baixa=1 | Média=2 | Alta=3 | Muito alta=4
```

## Quando uma linha está errada

O painel não deixa de abrir. A linha que ele não entendeu aparece em vermelho no alto da aba, com o
número dela no arquivo, e o resto do painel funciona.

## Atualizações

O instalador não troca um painel que você editou. Ele deixa o painel padrão da versão nova ao lado, em
`painel.padrao.txt`, para você copiar o que quiser. Um painel que nunca foi editado é trocado pelo da
versão nova.
