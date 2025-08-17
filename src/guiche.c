#include <stdlib.h>
#include "guiche.h"

// Inicializa lista circular de guichês
NoGuiche* inicializar_guiches(int n) {
    NoGuiche* primeiro = NULL;
    NoGuiche* anterior = NULL;
    for (int i = 1; i <= n; i++) {
        NoGuiche* novo = (NoGuiche*)malloc(sizeof(NoGuiche));
        novo->id = i;
        novo->disponivel = 1;
        novo->cliente_atual = NULL;
        if (!primeiro) primeiro = novo;
        novo->anterior = anterior;
        if (anterior) anterior->proximo = novo;
        anterior = novo;
    }
    primeiro->anterior = anterior;
    anterior->proximo = primeiro;
    return primeiro;
}

// Retorna próximo guichê disponível (rodízio)
NoGuiche* proximo_guiche_disponivel(NoGuiche** atual, NoGuiche* guiches) {
    if (!(*atual)) *atual = guiches;
    NoGuiche* inicio = *atual;
    do {
        if ((*atual)->disponivel) {
            NoGuiche* livre = *atual;
            *atual = (*atual)->proximo;
            return livre;
        }
        *atual = (*atual)->proximo;
    } while (*atual != inicio);
    return NULL;
}

// Busca guichê por ID
NoGuiche* buscar_guiche_por_id(NoGuiche* guiches, int id) {
    NoGuiche* g = guiches;
    do {
        if (g->id == id)
            return g;
        g = g->proximo;
    } while (g != guiches);
    return NULL;
}

// Libera memória dos guichês
void liberar_guiches(NoGuiche* guiches) {
    NoGuiche* g = guiches;
    if (!g) return;
    NoGuiche* inicio = g;
    do {
        if (g->cliente_atual)
            free(g->cliente_atual);
        NoGuiche* prox = g->proximo;
        free(g);
        g = prox;
    } while (g != inicio);
}