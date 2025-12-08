#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fila.h"

#define CAPACIDADE_MAX 5

// ========== GRAFO DE GRUPOS (MATRIZ DE ADJACÊNCIA) ==========

#define MAX_PESSOAS 200

char g_nomes[MAX_PESSOAS][60];   // nome de cada pessoa (vértice)
int  g_adj[MAX_PESSOAS][MAX_PESSOAS]; // arestas (amizades)
int  g_total = 0;                // quantidade de pessoas no grafo

void init_grafo() {
    g_total = 0;
    memset(g_adj, 0, sizeof(g_adj));
}

int id_por_nome(const char* nome) {
    for (int i = 0; i < g_total; i++)
        if (strcmp(g_nomes[i], nome) == 0) return i;
    return -1;
}

int add_pessoa_grafo(const char* nome) {
    int id = id_por_nome(nome);
    if (id != -1) return id;
    if (g_total >= MAX_PESSOAS) return -1;
    strcpy(g_nomes[g_total], nome);
    return g_total++;
}

void add_aresta_ids(int a, int b) {
    if (a < 0 || b < 0 || a >= g_total || b >= g_total || a == b) return;
    g_adj[a][b] = g_adj[b][a] = 1;
}

void ver_grupo_pessoa() {
    char nome[60];
    printf("Nome da pessoa: ");
    fgets(nome, sizeof(nome), stdin);
    nome[strcspn(nome, "\n")] = '\0';

    int id = id_por_nome(nome);
    if (id == -1) {
        printf("Pessoa não encontrada no grafo.\n");
        return;
    }

    int vis[MAX_PESSOAS] = {0}, fila[MAX_PESSOAS];
    int ini = 0, fim = 0;

    vis[id] = 1;
    fila[fim++] = id;

    printf("\nGrupo de %s:\n", nome);
    while (ini < fim) {
        int v = fila[ini++];
        printf("- %s\n", g_nomes[v]);
        for (int j = 0; j < g_total; j++) {
            if (g_adj[v][j] && !vis[j]) {
                vis[j] = 1;
                fila[fim++] = j;
            }
        }
    }
}

int ha_caminho(int a, int b) {
    if (a == b) return 1;
    int vis[MAX_PESSOAS] = {0}, fila[MAX_PESSOAS];
    int ini = 0, fim = 0;
    vis[a] = 1;
    fila[fim++] = a;

    while (ini < fim) {
        int v = fila[ini++];
        for (int j = 0; j < g_total; j++) {
            if (g_adj[v][j] && !vis[j]) {
                if (j == b) return 1;
                vis[j] = 1;
                fila[fim++] = j;
            }
        }
    }
    return 0;
}

void ver_mesmo_grupo() {
    char n1[60], n2[60];
    printf("Nome da primeira pessoa: ");
    fgets(n1, sizeof(n1), stdin);
    n1[strcspn(n1, "\n")] = '\0';
    printf("Nome da segunda pessoa: ");
    fgets(n2, sizeof(n2), stdin);
    n2[strcspn(n2, "\n")] = '\0';

    int id1 = id_por_nome(n1);
    int id2 = id_por_nome(n2);

    if (id1 == -1 || id2 == -1) {
        printf("Uma ou ambas não estão no grafo.\n");
        return;
    }

    if (ha_caminho(id1, id2))
        printf("%s e %s são do MESMO grupo.\n", n1, n2);
    else
        printf("%s e %s NÃO são do mesmo grupo.\n", n1, n2);
}

// ========== SISTEMA DO SHOW (FILAS) ==========

typedef struct {
    FilaPrioridade* pista;
    FilaPrioridade* premium;
    FilaPrioridade* camarote;
    FilaPrioridade* espera;
    FilaPrioridade* atendidos;
    int total_dentro;
    int contador_escalonamento;
} SistemaShow;

void inicializar_sistema(SistemaShow* s) {
    s->pista = criar_fila();
    s->premium = criar_fila();
    s->camarote = criar_fila();
    s->espera = criar_fila();
    s->atendidos = criar_fila();
    s->total_dentro = 0;
    s->contador_escalonamento = 0;
}

void destruir_sistema(SistemaShow* s) {
    destruir_fila(s->pista);
    destruir_fila(s->premium);
    destruir_fila(s->camarote);
    destruir_fila(s->espera);
    destruir_fila(s->atendidos);
}

// consulta no histórico (melhoria 2)
void consultar_historico(SistemaShow* s) {
    char nome[60];
    printf("Nome para consultar no histórico: ");
    fgets(nome, sizeof(nome), stdin);
    nome[strcspn(nome, "\n")] = '\0';
    consultar(s->atendidos, nome);
}

void adicionar_fa(SistemaShow* s) {
    char nome[60];
    int setor, prioridade = 1;

    printf("\nNome do fã: ");
    fgets(nome, sizeof(nome), stdin);
    nome[strcspn(nome, "\n")] = '\0';

    printf("Setor: 1=Pista, 2=Premium, 3=Camarote: ");
    scanf("%d", &setor);
    getchar();

    switch (setor) {
        case 1: prioridade = 1; break;
        case 2: prioridade = 5; break;
        case 3: prioridade = 10; break;
        default: printf("Setor inválido.\n"); return;
    }

    int total_fila = tamanho_fila(s->pista) + tamanho_fila(s->premium) + tamanho_fila(s->camarote);

    if (s->total_dentro + total_fila >= CAPACIDADE_MAX) {
        inserir(s->espera, nome, prioridade);
        printf("Capacidade atingida! Fã movido para lista de espera.\n");
    } else {
        if (setor == 1) inserir(s->pista, nome, prioridade);
        else if (setor == 2) inserir(s->premium, nome, prioridade);
        else inserir(s->camarote, nome, prioridade);
    }

    // integração simples com grafo: cadastra vértice + opção de grupo
    int id = add_pessoa_grafo(nome);
    if (id != -1) {
        char resp;
        printf("Está em grupo com alguém já cadastrado? (s/n): ");
        scanf(" %c", &resp);
        getchar();
        if (resp == 's' || resp == 'S') {
            char amigo[60];
            printf("Nome de alguém do grupo: ");
            fgets(amigo, sizeof(amigo), stdin);
            amigo[strcspn(amigo, "\n")] = '\0';
            int id2 = id_por_nome(amigo);
            if (id2 == -1)
                printf("Essa pessoa ainda não foi cadastrada.\n");
            else {
                add_aresta_ids(id, id2);
                printf("Ligação de grupo registrada.\n");
            }
        }
    }
}

void chamar_proximo(SistemaShow* s) {
    if (s->total_dentro >= CAPACIDADE_MAX) {
        printf("Capacidade máxima já atingida.\n");
        return;
    }

    NoFila* chamado = NULL;

    if (s->contador_escalonamento < 2 && s->premium->inicio != NULL) {
        chamado = remover(s->premium);
        s->contador_escalonamento++;
    } else if (s->pista->inicio != NULL) {
        chamado = remover(s->pista);
        s->contador_escalonamento = 0;
    } else if (s->camarote->inicio != NULL) {
        chamado = remover(s->camarote);
    } else {
        printf("Nenhum fã na fila.\n");
        return;
    }

    if (chamado) {
        printf("Chamando: %s (prioridade %d)\n", chamado->nome, chamado->prioridade);
        inserir(s->atendidos, chamado->nome, chamado->prioridade);
        s->total_dentro++;
        free(chamado);
    }

    if (s->espera->inicio != NULL && s->total_dentro < CAPACIDADE_MAX) {
        NoFila* da_espera = remover(s->espera);
        printf("Liberando da lista de espera: %s\n", da_espera->nome);
        inserir(s->pista, da_espera->nome, da_espera->prioridade);
        free(da_espera);
    }
}

void listar_tudo(SistemaShow* s) {
    imprimir(s->camarote, "Fila Camarote");
    imprimir(s->premium,  "Fila Premium");
    imprimir(s->pista,    "Fila Pista");
    imprimir(s->espera,   "Lista de Espera");
    printf("\nTotal dentro do show: %d / %d\n", s->total_dentro, CAPACIDADE_MAX);
}

void listar_atendidos(SistemaShow* s) {
    imprimir(s->atendidos, "Histórico de Atendidos");
}

int main() {
    SistemaShow s;
    inicializar_sistema(&s);
    init_grafo();

    int op;

    do {
        printf("\n====== SISTEMA DE FILA - SHOW KATY PERRY ======\n");
        printf("1 - Adicionar fã à fila\n");
        printf("2 - Chamar próximo fã\n");
        printf("3 - Listar todas as filas\n");
        printf("4 - Consultar fã nas filas\n");
        printf("5 - Ver histórico de atendidos\n");
        printf("6 - Consultar fã no histórico\n");
        printf("7 - Ver grupo de uma pessoa (BFS)\n");
        printf("8 - Ver se duas pessoas são do mesmo grupo\n");
        printf("0 - Sair\n");
        printf("Opção: ");
        scanf("%d", &op);
        getchar();

        switch (op) {
            case 1:
                adicionar_fa(&s);
                break;
            case 2:
                chamar_proximo(&s);
                break;
            case 3:
                listar_tudo(&s);
                break;
            case 4: {
                char nome[60];
                printf("Nome: ");
                fgets(nome, sizeof(nome), stdin);
                nome[strcspn(nome, "\n")] = '\0';
                consultar(s.pista, nome);
                consultar(s.premium, nome);
                consultar(s.camarote, nome);
                break;
            }
            case 5:
                listar_atendidos(&s);
                break;
            case 6:
                consultar_historico(&s);
                break;
            case 7:
                ver_grupo_pessoa();
                break;
            case 8:
                ver_mesmo_grupo();
                break;
            case 0:
                printf("Encerrando...\n");
                break;
            default:
                printf("Opção inválida.\n");
        }

    } while (op != 0);

    destruir_sistema(&s);
    return 0;
}
