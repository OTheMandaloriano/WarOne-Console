<!-- idiomas -->
<p align="right">
<a href="README.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../docs/idiomas/en/DLL.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../docs/idiomas/es/DLL.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../docs/idiomas/ru/DLL.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../docs/idiomas/zh/DLL.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# dll

O console: a DLL que roda dentro do jogo e desenha o console e o painel na tela.

| Pasta ou arquivo | O que é |
|---|---|
| `src/` | O código, um arquivo por assunto. O mapa está em [docs/ARQUITETURA.md](../docs/ARQUITETURA.md) |
| `dados/dados.txt` | Itens, caixas e conquistas das listas de escolha. Gerado por `servidor/ferramentas/gerar_lista_de_itens.py` |
| `dados/painel.txt`, `dados/config.txt` | O painel e a configuração padrão, exatamente como a DLL os cria. Atualizados pelo teste |
| `terceiros/imgui/` | Dear ImGui 1.89.9, sem alteração |
| `testes/` | O programa que imita o jogo, o roteiro de teste e a conferência das fotos |
| `compilar.bat` | Compila o cliente legado V1 x86 |
| `compilar-dev20.bat` | Compila o cliente DEV20 x64; recebe o workspace do jogo |
| `saida/` | O que a compilação gera. Não entra no repositório |

## Compilar e testar

Precisa do Visual Studio com C++ x86 e x64, MASM e Python 3 para gerar os dados DEV20.

```
compilar.bat                                  gera saida\d3d9.dll
powershell -File testes\rodar_teste.ps1       compila, roda fora do jogo e confere
```

O que o teste confere está em [docs/TESTES.md](../docs/TESTES.md).

Para DEV20, rode `.\compilar-dev20.bat "<workspace>"`. Depois de compilar os dois alvos, monte o pacote com `powershell -File ..\ferramentas\empacotar.ps1`.

## Mudar de versão

Cada alvo tem versão própria e uma única fonte: `src/versao.h` para V1 e `src/versao_dev20.h` para DEV20. O instalador seleciona a DLL conforme o PE e o hash do `Game.exe`; `instalador/alvos.json` registra essa identidade e a versão do pacote. Ao mudar qualquer alvo, atualize o changelog nos cinco idiomas, compile os dois e gere o pacote universal.

## Mudar o painel ou a configuração padrão

O painel padrão está escrito em `src/painel.cpp` e a configuração padrão em `src/registro.cpp`. Depois de
mudar, rode o teste: ele copia para `dados/` os arquivos que a DLL nova cria.
