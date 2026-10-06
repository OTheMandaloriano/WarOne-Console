# servidor

Os comandos de administrador: o que é instalado no emulador e no servidor de partida.

| Pasta ou arquivo | O que é |
|---|---|
| `instalar_ponte.py` | Instala e remove no kit. Sem argumento, só simula |
| `emulador/scripts/` | Arquivos novos do emulador: a ajuda (`admin_ajuda.js`), os nomes em português (`admin_nomes.js` e `admin_nomes.json`) e o lado do emulador da ponte (`admin_ponte.js`) |
| `jogo/Scripts/admin_ponte.lua` | O script que roda dentro do servidor de partida e executa `pausar` e `soltar` |
| `dados/` | Itens, conquistas e ofertas da loja como o emulador os conhece, exportados do kit |
| `ferramentas/` | Geram as listas e os guias, reiniciam os servidores |
| `testes/` | Testes a seco, sem jogo e sem servidor |

## Uso

```
python instalar_ponte.py                      simula a instalação (não grava nada)
python instalar_ponte.py --aplicar            instala, com cópia de segurança em <kit>\_backups
python instalar_ponte.py --remover --aplicar  desfaz a instalação
```

Depois de instalar ou remover, reinicie os Masterservers e os servidores de partida:

```
powershell -File ferramentas\reiniciar_masterservers.ps1 -Aplicar
powershell -File ferramentas\reiniciar_servidores_de_partida.ps1 -Aplicar
```

O passo a passo está em [docs/INSTALACAO.md](../docs/INSTALACAO.md), os comandos em
[docs/COMANDOS.md](../docs/COMANDOS.md) e o funcionamento da ponte em
[docs/ARQUITETURA.md](../docs/ARQUITETURA.md).

## Gerar as listas de novo

Depois de mudar itens ou a loja no kit:

```
"D:\Level Up Local 3\IgEmulator\NodeJs\node.exe" ferramentas\exportar_dados_do_kit.js
python ferramentas\gerar_lista_de_itens.py
```

O primeiro passo só lê o kit e grava em `dados`. O segundo monta `admin_nomes.json`, o `dados.txt` da DLL
e os guias `ITENS.md`, `itens.csv` e `WARBOX.md` de `docs/`. Os textos do jogo vêm da pasta indicada em
`--textos`.

## Acrescentar um comando de partida

1. `emulador/scripts/admin_ponte.js`, tabela `COMANDOS`: o nome do comando e as linhas de console.
2. `jogo/Scripts/admin_ponte.lua`, tabela `PERMITIDAS`: a variável tem de estar lá, senão a linha é
   recusada.
3. `emulador/scripts/admin_ajuda.js`: a descrição e os exemplos em português.
4. `instalar_ponte.py`, em `CMD_CASE_NOVO`: o `case` do comando novo.
5. `dll/src/motor.cpp`, em `COMANDOS_DE_ADMINISTRADOR`: para o console aceitar o nome sem o `/remote`.

O chat do jogo não desfaz o código do apóstrofo nem o das aspas: nenhum texto que vai para o chat pode ter
esses sinais, e nenhuma linha passa de 110 letras. Os testes conferem.
