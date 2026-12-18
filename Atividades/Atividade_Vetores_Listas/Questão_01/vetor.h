#ifndef VETOR_H
#define VETOR_H

typedef struct aluno {
    char nome[50];
    int matricula;
    float notaFinal;
} Aluno;

typedef struct vetordin VetorDin;

VetorDin *vd_cria(int capacidade);
void vd_insere(VetorDin *vet, Aluno aluno);
int vd_tam(const VetorDin *vet);
Aluno vd_acessa(const VetorDin *vet, int indice);
int vd_remove_matricula(VetorDin *vet, int matricula);
int vd_busca_nome(const VetorDin *vet, const char *nome);
void vd_libera(VetorDin *vet);

#endif