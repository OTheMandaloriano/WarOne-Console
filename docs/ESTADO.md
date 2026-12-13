<!-- idiomas -->
<p align="right">
<a href="ESTADO.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="idiomas/en/ESTADO.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="idiomas/es/ESTADO.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="idiomas/ru/ESTADO.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="idiomas/zh/ESTADO.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Estado e próximos passos

Onde o Console WarOne está, o que falta e o que cada coisa que falta tem de fazer. É a memória do projeto: mora
no repositório para viajar com ele. Quando algo daqui for entregue ou decidido, este arquivo muda no mesmo commit.

Última atualização: 12 de dezembro de 2026.

## Onde está

| Parte | Situação |
|---|---|
| Versões | V1 1.1.0 estável; DEV20 2.0.0-rc.3 em pré-lançamento. O manifesto limita a instalação às builds com hash conhecido |
| Console e painel | Interface em cinco idiomas; alvos x86 e x64 compilados; seleção automática pelo `Game.exe` |
| Comandos do servidor | V1: 17 comandos. DEV20: 20 nomes canônicos na ajuda e 5 aliases de despacho |
| Verificação | Harness da DLL e suíte do instalador passaram. A estabilidade DEV20 no jogo segue pendente pelo crash em `cryaction.dll` |
| Pacotes | V1 1.1.0 continua estável; pacote universal DEV20/V1 2.0.0-rc.3 publicado como pré-lançamento no GitHub |

## O que falta

Pendências que continuam abertas no projeto.

### 1. Escolher a missão e iniciar pelo painel

- Hoje: `funmap` troca a missão de uma sala que já existe, e a lista é a rotação do dia do servidor, que traz poucas cooperativas.
- Pedido: marcar no painel uma ou mais missões e apertar Iniciar. A sala abre e carrega uma das missões marcadas, sem a pessoa precisar estar numa sala antes. A lista tem de trazer as cooperativas.
- O que se sabe: o emulador tem 220 missões cooperativas nos dados do jogo, a rotação sai de `mission_generation_configuration.xml`, e a imagem de cada missão está no cache do servidor.
- Depende de: comandos novos no servidor e teste com uma partida de verdade.

### 2. Imagem da missão na lista

- Como já acontece com armas, itens, caixas e conquistas. O servidor precisa dizer qual é a imagem de cada missão. Entra junto com o item 1.

### 3. Remover itens

- Por jogador, por família de evento (itens de data comemorativa) e por campanha de entrega da equipe.
- Sempre simular antes, pedir confirmação e guardar o que saiu, para poder devolver.

### 4. Funções de teste para a equipe

- Não tomar dano e concluir a missão. A variável `g_godmode` não existe nesta versão do jogo: o caminho é um script no servidor de partida, pela ponte que já existe.

### 5. Ajuda dos comandos nos outros idiomas

- O console já traduz 73 respostas do servidor. Falta o texto do comando `ajuda`.

### 6. Sobras da proposta visual

- Atributos opcionais `icone=`, `acao=` e `risco=` no `painel.txt`, piso de opacidade nas áreas de leitura, e a conferência em partida e nas escalas 0,8 e 2,0.

### 7. Registros do lado do servidor

- Teto de tamanho para os arquivos de resposta da ponte e limpeza dos arquivos de portas que não existem mais.

## Decisões em aberto

| Assunto | Estado |
|---|---|
| Validar a estabilidade DEV20 em jogo | Pendente: WER não reteve dump nem pilha do crash em `cryaction.dll` |
| Suportar outra build do jogo | Pendente: requer `Game.exe`, módulos e validação binária daquela build |
| Tornar o repositório público | Solicitado; aguardando limpeza do histórico Git e ativação do relato privado de vulnerabilidades |

## Como refazer as imagens da documentação

```
python ferramentas\no_jogo\fotos_por_idioma.py
```

Abre o jogo cinco vezes, uma por idioma, com o roteiro de teste do console, e grava as 16 telas de cada idioma em
`docs/imagens/<idioma>/`. Precisa do servidor de pé, do jogo fechado, de uma conta da equipe e do `imagens.bin` na pasta do
console. No fim devolve o `config.txt` como estava.
