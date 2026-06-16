#include <stdio.h>
#include <string.h>
#include "livro.h"
#include "arvore.h"
#include "fila.h"
#include "lista.h"
#include "log.h"

void gerarArvorePreMontada(Arvore *arvore){
    Livro *novoLivro = criarLivro(001, "memórias póstumas de Brás Cubas", "Machado de Assis", 1880, 6);
    inserirLivroArvore(arvore, novoLivro);
    Livro *novoLivro2 = criarLivro(002, "sociedade esportiva Palmeiras 1924-2024", "Bonfim Amaro Junior", 2024, 10);
    inserirLivroArvore(arvore, novoLivro2);
    Livro *novoLivro3 = criarLivro(003, "O cortiço", "Aluísio Azevedo", 1890, 3);
    inserirLivroArvore(arvore, novoLivro3);
    Livro *novoLivro4 = criarLivro(004, "Gachiakuta Vol.01", "Kei Urana", 2022, 1);
    inserirLivroArvore(arvore, novoLivro4);
    /*estrutura com implementação correta:
    
                    sociedade esportiva Palmeiras 1924-2024(código 2)
                    /                                      \
                   /                                        \
    memórias póstumas de Brás Cubas(código 1)           O cortiço(código 3)
                                                              \
                                                               \
                                                        Gachiakuta Vol.01(código 4)
    */
    emprestarLivro(arvore, 1, "jose", false);
    emprestarLivro(arvore, 001, "alberto", false);
    emprestarLivro(arvore, 2, "pneumoultramicroscopicosilicovulcanoconiotico", false);
    emprestarLivro(arvore, 4, "L", false);
}

void voltar(){
    limpar_buffer();
    printf("Pressione enter para voltar ao menu\n");
    getchar(); 
    
}

int main(){
    log_set_quiet(true); //deixar false para ver mensagens de TRACE para identificar em quais funcões o programa está entrando
    Arvore *biblioteca = criarArvore();
    gerarArvorePreMontada(biblioteca);
    Fila *fila = criarFila();
    Lista *historico = criarLista();

    int opcao;

    do {

        printf("1 - Cadastrar livro\n");
        printf("2 - Buscar livro por codigo\n");
        printf("3 - Listar livros em ordem crescente de codigo\n");
        printf("4 - Listar livros em pre-ordem\n");
        printf("5 - Listar livros em pos-ordem\n");
        printf("6 - Realizar emprestimo de livro\n");
        printf("7 - Devolver livro\n");
        printf("8 - Exibir fila de reservas\n");
        printf("9 - Exibir historico de emprestimos\n");
        printf("10 - Exibir quantidade de livros cadastrados\n");
        printf("11 - Exibir altura da arvore\n");
        printf("0 - Sair\n");

        scanf("%d", &opcao);

        switch(opcao) {

            case 1: {
                int cod,ano,qtd;
                char tit[100];
                char aut[100];
                printf("Digite o código do livro:\n");
                scanf("%d",&cod);
                limpar_buffer();
                printf("Digite o título do livro:\n");
                fgets(tit, sizeof(tit), stdin);
                tit[strcspn(tit, "\n")] = '\0';
                printf("Digite o nome do autor:\n");
                fgets(aut, sizeof(aut), stdin);
                aut[strcspn(aut, "\n")] = '\0';
                printf("Digite o ano:\n");
                scanf("%d",&ano);
                limpar_buffer();
                printf("Digite a quantidade total de livros:\n");
                scanf("%d",&qtd);
                limpar_buffer();
                Livro *novoLivro = criarLivro(cod, tit, aut, ano, qtd);
                int resultado = exibirLivro(novoLivro);
                inserirLivroArvore(biblioteca, novoLivro);
                voltar();
                break;
            }
            case 2:{
                int cod;
                printf("Digite o código do livro que deseja:\n");
                scanf("%d",&cod);
                Livro *encontradoLivro = buscarLivroArvore(biblioteca,cod);
                int resultado = exibirLivro(encontradoLivro);
                voltar();
                break;
            }    
            case 3:
                listarLivrosEmOrdem(biblioteca, true); //mude para true para ver altura, filhos esquerdo e direito de cada nó
                voltar();
                break;
                
            case 4:
                listarLivrosPreOrdem(biblioteca);
                voltar();
                break;
                
            case 5:
                listarLivrosPosOrdem(biblioteca);
                voltar();
                break;
                
           case 6:{
               int codigo;
               printf("Digite o código do livro desejado: ");
               scanf("%d", &codigo);
               limpar_buffer();
               emprestarLivro(biblioteca, codigo, "", true);
               voltar();
               break;
            }
            case 7:{
                int codigo;
                printf("Digite o codigo do livro:\n");
                scanf("%d",&codigo);
                devolverLivro(biblioteca, codigo);
                voltar();
            }
            
                break;
            
            case 8:
                listarReservasEmOrdem(biblioteca->raiz, biblioteca);
                voltar();
                break;
            
            case 9:
                listarEmprestimosEmOrdem(biblioteca->raiz, biblioteca);
                voltar();
                break;
            
            case 10:
                contagemNo(biblioteca);
                voltar();
                break;
            
            case 11:
                mostrarAlturaArvore(biblioteca);
                voltar();
                break;
              
        }                                    
        
    } while(opcao != 0);

    return 0;
}