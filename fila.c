#include <stdio.h>      
#include <stdlib.h>     
#include <string.h>     
#include "fila.h"       

// Cria um nó com nome e prioridade
static NoFila* criar_no(const char* nome, int prioridade) {
    NoFila* novo = (NoFila*)malloc(sizeof(NoFila)); // Aloca nó
    if (!novo) {                                   
        printf("Erro ao alocar memoria.\n");        
        exit(1);                                    
    }
    strcpy(novo->nome, nome);       //  nome
    novo->prioridade = prioridade;  // prioridade
    novo->prox = NULL;              // proximo começa NULL
    return novo;                    // Retorna novo nó
}

// Cria uma fila de prioridade 
FilaPrioridade* criar_fila() {
    FilaPrioridade* f = (FilaPrioridade*)malloc(sizeof(FilaPrioridade)); // aloca fila
    if (!f) {                                       
        printf("Erro ao criar fila.\n");            
        exit(1);                                   
    }
    f->inicio = NULL;                               // Fila vazia
    f->tamanho = 0;                                 
    return f;                                       // Retorna fila
}

// Insere na fila pela prioridade
void inserir(FilaPrioridade* f, const char nome[], int prioridade) {
    if (!f) return;                                

    NoFila* novo = criar_no(nome, prioridade);      // Cria novo nó
    NoFila** pp = &f->inicio;                       

    // Avança enquanto prioridade atual for maior que a proxima 
    while (*pp && (*pp)->prioridade >= prioridade)
        pp = &((*pp)->prox);                        // próximo ponteiro

    novo->prox = *pp;                               // aponta para nó atual
    *pp = novo;                                     // anterior aponta para novo
    f->tamanho++;                                   

    printf("Fã \"%s\" adicionado (prioridade %d).\n", nome, prioridade); 
}

// Remove e coloca o fã mais prioritário 
NoFila* remover(FilaPrioridade* f) {
    if (!f || !f->inicio) {                         
        printf("Fila vazia.\n");                    
        return NULL;                                
    }

    NoFila* removido = f->inicio;                   // Guarda primeiro nó
    f->inicio = removido->prox;                     // Início vira próximo
    f->tamanho--;                                   

    return removido;                                // Retorna nó removido
}

// Imprime toda a fila com um título
void imprimir(FilaPrioridade* f, const char* titulo) {
    if (!f || !f->inicio) {                         
        printf("\n%s está vazia.\n", titulo);       
        return;
    }

    printf("\n========== %s ==========\n", titulo); 
    NoFila* atual = f->inicio;                      
    int pos = 1;                                    

    while (atual) {                                 // Percorre a fila
        printf("%2d) %-20s | Prioridade: %d\n",
               pos++, atual->nome, atual->prioridade); // Imprime fã
        atual = atual->prox;                        // Vai para próximo
    }
    printf("Total: %d\n", f->tamanho);              // Total 
    printf("===================================\n");
}

// Procura fã pelo nome na fila
void consultar(FilaPrioridade* f, const char* nome) {
    if (!f || !f->inicio) {                        
        printf("Fila vazia.\n");
        return;
    }

    NoFila* atual = f->inicio;                      // Começa no início
    int pos = 1;                                    

    while (atual) {                                 // Percorre fila
        if (strcmp(atual->nome, nome) == 0) {       
            printf("Fã encontrado na posição %d (prioridade %d)\n",
                   pos, atual->prioridade);         // Mostra posição e prioridade
            return;                                 
        }
        atual = atual->prox;                        // Próximo nó
        pos++;                                      
    }

    printf("Fã \"%s\" não encontrado.\n", nome);    
}

// Libera  os nós 
void destruir_fila(FilaPrioridade* f) {
    if (!f) return;                                 

    NoFila* atual = f->inicio;                      // Começa no início
    while (atual) {                                 // Percorre todos os nós
        NoFila* prox = atual->prox;                 // Guarda próximo
        free(atual);                                // Libera atual
        atual = prox;                               // Vai para próximo
    }
    free(f);                                        // Libera estrutura da fila
}

// Retorna quantidade na fila
int tamanho_fila(FilaPrioridade* f) {
    return (f ? f->tamanho : 0);                   
}
