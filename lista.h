#ifndef LISTA_H
#define LISTA_H

typedef struct Emprestimo{
    char nomeUsuario[100];
    int codigoLivro;
    char tituloLivro[100];
} Emprestimo;
typedef struct NoLista {
    Emprestimo emprestimo;
    struct NoLista *proximo;
} NoLista;

typedef struct Lista {
    NoLista *inicio;
} Lista;

Lista *criarLista();

int inserirEmprestimo(Lista *lista, Emprestimo emprestimo);

int listarEmprestimos(Lista *lista);

void exibirEmprestimos(Lista *lista);

#endif