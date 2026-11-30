#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "memoria.h"
#include "algoritmos.h"


int fifo(void) {
    unsigned long menorTempo = ULONG_MAX;
    int quadro = -1;
    for (int i = 0; i < nframes; i++) {
        if(quadros[i].ocupado == 1 && quadros[i].chegada < menorTempo) {
                menorTempo = quadros[i].chegada;
                quadro = i;
        }
    }
    return quadro;
}