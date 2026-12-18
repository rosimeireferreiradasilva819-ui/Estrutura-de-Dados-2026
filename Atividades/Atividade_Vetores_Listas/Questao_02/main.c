#include <stdio.h>
#include "lista.h"

int main(void) {
    /* Exercicios 1, 2 e 3: comprimento, quantidade maior que x e ultimo. */
    Lista *l = lst_cria();
    lst_insere(l, 7);
    lst_insere(l, 12);
    lst_insere(l, 5);       /* lista: 5 -> 12 -> 7 */

    printf("Ex. 1 - comprimento: %d\n", comprimento(l));
    printf("Ex. 2 - maiores que 6: %d\n", maiores(l, 6));
    printf("Ex. 3 - ultimo valor: %d\n", ultimo(l));

    /* Exercicio 4: concatena duas listas de reais; l2 fica vazia. */
    ListaReal *r1 = lreal_cria();
    ListaReal *r2 = lreal_cria();
    lreal_insere(r1, 2.5);
    lreal_insere(r1, 1.5);
    lreal_insere(r2, 4.5);
    lreal_insere(r2, 3.5);

    concatena(r1, r2);

    printf("Ex. 4 - lista concatenada: ");
    lreal_imprime(r1);

    printf("Ex. 4 - segunda lista (vazia): ");
    lreal_imprime(r2);

    lreal_libera(r1);
    lreal_libera(r2);

    /* Exercicio 5: retira todas as ocorrencias de x. */
    lst_insere(l, 5);
    lst_insere(l, 12);
    retira_n(l, 5);

    printf("Ex. 5 - depois de retirar 5: ");
    lst_imprime(l);

    /* Exercicio 6: separa depois da primeira ocorrencia de x. */
    Lista *parte = separa(l, 12);

    printf("Ex. 6 - lista original: ");
    lst_imprime(l);

    printf("Ex. 6 - lista separada: ");
    lst_imprime(parte);

    lst_libera(l);
    lst_libera(parte);

    /* Exercicio 7: intercala os nos e libera os dois cabecalhos originais. */
    Lista *a = lst_cria();
    Lista *b = lst_cria();
    lst_insere(a, 5);
    lst_insere(a, 3);
    lst_insere(a, 1);       /* 1 -> 3 -> 5 */
    lst_insere(b, 4);
    lst_insere(b, 2);       /* 2 -> 4 */

    Lista *intercalada = merge(a, b);

    printf("Ex. 7 - listas intercaladas: ");
    lst_imprime(intercalada);

    /* Exercicio 8: inverte o encadeamento. */
    inverte(intercalada);

    printf("Ex. 8 - lista invertida: ");
    lst_imprime(intercalada);

    lst_libera(intercalada);

    /* Exercicio 9: duas copias independentes de uma lista de strings. */
    ListaString *nomes = lstr_cria();
    lstr_insere(nomes, "Ana");
    lstr_insere(nomes, "Bia");

    ListaString *copia1 = copia_iterativa(nomes);
    ListaString *copia2 = copia_recursiva(nomes);

    printf("Ex. 9 - copia iterativa:\n");
    lstr_imprime(copia1);

    printf("Ex. 9 - copia recursiva:\n");
    lstr_imprime(copia2);

    lstr_libera(nomes);
    lstr_libera(copia1);
    lstr_libera(copia2);

    /* Exercicio 10: transforma lista simplesmente encadeada em circular. */
    Lista *circular = lst_cria();
    lst_insere(circular, 3);
    lst_insere(circular, 2);
    lst_insere(circular, 1);
    para_circular(circular);

    printf("Ex. 10 - lista circular: ");
    lst_imprime(circular);

    lst_libera(circular);

    /* Exercicio 11: retira nos das duas pontas da lista duplamente ligada. */
    Lista2 *dupla = l2_cria();
    l2_insere_final(dupla, 10);
    l2_insere_final(dupla, 20);
    l2_insere_final(dupla, 30);
    retira_inicio(dupla);
    retira_final(dupla);

    printf("Ex. 11 - apos retirar inicio e final: ");
    l2_imprime(dupla);

    l2_libera(dupla);

    /* Exercicio 12: insere e retira em lista duplamente circular. */
    ListaCircular2 *dupla_circular = lc2_cria();
    lc2_insere_final(dupla_circular, 10);
    lc2_insere_final(dupla_circular, 20);
    lc2_insere_final(dupla_circular, 30);
    lc2_retira(dupla_circular, 20);

    printf("Ex. 12 - lista circular apos retirar 20: ");
    lc2_imprime(dupla_circular);

    lc2_libera(dupla_circular);

    return 0;
}