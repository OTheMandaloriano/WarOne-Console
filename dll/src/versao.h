// A versão do Console WarOne. É o único lugar onde ela é escrita: a DLL mostra o texto na tela e no registro,
// o arquivo de recursos (versao.rc) grava os dois nas propriedades do d3d9.dll, e o instalador e o empacotador
// leem de lá. Ao mudar de versão, mude as duas linhas juntas e acrescente a entrada no CHANGELOG.md da raiz.
#pragma once

#define CONSOLE_VERSAO          "1.1.0"
#define CONSOLE_VERSAO_NUMEROS  1,1,0,0
