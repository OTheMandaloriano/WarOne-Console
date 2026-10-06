// Programa de teste do Console WarOne, para rodar FORA do jogo.
//
// Imita o que o jogo faz: carrega "d3d9.dll" pelo nome (o da própria pasta, que é o console), procura as funções
// pelo nome, cria um dispositivo em janela, lê o teclado pelo DirectInput antigo (DINPUT.dll, não exclusivo) e
// apresenta quadros. No meio do caminho reinicia o dispositivo com outro tamanho, como numa troca de resolução.
// Grava imagens do quadro pronto (com o console por cima) para conferência.
//
// O console é aberto pela variável de ambiente WARONE_CONSOLE_TESTE, que a DLL só olha quando ela existe:
// assim o teste não manda tecla nenhuma para a área de trabalho de quem está usando a máquina.
// Uso: hospedeiro.exe [quadros] [pasta das imagens]
#define WIN32_LEAN_AND_MEAN
#define DIRECTINPUT_VERSION 0x0700
#include <windows.h>
#include <d3d9.h>
#include <dinput.h>

#include <cstdio>
#include <cstdlib>
#include <string>

typedef IDirect3D9* (WINAPI* FnCreate9)(UINT);
typedef DWORD (WINAPI* FnPerfStatus)(void);
typedef int (WINAPI* FnPerfBegin)(D3DCOLOR, LPCWSTR);
typedef int (WINAPI* FnPerfEnd)(void);
typedef HRESULT (WINAPI* FnDirectInputCreateA)(HINSTANCE, DWORD, LPDIRECTINPUTA*, LPUNKNOWN);

static int g_falhas = 0;

static void Conferir(bool condicao, const char* rotulo) {
    printf("  [%s] %s\n", condicao ? "ok" : "FALHOU", rotulo);
    if (!condicao) {
        g_falhas++;
    }
}

static LRESULT CALLBACK Tratamento(HWND janela, UINT mensagem, WPARAM wParam, LPARAM lParam) {
    if (mensagem == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(janela, mensagem, wParam, lParam);
}

static bool GravarImagem(IDirect3DDevice9* dispositivo, const std::string& caminho) {
    IDirect3DSurface9* fundo = nullptr;
    if (FAILED(dispositivo->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &fundo))) {
        return false;
    }
    D3DSURFACE_DESC d;
    fundo->GetDesc(&d);
    IDirect3DSurface9* copia = nullptr;
    bool feito = false;
    if (SUCCEEDED(dispositivo->CreateOffscreenPlainSurface(d.Width, d.Height, d.Format, D3DPOOL_SYSTEMMEM, &copia, nullptr))) {
        D3DLOCKED_RECT trava;
        if (SUCCEEDED(dispositivo->GetRenderTargetData(fundo, copia)) && SUCCEEDED(copia->LockRect(&trava, nullptr, D3DLOCK_READONLY))) {
            BITMAPFILEHEADER arquivo = { 0 };
            BITMAPINFOHEADER info = { 0 };
            DWORD bytes = d.Width * d.Height * 4;
            arquivo.bfType = 0x4D42;
            arquivo.bfOffBits = sizeof(arquivo) + sizeof(info);
            arquivo.bfSize = arquivo.bfOffBits + bytes;
            info.biSize = sizeof(info);
            info.biWidth = (LONG)d.Width;
            info.biHeight = -(LONG)d.Height;        // de cima para baixo
            info.biPlanes = 1;
            info.biBitCount = 32;
            info.biCompression = BI_RGB;
            FILE* saida = nullptr;
            if (fopen_s(&saida, caminho.c_str(), "wb") == 0 && saida) {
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
    fundo->Release();
    return feito;
}

int main(int argc, char** argv) {
    int quadros = argc > 1 ? atoi(argv[1]) : 240;
    std::string pasta = argc > 2 ? argv[2] : ".";
    setvbuf(stdout, nullptr, _IONBF, 0);

    WNDCLASSA classe = { 0 };
    classe.lpfnWndProc = Tratamento;
    classe.hInstance = GetModuleHandleA(nullptr);
    classe.lpszClassName = "HospedeiroDoConsole";
    classe.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassA(&classe);
    RECT area = { 0, 0, 1280, 720 };
    AdjustWindowRect(&area, WS_OVERLAPPEDWINDOW, FALSE);
    HWND janela = CreateWindowA("HospedeiroDoConsole", "Teste do Console WarOne", WS_OVERLAPPEDWINDOW, 60, 40, area.right - area.left,
                                area.bottom - area.top, nullptr, nullptr, classe.hInstance, nullptr);
    ShowWindow(janela, SW_SHOWNOACTIVATE);

    printf("1. O d3d9.dll da pasta do programa\n");
    HMODULE d3d9 = LoadLibraryA("d3d9.dll");
    char caminho[MAX_PATH] = { 0 };
    if (d3d9) {
        GetModuleFileNameA(d3d9, caminho, MAX_PATH);
    }
    char propria[MAX_PATH] = { 0 };
    GetModuleFileNameA(nullptr, propria, MAX_PATH);
    std::string pastaPropria(propria);
    pastaPropria = pastaPropria.substr(0, pastaPropria.rfind('\\') + 1);
    Conferir(d3d9 != nullptr && std::string(caminho).find(pastaPropria) == 0, "carregado pelo nome, da pasta do programa (como o jogo faz)");
    FnCreate9 criar = d3d9 ? (FnCreate9)GetProcAddress(d3d9, "Direct3DCreate9") : nullptr;
    const char* nomes[] = { "D3DPERF_BeginEvent", "D3DPERF_EndEvent", "D3DPERF_SetMarker", "D3DPERF_SetRegion", "D3DPERF_QueryRepeatFrame",
                            "D3DPERF_SetOptions", "D3DPERF_GetStatus" };
    bool todos = criar != nullptr;
    for (int i = 0; i < 7; i++) {
        todos = todos && d3d9 && GetProcAddress(d3d9, nomes[i]) != nullptr;
    }
    Conferir(todos, "tem as 8 funções que o jogo procura pelo nome");
    if (!todos) {
        return 1;
    }
    FnPerfStatus status = (FnPerfStatus)GetProcAddress(d3d9, "D3DPERF_GetStatus");
    FnPerfBegin comeco = (FnPerfBegin)GetProcAddress(d3d9, "D3DPERF_BeginEvent");
    FnPerfEnd fim = (FnPerfEnd)GetProcAddress(d3d9, "D3DPERF_EndEvent");
    DWORD st = status();
    int nivel = comeco(0xFF00FF00, L"teste");
    int nivelFim = fim();
    Conferir(st == 0 && nivel >= -1 && nivelFim >= -1, "as funções repassadas respondem (sem ferramenta de medição ligada)");

    printf("2. Dispositivo e DirectInput\n");
    IDirect3D9* d3d = criar(D3D_SDK_VERSION);
    Conferir(d3d != nullptr, "Direct3DCreate9 devolveu o objeto");
    if (!d3d) {
        return 1;
    }
    D3DADAPTER_IDENTIFIER9 placa;
    Conferir(SUCCEEDED(d3d->GetAdapterIdentifier(0, 0, &placa)), "consulta à placa de vídeo passa pelo objeto acompanhado");
    D3DPRESENT_PARAMETERS pp = { 0 };
    pp.Windowed = TRUE;
    pp.SwapEffect = D3DSWAPEFFECT_COPY;         // o quadro continua no fundo depois de apresentado: dá para gravar a imagem
    pp.BackBufferFormat = D3DFMT_X8R8G8B8;
    pp.BackBufferWidth = 1280;
    pp.BackBufferHeight = 720;
    pp.hDeviceWindow = janela;
    pp.EnableAutoDepthStencil = TRUE;
    pp.AutoDepthStencilFormat = D3DFMT_D24S8;
    pp.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
    IDirect3DDevice9* dispositivo = nullptr;
    HRESULT hr = d3d->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, janela, D3DCREATE_HARDWARE_VERTEXPROCESSING, &pp, &dispositivo);
    if (FAILED(hr)) {
        hr = d3d->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, janela, D3DCREATE_SOFTWARE_VERTEXPROCESSING, &pp, &dispositivo);
    }
    Conferir(SUCCEEDED(hr) && dispositivo, "dispositivo criado");
    if (!dispositivo) {
        return 1;
    }

    HMODULE dinput = LoadLibraryA("DINPUT.dll");
    FnDirectInputCreateA criarDi = dinput ? (FnDirectInputCreateA)GetProcAddress(dinput, "DirectInputCreateA") : nullptr;
    LPDIRECTINPUTA di = nullptr;
    LPDIRECTINPUTDEVICEA teclado = nullptr, mouse = nullptr;
    bool entrada = criarDi && SUCCEEDED(criarDi(GetModuleHandleA(nullptr), DIRECTINPUT_VERSION, &di, nullptr)) && di;
    if (entrada) {
        entrada = SUCCEEDED(di->CreateDevice(GUID_SysKeyboard, &teclado, nullptr)) && SUCCEEDED(di->CreateDevice(GUID_SysMouse, &mouse, nullptr));
    }
    if (entrada) {
        DIPROPDWORD tamanho;
        tamanho.diph.dwSize = sizeof(DIPROPDWORD);
        tamanho.diph.dwHeaderSize = sizeof(DIPROPHEADER);
        tamanho.diph.dwObj = 0;
        tamanho.diph.dwHow = DIPH_DEVICE;
        tamanho.dwData = 64;
        teclado->SetDataFormat(&c_dfDIKeyboard);
        teclado->SetCooperativeLevel(janela, DISCL_NONEXCLUSIVE | DISCL_BACKGROUND);
        teclado->SetProperty(DIPROP_BUFFERSIZE, &tamanho.diph);
        teclado->Acquire();
        mouse->SetDataFormat(&c_dfDIMouse2);
        mouse->SetCooperativeLevel(janela, DISCL_NONEXCLUSIVE | DISCL_BACKGROUND);
        mouse->SetProperty(DIPROP_BUFFERSIZE, &tamanho.diph);
        mouse->Acquire();
    }
    Conferir(entrada, "teclado e mouse criados pelo DirectInputCreateA da DINPUT.dll");

    printf("3. Quadros\n");
    int apresentados = 0, falhasDePresent = 0, leituras = 0, falhasDeLeitura = 0;
    bool reiniciou = false, reinicioCerto = false;
    int imagens = 0;
    for (int quadro = 0; quadro < quadros; quadro++) {
        MSG mensagem;
        while (PeekMessageA(&mensagem, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&mensagem);
            DispatchMessageA(&mensagem);
        }
        if (teclado) {
            DIDEVICEOBJECTDATA dados[32];
            DWORD n = 32;
            HRESULT lido = teclado->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), dados, &n, 0);
            leituras++;
            falhasDeLeitura += FAILED(lido) ? 1 : 0;
            BYTE estado[256];
            teclado->GetDeviceState(sizeof(estado), estado);
            n = 32;
            mouse->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), dados, &n, 0);
        }
        // um fundo que muda, para se ver o console por cima de alguma coisa
        int tom = 40 + (quadro % 60);
        dispositivo->Clear(0, nullptr, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, D3DCOLOR_XRGB(tom / 2, tom, tom + 40), 1.0f, 0);
        dispositivo->BeginScene();
        // deixa estados "estranhos" ligados, como um jogo deixaria no fim do quadro
        dispositivo->SetRenderState(D3DRS_SRGBWRITEENABLE, TRUE);
        dispositivo->SetRenderState(D3DRS_COLORWRITEENABLE, 0x7);
        dispositivo->SetRenderState(D3DRS_ZENABLE, TRUE);
        dispositivo->SetSamplerState(0, D3DSAMP_SRGBTEXTURE, TRUE);
        dispositivo->EndScene();
        HRESULT apresentado = dispositivo->Present(nullptr, nullptr, nullptr, nullptr);
        apresentados++;
        falhasDePresent += FAILED(apresentado) ? 1 : 0;

        DWORD srgb = 0, cores = 0, z = 0;
        dispositivo->GetRenderState(D3DRS_SRGBWRITEENABLE, &srgb);
        dispositivo->GetRenderState(D3DRS_COLORWRITEENABLE, &cores);
        dispositivo->GetRenderState(D3DRS_ZENABLE, &z);
        if (quadro == 100) {
            Conferir(srgb == TRUE && cores == 0x7 && z == TRUE, "os estados do dispositivo voltam como estavam depois do desenho do console");
        }
        if (quadro == 110 || quadro == quadros - 5) {
            char nome[MAX_PATH];
            sprintf_s(nome, "%s\\quadro_%03d.bmp", pasta.c_str(), quadro);
            if (GravarImagem(dispositivo, nome)) {
                imagens++;
            }
        }
        if (quadro == 130 && !reiniciou) {
            reiniciou = true;
            pp.BackBufferWidth = 1600;
            pp.BackBufferHeight = 900;
            SetWindowPos(janela, nullptr, 0, 0, 1616, 939, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
            HRESULT reinicio = dispositivo->Reset(&pp);
            reinicioCerto = SUCCEEDED(reinicio);
            if (!reinicioCerto) {
                printf("       Reset devolveu 0x%08lx\n", (unsigned long)reinicio);
            }
        }
        Sleep(8);
    }
    Conferir(apresentados == quadros && falhasDePresent == 0, "todos os quadros foram apresentados sem erro");
    Conferir(leituras == quadros && falhasDeLeitura == 0, "a leitura do teclado pelo DirectInput continua funcionando");
    Conferir(reiniciou && reinicioCerto, "reinício do dispositivo com outra resolução (1600 x 900) deu certo com o console carregado");
    Conferir(imagens == 2, "imagens do quadro gravadas");

    if (teclado) { teclado->Unacquire(); teclado->Release(); }
    if (mouse) { mouse->Unacquire(); mouse->Release(); }
    if (di) { di->Release(); }
    ULONG restantes = dispositivo->Release();
    d3d->Release();
    printf("  [info] referências ao dispositivo ainda seguras pelo console no fim: %lu (são soltas quando o processo termina)\n", restantes);
    DestroyWindow(janela);
    printf("\nRESULTADO: %s\n", g_falhas ? "COM FALHAS" : "tudo certo");
    return g_falhas ? 1 : 0;
}
