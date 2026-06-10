#ifndef FILA_H
#define FILA_H

typedef struct Reserva {
    char nomeUsuario[100];
    int codigoLivro;
} Reserva;
typedef struct NoFila {
    Reserva reserva;
    struct NoFila *proximo;
} NoFila;

typedef struct Fila {
    NoFila *inicio;
    NoFila *fim;
} Fila;

Fila *criarFila();

int enfileirarReserva(Fila *fila, Reserva reserva);

Reserva desenfileirarReserva(Fila *fila);

int filaVazia(Fila *fila);

int exibirReservas(Fila *fila);

#endif