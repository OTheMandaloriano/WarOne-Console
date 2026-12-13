<!-- idiomas -->
<p align="right">
<a href="SECURITY.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../docs/idiomas/en/SECURITY.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../docs/idiomas/es/SECURITY.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../docs/idiomas/ru/SECURITY.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../docs/idiomas/zh/SECURITY.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Segurança

## O que este projeto é

O Console WarOne é uma ferramenta para a equipe de um servidor privado. Ele roda dentro do jogo de quem é
da equipe e manda comandos de administrador ao servidor. Esta página diz o que protege o servidor, o que
não protege e o que fazer se alguma coisa der errado.

## Quem pode usar o quê

| Camada | O que confere | Onde |
|---|---|---|
| **Servidor** | `admin_cmd` decide quais perfis podem executar comandos; a DLL não substitui essa validação | `modules/admin_cmd.js`, no Masterserver |
| **DLL V1** | O overlay só liga nas contas listadas para a equipe | `CONTAS_DA_EQUIPE`, em `dll/src/comum.h` |
| **DLL DEV20** | Valida a build e os hashes DEV20; os comandos ainda passam pela autorização do Masterserver | `dll/src/dev20_build.h` e `modules/admin_cmd.js` |
| **Distribuição** | O release público contém as builds administrativas; o pacote do cliente dos jogadores não as inclui | `ferramentas/empacotar.ps1` e blocos marcados nos roteiros do kit |

A proteção de verdade é a primeira. As outras duas evitam ruído e engano, e não devem ser tratadas como
barreira: uma DLL pode ser alterada por quem tem conhecimento técnico.

## Se o `d3d9.dll` for instalado no cliente de um jogador

Nada muda para o servidor.

- Os comandos de administrador são recusados, e a conta é desconectada, porque o servidor confere a conta
  logada.
- As variáveis protegidas do jogo continuam protegidas: o console usa a função normal do jogo para mudar
  uma variável, e ela recusa as protegidas.
- As variáveis que o console consegue mudar são as que o jogo já deixa qualquer jogador mudar.

O release administrativo é separado do cliente distribuído aos jogadores. Confira os roteiros do kit para
garantir que `d3d9.dll` e `ConsoleWarOne` não sejam copiados para o pacote do cliente.

## O que nunca fazer

> [!WARNING]
> - Não exponha a porta da API do jogo à internet. Ela não tem autenticação.
> - Não ponha senha, token ou endereço de servidor neste repositório. O console e os instaladores não
>   precisam de nenhum.
> - Mantenha o pacote administrativo separado do cliente distribuído aos jogadores.

## O que o console grava no computador

Só dentro da pasta `ConsoleWarOne`, ao lado do executável do jogo: a configuração, o painel, os dados das
listas, a ficha da instalação e o `registro.log`. O registro traz o que o console reconheceu no jogo e não
traz linha de comando, conta nem senha. O que foi digitado só aparece nele se o jogo der erro ao executar a
linha.

O console não abre conexão nenhuma. Os comandos de administrador saem pelo caminho que o próprio jogo já
usa para o chat.

## Relatar um problema

Relate vulnerabilidades pelo [formulário privado de segurança do GitHub](https://github.com/OTheMandaloriano/WarOne-Console/security/advisories/new), disponível quando o recurso de relatos privados estiver habilitado. Não publique detalhes de exploração em issues.

Diga o que acontece, como reproduzir e a versão do console (aparece no alto da aba Console e nas
propriedades do `d3d9.dll`). Se for o caso, mande o `registro.log`.
