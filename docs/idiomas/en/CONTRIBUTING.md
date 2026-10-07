<!-- idiomas -->
<p align="right">
<a href="../../../.github/CONTRIBUTING.md"><img src="https://api.iconify.design/flag/br-4x3.svg?width=22" alt="Português" title="Português" /></a>
<a href="CONTRIBUTING.md"><img src="https://api.iconify.design/flag/us-4x3.svg?width=22" alt="English" title="English" /></a>
<a href="../es/CONTRIBUTING.md"><img src="https://api.iconify.design/flag/es-4x3.svg?width=22" alt="Español" title="Español" /></a>
<a href="../ru/CONTRIBUTING.md"><img src="https://api.iconify.design/flag/ru-4x3.svg?width=22" alt="Русский" title="Русский" /></a>
<a href="../zh/CONTRIBUTING.md"><img src="https://api.iconify.design/flag/cn-4x3.svg?width=22" alt="中文" title="中文" /></a>
</p>
<!-- /idiomas -->

# Contributing

## Before you change anything

Read [AGENTS.md](AGENTS.md): it has the repository rules, which apply to people and to AI agents. The
three that matter most:

1. **No personal data and no secrets** in the repository. A person's name, the computer user name, a path
   inside the user folder, an e-mail address, a password, a token.
2. **Nothing untested is called done.** Say what was checked and what was not.
3. **No game file is modified** by the console. The installers touch the kit with a dry run first, a
   backup, and an uninstall that puts back what was there.

## The cycle of a change

```
1. change the code
2. powershell -File dll\testes\rodar_teste.ps1                   if you touched the DLL
   powershell -File instalador\testes\testar_instalador.ps1      if you touched the installer
   python servidor\testes\teste_instalador.py                    if you touched the commands
   python servidor\testes\teste_ponte.py                         if you touched the bridge
3. python ferramentas\conferir.py                                always
4. update the documentation, in the five languages, and CHANGELOG.md
5. python ferramentas\idiomas.py                                 if you touched documentation
6. commit
```

If the change alters what the user sees, take the screenshots again with the test script, inside the game
([TESTES.md](TESTES.md)), and replace the ones in `docs/imagens`.

The documentation exists in five languages: the originals in Portuguese and the translations in
`docs/idiomas/`. A change to a document goes into all five, in the same commit, and
`python ferramentas\idiomas.py` checks that none was left behind.

## Writing

- Brazilian Portuguese, with accents, in the code (comments, names, messages) and in the original
  documentation.
- No em dashes and no en dashes. Use a comma, parentheses or a colon.
- Short sentences. Say what the thing does and why, not how you got there.
- `.bat` files stay in ASCII: pick words that take no accent.
- Text that goes to the game chat cannot have an apostrophe or a quotation mark, and does not go past 110
  characters.

## Commits

One commit per change, with the title in the form `[category] description`, written in Portuguese:

| Category | For |
|---|---|
| `feat` | a new feature |
| `fix` | a bug fix |
| `docs` | documentation |
| `test` | tests |
| `infra` | build, packaging, installers and tools |
| `refactor` | reorganizing without changing behavior |
| `security` | security |
| `chore` | maintenance that fits none of the above |

They are the same categories as the main WarOne repository.

The title says what changed. The body, when there is one, says why: the cause that was not obvious, the
path that did not work, what was measured. No tool signature.

```
[fix] A seta do mouse aparece com a tela abaixo de 1000 pontos de altura

O tamanho da seta desenhada pelo console acompanha a escala da interface, e
a biblioteca arredonda esse tamanho para baixo. Com a escala menor que 1 ele
virava zero: a seta era desenhada, mas com tamanho nenhum.
```

## Version

The version lives in `dll/src/versao.h`. When closing a version: fix the two lines there, close its
section in `CHANGELOG.md`, run all the tests and build the package with `ferramentas\empacotar.ps1`.
