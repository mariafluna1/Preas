#include <stdio.h>      // printf, etc.
#include <stdlib.h>     // malloc, free, exit
#include <string.h>     // strcpy

// Nó da fila simples (sem prioridade, só ordem de chegada)
typedef struct NoSimples {
    char nome[60];               // Nome do fã
    int tipoIngresso;            // Tipo: 1 = Comum, 2 = Premium, 3 = VIP
    struct NoSimples* prox;      // Ponteiro para o próximo nó
} NoSimples;

// Estrutura da fila simples com ponteiros para início e fim
typedef struct {
    NoSimples* inicio;           // Primeiro elemento da fila
    NoSimples* fim;              // Último elemento da fila
} Fila;

// Converte o tipo do ingresso (número) para um texto legível
const char* tipo_para_texto(int tipo) {
    switch (tipo) {              // Verifica o valor de tipo
        case 3: return "VIP";        // Se for 3, retorna "VIP"
        case 2: return "Premium";    // Se for 2, retorna "Premium"
        case 1: return "Comum";      // Se for 1, retorna "Comum"
        default: return "Desconhecido"; // Qualquer outro valor é "Desconhecido"
    }
}

// Cria uma fila simples vazia
Fila* criar_fila_simples() {
    // Aloca memória para a estrutura Fila
    Fila* f = (Fila*)malloc(sizeof(Fila));
    if (f == NULL) { // Verifica se deu certo
        printf("Erro ao criar fila simples.\n");
        exit(1);     // Encerra o programa em caso de erro
    }
    // Inicialmente, fila vazia: inicio e fim são NULL
    f->inicio = NULL;
    f->fim = NULL;
    return f;        // Retorna a fila criada
}

// Insere fã no final da fila (FIFO)
void enfileirar(Fila* f, const char* nome, int tipoIngresso) {
    // Aloca memória para um novo nó
    NoSimples* novo = (NoSimples*)malloc(sizeof(NoSimples));
    if (novo == NULL) { // Se falhar
        printf("Erro ao alocar no.\n");
        exit(1);
    }

    // Copia o nome recebido 
    strcpy(novo->nome, nome);
    // Define o tipo de ingresso
    novo->tipoIngresso = tipoIngresso;
   
    novo->prox = NULL;

    // Se  NULL, fila vazia
    if (f->fim == NULL) {
        f->inicio = novo;    
        f->fim = novo;      
    } else {
        // Se não estiver vazia, liga o antigo ao novo nó
        f->fim->prox = novo;
        // Atualiza o fim da fila para ser o novo nó
        f->fim = novo;
    }
}

// Remove do início da fila
void desenfileirar(Fila* f) {
    // Se o início da fila é NULL, ela está vazia
    if (f->inicio == NULL) {
        printf("Fila simples vazia, nada para remover.\n");
        return; // Nada a remover
    }

    // Guarda o nó que será removido (o primeiro)
    NoSimples* removido = f->inicio;

    // Mostra na tela quem está sendo removido
    printf("Removendo fã: %s | Ingresso: %s (%d)\n",
           removido->nome,
           tipo_para_texto(removido->tipoIngresso),
           removido->tipoIngresso);

    // Atualiza o início da fila para o próximo elemento
    f->inicio = removido->prox;
    // Se depois da remoção a fila ficar vazia, fim também deve ser NULL
    if (f->inicio == NULL) {
        f->fim = NULL;
    }

    // Libera a memória do nó removido
    free(removido);
}

// Mostra todos os elementos da fila
void mostrar_fila(Fila* f) {
    // Começa pelo início da fila
    NoSimples* atual = f->inicio;
    // Se for NULL, fila está vazia
    if (atual == NULL) {
        printf("Fila simples vazia.\n");
        return;
    }

    printf("\nFila simples (ordem de chegada):\n");
    // Percorre atual ate não for NULL
    while (atual != NULL) {
        // Imprime os dados do fã atual
        printf("Fã: %-15s | Ingresso: %-7s (%d)\n",
               atual->nome,
               tipo_para_texto(atual->tipoIngresso),
               atual->tipoIngresso);
        // Avança para o próximo nó
        atual = atual->prox;
    }
    printf("\n");
}

// Exemplo de uso da fila simples
int main() {
    // Cria uma fila 
    Fila* f = criar_fila_simples();

    // Exemplo de fãs 
    enfileirar(f, "Ana",   3); 
    enfileirar(f, "Bruno", 1); 
    enfileirar(f, "Carla", 2); 
    enfileirar(f, "Diego", 1); 

    // Mostra a fila completa
    mostrar_fila(f);

    // Remove sempre o primeiro 
    desenfileirar(f);
    mostrar_fila(f);

    desenfileirar(f);
    mostrar_fila(f);


    return 0;   
}
