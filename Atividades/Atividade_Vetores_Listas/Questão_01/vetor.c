#include <stdlib.h>
#include <string.h>
#include "vetor.h"

struct vetordin {
    int n;       // quantidade de alunos armazenados
    int nmax;    // capacidade atual
    Aluno *v;    // vetor dinâmico de alunos
};

static int vd_redimensiona(VetorDin *vet, int novaCapacidade) {
    Aluno *novoVetor =
        realloc(vet->v, novaCapacidade * sizeof *novoVetor);

    if (novoVetor == NULL) {
        return 0;
    }

    vet->v = novoVetor;
    vet->nmax = novaCapacidade;
    return 1;
}

VetorDin *vd_cria(int capacidade) {
    if (capacidade < 1) {
        capacidade = 1;
    }

    VetorDin *vet = malloc(sizeof *vet);

    if (vet == NULL) {
        return NULL;
    }

    vet->v = malloc(capacidade * sizeof *vet->v);

    if (vet->v == NULL) {
        free(vet);
        return NULL;
    }

    vet->n = 0;
    vet->nmax = capacidade;
    return vet;
}

void vd_insere(VetorDin *vet, Aluno aluno) {
    if (vet == NULL) {
        return;
    }

    if (vet->n == vet->nmax) {
        if (!vd_redimensiona(vet, vet->nmax * 2)) {
            return;
        }
    }

    vet->v[vet->n] = aluno;
    vet->n++;
}

int vd_tam(const VetorDin *vet) {
    if (vet == NULL) {
        return 0;
    }

    return vet->n;
}

Aluno vd_acessa(const VetorDin *vet, int indice) {
    Aluno vazio = {"", 0, 0.0f};

    if (vet == NULL || indice < 0 || indice >= vet->n) {
        return vazio;
    }

    return vet->v[indice];
}

int vd_remove_matricula(VetorDin *vet, int matricula) {
    if (vet == NULL) {
        return -1;
    }

    for (int i = 0; i < vet->n; i++) {
        if (vet->v[i].matricula == matricula) {
            int indiceRemovido = i;

            // Desloca os alunos seguintes uma posição para a esquerda
            for (int j = i; j < vet->n - 1; j++) {
                vet->v[j] = vet->v[j + 1];
            }

            vet->n--;

            // Reduz a capacidade quando a ocupação fica abaixo da metade
            if (vet->nmax > 1 && 2 * vet->n < vet->nmax) {
                int novaCapacidade = vet->nmax / 2;

                if (novaCapacidade < 1) {
                    novaCapacidade = 1;
                }

                vd_redimensiona(vet, novaCapacidade);
            }

            return indiceRemovido;
        }
    }

    return -1;
}

int vd_busca_nome(const VetorDin *vet, const char *nome) {
    if (vet == NULL || nome == NULL) {
        return -1;
    }

    for (int i = 0; i < vet->n; i++) {
        if (strcmp(vet->v[i].nome, nome) == 0) {
            return i;
        }
    }

    return -1;
}

void vd_libera(VetorDin *vet) {
    if (vet == NULL) {
        return;
    }

    free(vet->v);
    free(vet);
}