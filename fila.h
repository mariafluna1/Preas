#ifndef FILA_PRIORIDADE_KATY_H   
#define FILA_PRIORIDADE_KATY_H


typedef struct NoFila {
    char nome[60];          // Nome do fã
    int prioridade;         // Prioridade do fã
    struct NoFila* prox;    // Próximo nó da fila
} NoFila;

// Estrutura prioridade
typedef struct {
    NoFila* inicio;         // Início da fila
    int tamanho;            // Quantidade na fila
} FilaPrioridade;

// Cria uma fila vazia
FilaPrioridade* criar_fila();

// Insere fã 
void inserir(FilaPrioridade* f, const char nome[], int prioridade);

// Remove fã mais prioritário
NoFila* remover(FilaPrioridade* f);

// Imprime todos na fila
void imprimir(FilaPrioridade* f, const char* titulo);

// Procura fã pelo nome
void consultar(FilaPrioridade* f, const char* nome);


void destruir_fila(FilaPrioridade* f);

int tamanho_fila(FilaPrioridade* f);

#endif
