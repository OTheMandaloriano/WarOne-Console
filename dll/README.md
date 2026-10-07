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
| `compilar.bat` | Compila com o Visual Studio instalado |
| `saida/` | O que a compilação gera. Não entra no repositório |

## Compilar e testar

Precisa do Visual Studio com a carga de trabalho de C++ para desktop e as ferramentas de 32 bits.

```
compilar.bat                                  gera saida\d3d9.dll
powershell -File testes\rodar_teste.ps1       compila, roda fora do jogo e confere
```

O que o teste confere está em [docs/TESTES.md](../docs/TESTES.md).

## Mudar de versão

A versão fica num lugar só, `src/versao.h`, em duas linhas (o texto e os números). Ela aparece na tela, no
registro e nas propriedades do `d3d9.dll`, de onde o instalador e o empacotador leem. Ao mudar, acrescente
a entrada no `CHANGELOG.md` da raiz.

## Mudar o painel ou a configuração padrão

O painel padrão está escrito em `src/painel.cpp` e a configuração padrão em `src/registro.cpp`. Depois de
mudar, rode o teste: ele copia para `dados/` os arquivos que a DLL nova cria.
