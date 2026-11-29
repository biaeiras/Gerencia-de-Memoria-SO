#include <stdio.h>
#include <stdlib.h>
#include "memoria.h"


int *tabelaPaginas;  // tabela[p] = indice do quadro, ou -1
Quadro *quadros;
int nframes = 0;
int s = 0;

void inicializa(int tam_pag_kb, int mem_mb) {
    unsigned int tam_pagina = tam_pag_kb * 1024;        // tam da pagina em bytes
    s = 0;
    while ((1u << s) < tam_pagina)     // encontra o menor valor de s para o qual 2^s e maior ou igual ao tamanho da pagina
        s++;
    nframes = (mem_mb * 1024 * 1024) / tam_pagina;     // quantidade de quadros na memoria
    
    int qtPaginas = 1u << (32 - s);
    tabelaPaginas = (int *) malloc(qtPaginas * sizeof(int));
    for (int i = 0; i < qtPaginas; i++)
        tabelaPaginas[i] = -1;

    quadros = (Quadro *) malloc(nframes * sizeof(Quadro));
    for (int i = 0; i < nframes; i++)
        quadros[i].ocupado = 0;
    return;
}

unsigned int calculaNumPag(unsigned int endereco) {
    return endereco >> s;
}