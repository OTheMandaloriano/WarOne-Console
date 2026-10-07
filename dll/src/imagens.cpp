// Imagens das listas do painel: o ícone do item, da caixa ou da conquista que está sob o mouse.
//
// Vêm de ConsoleWarOne\imagens.bin, que cada um gera a partir dos arquivos do próprio jogo
// (ferramentas/gerar_imagens.py): as imagens são do jogo e não acompanham o console. Sem o arquivo o painel
// funciona igual, só sem imagem.
//
// O custo é pequeno de propósito. Ao carregar, só o índice é lido (dezenas de KB). Os pontos de uma imagem saem
// do disco quando o mouse passa pela linha, já no formato que a placa de vídeo usa (DXT5), então não há o que
// decodificar: os bytes são copiados para uma textura. Só as últimas TEXTURAS_GUARDADAS ficam na memória.
#include "comum.h"

#include <algorithm>
#include <cstring>

struct EntradaDeImagem {
    unsigned posicao, tamanho;
    unsigned short largura, altura;
    unsigned char formato;      // 1 = DXT1, 5 = DXT5
    bool falhou;                // os dados não servem ou a placa recusou: não tenta de novo a cada quadro
};

struct ChaveDeImagem {
    std::string nome;
    unsigned imagem;
};

struct TexturaGuardada {
    int imagem;
    IDirect3DTexture9* textura;
    unsigned usadaEm;
};

static const int TEXTURAS_GUARDADAS = 12;
static const unsigned MAIOR_LADO = 1024;
static std::vector<EntradaDeImagem> g_entradas;
static std::vector<ChaveDeImagem> g_chaves;
static TexturaGuardada g_guardadas[TEXTURAS_GUARDADAS];
static std::vector<unsigned char> g_pontos;
static unsigned g_relogio = 0;
static bool g_anotouAPrimeira = false, g_anotouARecusa = false;

std::string Imagens_Caminho() {
    return PastaDoConsole() + "imagens.bin";
}

int Imagens_Quantas() {
    return (int)g_chaves.size();
}

static HANDLE Abrir() {
    // quem gera o arquivo troca o antigo pelo novo de uma vez: a leitura não pode impedir a troca
    return CreateFileA(Imagens_Caminho().c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                       FILE_ATTRIBUTE_NORMAL, nullptr);
}

static bool LerTrecho(HANDLE arquivo, unsigned posicao, void* destino, unsigned tamanho) {
    DWORD lidos = 0;
    return SetFilePointer(arquivo, (LONG)posicao, nullptr, FILE_BEGIN) != INVALID_SET_FILE_POINTER &&
           ReadFile(arquivo, destino, tamanho, &lidos, nullptr) && lidos == tamanho;
}

static unsigned Numero(const unsigned char* bytes) {
    return (unsigned)bytes[0] | ((unsigned)bytes[1] << 8) | ((unsigned)bytes[2] << 16) | ((unsigned)bytes[3] << 24);
}

static unsigned BytesPorBloco(unsigned char formato) {
    return formato == 1 ? 8u : 16u;
}

void Imagens_Soltar() {
    for (int i = 0; i < TEXTURAS_GUARDADAS; i++) {
        if (g_guardadas[i].textura) {
            g_guardadas[i].textura->Release();
        }
        g_guardadas[i].textura = nullptr;
        g_guardadas[i].imagem = -1;
    }
}

void Imagens_Carregar() {
    Imagens_Soltar();
    g_entradas.clear();
    g_chaves.clear();
    if (!g_config.imagens) {
        Registrar("imagens: desligadas no config.txt");
        return;
    }
    HANDLE arquivo = Abrir();
    if (arquivo == INVALID_HANDLE_VALUE) {
        Registrar("imagens: sem o arquivo imagens.bin; as listas do painel ficam sem imagem");
        return;
    }
    unsigned tamanhoDoArquivo = GetFileSize(arquivo, nullptr);
    unsigned char cabecalho[24];
    unsigned chaves = 0, imagens = 0, nomes = 0, inicioDosDados = 0;
    bool certo = LerTrecho(arquivo, 0, cabecalho, sizeof(cabecalho)) && memcmp(cabecalho, "WOIMAGEM", 8) == 0 && Numero(cabecalho + 8) == 1;
    if (certo) {
        chaves = Numero(cabecalho + 12);
        imagens = Numero(cabecalho + 16);
        nomes = Numero(cabecalho + 20);
        certo = chaves <= 200000 && imagens <= 50000 && nomes <= 8u * 1024u * 1024u;
    }
    std::vector<unsigned char> indice;
    if (certo) {
        inicioDosDados = (unsigned)sizeof(cabecalho) + imagens * 16 + chaves * 8 + nomes;
        certo = inicioDosDados <= tamanhoDoArquivo;
    }
    if (certo && inicioDosDados > sizeof(cabecalho)) {
        indice.resize(inicioDosDados - sizeof(cabecalho));
        certo = LerTrecho(arquivo, (unsigned)sizeof(cabecalho), indice.data(), (unsigned)indice.size());
    }
    CloseHandle(arquivo);
    if (!certo) {
        Registrar("imagens: o arquivo imagens.bin nao serve; gere de novo com ferramentas/gerar_imagens.py");
        return;
    }

    int semUso = 0;
    g_entradas.resize(imagens);
    for (unsigned i = 0; i < imagens; i++) {
        const unsigned char* p = indice.data() + i * 16;
        EntradaDeImagem& e = g_entradas[i];
        e.posicao = Numero(p);
        e.tamanho = Numero(p + 4);
        e.largura = (unsigned short)(p[8] | (p[9] << 8));
        e.altura = (unsigned short)(p[10] | (p[11] << 8));
        e.formato = p[12];
        bool serve = (e.formato == 1 || e.formato == 5) && e.largura >= 4 && e.altura >= 4 && e.largura <= MAIOR_LADO && e.altura <= MAIOR_LADO &&
                     e.largura % 4 == 0 && e.altura % 4 == 0 &&
                     e.tamanho == (unsigned)(e.largura / 4) * (unsigned)(e.altura / 4) * BytesPorBloco(e.formato) && e.posicao >= inicioDosDados &&
                     e.posicao <= tamanhoDoArquivo && e.tamanho <= tamanhoDoArquivo - e.posicao;
        e.falhou = !serve;
        semUso += serve ? 0 : 1;
    }
    const unsigned char* tabela = indice.data() + imagens * 16;
    const char* blocoDeNomes = (const char*)tabela + chaves * 8;
    g_chaves.reserve(chaves);
    for (unsigned i = 0; i < chaves; i++) {
        unsigned posicaoDoNome = Numero(tabela + i * 8), imagem = Numero(tabela + i * 8 + 4);
        if (posicaoDoNome >= nomes || imagem >= imagens) {
            continue;
        }
        const char* fim = (const char*)memchr(blocoDeNomes + posicaoDoNome, 0, nomes - posicaoDoNome);
        if (!fim) {
            continue;
        }
        ChaveDeImagem chave;
        chave.nome.assign(blocoDeNomes + posicaoDoNome, fim - (blocoDeNomes + posicaoDoNome));
        chave.imagem = imagem;
        g_chaves.push_back(chave);
    }
    std::sort(g_chaves.begin(), g_chaves.end(), [](const ChaveDeImagem& a, const ChaveDeImagem& b) { return a.nome < b.nome; });
    Registrar("imagens: %u chaves e %u imagens no indice (%u KB lidos de um arquivo de %u KB); %d imagens sem uso por dado invalido",
              (unsigned)g_chaves.size(), imagens, inicioDosDados / 1024, tamanhoDoArquivo / 1024, semUso);
}

// Cria a textura de uma imagem a partir dos bytes do arquivo. Nulo quando não dá.
static IDirect3DTexture9* Criar(IDirect3DDevice9* dispositivo, EntradaDeImagem& e) {
    HANDLE arquivo = Abrir();
    if (arquivo == INVALID_HANDLE_VALUE) {
        return nullptr;         // o arquivo pode estar sendo trocado agora: tenta de novo na próxima vez
    }
    g_pontos.resize(e.tamanho);
    bool leu = LerTrecho(arquivo, e.posicao, g_pontos.data(), e.tamanho);
    CloseHandle(arquivo);
    if (!leu) {
        e.falhou = true;
        return nullptr;
    }
    IDirect3DTexture9* textura = nullptr;
    HRESULT resultado = dispositivo->CreateTexture(e.largura, e.altura, 1, 0, e.formato == 1 ? D3DFMT_DXT1 : D3DFMT_DXT5, D3DPOOL_MANAGED, &textura, nullptr);
    D3DLOCKED_RECT travada;
    if (SUCCEEDED(resultado) && textura) {
        resultado = textura->LockRect(0, &travada, nullptr, 0);
    }
    if (FAILED(resultado) || !textura) {
        if (textura) {
            textura->Release();
        }
        e.falhou = true;
        if (!g_anotouARecusa) {
            g_anotouARecusa = true;
            Registrar("imagens: a placa de video recusou a textura de %ux%u (0x%08lx); essa imagem fica de fora", e.largura, e.altura,
                      (unsigned long)resultado);
        }
        return nullptr;
    }
    // em DXT a "linha" da textura é uma fileira de blocos de 4 por 4 pontos
    unsigned bytesPorFileira = (unsigned)(e.largura / 4) * BytesPorBloco(e.formato), fileiras = e.altura / 4;
    for (unsigned f = 0; f < fileiras; f++) {
        memcpy((unsigned char*)travada.pBits + f * travada.Pitch, g_pontos.data() + f * bytesPorFileira, bytesPorFileira);
    }
    textura->UnlockRect(0);
    if (!g_anotouAPrimeira) {
        g_anotouAPrimeira = true;
        Registrar("imagens: primeira textura criada (%ux%u, %u bytes)", e.largura, e.altura, e.tamanho);
    }
    return textura;
}

bool Imagens_Achar(IDirect3DDevice9* dispositivo, const std::string& chave, Imagem& imagem) {
    imagem.textura = nullptr;
    imagem.largura = imagem.altura = 0;
    if (g_chaves.empty() || !dispositivo) {
        return false;
    }
    std::vector<ChaveDeImagem>::const_iterator achada =
        std::lower_bound(g_chaves.begin(), g_chaves.end(), chave, [](const ChaveDeImagem& a, const std::string& nome) { return a.nome < nome; });
    if (achada == g_chaves.end() || achada->nome != chave) {
        return false;
    }
    EntradaDeImagem& e = g_entradas[achada->imagem];
    if (e.falhou) {
        return false;
    }
    int vaga = 0;
    for (int i = 0; i < TEXTURAS_GUARDADAS; i++) {
        if (g_guardadas[i].textura && g_guardadas[i].imagem == (int)achada->imagem) {
            vaga = -1;
            g_guardadas[i].usadaEm = ++g_relogio;
            imagem.textura = g_guardadas[i].textura;
            break;
        }
        // a vaga para uma textura nova: uma vazia, ou a que foi usada há mais tempo
        if (!g_guardadas[i].textura) {
            if (g_guardadas[vaga].textura) {
                vaga = i;
            }
        } else if (g_guardadas[vaga].textura && g_guardadas[i].usadaEm < g_guardadas[vaga].usadaEm) {
            vaga = i;
        }
    }
    if (vaga >= 0) {
        IDirect3DTexture9* nova = Criar(dispositivo, e);
        if (!nova) {
            return false;
        }
        if (g_guardadas[vaga].textura) {
            g_guardadas[vaga].textura->Release();
        }
        g_guardadas[vaga].textura = nova;
        g_guardadas[vaga].imagem = (int)achada->imagem;
        g_guardadas[vaga].usadaEm = ++g_relogio;
        imagem.textura = nova;
    }
    imagem.largura = e.largura;
    imagem.altura = e.altura;
    return true;
}
