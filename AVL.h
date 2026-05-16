#ifndef AVL_H
#define AVL_H

typedef struct TNo {
    int valor;
    int altura;
    struct TNo *left;
    struct TNo *right;
} TNo;

TNo* novoNo(int valor);
TNo* insercao(TNo *no, int valor);
TNo* remocao(TNo *no, int valor, int *rem);
int altura(TNo *no);
int balance(TNo *no);
TNo* minNo(TNo *no);
TNo* rotacaoDir(TNo *y);
TNo* rotacaoEsq(TNo *x);

#endif