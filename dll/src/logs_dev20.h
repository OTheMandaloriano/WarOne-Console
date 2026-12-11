#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

// Captura somente leitura de GameClient\Game.log. O texto ocupa tamanho fixo
// para manter o armazenamento interno limitado a 512 linhas.
constexpr std::size_t TAMANHO_LINHA_LOG_JOGO = 2048;

enum class LogJogoNivel : int {
    Depuracao = 0,
    Informacao = 1,
    Aviso = 2,
    Erro = 3
};

struct LogJogoLinha {
    std::uint64_t sequencia;
    LogJogoNivel nivel;
    char texto[TAMANHO_LINHA_LOG_JOGO];
};

void LogsJogo_Iniciar();
// Chame na rotina de quadro. Faz I/O no máximo a cada 250 ms e limita cada
// chamada a bytes novos; não usa thread nem mantém handle aberto.
void LogsJogo_Atualizar();

// Copia as linhas em ordem cronológica com nível igual ou superior ao filtro.
// Retorna a sequência mais recente vista, mesmo quando o filtro remove linhas.
std::uint64_t LogsJogo_Copiar(LogJogoNivel nivelMinimo, std::vector<LogJogoLinha>& destino);
std::uint64_t LogsJogo_SequenciaAtual();
