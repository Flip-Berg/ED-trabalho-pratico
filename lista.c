#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lista.h"



Lista* criarLista(){
    Lista *lista = malloc(sizeof(Lista));
    if(lista == NULL){
        printf("Erro ao alocar memoria. Não foi possível criar lista\n");
        return NULL;
    }
    lista->inicio = NULL;
    
    return lista;
}

int inserirEmprestimo(Lista *lista, Emprestimo emprestimo){

    NoLista *novo = malloc(sizeof(NoLista));

    if(novo == NULL){
        printf("Erro ao alocar memoria. Não foi possível inserir emprestimo\n");
        return 1;
    }

    novo->emprestimo = emprestimo;

    novo->proximo = lista->inicio;

    lista->inicio = novo;
    return 0;
}

int listaVazia(Lista *lista){
    return lista->inicio == NULL;
}

int listarEmprestimos(Lista *lista){
    if(listaVazia(lista)){
        printf("Nenhum emprestimo registrado, portanto, não há como listar emprestimos\n");
        return 1;
    }

    NoLista *aux = lista->inicio;

    int i = 0;
    while(aux != NULL){
        printf("Emprestimo n°: %d\n", i++);
        printf("Usuario: %s\n", aux->emprestimo.nomeUsuario);
        printf("Codigo do livro: %d\n", aux->emprestimo.codigoLivro);
        printf("Titulo do livro: %s\n", aux->emprestimo.tituloLivro);
        printf("-------------------------\n");

        aux = aux->proximo;
    }
    return 0;
}

void exibirEmprestimos(Lista *lista){
    NoLista *aux = lista->inicio;
    int i=0;
    while(aux!=NULL){
        printf("-emprestimo n°: %d-\n", i++);
        printf("nome do usuário: %s\n",aux->emprestimo.nomeUsuario);
        printf("código do livro: %d\n",aux->emprestimo.codigoLivro);
        printf("titulo do livro: %s\n",aux->emprestimo.tituloLivro);
        aux = aux->proximo;
    }
}