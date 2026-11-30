#ifndef ALGORITMOS_H
#define ALGORITMOS_H

#include <stdio.h>
#include "memoria.h"

int lru(void); 
int fifo(void);
int nru(void); 
int otimo(void); 
void preparaOtimo(FILE *arquivo);

#endif