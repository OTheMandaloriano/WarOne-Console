// Roteiro de teste: só existe para conferir o console sem ninguém no teclado.
//
// Fica parado a não ser que a variável de ambiente WARONE_CONSOLE_TESTE exista quando o jogo (ou o programa de
// teste) abre. Ela traz passos separados por ponto e vírgula, executados em ordem:
//   esperar=segundos      espera
//   esperarjogo           espera o jogo ser reconhecido e o chat existir (no máximo 3 minutos)
//   abrir / fechar        abre ou fecha o console
//   aba=0..5              Console, Painel, Cheats, Variáveis, Ajuda, Logs
//   texto=...             deixa o texto digitado no campo do console
//   linha=...             envia a linha, como se fosse digitada
//   campo=Rótulo|N|valor  preenche o campo N (a partir de 0) do controle do painel com esse rótulo
//   mouse=x,y             põe o mouse do console nesse ponto da tela
//   sobre=Rótulo|N        põe o mouse do console sobre o campo N do controle do painel com esse rótulo
//   sobre=linha           põe o mouse do console sobre a primeira linha da lista que estiver aberta
//   grupo=Título          leva o painel até o grupo com esse título (o que está escrito no painel.txt)
//   seta=escondida        finge que o jogo escondeu a seta do Windows (visivel finge o contrário; normal desfaz)
//   andar=dx,dy           finge um movimento do mouse lido pelo DirectInput
//   foto                  grava o quadro pronto em ConsoleWarOne\foto_N.bmp
//   missoes               pede ao servidor a lista de missões, como o painel faz quando a lista é aberta
//   clique                aperta e solta o botão esquerdo onde o mouse do console está
//   digitar=texto         digita no campo que estiver com o teclado (o filtro de uma lista aberta, por exemplo)
//   rolar=passos          gira a roda do mouse onde o mouse do console está (número negativo desce)
// No uso normal ninguém define essa variável, e nada aqui roda.
//
// Enquanto o roteiro roda, o jogo não recebe teclado nem mouse e as teclas de abrir não valem: quem estiver
// usando o computador durante o teste não muda o resultado nem aperta nada no jogo sem querer.
#include "comum.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

struct Passo {
    std::string nome;
    std::string valor;
};

static std::vector<Passo> g_passos;
static size_t g_atual = 0;
static DWORD g_esperarAte = 0;
static DWORD g_limiteDoJogo = 0;
static bool g_lido = false;
static int g_fotoPendente = 0;
static int g_fotos = 0;

// Vale também enquanto há foto pedida e ainda não tirada: sem isso, a foto do último passo se perdia quando o
// console estava fechado e o aviso de abertura já tinha sumido (nesse caso nada é desenhado).
bool Roteiro_Ativo() {
    return g_lido && (g_atual < g_passos.size() || g_fotoPendente != 0);
}

static void Ler() {
    g_lido = true;
    // lida em UTF-16 e passada para UTF-8, para os rótulos com acento baterem com os do painel
    static wchar_t largo[4096];
    static char bruto[8192];
    DWORD tamanho = GetEnvironmentVariableW(L"WARONE_CONSOLE_TESTE", largo, 4096);
    if (!tamanho || tamanho >= 4096 || !WideCharToMultiByte(CP_UTF8, 0, largo, -1, bruto, sizeof(bruto), nullptr, nullptr)) {
        return;
    }
    std::string texto = bruto;
    size_t inicio = 0;
    while (inicio <= texto.size()) {
        size_t fim = texto.find(';', inicio);
        if (fim == std::string::npos) {
            fim = texto.size();
        }
        std::string item = Aparar(texto.substr(inicio, fim - inicio));
        inicio = fim + 1;
        if (item.empty()) {
            continue;
        }
        Passo passo;
        size_t igual = item.find('=');
        passo.nome = Minusculas(igual == std::string::npos ? item : item.substr(0, igual));
        passo.valor = igual == std::string::npos ? "" : item.substr(igual + 1);
        g_passos.push_back(passo);
    }
    Registrar("roteiro de teste: %d passos", (int)g_passos.size());
}

// Chamada uma vez por quadro, antes do desenho.
void Roteiro_Quadro() {
    if (!g_lido) {
        Ler();
    }
    DWORD agora = GetTickCount();
    while (g_atual < g_passos.size()) {
        const Passo& passo = g_passos[g_atual];
        if (g_esperarAte) {
            if (agora < g_esperarAte) {
                return;
            }
            g_esperarAte = 0;
            g_atual++;
            continue;
        }
        if (g_fotoPendente) {
            return;         // a foto do passo anterior ainda não foi tirada
        }
        if (passo.nome == "esperar") {
            g_esperarAte = agora + (DWORD)(atof(passo.valor.c_str()) * 1000.0) + 1;
            return;
        }
        if (passo.nome == "esperarjogo") {
            if (!g_limiteDoJogo) {
                g_limiteDoJogo = agora + 180000;
            }
            if (!(Motor_Reconhecido() && Motor_ChatPronto()) && agora < g_limiteDoJogo) {
                return;
            }
            Registrar("roteiro: jogo %s", (Motor_Reconhecido() && Motor_ChatPronto()) ? "pronto" : "NAO ficou pronto em 3 minutos");
        } else if (passo.nome == "abrir") {
            Entrada_Abrir(true);
        } else if (passo.nome == "fechar") {
            Entrada_Abrir(false);
        } else if (passo.nome == "aba") {
            Interface_SelecionarAba(atoi(passo.valor.c_str()));
        } else if (passo.nome == "texto") {
            Interface_Texto(passo.valor.c_str());
        } else if (passo.nome == "linha") {
            Interface_Enviar(passo.valor.c_str());
        } else if (passo.nome == "campo") {
            // campo=Rótulo do controle|posição do campo|valor
            size_t primeira = passo.valor.find('|');
            size_t segunda = primeira == std::string::npos ? std::string::npos : passo.valor.find('|', primeira + 1);
            if (segunda != std::string::npos) {
                Interface_PreencherCampo(passo.valor.substr(0, primeira).c_str(), atoi(passo.valor.substr(primeira + 1, segunda - primeira - 1).c_str()),
                                         passo.valor.substr(segunda + 1).c_str());
            }
        } else if (passo.nome == "mouse" || passo.nome == "andar") {
            size_t virgula = passo.valor.find(',');
            if (virgula != std::string::npos) {
                int a = atoi(passo.valor.substr(0, virgula).c_str()), b = atoi(passo.valor.substr(virgula + 1).c_str());
                if (passo.nome == "mouse") {
                    Interface_PorMouse((float)a, (float)b);
                    Entrada_FingirPosicao((float)a, (float)b);
                } else {
                    Entrada_FingirMovimento(a, b);
                }
            }
        } else if (passo.nome == "sobre") {
            size_t barra = passo.valor.find('|');
            if (barra == std::string::npos) {
                Interface_MouseNaLinha();
            } else {
                Interface_MouseSobre(passo.valor.substr(0, barra).c_str(), atoi(passo.valor.substr(barra + 1).c_str()));
            }
        } else if (passo.nome == "grupo") {
            Interface_IrParaGrupo(passo.valor.c_str());
        } else if (passo.nome == "missoes") {
            Motor_PedirMissoes();
        } else if (passo.nome == "clique") {
            Interface_Clique();
        } else if (passo.nome == "digitar") {
            Interface_Digitar(passo.valor.c_str());
        } else if (passo.nome == "rolar") {
            Interface_Rolar((float)atof(passo.valor.c_str()));
        } else if (passo.nome == "seta") {
            Entrada_FingirSeta(passo.valor == "escondida" ? 0 : (passo.valor == "visivel" ? 1 : -1));
        } else if (passo.nome == "idioma") {
            Interface_Idioma(passo.valor.c_str());
        } else if (passo.nome == "janela") {
            size_t virgula = passo.valor.find(',');
            if (virgula != std::string::npos) {
                Interface_Tamanho((float)atof(passo.valor.substr(0, virgula).c_str()), (float)atof(passo.valor.substr(virgula + 1).c_str()));
            }
        } else if (passo.nome == "falha") {
            Vigia_FingirFalha();
        } else if (passo.nome == "memoria") {
            Vigia_Fingir(atoi(passo.valor.c_str()));
        } else if (passo.nome == "foto") {
            g_fotoPendente = ++g_fotos;
        }
        g_atual++;
        if (g_fotoPendente) {
            return;
        }
    }
}

// Depois do desenho do console e antes de devolver o estado: grava o fundo se há foto pedida.
void Roteiro_Foto(IDirect3DDevice9* dispositivo, IDirect3DSurface9* fundo) {
    if (!g_fotoPendente) {
        return;
    }
    int numero = g_fotoPendente;
    g_fotoPendente = 0;
    D3DSURFACE_DESC d;
    if (FAILED(fundo->GetDesc(&d))) {
        return;
    }
    IDirect3DSurface9* copia = nullptr;
    bool feito = false;
    if (SUCCEEDED(dispositivo->CreateOffscreenPlainSurface(d.Width, d.Height, d.Format, D3DPOOL_SYSTEMMEM, &copia, nullptr)) && copia) {
        D3DLOCKED_RECT trava;
        if (SUCCEEDED(dispositivo->GetRenderTargetData(fundo, copia)) && SUCCEEDED(copia->LockRect(&trava, nullptr, D3DLOCK_READONLY))) {
            char caminho[MAX_PATH];
            sprintf_s(caminho, "%sfoto_%d.bmp", PastaDoConsole().c_str(), numero);
            BITMAPFILEHEADER arquivo;
            BITMAPINFOHEADER info;
            memset(&arquivo, 0, sizeof(arquivo));
            memset(&info, 0, sizeof(info));
            arquivo.bfType = 0x4D42;
            arquivo.bfOffBits = sizeof(arquivo) + sizeof(info);
            arquivo.bfSize = arquivo.bfOffBits + d.Width * d.Height * 4;
            info.biSize = sizeof(info);
            info.biWidth = (LONG)d.Width;
            info.biHeight = -(LONG)d.Height;
            info.biPlanes = 1;
            info.biBitCount = 32;
            FILE* saida = nullptr;
            if (fopen_s(&saida, caminho, "wb") == 0 && saida) {
                fwrite(&arquivo, sizeof(arquivo), 1, saida);
                fwrite(&info, sizeof(info), 1, saida);
                for (UINT y = 0; y < d.Height; y++) {
                    fwrite((const char*)trava.pBits + y * trava.Pitch, 4, d.Width, saida);
                }
                fclose(saida);
                feito = true;
            }
            copia->UnlockRect();
        }
        copia->Release();
    }
    int noQuadro[2], naJanela[2];
    Interface_PosicaoDoMouse(noQuadro, naJanela);
    Registrar("roteiro: foto %d %s (%ux%u, formato %d, mouse em %d,%d; ponto da janela %d,%d)", numero, feito ? "gravada" : "NAO gravada",
              d.Width, d.Height, (int)d.Format, noQuadro[0], noQuadro[1], naJanela[0], naJanela[1]);
}
