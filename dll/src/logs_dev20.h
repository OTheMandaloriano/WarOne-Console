#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

// Captura GameClient\Game.log e a saída nativa de IConsole em um buffer limitado.
// Cada linha usa armazenamento fixo para não alocar memória no callback do jogo.
constexpr std::size_t TAMANHO_LINHA_LOG_JOGO = 2048;

enum class LogJogoNivel : int {
    Depuracao = 0,
    Informacao = 1,
    Aviso = 2,
    Erro = 3
};

enum class LogJogoOrigem : int {
    Arquivo,
    ConsoleNativo
};

struct LogJogoLinha {
    std::uint64_t sequencia;
    LogJogoNivel nivel;
    LogJogoOrigem origem;
    char texto[TAMANHO_LINHA_LOG_JOGO];
};

void LogsJogo_Iniciar();
// Chame na rotina de quadro. Faz I/O no máximo a cada 250 ms e limita cada
// chamada a bytes novos; não usa thread nem mantém handle aberto.
void LogsJogo_Atualizar();
// Entrada limitada de uma chamada IConsole::IOutputPrintSink; pode vir de outra thread.
void LogsJogo_AdicionarConsole(const char* texto);

// Copia as linhas em ordem cronológica com nível igual ou superior ao filtro.
// Retorna a sequência mais recente vista, mesmo quando o filtro remove linhas.
std::uint64_t LogsJogo_Copiar(LogJogoNivel nivelMinimo, std::vector<LogJogoLinha>& destino);
std::uint64_t LogsJogo_SequenciaAtual();
