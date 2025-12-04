#include <stdio.h>     
#include <stdlib.h>    
#include <string.h>    
#include "fila.h"      

// capacidade máxima 
#define CAPACIDADE_MAX 5


typedef struct {
    FilaPrioridade* pista;       // Fila de  Pista
    FilaPrioridade* premium;     // Fila de  Premium
    FilaPrioridade* camarote;    // Fila de  Camarote
    FilaPrioridade* espera;      // Fila de espera 
    FilaPrioridade* atendidos;   // Histórico de quem já entrou
    int total_dentro;            // Quantidade de pessoas no show
    int contador_escalonamento;  // Controla a regra de atendimento
} SistemaShow;

void inicializar_sistema(SistemaShow* s) {
    s->pista = criar_fila();        // Cria fila de Pista
    s->premium = criar_fila();      // Cria fila de Premium
    s->camarote = criar_fila();     // Cria fila de Camarote
    s->espera = criar_fila();       // Cria fila de Espera
    s->atendidos = criar_fila();    // Cria fila de Histórico 
    s->total_dentro = 0;            // Começa com 0 pessoas 
    s->contador_escalonamento = 0;  
}

// Liberantodas as filas
void destruir_sistema(SistemaShow* s) {
    destruir_fila(s->pista);       
    destruir_fila(s->premium);      
    destruir_fila(s->camarote);     
    destruir_fila(s->espera);       
    destruir_fila(s->atendidos);   
}

// Add fã em alguma fila 
void adicionar_fa(SistemaShow* s) {
    char nome[60];  // Buffer para o nome do fã
    int setor, prioridade = 1;  // setor e prioridade 

    // Lê o nome do fã 
    printf("\nNome do fã: ");
    fgets(nome, sizeof(nome), stdin); 
    nome[strcspn(nome, "\n")] = '\0';   

    // Pergunta o setor
    printf("Setor: 1=Pista, 2=Premium, 3=Camarote: ");
    scanf("%d", &setor);    
    getchar();              

    // Define a prioridade de acordo com o setor
    switch (setor) {
        case 1: prioridade = 1;  break;   
        case 2: prioridade = 5;  break;   
        case 3: prioridade = 10; break;   
        default:
            printf("Setor inválido.\n");  
            return;                       // Sai da função se digitar errado
    }

    // Calcula quantas pessoas ainda estão nas filas
    int total_fila = tamanho_fila(s->pista) + tamanho_fila(s->premium) + tamanho_fila(s->camarote);

    // Verifica se ta cheio a fila
    if (s->total_dentro + total_fila >= CAPACIDADE_MAX) {
        // Se tiver cheio, o fã vai para a fila de espera
        inserir(s->espera, nome, prioridade);
        printf("Capacidade atingida! Fã movido para lista de espera.\n");
        return; // Sai sem colocar nas filas principais
    }

    // insere o fã na fila
    if (setor == 1) inserir(s->pista, nome, prioridade);
    else if (setor == 2) inserir(s->premium, nome, prioridade);
    else inserir(s->camarote, nome, prioridade);
}

// Chama o próximo fã 
void chamar_proximo(SistemaShow* s) {

    if (s->total_dentro >= CAPACIDADE_MAX) {
        printf("Capacidade máxima já atingida.\n");
        return;
    }

    NoFila* chamado = NULL;   // Ponteiro para o nó que será chamado

    
    if (s->contador_escalonamento < 2 && s->premium->inicio != NULL) {
        chamado = remover(s->premium);   // Remove um do Premium
        s->contador_escalonamento++;     // contador do premium
    } else if (s->pista->inicio != NULL) {
        // Se já chamou premium, chama da Pista
        chamado = remover(s->pista);     // Remove um  Pista
        s->contador_escalonamento = 0;   // Zera o contador 
    } else if (s->camarote->inicio != NULL) {
        
        chamado = remover(s->camarote);  // Remove um  Camarote
    } else {

        printf("Nenhum fã na fila.\n");
        return;
    }

    
    if (chamado) {
        // Mostra quem está entrando
        printf("Chamando: %s (prioridade %d)\n", chamado->nome, chamado->prioridade);
        // Adiciona histórico
        inserir(s->atendidos, chamado->nome, chamado->prioridade);
        // Atualiza o total de pessoas 
        s->total_dentro++;
        free(chamado);
    }

    // Ve se cabe gente dentro ou se tem espera
    if (s->espera->inicio != NULL && s->total_dentro < CAPACIDADE_MAX) {
        // Remove um fã da lista de espera
        NoFila* da_espera = remover(s->espera);

        printf("Liberando da lista de espera: %s\n", da_espera->nome);
        // Coloca na pista
        inserir(s->pista, da_espera->nome, da_espera->prioridade);
        // Libera a memória do nó removido da espera
        free(da_espera);
    }
}

// Mostra todas as filas atuais
void listar_tudo(SistemaShow* s) {
    imprimir(s->camarote, "Fila Camarote"); 
    imprimir(s->premium,  "Fila Premium");   
    imprimir(s->pista,    "Fila Pista");      
    imprimir(s->espera,   "Lista de Espera"); 
    // Mostra quantos já entraram comparado à capacidade máxima
    printf("\nTotal dentro do show: %d / %d\n", s->total_dentro, CAPACIDADE_MAX);
}

// Mostra a fila de atendidos 
void listar_atendidos(SistemaShow* s) {
    imprimir(s->atendidos, "Histórico de Atendidos");    // Imprime o histórico
}

// Função principal
int main() {
    SistemaShow s;                 // Cria uma variável do tipo SistemaShow
    inicializar_sistema(&s);       // Inicializa todas as filas e contadores
    int op;                        // Variável para guardar a opção do menu

    // Loop principal do menu
    do {
        // Imprime o menu de opções
        printf("\n====== SISTEMA DE FILA - SHOW KATY PERRY ======\n");
        printf("1 - Adicionar fã à fila\n");
        printf("2 - Chamar próximo fã\n");
        printf("3 - Listar todas as filas\n");
        printf("4 - Consultar fã\n");
        printf("5 - Ver histórico de atendidos\n");
        printf("0 - Sair\n");
        printf("Opção: ");
        // Lê a opção digitada
        scanf("%d", &op);
        getchar(); // Consome o '\n' que sobrou no buffer

        // Decide o que fazer com base na opção escolhida
        switch (op) {
            case 1:
                // Adiciona novo fã em alguma fila
                adicionar_fa(&s);
                break;
            case 2:
                // Chama o próximo fã (respeitando escalonamento)
                chamar_proximo(&s);
                break;
            case 3:
                // Lista todas as filas
                listar_tudo(&s);
                break;
            case 4: {
                // Bloco separado para declarar variável nome
                char nome[60];
                printf("Nome: ");
                // Lê o nome a ser consultado
                fgets(nome, sizeof(nome), stdin);
                nome[strcspn(nome, "\n")] = '\0';  // Remove '\n'

                // Consulta o fã em cada uma das filas principais
                consultar(s.pista, nome);
                consultar(s.premium, nome);
                consultar(s.camarote, nome);
                break;
            }
            case 5:
                // Lista o histórico de atendidos
                listar_atendidos(&s);
                break;
            case 0:
                // Sai do programa
                printf("Encerrando...\n");
                break;
            default:
                // Caso o usuário digite opção inválida
                printf("Opção inválida.\n");
        }

    } while (op != 0);   // Repete até o usuário escolher 0

    // Libera toda a memória utilizada pelo sistema
    destruir_sistema(&s);
    return 0;   // Fim do programa
}
