# design

Material de trabalho do visual do Console WarOne. Fica só em português até uma direção ser aprovada; o que
for aprovado vira documentação em `docs/`, nos cinco idiomas.

| Pasta | O que tem |
|---|---|
| `propostas/` | Propostas em avaliação: a especificação, a fonte editável e as imagens |
| `referencias/` | Referências recebidas e capturas reais usadas de fundo, com a origem |
| `aprovado/` | A versão aprovada e a especificação dela (ainda vazia) |
| `capturas/` | Capturas da DLL fora do jogo e dentro do jogo, para comparar com o aprovado (ainda vazia) |

## Integrada, com a direção aberta a ajustes

**[Proposta v01](propostas/proposta-v01.md)**, de 7 de outubro de 2026, sobre o commit `c318ba6`. Foi integrada à DLL
no mesmo dia, a pedido de quem cuida do servidor. As capturas reais, tiradas dentro do jogo, estão em `docs/imagens/`.

| Tela | Imagem |
|---|---|
| Aba Painel, ações da equipe | [neutro](propostas/painel-equipe-v01-mockup.png), [sobre o jogo](propostas/painel-equipe-v01-mockup-sobre-o-jogo.jpg) |
| Aba Painel, ajustes do jogo | [neutro](propostas/painel-ajustes-v01-mockup.png) |
| Aba Console | [neutro](propostas/console-v01-mockup.png), [sobre o jogo](propostas/console-v01-mockup-sobre-o-jogo.jpg) |
| Estados de sistema | [imagem](propostas/estados-v01-mockup.png) |
| Prancha do sistema visual | [imagem](propostas/prancha-v01-mockup.png) |
| Chances das caixas (função nova pedida) | [imagem](propostas/warbox-v01-mockup.png) |

## Como refazer as imagens

As imagens saem de [propostas/console-v01.html](propostas/console-v01.html), aberto num navegador sem janela,
uma tela por vez:

```
chrome --headless=new --allow-file-access-from-files --window-size=1232,624 --screenshot=saida.png "arquivo.html?tela=painel-equipe&fundo=neutro"
```

Telas: `painel-equipe`, `painel-ajustes`, `console`, `warbox`, `estados`, `prancha`. Fundo: `neutro` ou `jogo`
(1600 por 900, com `referencias/fundo-jogo-saguao.jpg` atrás).

## Regras

- Toda imagem diz o que é no nome: `conceito`, `mockup` ou `captura`. Mockup não é captura do produto.
- Imagem com mais de 1 MB não entra no repositório.
- `referencias/fundo-jogo-saguao.jpg` é um quadro do jogo: pertence aos donos do jogo (ver `NOTICE.md`).
