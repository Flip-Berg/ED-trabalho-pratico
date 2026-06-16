#ifndef ARVORE_H
#define ARVORE_H

#include "livro.h"

typedef struct NoArvore NoArvore;
typedef struct Arvore {
    NoArvore *raiz;
} Arvore;

void limpar_buffer();

Arvore *criarArvore();

NoArvore *criarNo(Livro *livro);

NoArvore *inserirNo(NoArvore *raiz, Livro *livro);

void inserirLivroArvore(Arvore *arvore, Livro *livro);

Livro *buscarLivroArvore(Arvore *arvore, int codigo);

void listarLivrosEmOrdem(Arvore *arvore, int printDetalhes);

void listarLivrosPreOrdem(Arvore *arvore);

void listarLivrosPosOrdem(Arvore *arvore);

void contagemNo(Arvore *arvore);

void emprestarLivro(Arvore *arvore, int codigo, char* nomeInicial, int verbose);

void devolverLivro(Arvore *arvore, int codigo);

void listarReservasEmOrdem(NoArvore *no, Arvore *arvore);

void listarEmprestimosEmOrdem(NoArvore *no, Arvore *arvore);

void mostrarAlturaArvore(Arvore *arvore);

#endif