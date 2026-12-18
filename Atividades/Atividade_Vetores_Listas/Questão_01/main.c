#include <stdio.h>
#include "vetor.h"

int main(void) {
    VetorDin *turma = vd_cria(2);

    if (turma == NULL) {
        printf("Não foi possível criar o vetor.\n");
        return 1;
    }

    int opcao;

    do {
        printf("\n=== Cadastro de alunos ===\n");
        printf("1. Inserir aluno\n");
        printf("2. Exibir todos os alunos\n");
        printf("3. Remover aluno pela matrícula\n");
        printf("4. Buscar aluno pelo nome\n");
        printf("5. Sair\n");
        printf("Escolha uma opção: ");

        if (scanf("%d", &opcao) != 1) {
            int caractere;

            while ((caractere = getchar()) != '\n' &&
                   caractere != EOF) {
            }

            opcao = 0;
            continue;
        }

        switch (opcao) {
            case 1: {
                Aluno aluno;

                printf("Nome: ");
                scanf(" %49[^\n]", aluno.nome);

                printf("Matrícula: ");
                scanf("%d", &aluno.matricula);

                printf("Nota final: ");
                scanf("%f", &aluno.notaFinal);

                vd_insere(turma, aluno);
                printf("Aluno cadastrado.\n");
                break;
            }

            case 2: {
                if (vd_tam(turma) == 0) {
                    printf("Nenhum aluno cadastrado.\n");
                    break;
                }

                for (int i = 0; i < vd_tam(turma); i++) {
                    Aluno aluno = vd_acessa(turma, i);

                    printf("\nÍndice: %d\n", i);
                    printf("Nome: %s\n", aluno.nome);
                    printf("Matrícula: %d\n", aluno.matricula);
                    printf("Nota final: %.2f\n", aluno.notaFinal);
                }

                break;
            }

            case 3: {
                int matricula;

                printf("Matrícula do aluno a remover: ");
                scanf("%d", &matricula);

                int indice = vd_remove_matricula(turma, matricula);

                if (indice == -1) {
                    printf("Aluno não encontrado.\n");
                } else {
                    printf("Aluno removido do índice %d.\n", indice);
                }

                break;
            }

            case 4: {
                char nome[50];

                printf("Nome do aluno a buscar: ");
                scanf(" %49[^\n]", nome);

                int indice = vd_busca_nome(turma, nome);

                if (indice == -1) {
                    printf("Aluno não encontrado.\n");
                } else {
                    Aluno aluno = vd_acessa(turma, indice);

                    printf("Aluno encontrado no índice %d.\n", indice);
                    printf("Nome: %s\n", aluno.nome);
                    printf("Matrícula: %d\n", aluno.matricula);
                    printf("Nota final: %.2f\n", aluno.notaFinal);
                }

                break;
            }

            case 5:
                printf("Encerrando o programa.\n");
                break;

            default:
                printf("Opção inválida.\n");
        }

    } while (opcao != 5);

    vd_libera(turma);
    return 0;
}