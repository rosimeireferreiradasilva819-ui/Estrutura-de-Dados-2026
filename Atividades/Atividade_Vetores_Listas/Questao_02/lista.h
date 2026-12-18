#ifndef LISTA_H
#define LISTA_H

/* Lista simplesmente encadeada de inteiros (exercicios 1 a 3 e 5 a 8). */
typedef struct lista Lista;

Lista *lst_cria(void);
void lst_insere(Lista *l, int valor);
void lst_imprime(Lista *l);
void lst_libera(Lista *l);

int comprimento(Lista *l);
int maiores(Lista *l, int x);
int ultimo(Lista *l);
void retira_n(Lista *l, int x);
Lista *separa(Lista *l, int x);
Lista *merge(Lista *l1, Lista *l2);
void inverte(Lista *l);
void para_circular(Lista *l);

/* Lista de numeros reais (exercicio 4). */
typedef struct lista_real ListaReal;

ListaReal *lreal_cria(void);
void lreal_insere(ListaReal *l, double valor);
void concatena(ListaReal *l1, ListaReal *l2);
void lreal_imprime(ListaReal *l);
void lreal_libera(ListaReal *l);

/* Lista de cadeias de caracteres (exercicio 9). */
typedef struct lista_string ListaString;

ListaString *lstr_cria(void);
void lstr_insere(ListaString *l, const char *texto);
void lstr_imprime(ListaString *l);
ListaString *copia_iterativa(ListaString *l);
ListaString *copia_recursiva(ListaString *l);
void lstr_libera(ListaString *l);

/* Lista duplamente encadeada linear (exercicio 11). */
typedef struct lista2 Lista2;

Lista2 *l2_cria(void);
void l2_insere_final(Lista2 *l, int valor);
void retira_inicio(Lista2 *l);
void retira_final(Lista2 *l);
void l2_imprime(Lista2 *l);
void l2_libera(Lista2 *l);

/* Lista duplamente encadeada circular (exercicio 12). */
typedef struct lista_circular2 ListaCircular2;

ListaCircular2 *lc2_cria(void);
void lc2_insere_final(ListaCircular2 *l, int valor);
int lc2_retira(ListaCircular2 *l, int valor);
void lc2_imprime(ListaCircular2 *l);
void lc2_libera(ListaCircular2 *l);

#endif