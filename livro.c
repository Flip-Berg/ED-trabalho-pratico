#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "livro.h"
#include "log.h"



Livro* criarLivro(int codigo, char titulo[],char autor[], int ano, int quantidadeTotal){
    log_trace("criarLivro");
    Livro *novo = malloc(sizeof(Livro));
    if(novo == NULL){
        
        printf("Erro ao alocar memoria. Não foi possível criar livro\n");
        return NULL;
    }
    novo->codigo = codigo;
    
    strcpy(novo->titulo,titulo);
    
    strcpy(novo->autor,autor);
    
    novo->ano = ano;
    
    novo->quantidadeTotal = quantidadeTotal;
    
    novo->quantidadeDisponivel = quantidadeTotal;
    
    return novo;
}

int exibirLivro(Livro *livro){
    log_trace("exibirlivro");
    if(livro == NULL) {

        printf("Livro inexistente. Não foi possível exibir livro\n");
        return 1;
    }

    printf("Codigo: %d\n",livro->codigo);

    printf("Titulo: %s\n",livro->titulo);

    printf("Autor: %s\n",livro->autor);

    printf("Ano: %d\n",livro->ano);

    printf("Quantidade total: %d\n",livro->quantidadeTotal);

    printf("Quantidade disponivel: %d\n",livro->quantidadeDisponivel);
    
    return 0;

}

int obterCodigoLivro(Livro *livro){
    if(livro == NULL) {
        printf("Livro inexistente. Não foi possível obter codigo do livro\n");
        return -1;
    }
    return livro->codigo;
}

char *obterTituloLivro(Livro *livro){
    if(livro == NULL) {
        printf("Livro inexistente. Não foi possível obter codigo do livro\n");
        return NULL;
    }
    return livro->titulo;
}

int obterQuantidadeDisponivel(Livro *livro){
    if(livro == NULL) {
        printf("Livro inexistente. Não foi possível obter quantidade disponivel\n");
        return -1;
    }
    return livro->quantidadeDisponivel;
}

int emprestarExemplar(Livro *livro){
    if(livro == NULL) {

        printf("Livro inexistente. Não foi possível emprestar exemplar\n");
        return -1;
    }
    if(livro->quantidadeDisponivel > 0) {

        livro->quantidadeDisponivel--;
        return 0;

    } else {
        printf("Nao ha exemplares disponiveis, portanto não há como emprestar.\n");
        return -1;
    }
}

int devolverExemplar(Livro *livro){
    if(livro == NULL) {

        printf("Livro inexistente. Não foi possível devolver exemplar\n");
        return 1;
    }
    if(livro->quantidadeDisponivel < livro->quantidadeTotal){
        livro->quantidadeDisponivel++;
    }
    return 0;
}    