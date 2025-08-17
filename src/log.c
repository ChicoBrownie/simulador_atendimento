#include <stdlib.h>
#include "log.h"

// Cria log de atendimento
LogAtendimento* criar_log(int id_cliente, int id_guiche, long tempo_espera, long tempo_atendimento, int tipo_fila) {
    LogAtendimento* log = (LogAtendimento*)malloc(sizeof(LogAtendimento));
    log->id_cliente = id_cliente;
    log->id_guiche = id_guiche;
    log->tempo_espera = tempo_espera;
    log->tempo_atendimento = tempo_atendimento;
    log->tipo_fila = tipo_fila;
    log->proximo = NULL;
    return log;
}