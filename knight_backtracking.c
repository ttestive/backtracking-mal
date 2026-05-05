#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

// Function to print the solution
void printSolution(int **board, int N) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%2d ", board[i][j]);
        }
        printf("\n");
    }
}

// Check if the move is valid
bool isSafe(int x, int y, int **board, int N) {
    return (x >= 0 && x < N && y >= 0 && y < N && board[x][y] == -1);
}

// momento em que deve ocorrer o retrocesso pois ele verifica se a quantidade de k ainda é menor que 8, o definido inicialmente no topo
// validando as percorridas para nao efetuar sabendo ja do resultado e assim executando o backtrack
bool solveKnightTourUtil(int x, int y, int movei, int **board, int xMove[], int yMove[], int N) {
    if (movei == N * N) {
        return true;
    }

    for (int k = 0; k < 8; k++) {
        int nextX = x + xMove[k];
        int nextY = y + yMove[k];
        if (isSafe(nextX, nextY, board, N)) {
            board[nextX][nextY] = movei;
            if (solveKnightTourUtil(nextX, nextY, movei + 1, board, xMove, yMove, N)) {
                return true;
            } else {
                board[nextX][nextY] = -1; // especificamente aqui o retrocesso
            }
        }
    }

    return false;
}

// modificaçao adicional para conseguir decidir onde quero que o cavalo inicie no tabuleiro
bool solveKnightTour(int N, int startX, int startY) {
    // Alocação dinâmica da matriz
    int **board = (int **)malloc(N * sizeof(int *));
    for (int i = 0; i < N; i++) {
        board[i] = (int *)malloc(N * sizeof(int));
    }

    // Inicializa o tabuleiro
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            board[i][j] = -1;
        }
    }

    //movimentos possiveis para o cavalo
    int xMove[8] = {2, 1, -1, -2, -2, -1, 1, 2};
    int yMove[8] = {1, 2, 2, 1, -1, -2, -2, -1};

    // Validação da posição inicial
    if (startX < 0 || startX >= N || startY < 0 || startY >= N) {
        printf("Posição inicial inválida! Use valores entre 0 e %d.\n", N - 1);
        // Libera a memória alocada
        for (int i = 0; i < N; i++) {
            free(board[i]);
        }
        free(board);
        return false;
    }

    // inicia em uma casa especifica o cavalo
    board[startX][startY] = 0;

    if (!solveKnightTourUtil(startX, startY, 1, board, xMove, yMove, N)) {
        printf("Solution does not exist\n");
        // Libera a memória alocada
        for (int i = 0; i < N; i++) {
            free(board[i]);
        }
        free(board);
        return false;
    } else {
        printSolution(board, N);
        // Libera a memória alocada
        for (int i = 0; i < N; i++) {
            free(board[i]);
        }
        free(board);
    }

    return true;
}

int main() {
    int N = 5; // Tamanho do tabuleiro
    int startX = 3; // linha em que o cavalo vai iniciar
    int startY = 3; // coluna em que o cavalo vai iniciar
    
    printf("Knight's Tour em um tabuleiro %dx%d\n", N, N);
    printf("Starting Knight's Tour at position (%d, %d):\n\n", startX, startY);
    
    solveKnightTour(N, startX, startY);

    return 0;
}