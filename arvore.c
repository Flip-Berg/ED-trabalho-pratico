#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arvore.h"
#include "livro.h"
#include "fila.h"
#include "lista.h"
#include "log.h"


typedef struct NoArvore {
    Livro *livro;
    struct NoArvore *esquerda;
    struct NoArvore *direita;
    Fila *reservas;
    Lista *historico;
    int altura;
} NoArvore;


NoArvore *criarNo(Livro *livro){
    NoArvore *novo = (NoArvore *) malloc(sizeof(NoArvore));

    if(novo == NULL){
        printf("Erro ao alocar memoria.\n");
        exit(1);
    }

    novo->livro = livro;
    novo->esquerda = NULL;
    novo->direita = NULL;
    novo->reservas = criarFila();
    novo->historico = criarLista();
    if (livro == NULL){
        novo->altura = -1; //Nó sem livro(utilizado na inicialização da raíz)
    }else
        novo->altura = 0;
    return novo;
}


void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

Arvore* criarArvore(){
    Arvore *arvore = malloc(sizeof(Arvore));
    if(arvore == NULL){
        printf("Erro de alocação\n");
        exit(1);
    }
    arvore->raiz = NULL;
    return arvore;
}


int altura(NoArvore *n) {
    if (n == NULL){
        return -1;
    }
    
    return n->altura;
}


int maior(int a, int b) {
    return (a > b) ? a : b;
}


int fatorBalanceamento(NoArvore *n){
    if (n==NULL){
        return 0;
    }
    
    return altura(n->esquerda) - altura(n->direita);
}

NoArvore* rotacaoDireita(NoArvore *y) { //y: nó pai(vai descer)
    NoArvore *x = y->esquerda; //x: nó filho da esquerda(vai subir)
    NoArvore *T2 = x->direita; //T2: subárvore à direita de x(vai descer pra esquerda de y)(pode ser null)
    
    x->direita = y;
    y->esquerda = T2;
    
    y->altura = maior(altura(y->esquerda),
    altura(y->direita)) + 1;
    x->altura = maior(altura(x->esquerda),
    altura(x->direita)) + 1;
    
    return x;
}

NoArvore* rotacaoEsquerda(NoArvore *x) { //x: nó pai(vai descer)
    NoArvore *y = x->direita; //y: nó filho à direita(vai subir)
    NoArvore *T2 = y->esquerda; //T2: subárvore à esquerda de x(vai descer pra direita de x)(pode ser null)
    
    y->esquerda = x;
    x->direita = T2;
    
    x->altura = maior(altura(x->esquerda),
    altura(x->direita)) + 1;
    y->altura = maior(altura(y->esquerda),
    altura(y->direita)) + 1;
    
    return y;
}


NoArvore *inserirNo(NoArvore *raiz, Livro *livro){
    log_trace("inserirNo");
    if(raiz == NULL){
        return criarNo(livro);
    }

    int codigoLivro = obterCodigoLivro(livro);
    int codigoRaiz = obterCodigoLivro(raiz->livro);

    if(codigoLivro < codigoRaiz){
        raiz->esquerda = inserirNo(raiz->esquerda, livro);
    }
    else if(codigoLivro > codigoRaiz){
        raiz->direita = inserirNo(raiz->direita, livro);
    }
    else{
        printf("Codigo ja cadastrado.\n");
    }
    
    //atualizar alturas
    raiz->altura = 1 + maior(altura(raiz->esquerda),
    altura(raiz->direita));
    int fb = fatorBalanceamento(raiz);

    //reequilibrar AVL
    if (fb > 1 && codigoLivro < raiz->esquerda->livro->codigo) //caso esquerda esquerda: desequilibrado para a esquerda e código inserido menor
        return rotacaoDireita(raiz);
    
    if (fb < -1 && codigoLivro > raiz->direita->livro->codigo) //caso direita direita: desequilibrado para a direita e código inserido maior
        return rotacaoEsquerda(raiz);
    
    if (fb > 1 && codigoLivro > raiz->esquerda->livro->codigo) { //caso esquerda direita: desequilibrado para a esquerda e código inserido maior
        raiz->esquerda = rotacaoEsquerda(raiz->esquerda); //primeiro sobe o filho, se não se tornaria um caso direita direita
        return rotacaoDireita(raiz);
    }
    
    if (fb < -1 && codigoLivro < raiz->direita->livro->codigo) { //caso direita esquerda: desequilibrado para a direita e código inserido menor
        raiz->direita = rotacaoDireita(raiz->direita); //primeiro sobe o filho, se não se tornaria um caso esquerda esquerda
        return rotacaoEsquerda(raiz);
    }
    
    return raiz;
}

void inserirLivroArvore(Arvore *arvore, Livro *livro)
{
    log_trace("inserirLivroArvore");
    arvore->raiz = inserirNo(arvore->raiz, livro);
}

NoArvore *buscarNo(NoArvore *raiz, int codigo)
{
    log_trace("buscarNo");
    if(raiz == NULL){
        return NULL;
    }

    int codigoRaiz = obterCodigoLivro(raiz->livro);

    if(codigo == codigoRaiz){
        return raiz;
    }

    if(codigo < codigoRaiz){
        log_trace("buscarNo indo pra esquerda");
        return buscarNo(raiz->esquerda, codigo);
    }
    else{
        log_trace("buscarNo indo pra direita");
        return buscarNo(raiz->direita, codigo);
    }
}

Livro *buscarLivroArvore(Arvore *arvore, int codigo)
{
    log_trace("buscarLivroArvore");
    NoArvore *noLivro = (buscarNo(arvore->raiz, codigo));
    if (noLivro != NULL){
        Livro *livro = noLivro->livro;
        return livro;
    }else{
        return NULL;
    }
}

void listaremOrdem(NoArvore* no, int printDetalhes){
    if(no != NULL){
        listaremOrdem(no->esquerda, printDetalhes);
        printf("---\n");
        exibirLivro(no->livro);
        if (printDetalhes==true){
            printf("altura: %d\n", no->altura);
            if (no->esquerda != NULL){
                printf("filho à esquerda: %s\n", (no->esquerda)->livro->titulo);
            }else{
                printf("filho à esquerda: NULL\n");
            }
            if (no->direita != NULL){
                printf("filho à direita: %s\n", (no->direita)->livro->titulo);
            }else{
                printf("filho à direita: NULL\n");
            }
        }
        printf("---\n");
        listaremOrdem(no->direita, printDetalhes);
    }
    
}

void listarLivrosEmOrdem(Arvore *arvore, int printDetalhes){ 
    if(arvore == NULL || arvore->raiz == NULL){
        printf("Arvore está vazia\n");
    }
    listaremOrdem(arvore->raiz, printDetalhes);
}

void listarpreOrdem(NoArvore* no){
    if(no != NULL){
        printf("---\n");
        exibirLivro(no->livro);
        printf("altura: %d\n", no->altura);
        printf("---\n");
        listarpreOrdem(no->esquerda);
        listarpreOrdem(no->direita);
    }
    
}
void listarLivrosPreOrdem(Arvore *arvore){
    if(arvore == NULL || arvore->raiz == NULL){
        printf("Arvore está vazia\n");
    }
    listarpreOrdem(arvore->raiz);
}

void listarposOrdem(NoArvore* no){
    if(no != NULL){
        listarposOrdem(no->esquerda);
        listarposOrdem(no->direita);
        printf("---\n");
        exibirLivro(no->livro);
        printf("altura: %d\n", no->altura);
        printf("---\n");
    }
    
}
void listarLivrosPosOrdem(Arvore *arvore){
    if(arvore == NULL || arvore->raiz == NULL){
        printf("Arvore está vazia\n");
    }
    listarposOrdem(arvore->raiz);
}

void listarReservasEmOrdem(NoArvore* no, Arvore *arvore){
    if(no != NULL){
        listarReservasEmOrdem(no->esquerda, arvore);
        if ((no->reservas)->inicio!=NULL){
            printf("---\n");
            exibirReservas(no->reservas);
            printf("---\n");
        }
        listarReservasEmOrdem(no->direita, arvore);
    }
}

void listarEmprestimosEmOrdem(NoArvore* no, Arvore *arvore){
    if(no != NULL){
        listarEmprestimosEmOrdem(no->esquerda, arvore);
        printf("---\n");
        if ((no->historico)->inicio != NULL){
            printf("===livro: %s===\n", (no->livro)->titulo);
            exibirEmprestimos(no->historico);
            printf("---\n");
        }
        listarEmprestimosEmOrdem(no->direita, arvore);
    }
    
}

int contadorNo(NoArvore* no){
    int cont=0;
    if(no != NULL){
        cont++;
        cont = cont+contadorNo(no->esquerda);
        cont = cont+contadorNo(no->direita);
    }
    return cont;
}
void contagemNo(Arvore *arvore){
    int quant;
    if(arvore == NULL || arvore->raiz == NULL){
        printf("Arvore está vazia\n");
    }
    quant = contadorNo(arvore->raiz);
    printf("quantidade de nós na árvore: %d\n", quant);
    
}    

void mostrarAlturaArvore(Arvore *arvore){
    printf("altura da árvore: %d\n", arvore->raiz->altura);
}

void emprestarLivro(Arvore *arvore, int codigo, char* nomeInicial, int verbose){
    log_trace("emprestarLivro");
    NoArvore *noLivro = buscarNo(arvore->raiz, codigo);
    log_trace("buscarNo -> emprestarLivro");
    if (noLivro == NULL){
        printf("livro não encontrado");
        return;
    }
    char nome[100];
    if (strcmp(nomeInicial, "") == 0){
        printf("livro encontrado. digite seu nome: ");
        fgets(nome, sizeof(nome), stdin);
        nome[strcspn(nome, "\n")] = '\0';
        log_trace("\nnome: %s\n", nome);
    }else{
        strcpy(nome, nomeInicial);
    }
    Livro *livro = noLivro->livro;
    int resultadoEmprestimo = emprestarExemplar(livro);
    log_debug("\nresultadoEmprestimo: %d\n", resultadoEmprestimo );
    if (resultadoEmprestimo == 1){ //erro
        return;
    }else if (resultadoEmprestimo == -1){ //todos os exemplares foram pegos
        char resposta[100];
        printf("gostaria de entrar na fila de reserva para o livro? [s/n]\n");
        fgets(resposta, sizeof(resposta), stdin);
        resposta[strcspn(resposta, "\n")] = '\0';
        Reserva reserva;
        strcpy(reserva.nomeUsuario, nome);
        reserva.codigoLivro=codigo;
        limpar_buffer();
        int resultadoReserva = enfileirarReserva(noLivro->reservas, reserva);
        if (verbose==true){
            printf("reserva do livro %s feita com sucesso", livro->titulo);
        }
    }else{
        Emprestimo emprestimo;
        strcpy(emprestimo.nomeUsuario, nome);
        log_debug("nome do usuario: %s\n", emprestimo.nomeUsuario);
        emprestimo.codigoLivro=codigo;
        strcpy(emprestimo.tituloLivro, livro->titulo);
        resultadoEmprestimo=inserirEmprestimo(noLivro->historico, emprestimo);
        log_debug("noLivro->historico->inicio: %p\n", (noLivro->historico)->inicio);
        if (verbose==true){
            printf("emprestimo do livro %s feito com sucesso", livro->titulo);
        }
    }
}

void devolverLivro(Arvore *arvore, int codigo){
    NoArvore *noDevolvido = buscarNo(arvore->raiz, codigo);
    if (noDevolvido == NULL){
        printf("livro não encontrado");
        return;
    }
    Livro *devolvido = noDevolvido->livro;
    Fila *reservaDevolvido = noDevolvido->reservas;
    if (reservaDevolvido->inicio != NULL){ //tem reservas esperando: tira da reserva, bota no histórico
        Reserva reservaRemovida = desenfileirarReserva(reservaDevolvido);
        Emprestimo emprestimo;
        strcpy(emprestimo.nomeUsuario, reservaRemovida.nomeUsuario);
        emprestimo.codigoLivro = codigo;
        strcpy(emprestimo.tituloLivro, devolvido->titulo);
        int resultadoEmprestimo = inserirEmprestimo(noDevolvido->historico, emprestimo);
        
    }else{ //não tem reservas: apenas aumenta quantidade disponível
        devolverExemplar(devolvido);
    }
    
}