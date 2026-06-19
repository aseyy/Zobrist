/* * Experimental Perft Benchmark: Array Copy vs Zobrist Hashing 
 * Compiler Target: C89 / ANSI C
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef unsigned long long U64;

/* Global Variables for Zobrist State Management */
U64 piece_keys[12][64];
U64 side_key;
U64 current_hash;
int board_array[64];

/* Function Prototypes */
U64 generate_random_U64(void);
void init_zobrist(void);
long perft_array(int depth);
long perft_zobrist(int depth);

/* PRNG Function */
U64 generate_random_U64(void) {
    U64 n1, n2, n3, n4;
    
    n1 = (U64)(rand() & 0xFFFF);
    n2 = (U64)(rand() & 0xFFFF);
    n3 = (U64)(rand() & 0xFFFF);
    n4 = (U64)(rand() & 0xFFFF);
    
    return n1 | (n2 << 16) | (n3 << 32) | (n4 << 48);
}

/* Initialization */
void init_zobrist(void) {
    int piece, square;
    
    for (piece = 0; piece < 12; piece++) {
        for (square = 0; square < 64; square++) {
            piece_keys[piece][square] = generate_random_U64();
        }
    }
    side_key = generate_random_U64();
    current_hash = generate_random_U64();
}

/* 1. Traditional Array Deep Copy Traversal */
long perft_array(int depth) {
    long nodes;
    int i, j;
    int piece, from_sq, to_sq;
    int temp_board[64];

    nodes = 0;
    if (depth == 0) return 1;

    for (i = 0; i < 20; i++) {
        piece = i % 12;
        from_sq = i % 64;
        to_sq = (i + 10) % 64;

        /* Deep Copy Array */
        for (j = 0; j < 64; j++) {
            temp_board[j] = board_array[j];
        }

        board_array[from_sq] = -1; 
        board_array[to_sq] = piece;

        nodes += perft_array(depth - 1);

        /* Revert Array from Copy */
        for (j = 0; j < 64; j++) {
            board_array[j] = temp_board[j];
        }
    }
    return nodes;
}

/* 2. XOR-Based Zobrist Hashing Traversal */
long perft_zobrist(int depth) {
    long nodes;
    int i;
    int piece, from_sq, to_sq;

    nodes = 0;
    if (depth == 0) return 1;

    for (i = 0; i < 20; i++) {
        piece = i % 12;
        from_sq = i % 64;
        to_sq = (i + 10) % 64;

        /* Make Move: Constant Time XOR */
        current_hash ^= piece_keys[piece][from_sq];
        current_hash ^= piece_keys[piece][to_sq];
        current_hash ^= side_key;

        nodes += perft_zobrist(depth - 1);

        /* Undo Move: Involution Property Reversal */
        current_hash ^= side_key;
        current_hash ^= piece_keys[piece][to_sq];
        current_hash ^= piece_keys[piece][from_sq];
    }
    return nodes;
}

int main(void) {
    int depth;
    clock_t start, end;
    double time_zobrist, time_array;
    long nodes;

    srand(12345);
    init_zobrist();

    for (depth = 1; depth <= 5; depth++) {
        start = clock();
        nodes = perft_array(depth);
        end = clock();
        time_array = (double)(end - start) / CLOCKS_PER_SEC;

        start = clock();
        nodes = perft_zobrist(depth);
        end = clock();
        time_zobrist = (double)(end - start) / CLOCKS_PER_SEC;
        
        /* Execution printout lines omitted for brevity */
    }
    return 0;
}
