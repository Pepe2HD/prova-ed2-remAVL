#include "AVL.h"
#include <stdio.h>
#include <stdlib.h>

// AQUI, é basicamente inserção apenas para os testes que iremos realizar conforme as funções e na Main
TNo* novoNo(int valor) {
    TNo *no = (TNo*) malloc(sizeof(TNo)); 
    if(no != NULL) {
        no->valor = valor;
        no->left = NULL;
        no->right = NULL;
        no->altura = 0;
    }
    
    return no;
}
TNo* insercao(TNo *no, int valor) {
    if (no == NULL) {
        return novoNo(valor);
    }

    if (valor < no->valor)
        no->left = insercao(no->left, valor);
    else if (valor > no->valor)
        no->right = insercao(no->right, valor);
    else
        return no; 

    no->altura = altura(no);

    int b = balance(no);

    if (b > 1 && valor < no->left->valor) {
        return rotacaoDir(no);
    }

    if (b < -1 && valor > no->right->valor) {
        return rotacaoEsq(no);
    }

    if (b > 1 && valor > no->left->valor) {
        no->left = rotacaoEsq(no->left);
        return rotacaoDir(no);
    }

    if (b < -1 && valor < no->right->valor) {
        no->right = rotacaoDir(no->right);
        return rotacaoEsq(no);
    }

    return no;
}

// Aqui as rotações, que na prova eu não fiz, porque o senhor disse que poderiamos utiliza-las, e para fim de testes, criei elas.
TNo* rotacaoDir(TNo *y) {
    TNo *x = y->left;
    TNo *T2 = x->right;

    x->right = y;
    y->left = T2;

    y->altura = altura(y);
    x->altura = altura(x);

    return x;
}

TNo* rotacaoEsq(TNo *x) {
    TNo *y = x->right;
    TNo *T2 = y->left;

    y->left = x;
    x->right = T2;

    x->altura = altura(x);
    y->altura = altura(y);

    return y;
}

// As funções auxiliares que fiz na prova, para ajudar na questão.

//Altura, onde basicamente vai medir de maneira recursiva a altura do no, que for passado como parametro, retornando
// a maior altura sempre com + 1
int altura(TNo *no) {
    if(no == NULL) {
        return 0;
    }
    int esq = altura(no->left);
    int dir = altura(no->right);
    
    if(esq > dir) {
        return esq + 1;
    }
    return dir + 1;
}

//Função de balanço, para retornar a subtração das alturas da esquerda e direita.
int balance(TNo *no) {
    if (no == NULL) {
        return 0;
    }
    return altura(no->left) - altura(no->right);
}

//Pegar o minimo nó de uma arvore
TNo* minNo(TNo *no) {
    TNo *atual = no;
    while (atual->left != NULL)
        atual = atual->left;
    return atual;
}

//E enfim a função de remoção, que utiliza um no, um valor e uma variavel rem para verificarmos se houve exclusão ou não.
TNo* remocao(TNo *no, int valor, int *rem) {
    if (no == NULL) {
        return NULL;
    }

    //Verificação para ver se está menor ou maior, o valor que queremos excluir
    if (valor < no->valor) {
        no->left = remocao(no->left, valor, rem);
    } 
    else if (valor > no->valor) {
        no->right = remocao(no->right, valor, rem);
    } 
    else {
        *rem = 1;

        //Operações para excluir, onde verifica se caso ele possui um unico no a esquerda ou a direita, ou, se tem dois filhos.
        if(no->left == NULL) {
            TNo* temp = no->right;
            free(no);
            return temp;
        } else if(no->right == NULL) {
            TNo* temp = no->left;
            free(no);
            return temp;
        } else {
            TNo* temp = minNo(no->right);
            no->valor = temp->valor;
            no->right = remocao(no->right, temp->valor, rem);
        }
    }


    //Atualiza o atributo altura
    no->altura = altura(no);

    //Guarda na variavel b o resultado do balanceamento do nó
    int b = balance(no);

    //Se caso o resultado, for maior que 1 (portando, puxando para a esquerda)
    // vamos verificar o balanço do no a esquerda, pois é nele que foi adicionado,
    // e vamos utilizar esse conceito para descobrir se está puxando mais a direita ou esquerda
    // No caso, >= 0, ou seja, se caso está puxando mais para a esquerda, ou mesmo balanceamento,
    if (b > 1 && balance(no->left) >= 0) {
        return rotacaoDir(no);
    }
      
    //Aqui a mesma coisa, verificar se b é maior que 1 
    // POREM, nesse aqui, a gente verificar se a arvore da esquerda está puxando mais a direita
    //Portanto, o resultado nessas condições sempre vai ser menor que 0, pois 1 - 2 = -1
    //Ou seja, nessa caso aplicamos rotação dupla a esquerda
    if (b > 1 && balance(no->left) < 0) {
        no->left = rotacaoEsq(no->left);
        return rotacaoDir(no);
    }

    //Para rotação a direita simples mesma coisa, verificamos o b < -1, e se caso sim, vamos no nó
    // da direita, que irá nos dizer para onde está seu balanço
    // nesse if, ele verificar se está mais para a direita ou igual
    if (b < -1 && balance(no->right) <= 0) {
        return rotacaoEsq(no);
    }
        
    //Já nesse aqui, ele verificar se o balanço do nó a direita, está puxando mais para a esquerda 
    // Portanto, rotação dupla a direita
    if (b < -1 && balance(no->right) > 0) {
        no->right = rotacaoDir(no->right);
        return rotacaoEsq(no);
    }

    //Eu não utilizei switch case, por achar esse mais prática e melhor vizualmente. Eu acabei não usando a variavel 
    // rem aqui nessa função, pois na hora da prova tava bem corrido, mas acabei utilizando na main, a fim de 
    // demonstrar se foi achado ou não 
    return no;
}
