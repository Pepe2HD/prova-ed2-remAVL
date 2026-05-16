#include <stdio.h>
#include <stdlib.h>
#include "AVL.h"

void emOrdem(TNo *raiz) {
    if (raiz != NULL) {
        emOrdem(raiz->left);
        printf("%d ", raiz->valor);
        emOrdem(raiz->right);
    }
}

void preOrdem(TNo *raiz) {
    if (raiz != NULL) {
        printf("%d ", raiz->valor);
        preOrdem(raiz->left);
        preOrdem(raiz->right);
    }
}

void posOrdem(TNo *raiz) {
    if (raiz != NULL) {
        posOrdem(raiz->left);
        posOrdem(raiz->right);
        printf("%d ", raiz->valor);
    }
}


int main() {
    TNo *raiz = NULL;
    int rem = 0;

    int valores[] = {10, 20, 30, 40, 50, 25};
    int n = sizeof(valores) / sizeof(valores[0]);

    for (int i = 0; i < n; i++) {
        raiz = insercao(raiz, valores[i]);
    }

    printf("Arvore pré-ordem:\n");
    preOrdem(raiz);
    printf("\n");
    printf("Arvore em ordem:\n");
    emOrdem(raiz);
    printf("\n");
    printf("Arvore pós-ordem:\n");
    posOrdem(raiz);
    printf("\n\n");


    int remover;

    printf("\nDigite um valor para remover: ");
    scanf("%d", &remover);

    raiz = remocao(raiz, remover, &rem);

    if (rem) {
        printf("\nValor removido com sucesso!\n");
        printf("\nArvore apos remocao:\n");
        
        printf("Arvore pré-ordem: ");
        preOrdem(raiz);
        printf("\n");
        printf("Arvore em ordem: ");
        emOrdem(raiz);
        printf("\n");
        printf("Arvore pós-ordem: ");
        posOrdem(raiz);
        
    }
    else
        printf("\nValor nao encontrado!\n");

    


    return 0;
}