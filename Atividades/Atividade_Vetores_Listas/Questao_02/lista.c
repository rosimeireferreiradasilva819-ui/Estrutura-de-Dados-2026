#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lista.h"

/* ------------------------------------------------------------------------- */
/* Exercicios 1, 2, 3, 5, 6, 7, 8 e 10: lista simplesmente encadeada de int. */

typedef struct lista_no ListaNo;

struct lista_no {
    int info;
    ListaNo *prox;
};

struct lista {
    ListaNo *prim;
    int circular;
};

Lista *lst_cria(void) {
    Lista *l = malloc(sizeof *l);

    if (l == NULL) {
        return NULL;
    }

    l->prim = NULL;
    l->circular = 0;
    return l;
}

void lst_insere(Lista *l, int valor) {
    if (l == NULL || l->circular) {
        return;
    }

    ListaNo *novo = malloc(sizeof *novo);

    if (novo == NULL) {
        return;
    }

    novo->info = valor;
    novo->prox = l->prim;
    l->prim = novo;
}

void lst_imprime(Lista *l) {
    if (l == NULL) {
        puts("(lista inexistente)");
        return;
    }

    ListaNo *p = l->prim;

    if (p == NULL) {
        puts("(lista vazia)");
        return;
    }

    if (l->circular) {
        ListaNo *inicio = p;

        do {
            printf("%d ", p->info);
            p = p->prox;
        } while (p != inicio);
    } else {
        while (p != NULL) {
            printf("%d ", p->info);
            p = p->prox;
        }
    }

    putchar('\n');
}

int comprimento(Lista *l) {
    if (l == NULL) {
        return 0;
    }

    int n = 0;
    ListaNo *p = l->prim;

    while (p != NULL) {
        n++;
        p = p->prox;

        if (l->circular && p == l->prim) {
            break;
        }
    }

    return n;
}

int maiores(Lista *l, int x) {
    if (l == NULL) {
        return 0;
    }

    int n = 0;
    ListaNo *p = l->prim;

    while (p != NULL) {
        if (p->info > x) {
            n++;
        }

        p = p->prox;

        if (l->circular && p == l->prim) {
            break;
        }
    }

    return n;
}

/* Retorna -1 se a lista estiver vazia; nesse caso -1 funciona como sentinela. */
int ultimo(Lista *l) {
    if (l == NULL || l->prim == NULL) {
        return -1;
    }

    ListaNo *p = l->prim;

    while (p->prox != NULL && p->prox != l->prim) {
        p = p->prox;
    }

    return p->info;
}

void retira_n(Lista *l, int x) {
    if (l == NULL || l->circular) {
        return;
    }

    ListaNo *p = l->prim;
    ListaNo *ant = NULL;

    while (p != NULL) {
        if (p->info == x) {
            ListaNo *remover = p;

            if (ant == NULL) {
                l->prim = p->prox;
            } else {
                ant->prox = p->prox;
            }

            p = p->prox;
            free(remover);
        } else {
            ant = p;
            p = p->prox;
        }
    }
}

Lista *separa(Lista *l, int x) {
    Lista *nova = lst_cria();

    if (nova == NULL || l == NULL || l->circular) {
        return nova;
    }

    ListaNo *p = l->prim;

    while (p != NULL && p->info != x) {
        p = p->prox;
    }

    if (p != NULL) {
        nova->prim = p->prox;
        p->prox = NULL;
    }

    return nova;
}

Lista *merge(Lista *l1, Lista *l2) {
    if (l1 == l2) {
        return NULL;
    }

    if ((l1 != NULL && l1->circular) ||
        (l2 != NULL && l2->circular)) {
        return NULL;
    }

    Lista *nova = lst_cria();

    if (nova == NULL) {
        return NULL;
    }

    ListaNo *p1 = l1 != NULL ? l1->prim : NULL;
    ListaNo *p2 = l2 != NULL ? l2->prim : NULL;
    ListaNo *inicio = NULL;
    ListaNo *fim = NULL;

    while (p1 != NULL || p2 != NULL) {
        if (p1 != NULL) {
            ListaNo *no = p1;
            p1 = p1->prox;
            no->prox = NULL;

            if (fim == NULL) {
                inicio = no;
            } else {
                fim->prox = no;
            }

            fim = no;
        }

        if (p2 != NULL) {
            ListaNo *no = p2;
            p2 = p2->prox;
            no->prox = NULL;

            if (fim == NULL) {
                inicio = no;
            } else {
                fim->prox = no;
            }

            fim = no;
        }
    }

    nova->prim = inicio;

    free(l1);
    free(l2);

    return nova;
}

void inverte(Lista *l) {
    if (l == NULL || l->prim == NULL) {
        return;
    }

    int era_circular = l->circular;

    if (era_circular) {
        ListaNo *cauda = l->prim;

        while (cauda->prox != l->prim) {
            cauda = cauda->prox;
        }

        cauda->prox = NULL;
    }

    ListaNo *ant = NULL;
    ListaNo *atual = l->prim;

    while (atual != NULL) {
        ListaNo *proximo = atual->prox;
        atual->prox = ant;
        ant = atual;
        atual = proximo;
    }

    l->prim = ant;

    if (era_circular) {
        ListaNo *cauda = l->prim;

        while (cauda->prox != NULL) {
            cauda = cauda->prox;
        }

        cauda->prox = l->prim;
    }

    l->circular = era_circular;
}

void para_circular(Lista *l) {
    if (l == NULL || l->prim == NULL || l->circular) {
        return;
    }

    ListaNo *p = l->prim;

    while (p->prox != NULL) {
        p = p->prox;
    }

    p->prox = l->prim;
    l->circular = 1;
}

void lst_libera(Lista *l) {
    if (l == NULL) {
        return;
    }

    if (l->circular && l->prim != NULL) {
        ListaNo *cauda = l->prim;

        while (cauda->prox != l->prim) {
            cauda = cauda->prox;
        }

        cauda->prox = NULL;
    }

    ListaNo *p = l->prim;

    while (p != NULL) {
        ListaNo *proximo = p->prox;
        free(p);
        p = proximo;
    }

    free(l);
}

/* ------------------------------------------------------------------------- */
/* Exercicio 4: lista de reais e transferencia dos nos de l2 para l1.         */

typedef struct lista_real_no ListaRealNo;

struct lista_real_no {
    double info;
    ListaRealNo *prox;
};

struct lista_real {
    ListaRealNo *prim;
};

ListaReal *lreal_cria(void) {
    ListaReal *l = malloc(sizeof *l);

    if (l == NULL) {
        return NULL;
    }

    l->prim = NULL;
    return l;
}

void lreal_insere(ListaReal *l, double valor) {
    if (l == NULL) {
        return;
    }

    ListaRealNo *novo = malloc(sizeof *novo);

    if (novo == NULL) {
        return;
    }

    novo->info = valor;
    novo->prox = l->prim;
    l->prim = novo;
}

void concatena(ListaReal *l1, ListaReal *l2) {
    if (l1 == NULL || l2 == NULL || l1 == l2 || l2->prim == NULL) {
        return;
    }

    if (l1->prim == NULL) {
        l1->prim = l2->prim;
    } else {
        ListaRealNo *p = l1->prim;

        while (p->prox != NULL) {
            p = p->prox;
        }

        p->prox = l2->prim;
    }

    l2->prim = NULL;
}

void lreal_imprime(ListaReal *l) {
    if (l == NULL) {
        return;
    }

    for (ListaRealNo *p = l->prim; p != NULL; p = p->prox) {
        printf("%.2f ", p->info);
    }

    putchar('\n');
}

void lreal_libera(ListaReal *l) {
    if (l == NULL) {
        return;
    }

    ListaRealNo *p = l->prim;

    while (p != NULL) {
        ListaRealNo *proximo = p->prox;
        free(p);
        p = proximo;
    }

    free(l);
}

/* ------------------------------------------------------------------------- */
/* Exercicio 9: lista de strings e copias iterativa e recursiva.              */

typedef struct lista_string_no ListaStringNo;

struct lista_string_no {
    char *info;
    ListaStringNo *prox;
};

struct lista_string {
    ListaStringNo *prim;
};

static char *duplica_texto(const char *texto) {
    size_t tamanho = strlen(texto) + 1;
    char *copia = malloc(tamanho);

    if (copia != NULL) {
        memcpy(copia, texto, tamanho);
    }

    return copia;
}

ListaString *lstr_cria(void) {
    ListaString *l = malloc(sizeof *l);

    if (l == NULL) {
        return NULL;
    }

    l->prim = NULL;
    return l;
}

void lstr_insere(ListaString *l, const char *texto) {
    if (l == NULL || texto == NULL) {
        return;
    }

    ListaStringNo *novo = malloc(sizeof *novo);

    if (novo == NULL) {
        return;
    }

    novo->info = duplica_texto(texto);

    if (novo->info == NULL) {
        free(novo);
        return;
    }

    novo->prox = NULL;

    if (l->prim == NULL) {
        l->prim = novo;
    } else {
        ListaStringNo *p = l->prim;

        while (p->prox != NULL) {
            p = p->prox;
        }

        p->prox = novo;
    }
}

void lstr_imprime(ListaString *l) {
    if (l == NULL) {
        return;
    }

    for (ListaStringNo *p = l->prim; p != NULL; p = p->prox) {
        printf("%s\n", p->info);
    }
}

ListaString *copia_iterativa(ListaString *l) {
    ListaString *nova = lstr_cria();

    if (nova == NULL || l == NULL) {
        return nova;
    }

    for (ListaStringNo *p = l->prim; p != NULL; p = p->prox) {
        lstr_insere(nova, p->info);
    }

    return nova;
}

static void copia_nos_rec(ListaStringNo *origem,
                          ListaStringNo **inicio,
                          ListaStringNo **fim) {
    if (origem == NULL) {
        return;
    }

    ListaStringNo *novo = malloc(sizeof *novo);

    if (novo == NULL) {
        return;
    }

    novo->info = duplica_texto(origem->info);

    if (novo->info == NULL) {
        free(novo);
        return;
    }

    novo->prox = NULL;

    if (*fim == NULL) {
        *inicio = novo;
    } else {
        (*fim)->prox = novo;
    }

    *fim = novo;
    copia_nos_rec(origem->prox, inicio, fim);
}

ListaString *copia_recursiva(ListaString *l) {
    ListaString *nova = lstr_cria();

    if (nova == NULL || l == NULL) {
        return nova;
    }

    ListaStringNo *fim = NULL;
    copia_nos_rec(l->prim, &nova->prim, &fim);

    return nova;
}

void lstr_libera(ListaString *l) {
    if (l == NULL) {
        return;
    }

    ListaStringNo *p = l->prim;

    while (p != NULL) {
        ListaStringNo *proximo = p->prox;
        free(p->info);
        free(p);
        p = proximo;
    }

    free(l);
}

/* ------------------------------------------------------------------------- */
/* Exercicio 11: lista duplamente encadeada linear.                           */

typedef struct lista2_no Lista2No;

struct lista2_no {
    int info;
    Lista2No *ant;
    Lista2No *prox;
};

struct lista2 {
    Lista2No *prim;
    Lista2No *ult;
};

Lista2 *l2_cria(void) {
    Lista2 *l = malloc(sizeof *l);

    if (l == NULL) {
        return NULL;
    }

    l->prim = NULL;
    l->ult = NULL;
    return l;
}

void l2_insere_final(Lista2 *l, int valor) {
    if (l == NULL) {
        return;
    }

    Lista2No *novo = malloc(sizeof *novo);

    if (novo == NULL) {
        return;
    }

    novo->info = valor;
    novo->prox = NULL;
    novo->ant = l->ult;

    if (l->ult != NULL) {
        l->ult->prox = novo;
    } else {
        l->prim = novo;
    }

    l->ult = novo;
}

void retira_inicio(Lista2 *l) {
    if (l == NULL || l->prim == NULL) {
        return;
    }

    Lista2No *remover = l->prim;
    l->prim = remover->prox;

    if (l->prim != NULL) {
        l->prim->ant = NULL;
    } else {
        l->ult = NULL;
    }

    free(remover);
}

void retira_final(Lista2 *l) {
    if (l == NULL || l->ult == NULL) {
        return;
    }

    Lista2No *remover = l->ult;
    l->ult = remover->ant;

    if (l->ult != NULL) {
        l->ult->prox = NULL;
    } else {
        l->prim = NULL;
    }

    free(remover);
}

void l2_imprime(Lista2 *l) {
    if (l == NULL) {
        return;
    }

    for (Lista2No *p = l->prim; p != NULL; p = p->prox) {
        printf("%d ", p->info);
    }

    putchar('\n');
}

void l2_libera(Lista2 *l) {
    if (l == NULL) {
        return;
    }

    while (l->prim != NULL) {
        retira_inicio(l);
    }

    free(l);
}

/* ------------------------------------------------------------------------- */
/* Exercicio 12: lista duplamente encadeada circular.                         */

typedef struct lista_circular2_no ListaCircular2No;

struct lista_circular2_no {
    int info;
    ListaCircular2No *ant;
    ListaCircular2No *prox;
};

struct lista_circular2 {
    ListaCircular2No *prim;
};

ListaCircular2 *lc2_cria(void) {
    ListaCircular2 *l = malloc(sizeof *l);

    if (l == NULL) {
        return NULL;
    }

    l->prim = NULL;
    return l;
}

void lc2_insere_final(ListaCircular2 *l, int valor) {
    if (l == NULL) {
        return;
    }

    ListaCircular2No *novo = malloc(sizeof *novo);

    if (novo == NULL) {
        return;
    }

    novo->info = valor;

    if (l->prim == NULL) {
        novo->prox = novo;
        novo->ant = novo;
        l->prim = novo;
    } else {
        ListaCircular2No *cauda = l->prim->ant;
        novo->prox = l->prim;
        novo->ant = cauda;
        cauda->prox = novo;
        l->prim->ant = novo;
    }
}

int lc2_retira(ListaCircular2 *l, int valor) {
    if (l == NULL || l->prim == NULL) {
        return 0;
    }

    ListaCircular2No *p = l->prim;

    do {
        if (p->info == valor) {
            if (p->prox == p) {
                l->prim = NULL;
            } else {
                p->ant->prox = p->prox;
                p->prox->ant = p->ant;

                if (p == l->prim) {
                    l->prim = p->prox;
                }
            }

            free(p);
            return 1;
        }

        p = p->prox;
    } while (p != l->prim);

    return 0;
}

void lc2_imprime(ListaCircular2 *l) {
    if (l == NULL || l->prim == NULL) {
        puts("(lista vazia)");
        return;
    }

    ListaCircular2No *p = l->prim;

    do {
        printf("%d ", p->info);
        p = p->prox;
    } while (p != l->prim);

    putchar('\n');
}

void lc2_libera(ListaCircular2 *l) {
    if (l == NULL) {
        return;
    }

    while (l->prim != NULL) {
        ListaCircular2No *remover = l->prim;

        if (remover->prox == remover) {
            l->prim = NULL;
        } else {
            remover->ant->prox = remover->prox;
            remover->prox->ant = remover->ant;
            l->prim = remover->prox;
        }

        free(remover);
    }

    free(l);
}