#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_HASH 10

// ----------------------------
// Estruturas de Dados
// ----------------------------

// Árvore Binária - Representa o mapa da mansão
typedef struct NoMapa {
    char nome[50];
    struct NoMapa *esquerda;
    struct NoMapa *direita;
} NoMapa;

// Árvore de Busca - Armazena as pistas
typedef struct NoPista {
    char nome[50];
    struct NoPista *esq;
    struct NoPista *dir;
} NoPista;

// Estrutura de item da tabela hash (pista → suspeito)
typedef struct ItemHash {
    char pista[50];
    char suspeito[50];
    struct ItemHash *prox;
} ItemHash;

// ----------------------------
// Funções Árvore Binária (Mapa da Mansão)
// ----------------------------

NoMapa* criarNoMapa(char *nome) {
    NoMapa* novo = (NoMapa*)malloc(sizeof(NoMapa));
    strcpy(novo->nome, nome);
    novo->esquerda = novo->direita = NULL;
    return novo;
}

NoMapa* adicionarComodo(NoMapa* raiz, char *nome, char *direcao) {
    if (raiz == NULL) return criarNoMapa(nome);

    if (strcmp(direcao, "E") == 0) {
        raiz->esquerda = criarNoMapa(nome);
    } else if (strcmp(direcao, "D") == 0) {
        raiz->direita = criarNoMapa(nome);
    }
    return raiz;
}

void mostrarMapa(NoMapa* raiz, int nivel) {
    if (raiz == NULL) return;
    mostrarMapa(raiz->direita, nivel + 1);
    for (int i = 0; i < nivel; i++) printf("   ");
    printf("%s\n", raiz->nome);
    mostrarMapa(raiz->esquerda, nivel + 1);
}

// ----------------------------
// Funções Árvore de Busca (Pistas)
// ----------------------------

NoPista* inserirPista(NoPista* raiz, char *nome) {
    if (raiz == NULL) {
        NoPista* novo = (NoPista*)malloc(sizeof(NoPista));
        strcpy(novo->nome, nome);
        novo->esq = novo->dir = NULL;
        return novo;
    }

    if (strcmp(nome, raiz->nome) < 0)
        raiz->esq = inserirPista(raiz->esq, nome);
    else if (strcmp(nome, raiz->nome) > 0)
        raiz->dir = inserirPista(raiz->dir, nome);

    return raiz;
}

void listarPistas(NoPista* raiz) {
    if (raiz != NULL) {
        listarPistas(raiz->esq);
        printf("- %s\n", raiz->nome);
        listarPistas(raiz->dir);
    }
}

NoPista* buscarPista(NoPista* raiz, char *nome) {
    if (raiz == NULL || strcmp(raiz->nome, nome) == 0)
        return raiz;
    if (strcmp(nome, raiz->nome) < 0)
        return buscarPista(raiz->esq, nome);
    else
        return buscarPista(raiz->dir, nome);
}

// ----------------------------
// Funções Tabela Hash (Pista → Suspeito)
// ----------------------------

int hash(char *pista) {
    int soma = 0;
    for (int i = 0; pista[i] != '\0'; i++)
        soma += pista[i];
    return soma % TAM_HASH;
}

void inserirHash(ItemHash* tabela[], char *pista, char *suspeito) {
    int indice = hash(pista);
    ItemHash* novo = (ItemHash*)malloc(sizeof(ItemHash));
    strcpy(novo->pista, pista);
    strcpy(novo->suspeito, suspeito);
    novo->prox = tabela[indice];
    tabela[indice] = novo;
}

char* buscarSuspeito(ItemHash* tabela[], char *pista) {
    int indice = hash(pista);
    ItemHash* atual = tabela[indice];
    while (atual != NULL) {
        if (strcmp(atual->pista, pista) == 0)
            return atual->suspeito;
        atual = atual->prox;
    }
    return NULL;
}

void mostrarTabelaHash(ItemHash* tabela[]) {
    printf("\n--- Relação Pista → Suspeito ---\n");
    for (int i = 0; i < TAM_HASH; i++) {
        ItemHash* atual = tabela[i];
        if (atual != NULL) {
            printf("[%d]: ", i);
            while (atual != NULL) {
                printf("(%s → %s) ", atual->pista, atual->suspeito);
                atual = atual->prox;
            }
            printf("\n");
        }
    }
}

// ----------------------------
// Função Principal
// ----------------------------

int main() {
    NoMapa* mapa = NULL;
    NoPista* pistas = NULL;
    ItemHash* tabela[TAM_HASH] = {NULL};
    int opcao;
    char nome[50], direcao[2], suspeito[50];

    mapa = criarNoMapa("Entrada Principal");

    do {
        printf("\n===== DETECTIVE QUEST =====\n");
        printf("1. Adicionar cômodo à mansão\n");
        printf("2. Mostrar mapa da mansão\n");
        printf("3. Inserir nova pista\n");
        printf("4. Listar pistas\n");
        printf("5. Relacionar pista a suspeito\n");
        printf("6. Buscar suspeito por pista\n");
        printf("7. Mostrar tabela hash\n");
        printf("0. Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        getchar(); // limpar buffer

        switch (opcao) {
            case 1:
                printf("Nome do novo cômodo: ");
                fgets(nome, 50, stdin); nome[strcspn(nome, "\n")] = 0;
                printf("Direção a partir da entrada (E/D): ");
                scanf("%s", direcao);
                mapa = adicionarComodo(mapa, nome, direcao);
                break;

            case 2:
                printf("\n--- MAPA DA MANSÃO ---\n");
                mostrarMapa(mapa, 0);
                break;

            case 3:
                printf("Nome da pista: ");
                fgets(nome, 50, stdin); nome[strcspn(nome, "\n")] = 0;
                pistas = inserirPista(pistas, nome);
                break;

            case 4:
                printf("\n--- LISTA DE PISTAS ---\n");
                listarPistas(pistas);
                break;

            case 5:
                printf("Pista: ");
                fgets(nome, 50, stdin); nome[strcspn(nome, "\n")] = 0;
                printf("Suspeito relacionado: ");
                fgets(suspeito, 50, stdin); suspeito[strcspn(suspeito, "\n")] = 0;
                inserirHash(tabela, nome, suspeito);
                break;

            case 6:
                printf("Digite o nome da pista: ");
                fgets(nome, 50, stdin); nome[strcspn(nome, "\n")] = 0;
                char* resultado = buscarSuspeito(tabela, nome);
                if (resultado)
                    printf("Suspeito encontrado: %s\n", resultado);
                else
                    printf("Nenhum suspeito encontrado para essa pista.\n");
                break;

            case 7:
                mostrarTabelaHash(tabela);
                break;

            case 0:
                printf("Encerrando o jogo...\n");
                break;

            default:
                printf("Opção inválida!\n");
        }
    } while (opcao != 0);

    return 0;
}
