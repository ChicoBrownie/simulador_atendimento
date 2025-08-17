#include <stdio.h>
#include <stdlib.h>
#include "utils.h"

// Busca cliente por ID nas filas e guichês
void buscar_cliente_por_id(int id, Fila* fila_normal, Fila* fila_prioritaria, NoGuiche* guiches) {
    Cliente* c = fila_prioritaria->inicio;
    while (c) {
        if (c->id == id) {
            printf("Cliente %d está na fila prioritária.\n", id);
            return;
        }
        c = c->proximo;
    }
    c = fila_normal->inicio;
    while (c) {
        if (c->id == id) {
            printf("Cliente %d está na fila normal.\n", id);
            return;
        }
        c = c->proximo;
    }
    NoGuiche* g = guiches;
    int achou = 0;
    do {
        if (g->cliente_atual && g->cliente_atual->id == id) {
            printf("Cliente %d está sendo atendido no guichê %d.\n", id, g->id);
            achou = 1;
            break;
        }
        g = g->proximo;
    } while (g != guiches);
    if (!achou)
        printf("Cliente %d não encontrado.\n", id);
}

// Relatório de tempos (ordena logs por tempo de espera decrescente)
void gerar_relatorio_tempos(Pilha* pilha_log) {
    int n = 0;
    LogAtendimento* l = pilha_log->topo;
    while (l) {
        n++;
        l = l->proximo;
    }
    if (n == 0) {
        printf("Nenhum atendimento realizado.\n");
        return;
    }
    LogAtendimento** logs = (LogAtendimento**)malloc(n * sizeof(LogAtendimento*));
    l = pilha_log->topo;
    for (int i = 0; i < n; i++) {
        logs[i] = l;
        l = l->proximo;
    }
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (logs[i]->tempo_espera < logs[j]->tempo_espera) {
                LogAtendimento* tmp = logs[i];
                logs[i] = logs[j];
                logs[j] = tmp;
            }
        }
    }
    printf("Relatório de atendimentos (ordenado por tempo de espera):\n");
    printf("ID Cliente | ID Guichê | Espera (s) | Atendimento (s) | Fila\n");
    for (int i = 0; i < n; i++) {
        printf("%10d | %9d | %10ld | %15ld | %s\n",
               logs[i]->id_cliente, logs[i]->id_guiche,
               logs[i]->tempo_espera, logs[i]->tempo_atendimento,
               logs[i]->tipo_fila ? "Prioritária" : "Normal");
    }
    free(logs);
}