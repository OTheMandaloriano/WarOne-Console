<!-- idiomas -->
<p align="right">
<a href="CONTRIBUTING.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="../docs/idiomas/en/CONTRIBUTING.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../docs/idiomas/es/CONTRIBUTING.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../docs/idiomas/ru/CONTRIBUTING.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../docs/idiomas/zh/CONTRIBUTING.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Como contribuir

## Antes de mexer

Leia o [AGENTS.md](../AGENTS.md): ele traz as regras do repositório, que valem para pessoas e para agentes
de IA. As três que mais importam:

1. **Nenhum dado pessoal e nenhum segredo** no repositório. Nome de pessoa, usuário do computador, caminho
   dentro da pasta de usuário, e-mail, senha, token.
2. **Nada que não foi testado é dado como pronto.** Diga o que foi conferido e o que não foi.
3. **Nenhum arquivo do jogo é alterado** pelo console. Os instaladores mexem no kit com simulação antes,
   cópia de segurança e remoção que devolve o que havia.

## O ciclo de uma mudança

```
1. mude o código
2. powershell -File dll\testes\rodar_teste.ps1                   se mexeu na DLL
   powershell -File instalador\testes\testar_instalador.ps1      se mexeu no instalador
python servidor\testes\teste_instalador.py --kit "<kit>" se mexeu nos comandos
   python servidor\testes\teste_ponte.py                         se mexeu na ponte
3. python ferramentas\conferir.py                                sempre
4. atualize a documentação, nos cinco idiomas, e o CHANGELOG.md
5. python ferramentas\idiomas.py                                 se mexeu em documentação
6. commit
```

Se a mudança altera o que o usuário vê, tire as fotos de novo pelo roteiro de teste, dentro do jogo
([docs/TESTES.md](../docs/TESTES.md)), e troque as de `docs/imagens`.

A documentação existe em cinco idiomas: os originais em português e as traduções em `docs/idiomas/`. Uma
mudança num documento entra nos cinco, no mesmo commit, e `python ferramentas\idiomas.py` confere se nenhum
ficou para trás.

## Escrita

- Português do Brasil, com acentos, no código (comentários, nomes, mensagens) e na documentação.
- Sem travessão e sem meia-risca. Use vírgula, parênteses ou dois-pontos.
- Frases curtas. Diga o que a coisa faz e por quê, não como você chegou lá.
- Arquivos `.bat` ficam em ASCII: escolha palavras que não levam acento.
- Texto que vai para o chat do jogo não pode ter apóstrofo nem aspas, e não passa de 110 letras.

## Commits

Um commit por mudança, com o título no formato `[categoria] descrição`:

| Categoria | Para |
|---|---|
| `feat` | funcionalidade nova |
| `fix` | correção de defeito |
| `docs` | documentação |
| `test` | testes |
| `infra` | compilação, empacotamento, instaladores e ferramentas |
| `refactor` | reorganização sem mudança de comportamento |
| `security` | segurança |
| `chore` | manutenção que não cabe acima |

São as mesmas categorias do repositório principal do WarOne.

O título diz o que mudou. O corpo, quando existe, diz por quê: a causa que não era óbvia, o caminho que
não deu certo, o que foi medido. Sem assinatura de ferramenta.

```
[fix] A seta do mouse aparece com a tela abaixo de 1000 pontos de altura

O tamanho da seta desenhada pelo console acompanha a escala da interface, e
a biblioteca arredonda esse tamanho para baixo. Com a escala menor que 1 ele
virava zero: a seta era desenhada, mas com tamanho nenhum.
```

## Versão

Há duas versões de cliente: `dll/src/versao.h` para V1 x86 e `dll/src/versao_dev20.h` para DEV20 x64. Os alvos suportados e a versão do pacote ficam em `instalador/alvos.json`.
Ao fechar uma versão, atualize os recursos de ambas as DLLs e o changelog nos cinco idiomas, compile os dois alvos, simule a instalação para cada arquitetura e gere o pacote universal com `ferramentas\empacotar.ps1`. Tag e Release do GitHub só são criadas após a validação do candidato.
