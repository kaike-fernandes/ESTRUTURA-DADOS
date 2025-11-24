#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPONENTES 20

// -------------------------------
// Structs
// -------------------------------
typedef struct {
    char nome[30];
    char tipo[20];
    int prioridade;
} Componente;

typedef struct {
    long comparacoes;    // nº de comparações realizadas pelo algoritmo
    double tempo;        // tempo em segundos
} ResultadoOrdenacao;

// -------------------------------
// Utilidades
// -------------------------------
static void lerLinha(char *dest, size_t tam) {
    if (!fgets(dest, (int)tam, stdin)) {
        // Em caso de erro de leitura, garante string vazia
        if (tam > 0) dest[0] = '\0';
        return;
    }
    // Remove \n do final, se existir
    size_t n = strlen(dest);
    if (n > 0 && dest[n-1] == '\n') dest[n-1] = '\0';
}

static void pausar() {
    printf("\nPressione ENTER para continuar...");
    fflush(stdout);
    char tmp[4];
    lerLinha(tmp, sizeof(tmp));
}

static void trocar(Componente *a, Componente *b) {
    Componente tmp = *a;
    *a = *b;
    *b = tmp;
}

// -------------------------------
// Exibição
// -------------------------------
void mostrarComponentes(Componente v[], int n) {
    printf("\n=== Componentes (%d) ===\n", n);
    printf("%-3s | %-28s | %-18s | %-10s\n", "#", "Nome", "Tipo", "Prioridade");
    printf("%-3s-+-%-28s-+-%-18s-+-%-10s\n", "---", "----------------------------", "------------------", "----------");
    for (int i = 0; i < n; i++) {
        printf("%3d | %-28s | %-18s | %10d\n", i+1, v[i].nome, v[i].tipo, v[i].prioridade);
    }
}

// -------------------------------
// Algoritmos de ordenação (com contagem de comparações)
// Assinatura padronizada: void sort(Componente v[], int n, long *comparacoes)
// -------------------------------

// 1) Bubble Sort por nome (string)
void bubbleSortNome(Componente v[], int n, long *comparacoes) {
    long comp = 0;
    int trocou;
    for (int i = 0; i < n - 1; i++) {
        trocou = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            comp++; // comparação de strings conta como 1 comparação lógico-algoritmica
            if (strcmp(v[j].nome, v[j+1].nome) > 0) {
                trocar(&v[j], &v[j+1]);
                trocou = 1;
            }
        }
        if (!trocou) break; // já está ordenado
    }
    if (comparacoes) *comparacoes = comp;
}

// 2) Insertion Sort por tipo (string)
void insertionSortTipo(Componente v[], int n, long *comparacoes) {
    long comp = 0;
    for (int i = 1; i < n; i++) {
        Componente chave = v[i];
        int j = i - 1;
        // No while, contamos cada comparação realizada (inclusive a que falha)
        while (j >= 0) {
            comp++; // compara v[j].tipo com chave.tipo
            if (strcmp(v[j].tipo, chave.tipo) > 0) {
                v[j+1] = v[j];
                j--;
            } else {
                break;
            }
        }
        v[j+1] = chave;
    }
    if (comparacoes) *comparacoes = comp;
}

// 3) Selection Sort por prioridade (int)
void selectionSortPrioridade(Componente v[], int n, long *comparacoes) {
    long comp = 0;
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            comp++; // comparação de inteiros
            if (v[j].prioridade < v[minIdx].prioridade) {
                minIdx = j;
            }
        }
        if (minIdx != i) trocar(&v[i], &v[minIdx]);
    }
    if (comparacoes) *comparacoes = comp;
}

// -------------------------------
// Busca Binária por nome (apenas após ordenar por nome)
// Retorna índice encontrado ou -1; também conta comparações
// -------------------------------
int buscaBinariaPorNome(Componente v[], int n, const char chave[], long *comparacoes) {
    int ini = 0, fim = n - 1;
    long comp = 0;
    while (ini <= fim) {
        int mid = ini + (fim - ini) / 2;
        comp++;
        int c = strcmp(v[mid].nome, chave);
        if (c == 0) {
            if (comparacoes) *comparacoes = comp;
            return mid;
        } else if (c < 0) {
            ini = mid + 1;
        } else {
            fim = mid - 1;
        }
    }
    if (comparacoes) *comparacoes = comp;
    return -1;
}

// -------------------------------
// Medição de tempo: executa o algoritmo e retorna métricas
// -------------------------------
typedef void (*SortFn)(Componente[], int, long*);

ResultadoOrdenacao medirTempo(SortFn algoritmo, Componente v[], int n) {
    ResultadoOrdenacao r;
    long comps = 0;
    clock_t ini = clock();
    algoritmo(v, n, &comps);
    clock_t fim = clock();
    r.comparacoes = comps;
    r.tempo = (double)(fim - ini) / CLOCKS_PER_SEC;
    return r;
}

// -------------------------------
// Entrada de dados
// -------------------------------
int cadastrarComponente(Componente v[], int *n) {
    if (*n >= MAX_COMPONENTES) {
        printf("\nLimite de %d componentes atingido.\n", MAX_COMPONENTES);
        return 0;
    }
    Componente c;

    printf("\nNome do componente: ");
    lerLinha(c.nome, sizeof(c.nome));
    while (strlen(c.nome) == 0) {
        printf("Nome nao pode ser vazio. Digite novamente: ");
        lerLinha(c.nome, sizeof(c.nome));
    }

    printf("Tipo (controle/suporte/propulsao/etc.): ");
    lerLinha(c.tipo, sizeof(c.tipo));
    while (strlen(c.tipo) == 0) {
        printf("Tipo nao pode ser vazio. Digite novamente: ");
        lerLinha(c.tipo, sizeof(c.tipo));
    }

    char buf[32];
    int prioridade = 0;
    do {
        printf("Prioridade (1 a 10): ");
        lerLinha(buf, sizeof(buf));
        prioridade = atoi(buf);
    } while (prioridade < 1 || prioridade > 10);
    c.prioridade = prioridade;

    v[*n] = c;
    (*n)++;
    printf("Componente cadastrado com sucesso!\n");
    return 1;
}

// -------------------------------
// Menu de ordenação
// -------------------------------
void menuOrdenar(Componente v[], int n, int *ordenadoPorNome) {
    if (n == 0) {
        printf("\nNenhum componente cadastrado. Cadastre antes de ordenar.\n");
        return;
    }

    printf("\n=== Estrategias de Ordenacao ===\n");
    printf("1) Bubble Sort por NOME\n");
    printf("2) Insertion Sort por TIPO\n");
    printf("3) Selection Sort por PRIORIDADE\n");
    printf("Escolha: ");

    char buf[8];
    lerLinha(buf, sizeof(buf));
    int op = atoi(buf);

    ResultadoOrdenacao r;
    switch (op) {
        case 1:
            r = medirTempo(bubbleSortNome, v, n);
            *ordenadoPorNome = 1;
            printf("\n[BubbleSort/NOME] Comparacoes: %ld | Tempo: %.6f s\n", r.comparacoes, r.tempo);
            mostrarComponentes(v, n);
            break;
        case 2:
            r = medirTempo(insertionSortTipo, v, n);
            *ordenadoPorNome = 0;
            printf("\n[InsertionSort/TIPO] Comparacoes: %ld | Tempo: %.6f s\n", r.comparacoes, r.tempo);
            mostrarComponentes(v, n);
            break;
        case 3:
            r = medirTempo(selectionSortPrioridade, v, n);
            *ordenadoPorNome = 0;
            printf("\n[SelectionSort/PRIORIDADE] Comparacoes: %ld | Tempo: %.6f s\n", r.comparacoes, r.tempo);
            mostrarComponentes(v, n);
            break;
        default:
            printf("Opcao invalida.\n");
    }
}

// -------------------------------
// Menu de busca binária por nome
// -------------------------------
void menuBusca(Componente v[], int n, int ordenadoPorNome) {
    if (n == 0) {
        printf("\nNenhum componente cadastrado.\n");
        return;
    }
    if (!ordenadoPorNome) {
        printf("\nA busca binaria por NOME exige que o vetor esteja ORDENADO por NOME (Bubble Sort).\n");
        printf("Use a opcao de ordenacao por nome primeiro.\n");
        return;
    }

    char chave[30];
    printf("\nDigite o NOME a buscar: ");
    lerLinha(chave, sizeof(chave));

    long comparacoes = 0;
    int idx = buscaBinariaPorNome(v, n, chave, &comparacoes);

    printf("\n[Busca Binaria/NOME] Comparações: %ld\n", comparacoes);

    if (idx >= 0) {
        printf("Componente-chave ENCONTRADO no indice %d!\n", idx);
        printf("\n========= ATIVACAO DA TORRE =========\n");
        printf(">>> %s | %s | prioridade %d <<<\n", v[idx].nome, v[idx].tipo, v[idx].prioridade);
        printf("====================================\n");
    } else {
        printf("Componente-chave NAO encontrado.\n");
    }
}

// -------------------------------
// Dados de exemplo para acelerar testes (opcional)
// -------------------------------
void carregarExemplo(Componente v[], int *n) {
    Componente base[] = {
        {"chip central", "controle", 1},
        {"aneis de suporte", "suporte", 4},
        {"turbina X", "propulsao", 2},
        {"sensor gamma", "controle", 6},
        {"placa estabilizadora", "suporte", 3},
        {"motor ionico", "propulsao", 5}
    };
    int qtd = (int)(sizeof(base)/sizeof(base[0]));
    for (int i = 0; i < qtd && *n < MAX_COMPONENTES; i++) {
        v[*n] = base[i];
        (*n)++;
    }
}

// -------------------------------
// Menu principal
// -------------------------------
int main(void) {
    Componente componentes[MAX_COMPONENTES];
    int n = 0;                   // quantidade atual de componentes
    int ordenadoPorNome = 0;     // flag para permitir busca binária

    // Descomente para iniciar com dados de exemplo:
    // carregarExemplo(componentes, &n);

    while (1) {
        printf("\n================ TORRE DE FUGA ================\n");
        printf("1) Cadastrar componente\n");
        printf("2) Mostrar componentes\n");
        printf("3) Ordenar (nome/tipo/prioridade)\n");
        printf("4) Buscar componente-chave por NOME\n");
        printf("5) Carregar dados de exemplo\n");
        printf("0) Sair\n");
        printf("Escolha: ");

        char buf[8];
        lerLinha(buf, sizeof(buf));
        int op = atoi(buf);

        switch (op) {
            case 1:
                cadastrarComponente(componentes, &n);
                ordenadoPorNome = 0; // vetor pode ter saído de ordem
                break;
            case 2:
                mostrarComponentes(componentes, n);
                break;
            case 3:
                menuOrdenar(componentes, n, &ordenadoPorNome);
                break;
            case 4:
                menuBusca(componentes, n, ordenadoPorNome);
                break;
            case 5:
                carregarExemplo(componentes, &n);
                printf("Dados de exemplo carregados.\n");
                break;
            case 0:
                printf("Saindo... Boa sorte na missao!\n");
                return 0;
            default:
                printf("Numero invalido.\n");
        }
        pausar();
    }
}
