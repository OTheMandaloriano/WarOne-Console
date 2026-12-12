// Console WarOne: console e painel na tela para o cliente de 2015 do Level Up Local 3.
// Declarações compartilhadas entre os arquivos da DLL.
#pragma once

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <d3d9.h>

#include <string>
#include <vector>

#if defined(WARONE_DEV20)
#include "versao_dev20.h"
#else
#include "versao.h"
#endif

// Contas administrativas do emulador. O cliente legado usa este array para decidir se liga o overlay.
// No DEV20, a DLL valida build/hash e o Masterserver continua sendo a autoridade para admin_cmd;
// não se usa -uid na linha de comando porque o launcher normal não fornece esse argumento.
#if defined(WARONE_DEV20)
static const int CONTAS_DA_EQUIPE[] = { 1 };
#else
static const int CONTAS_DA_EQUIPE[] = { 1, 2 };
#endif

// ---- registro.cpp: registro em arquivo, utilidades e configuração ---------------------------------------
void Registrar(const char* formato, ...);
void Registro_Falha(const char* linha);     // para a hora de uma falha: acrescenta a linha sem memória nova e sem trava
std::string PastaDoModulo();            // a pasta do executável do jogo, onde a DLL fica
std::string PastaDoConsole();           // a subpasta ConsoleWarOne, com a configuração, o painel, os dados e o registro
bool ArquivoExiste(const std::string& caminho);
bool LerArquivo(const std::string& caminho, std::string& conteudo);
std::string Minusculas(const std::string& texto);
std::string Aparar(const std::string& texto);
// Sem acento e em minúsculas, para comparar o que foi digitado (texto em UTF-8).
std::string SemAcento(const std::string& texto);
extern HMODULE g_modulo;

struct Configuracao {
    int teclaAbrir1;            // código de tecla virtual; 0 = a tecla embaixo do Esc; -1 = nenhuma
    int teclaAbrir2;
    float escala;               // 0 = automática pela altura da tela
    float opacidade;            // 0.3 a 1
    float avisoSegundos;        // por quanto tempo o aviso de abertura aparece quando o jogo abre; 0 = não aparece
    int seta;                   // quem desenha a seta do mouse com o console aberto: uma das três opções abaixo
    int avisoDeMemoria;         // avisa quando o Windows tem menos megabytes livres do que isto; 0 = não avisa
    int imagens;                // 1 = mostra a imagem da opção sob o mouse nas listas do painel; 0 = não mostra
};
enum { SETA_AUTOMATICA = 0, SETA_DO_CONSOLE = 1, SETA_DO_WINDOWS = 2 };
extern Configuracao g_config;
void Config_Carregar();

// ---- proxy.cpp ------------------------------------------------------------------------------------------
// Chamada a cada apresentação de quadro do jogo, com o dispositivo que está apresentando.
void Quadro(IDirect3DDevice9* dispositivo);
void AntesDoReset(IDirect3DDevice9* dispositivo);
void DepoisDoReset(IDirect3DDevice9* dispositivo, HRESULT resultado);

// ---- entrada.cpp: janela, teclado e mouse ----------------------------------------------------------------
bool Entrada_Instalar(HWND janela);
// Uma vez por quadro: confere a tecla de abrir e fechar. Devolve true se o console está aberto.
bool Entrada_Quadro();
// Com o console aberto, uma vez por quadro e antes do quadro do ImGui: decide de onde vem a posição do mouse e
// quem desenha a seta (a do Windows, quando está à mostra e solta; a do console, quando o jogo a esconde ou
// prende). Devolve true se é o console que desenha.
bool Entrada_Mouse(float escalaX, float escalaY);
// Depois de montar o quadro: a forma que a seta deve ter (seta, texto, redimensionar...), para a seta do Windows.
void Entrada_FormaDaSeta(int forma);
// Roteiro de teste: finge a situação da seta do Windows (-1 = a de verdade, 0 = escondida, 1 = à mostra) e um
// movimento do mouse lido pelo DirectInput.
void Entrada_FingirSeta(int setaDoWindows);
void Entrada_FingirMovimento(int dx, int dy);
void Entrada_FingirPosicao(float x, float y);       // de onde a seta movida pelo DirectInput parte
bool Entrada_BloqueioDoJogoAtivo();     // o teclado e o mouse do jogo estão sendo segurados
void Entrada_Abrir(bool abrir);         // abre ou fecha sem tecla (botão de fechar, roteiro de teste)
const char* Entrada_NomeDaTecla();
extern bool g_aberto;

// ---- motor.cpp: conversa com o jogo ----------------------------------------------------------------------
enum TipoDeVariavel { VAR_DESCONHECIDA, VAR_INTEIRO, VAR_REAL, VAR_TEXTO, VAR_GRUPO };

struct Variavel {
    std::string nome;
    std::string busca;          // nome em minúsculas
    TipoDeVariavel tipo;
    unsigned flags;
    void* objeto;               // objeto da variável dentro do jogo; só para leitura do valor
    bool protegida;             // marcada como CHEAT: o jogo só deixa mudar em modo de desenvolvimento
};

struct Opcao {
    std::string rotulo;
    std::string valor;
};

bool Motor_Reconhecido();                       // é a build esperada e o jogo já montou o console
#if defined(WARONE_DEV20)
bool Motor_GameBuildValido();                    // identidade do executável antes de instalar hooks de apresentação
#endif
const char* Motor_Estado();                     // texto curto sobre o que foi reconhecido
// Pede a execução de uma linha. A execução acontece na linha de execução principal do jogo, na bomba de mensagens.
bool Motor_Enfileirar(const std::string& linha); // false se a linha não coube na fila ou passou do limite
void Motor_PedirLista();                        // pede para reler a lista de variáveis e comandos
void Motor_ProcessarFila();                     // chamada pela janela do jogo (linha principal)
void Motor_DefinirJanela(HWND janela);
void Motor_AcordarJanela(HWND janela);          // entrada.cpp: põe na fila da janela o aviso de que há linha para executar
void Motor_Quadro();                            // uma vez por quadro: avisa quando um comando de administrador ficou sem resposta
int Motor_ContarProtegidas();
bool Motor_ChatPronto();                        // o jogo já montou o executor dos comandos do chat
#if defined(WARONE_DEV20)
bool Motor_PedirInventarioDaSessao();          // uma releitura ao entrar na sessão, sem varredura periódica
unsigned long long Motor_RespostaAdmin(std::string& comando, std::string& resultado);
bool Motor_PedirEstadosCVarRemotas(const std::vector<std::string>& nomes);
bool Motor_EstadoCVarRemota(const std::string& nome, std::string& valor, DWORD& iniciouEm, DWORD& atualizadoEm);
int Motor_MotivoEstadoRemoto();                 // 0 desconhecido; 1 sem sala; 2 sem dedicado; 3 sem resposta
#endif
// Cópia da lista lida do jogo. Devolve a versão da lista, que muda quando ela é relida.
unsigned Motor_Listas(std::vector<Variavel>& variaveis, std::vector<std::string>& comandos);
unsigned Motor_VersaoDasListas();               // para saber se mudou sem copiar nada
#if defined(WARONE_DEV20)
bool Motor_CVarsEnumCompleta();                   // false se houve CVar ilegível ou o teto de enumeração foi atingido
bool Motor_ArvoreComandosCompleta();              // false se a árvore não passou na validação ou atingiu o teto
#endif
// Valor atual de uma variável, lido da memória do objeto. false se não foi possível.
bool Motor_Valor(const Variavel& variavel, std::string& texto, double* numero);
// Procura uma variável pelo nome exato (sem diferenciar maiúsculas) na última lista lida.
bool Motor_Achar(const std::string& nome, Variavel& variavel);
// Missões PvE que o servidor devolveu no último /remote funmap sem número: valor = número, rótulo = nome.
// Devolve a versão da lista, que muda a cada resposta nova.
unsigned Motor_Missoes(std::vector<Opcao>& missoes);
unsigned Motor_VersaoDasMissoes();
// Pede a lista de missões ao servidor sem escrever nada no console nem no chat (é o pedido do painel).
void Motor_PedirMissoes();

// As chances de uma caixa (Warbox), como o servidor mandou: uma linha por prêmio.
struct ChanceDaCaixa {
    int grupo, posicao;                     // a posição é a do prêmio no grupo, e é ela que o comando de aplicar usa
    std::string nome, forma, rotulo;        // nome interno; d, e:7 day ou q:5; nome no jogo
    int pesoOriginal, pesoAtual, garantiaOriginal, garantiaAtual;
};
struct ChancesDaCaixa {
    std::string caixa, por, em;             // quem ajustou e quando; vazios se a caixa está como no jogo
    std::vector<ChanceDaCaixa> premios;
};
enum EstadoConsultaChances { CHANCES_SEM_PEDIDO, CHANCES_NA_FILA, CHANCES_AGUARDANDO, CHANCES_RECEBENDO, CHANCES_CONCLUIDA, CHANCES_FALHA, CHANCES_EXPIRADA };
struct ProgressoChances {
    EstadoConsultaChances estado;
    std::string caixa;
    std::size_t recebidas, esperadas;
};
bool Motor_PedirChances(const std::string& caixa);      // em silêncio, como a lista de missões
void Motor_ProgressoChances(ProgressoChances& progresso);
unsigned Motor_VersaoDasChances();                      // muda a cada resposta que chega inteira
void Motor_Chances(ChancesDaCaixa& chances);

// ---- dados.cpp: itens, caixas e conquistas para as listas de escolha do painel ------------------------------
struct CompatibilidadeDeDado {
    std::string armaBase;
    std::string socket;
};

struct Dado {
    std::string valor;          // o que vai para o comando: nome interno do item ou da caixa, número da conquista
    std::string rotulo;         // nome no jogo
    std::string grupo;          // itens: o que é (Fuzil de assalto, Colete...)
    std::string extra;          // itens: entrega sugerida (d 0, e 7d, q 5, u 0); caixas: o que importa da caixa
    std::string busca;          // rótulo e valor sem acento e em minúsculas, para o filtro
    std::string classesXml;     // códigos brutos do XML; combinações são associação múltipla
    std::string categoriaXml;   // item_category bruta
    std::string tipoRaizXml;    // type bruta da definição XML
    std::vector<std::string> slotsXml;              // nomes explícitos em <slots><slot name=...>
    std::vector<CompatibilidadeDeDado> compatibilidades; // relações <socket>/<support> do XML
    std::vector<std::string> ofertasVisuaisArma;    // vínculo shop_item/skin_content do XML
};
enum ListaDeDados { LISTA_NENHUMA, LISTA_ITENS, LISTA_ARMAS, LISTA_EQUIPAMENTOS, LISTA_CAIXAS, LISTA_CONQUISTAS, LISTA_MISSOES };
void Dados_Carregar();
const std::vector<Dado>& Dados_Lista(ListaDeDados lista);
ListaDeDados Dados_PeloNome(const std::string& nome);
bool Dados_CompatibilidadeEncontrada(const Dado& item, const std::string& armaBase);
bool Dados_VinculoVisualEncontrado(const Dado& item, const std::string& ofertaArma);
std::string Dados_Caminho();

// ---- imagens.cpp: a imagem do item, da caixa ou da conquista sob o mouse, nas listas do painel -------------
struct Imagem {
    IDirect3DTexture9* textura;     // é da DLL: quem recebe não solta
    int largura, altura;
};
void Imagens_Carregar();            // lê o índice de ConsoleWarOne\imagens.bin; sem o arquivo, não há imagem
void Imagens_Soltar();              // solta as texturas guardadas
int Imagens_Quantas();              // quantas chaves o índice tem
std::string Imagens_Caminho();
// A imagem de uma chave: nome interno do item ou da caixa em minúsculas, ou # e o número da conquista.
bool Imagens_Achar(IDirect3DDevice9* dispositivo, const std::string& chave, Imagem& imagem);

// ---- idiomas.cpp: os textos da interface em cinco idiomas ---------------------------------------------------
enum { IDIOMA_PT = 0, IDIOMA_EN, IDIOMA_ES, IDIOMA_RU, IDIOMA_ZH, IDIOMAS };
extern int g_idioma;
const char* T(const char* pt);              // texto fixo do código, no idioma escolhido
std::string Idioma_Em(const char* texto, int idioma);   // o mesmo texto (da tabela ou resposta do servidor) em outro idioma
std::string Tr(const std::string& pt);      // texto vindo de arquivo (rótulo do painel.txt): o que não está na tabela volta igual
const char* Idioma_Nome(int idioma);        // o nome do idioma, escrito nele mesmo
const char* Idioma_Codigo(int idioma);      // pt, en, es, ru, zh
int Idioma_PeloCodigo(const std::string& codigo);
std::string Idioma_Letras(int idioma);      // todas as letras que a tabela usa nesse idioma
void Config_GravarIdioma();                 // guarda o idioma escolhido no config.txt

// ---- vigia.cpp: memória do Windows e registro de falha -----------------------------------------------------
enum { MEMORIA_BOA = 0, MEMORIA_BAIXA = 1, MEMORIA_CRITICA = 2 };
void Vigia_Iniciar();
void Vigia_Encerrar();
void Vigia_Quadro();                                // mede de tempos em tempos; barato e sem Direct3D
int Vigia_Estado();
int Vigia_CompromissoLivreMb();                     // MB de commit que o Windows ainda pode conceder
int Vigia_RamFisicaLivreMb();                        // MB de RAM física disponível neste instante
bool Vigia_Texto(char* texto, size_t tamanho);      // o aviso por extenso; falso com a memória boa
bool Vigia_AvisoNaTela(float* opacidade);           // há aviso para desenhar com o console fechado?
void Vigia_Fingir(int compromissoLivreMb);          // roteiro de teste: finge o commit livre; negativo desfaz
void Vigia_FingirFalha();                           // roteiro de teste: anota uma falha de mentira, sem derrubar nada

// ---- interface.cpp: o que aparece na tela ----------------------------------------------------------------
enum CorDaLinha { COR_NORMAL, COR_COMANDO, COR_RESPOSTA, COR_ERRO, COR_AVISO, COR_OK };
enum EstadoToastWarOne { TOAST_NA_FILA, TOAST_ENVIADO, TOAST_SUCESSO, TOAST_PARCIAL, TOAST_RECUSADO, TOAST_FALHA_LOCAL, TOAST_SEM_RESPOSTA, TOAST_RESPOSTA };
void Console_Linha(CorDaLinha cor, const char* formato, ...);
void Interface_NotificarToast(EstadoToastWarOne estado, bool servidor = false, bool alteracao = false, const std::string& detalhe = {});
bool Interface_Iniciar(IDirect3DDevice9* dispositivo, HWND janela);
bool Interface_TravarRender();             // seção crítica recursiva para Present, WndProc e Reset
void Interface_DestravarRender();
void Interface_DesativarAposExcecao();      // desarma novas chamadas ao overlay depois de falha SEH
bool Interface_RenderDisponivel();           // deve ser consultado sob a trava de render
void Interface_Desenhar(float largura, float altura);
void Interface_AoAbrir();
void Interface_SelecionarAba(int aba);   // 0 Console, 1 Painel, 2 Cheats, 3 Variáveis, 4 Ajuda, 5 Logs
void Interface_Texto(const char* texto);
void Interface_Enviar(const char* linha);
// Roteiro de teste: preenche um campo de um controle do painel (pelo rótulo do controle e a posição do campo).
void Interface_PreencherCampo(const char* rotuloDoControle, int campo, const char* valor);
void Interface_MouseSobre(const char* rotuloDoControle, int campo);     // roteiro: põe o mouse sobre um campo do painel
void Interface_MouseNaLinha();      // roteiro: põe o mouse sobre a primeira linha da lista que estiver aberta
void Interface_IrParaGrupo(const char* titulo);     // roteiro: leva o painel até o grupo com esse título
// Roteiro de teste: põe o mouse do console num ponto da tela, e diz onde ele está (no quadro desenhado e no
// ponto correspondente da janela; -1 se ainda não se sabe).
void Interface_PorMouse(float x, float y);
void Interface_PosicaoDoMouse(int* noQuadro, int* naJanela);
void Interface_Clique();                    // roteiro de teste: clique do botão esquerdo onde o mouse do console está
void Interface_Digitar(const char* texto);  // roteiro de teste: digita no campo que estiver com o teclado
void Interface_Rolar(float passos);         // roteiro de teste: roda do mouse (negativo desce)
void Interface_Tamanho(float largura, float altura);   // roteiro de teste: muda o tamanho da janela do console
void Interface_Idioma(const char* codigo);              // roteiro de teste: troca o idioma (pt, en, es, ru, zh) sem gravar

// ---- painel.cpp: controles definidos em arquivo de texto ---------------------------------------------------
enum TipoDeControle { CTL_BOTAO, CTL_CAIXA, CTL_BARRA, CTL_LISTA, CTL_TEXTO, CTL_NOTA, CTL_ENTREGA, CTL_ALTERNAR_COMANDO };
enum TipoDeCampo { CAMPO_TEXTO, CAMPO_DADOS, CAMPO_OPCOES };

// Um campo de um botão: o que estava entre chaves na linha de comando.
struct Campo {
    std::string filtroClasseXml, filtroCategoriaXml, filtroTipoXml, filtroSlotXml, filtroCompatibilidade;
    char filtroArmaBase[96]{};
    char filtroOfertaVisual[96]{};
    std::vector<Opcao> classesDisponiveis, categoriasDisponiveis, tiposDisponiveis, slotsDisponiveis;
    bool filtrosXmlCarregados;
    bool filtrosDependentesXmlCarregados;
    std::string classeDependenteCache, classeDependenteTipoCache, classeDependenteSlotCache;
    std::string categoriaDependenteCache, categoriaDependenteSlotCache, tipoDependenteCache;
    std::vector<Opcao> categoriasDependentes, tiposDependentes, slotsDependentes;
    std::string marca;          // o trecho inteiro entre chaves, como está na linha de comando
    std::string rotulo;         // o que aparece como dica dentro do campo
    TipoDeCampo tipo;
    ListaDeDados lista;         // CAMPO_DADOS: de onde vêm as opções
    std::vector<Opcao> opcoes;  // CAMPO_OPCOES: opções escritas na própria linha
    std::string valor;          // o que vai para o comando
    std::string mostrado;       // o que aparece no campo depois de escolher
    std::string extra;          // texto de apoio da opção escolhida (resumo da caixa)
    char filtro[64];            // o que foi digitado para filtrar a lista
};

struct Controle {
    TipoDeControle tipo;
    std::string rotulo;
    std::string alvo;                   // variável do jogo, ou a linha de comando do botão
    std::string valorDesligado, valorLigado;     // caixa
    std::string comandoDesligado, cvarEstado;    // alternar: comando de saída, CVar local ou remote:<nome> para readback
    double minimo, maximo, passo;       // barra
    std::vector<Opcao> opcoes;          // lista
    std::vector<Campo> campos;          // botão e entrega
    std::string dica;
    int linhaDoArquivo;
};

struct Secao {
    std::string titulo;
    std::vector<Controle> controles;
};

struct Painel {
    std::vector<Secao> secoes;
    std::vector<std::string> erros;     // linhas do arquivo que não foram entendidas
    std::string caminho;
};

// Lê o arquivo do painel; se ele não existir, cria um com o painel padrão.
void Painel_Carregar(Painel& painel);
std::string Painel_Caminho();

// ---- roteiro.cpp: roteiro de teste, parado no uso normal -------------------------------------------------
void Roteiro_Quadro();
void Roteiro_Foto(IDirect3DDevice9* dispositivo, IDirect3DSurface9* fundo);
bool Roteiro_Ativo();
