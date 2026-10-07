// Tema do Console WarOne: as cores e as medidas num lugar só.
// As medidas estão na escala 1; quem usa multiplica pela escala da interface, uma vez só.
// Os nomes entre parênteses são os tokens de docs/SISTEMA-VISUAL e de design/propostas/proposta-v01.md.
#pragma once

#include "imgui.h"
#include "IconsFontAwesome6.h"

#define COR_HEX(hex) ImVec4((((hex) >> 16) & 0xFF) / 255.0f, (((hex) >> 8) & 0xFF) / 255.0f, ((hex) & 0xFF) / 255.0f, 1.0f)

namespace tema {

// Superfícies, da mais funda para a mais alta. Sem sombra: a elevação é clareza e borda.
static const ImVec4 FundoJanela = COR_HEX(0x13161B);            // bg.canvas
static const ImVec4 FundoAfundado = COR_HEX(0x0E1014);          // bg.sunken: a saída do console
static const ImVec4 FundoSuperficie = COR_HEX(0x1B1F26);        // bg.surface: título, abas, trilho, rodapé
static const ImVec4 FundoElevado = COR_HEX(0x232831);           // bg.raised: lista aberta, item selecionado
static const ImVec4 FundoCampo = COR_HEX(0x262B36);             // bg.control
static const ImVec4 FundoCampoVivo = COR_HEX(0x2E3441);
static const ImVec4 FundoCampoAtivo = COR_HEX(0x343B49);
static const ImVec4 FundoBotao = COR_HEX(0x303845);             // bg.button
static const ImVec4 FundoBotaoVivo = COR_HEX(0x3A4353);
static const ImVec4 FundoBotaoApertado = COR_HEX(0x465063);

static const ImVec4 Divisor = COR_HEX(0x2C323D);                // divider: linha decorativa
static const ImVec4 BordaDaJanela = COR_HEX(0x3D4554);
static const ImVec4 BordaDoCampo = COR_HEX(0x6A7488);           // border.control: 3,86:1 na janela

static const ImVec4 Texto = COR_HEX(0xE6EBF0);                  // text.primary: 15,1:1 na janela
static const ImVec4 TextoDeApoio = COR_HEX(0x9AA4B2);           // text.secondary: 7,19:1 na janela, 5,62:1 no campo
static const ImVec4 TextoDesligado = COR_HEX(0x6B7483);         // text.disabled
static const ImVec4 TextoDoConsole = COR_HEX(0xDBE0E6);

static const ImVec4 Destaque = COR_HEX(0xF59E24);               // accent
static const ImVec4 DestaqueVivo = COR_HEX(0xFFB54D);
static const ImVec4 DestaqueApertado = COR_HEX(0xD98A1C);
static const ImVec4 TextoNoDestaque = COR_HEX(0x17120A);        // text.onAccent: 8,69:1 no âmbar

static const ImVec4 Erro = COR_HEX(0xFA736B);                   // status.error
static const ImVec4 TextoNoErro = COR_HEX(0x1A0B0A);
static const ImVec4 Aviso = COR_HEX(0xFAD466);                  // status.warning
static const ImVec4 Feito = COR_HEX(0x85E08F);                  // status.success
static const ImVec4 Servidor = COR_HEX(0x8CD1FA);               // status.server
static const ImVec4 Foco = COR_HEX(0xFFD08A);                   // focus.ring

// Medidas, na escala 1.
static const float LarguraDoTrilho = 238.0f;        // a lista de grupos da aba Painel
static const float LarguraDoTrilhoCompacto = 54.0f; // a mesma lista só com os ícones, na janela estreita
static const float LarguraDoRotulo = 238.0f;        // a coluna do rótulo de cada linha de controle
static const float AlturaDoRodape = 34.0f;
static const float AlturaDoTitulo = 38.0f;       // a faixa com a marca, a versão, o idioma e o botão de fechar
static const float AlturaDaFaixaDeAbas = 40.0f;
static const float AlturaDoItemDoTrilho = 33.0f;
static const float LarguraMinimaDaAcao = 220.0f;    // cada botão da grade de ações

}   // namespace tema
