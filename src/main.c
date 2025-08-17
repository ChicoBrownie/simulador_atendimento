#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "cliente.h"
#include "fila.h"
#include "guiche.h"
#include "pilha.h"
#include "log.h"
#include "utils.h"

// Inicializa sistema
void initializer_sistema(Fila* fila_normal, Fila* fila_prioritaria, NoGuiche** guiches, Pilha* pilha_log) {
    inicializar_fila(fila_normal);
    inicializar_fila(fila_prioritaria);
    *guiches = inicializar_guiches(3);
    inicializar_pilha(pilha_log);
    srand(time(NULL));
}

// Simula chegada de cliente
void simular_chegada_cliente(Fila* fila_normal, Fila* fila_prioritaria, int* contador_clientes) {
    int tipo;
    printf("Tipo de fila (0-Normal, 1-Prioritária): ");
    scanf("%d", &tipo);
    if (tipo != 0 && tipo != 1) {
        printf("Tipo inválido!\n");
        return;
    }
    Cliente* c = criar_cliente(tipo, contador_clientes);
    if (tipo == 1)
        enfileirar(fila_prioritaria, c);
    else
        enfileirar(fila_normal, c);
    printf("Cliente %d inserido na fila %s.\n", c->id, tipo ? "prioritária" : "normal");
}

// Simula atendimento (aloca cliente em guichê)
void simular_atendimento(Fila* fila_normal, Fila* fila_prioritaria, NoGuiche* guiches, NoGuiche** atual_guiche) {
    Cliente* c = desenfileirar(fila_prioritaria);
    int tipo = 1;
    if (!c) {
        c = desenfileirar(fila_normal);
        tipo = 0;
    }
    if (!c) {
        printf("Nenhum cliente aguardando.\n");
        return;
    }
    NoGuiche* guiche = proximo_guiche_disponivel(atual_guiche, guiches);
    if (!guiche) {
        printf("Nenhum guichê disponível.\n");
        if (tipo == 1)
            enfileirar(fila_prioritaria, c);
        else
            enfileirar(fila_normal, c);
        return;
    }
    guiche->disponivel = 0;
    guiche->cliente_atual = c;
    c->timestamp_inicio_atendimento = time(NULL);
    printf("Cliente %d alocado no guichê %d.\n", c->id, guiche->id);
}

// listar clientes nas filas e nos guichês.
void listar_clientes_em_espera(Fila* fila_normal, Fila* fila_prioritaria) {
    int tipo;
    printf("Qual fila deseja listar? (0-Normal, 1-Prioritária): ");
    scanf("%d", &tipo);

    if (tipo == 1) {
        printf("\nClientes em espera (Prioritária):\n");
        Cliente* c = fila_prioritaria->inicio;
        if (!c) {
            printf("Nenhum cliente na fila prioritária.\n");
        }
        while (c) {
            printf("ID: %d | Nome: %s\n", c->id, c->nome);
            c = c->proximo;
        }
    } else if (tipo == 0) {
        printf("\nClientes em espera (Normal):\n");
        Cliente* c = fila_normal->inicio;
        if (!c) {
            printf("Nenhum cliente na fila normal.\n");
        }
        while (c) {
            printf("ID: %d | Nome: %s\n", c->id, c->nome);
            c = c->proximo;
        }
    } else {
        printf("Tipo de fila inválido!\n");
    }
}

// listar clientes nos guichês.
void listar_clientes_sendo_atendidos(NoGuiche* guiches) {
    printf("\nClientes sendo atendidos:\n");
    NoGuiche* g = guiches;
    do {
        if (g->cliente_atual)
            printf("Guichê %d | ID: %d | Nome: %s\n", g->id, g->cliente_atual->id, g->cliente_atual->nome);
        g = g->proximo;
    } while (g != guiches);
}

// Finaliza atendimento (libera guichê)
void finalizar_atendimento(NoGuiche* guiches, Pilha* pilha_log) {
    int id;
    printf("ID do guichê para finalizar: ");
    scanf("%d", &id);
    NoGuiche* g = buscar_guiche_por_id(guiches, id);
    if (!g) {
        printf("Guichê não encontrado.\n");
        return;
    }
    if (g->disponivel || !g->cliente_atual) {
        printf("Guichê %d já está livre.\n", id);
        return;
    }
    Cliente* c = g->cliente_atual;
    c->timestamp_fim_atendimento = time(NULL);
    long tempo_espera = c->timestamp_inicio_atendimento - c->timestamp_chegada;
    long tempo_atendimento = c->timestamp_fim_atendimento - c->timestamp_inicio_atendimento;

    int tempo_simulado = 5 + rand() % 11;
    printf("Simulando atendimento por %d segundos...\n", tempo_simulado);
    sleep(tempo_simulado);

    LogAtendimento* log = criar_log(c->id, g->id, tempo_espera, tempo_atendimento + tempo_simulado, c->tipo_fila);
    empilhar(pilha_log, log);

    printf("Atendimento finalizado: Cliente %d, Guichê %d, Espera %lds, Atendimento %lds\n",
           c->id, g->id, tempo_espera, tempo_atendimento + tempo_simulado);

    salvar_log_em_arquivo(log, c->nome);
    free(c);
    g->cliente_atual = NULL;
    g->disponivel = 1;
}

// Para salvar logs de atendimento em arquivo.txt.
void salvar_log_em_arquivo(LogAtendimento* log, const char* nome_cliente) {
    FILE* f = fopen("atendimentos.txt", "a");
    if (f) {
        fprintf(f, "ID: %d | Nome: %s | Guichê: %d | Espera: %ld | Atendimento: %ld | Fila: %s\n",
            log->id_cliente, nome_cliente, log->id_guiche, log->tempo_espera, log->tempo_atendimento,
            log->tipo_fila ? "Prioritária" : "Normal");
        fclose(f);
    }
}

// Desfaz última chamada (desempilha log e recoloca cliente)
void desfazer_ultima_chamada(Pilha* pilha_log, Fila* fila_normal, Fila* fila_prioritaria, int* contador_clientes) {
    LogAtendimento* log = desempilhar(pilha_log);
    if (!log) {
        printf("Nenhum atendimento para desfazer.\n");
        return;
    }
    Cliente* c = (Cliente*)malloc(sizeof(Cliente));
    c->id = log->id_cliente;
    c->timestamp_chegada = time(NULL) - log->tempo_espera - log->tempo_atendimento;
    c->tipo_fila = log->tipo_fila;
    c->timestamp_inicio_atendimento = 0;
    c->timestamp_fim_atendimento = 0;
    c->proximo = NULL;
    if (c->tipo_fila == 1)
        enfileirar(fila_prioritaria, c);
    else
        enfileirar(fila_normal, c);
    printf("Desfeito atendimento do cliente %d, recolocado na fila %s.\n",
           c->id, c->tipo_fila ? "prioritária" : "normal");
    free(log);
}



// Menu interativo
void menu(Fila* fila_normal, Fila* fila_prioritaria, NoGuiche* guiches, Pilha* pilha_log, int* contador_clientes) {
    int opcao;
    NoGuiche* atual_guiche = NULL;
  // ...dentro da função menu...
    do {
        printf("\n=== Simulador de Atendimento ===\n");
        printf("1. Inserir cliente\n");
        printf("2. Atender cliente\n");
        printf("3. Finalizar atendimento\n");
        printf("4. Desfazer última chamada\n");
        printf("5. Buscar cliente por ID\n");
        printf("6. Relatório de tempos\n");
        printf("7. Listar clientes em espera\n");
        printf("8. Listar clientes sendo atendidos\n");
        printf("9. Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        switch (opcao) {
            case 1: simular_chegada_cliente(fila_normal, fila_prioritaria, contador_clientes); break;
            case 2: simular_atendimento(fila_normal, fila_prioritaria, guiches, &atual_guiche); break;
            case 3: finalizar_atendimento(guiches, pilha_log); break;
            case 4: desfazer_ultima_chamada(pilha_log, fila_normal, fila_prioritaria, contador_clientes); break;
            case 5: {
                int id;
                printf("ID do cliente: ");
                scanf("%d", &id);
                buscar_cliente_por_id(id, fila_normal, fila_prioritaria, guiches);
                break;
            }
            case 6: gerar_relatorio_tempos(pilha_log); break;
            case 7: listar_clientes_em_espera(fila_normal, fila_prioritaria); break;
            case 8: listar_clientes_sendo_atendidos(guiches); break;
            case 9: printf("Saindo...\n"); break;
            default: printf("Opção inválida!\n");
        }
    } while (opcao != 9);
}

int main() {
    Fila fila_normal, fila_prioritaria;
    NoGuiche* guiches = NULL;
    Pilha pilha_log;
    int contador_clientes = 1;

    initializer_sistema(&fila_normal, &fila_prioritaria, &guiches, &pilha_log);
    menu(&fila_normal, &fila_prioritaria, guiches, &pilha_log, &contador_clientes);

    liberar_fila(&fila_normal);
    liberar_fila(&fila_prioritaria);
    liberar_guiches(guiches);
    liberar_pilha(&pilha_log);
    return 0;
}