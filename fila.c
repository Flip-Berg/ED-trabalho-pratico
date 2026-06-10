#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fila.h"
#include "arvore.h"




Fila* criarFila(){
    Fila *fila = malloc(sizeof(Fila));

    if(fila == NULL)
    {
        printf("Erro ao alocar memoria em criarFila.\n");
        return NULL;
    }

    fila->inicio = NULL;
    fila->fim = NULL;

    return fila;
}

int enfileirarReserva(Fila *fila, Reserva reserva){ //enqueue
    NoFila* novo = malloc(sizeof(NoFila));
    if(novo == NULL){
        printf("Erro ao alocar memoria. não foi possível enfileirar reserva.\n");
        return 1;
    }
    novo->reserva = reserva;
    novo->proximo = NULL;
    if(fila->inicio == NULL){
    fila->inicio = novo;
    }
    else{
    fila->fim->proximo = novo;
    }
    fila->fim = novo;
    printf("Reserva adicionada com sucesso.\n");
    limpar_buffer();
    return 0;
}

Reserva desenfileirarReserva(Fila *fila){ //dequeue
    Reserva reservaVazia;

    if (filaVazia(fila)) {
        printf("Fila vazia! não foi possível desenfileirar reserva.\n");

        strcpy(reservaVazia.nomeUsuario, "");
        reservaVazia.codigoLivro = -1;

        return reservaVazia;
    }

    NoFila *temp = fila->inicio;

    Reserva reservaRemovida = temp->reserva;

    fila->inicio = temp->proximo;

    if (fila->inicio == NULL) {
        fila->fim = NULL;
    }

    free(temp);

    return reservaRemovida;
}

int filaVazia(Fila *fila){
    return fila->inicio == NULL;
}

int exibirReservas(Fila *fila){
    if(filaVazia(fila)){
        printf("Fila vazia! não há o que imprimir, não foi possível exibir reservas\n");
        return 1;
    }
    NoFila *temp = fila->inicio;
    
    int i = 0;
    while(temp != NULL){
        printf("===reserva n°: %d\n===", i++);
        printf("nome do usuário: %s\n",temp->reserva.nomeUsuario);
        printf("código do livro: %d\n",temp->reserva.codigoLivro);
        temp = temp->proximo;
    }
    return 0;
}