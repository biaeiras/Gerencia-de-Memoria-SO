#include <stdio.h>
#include <stdlib.h>
#include "memoria.h"


int *tabelaPaginas;  // tabela[p] = indice do quadro, ou -1
Quadro *quadros;
int nframes = 0;
int s = 0;
long pageFaults = 0;         // page faults
long paginasSujas = 0;   // páginas sujas escritas de volta


void inicializa(int tam_pag_kb, int mem_mb) {       // inicializa variaveis e aloca espacos necessarios
    unsigned int tam_pagina = tam_pag_kb * 1024;        // tam da pagina em bytes
    s = 0;
    while ((1u << s) < tam_pagina)     // encontra o menor valor de s para o qual 2^s eh maior ou igual ao tamanho da pagina
        s++;
    nframes = (mem_mb * 1024 * 1024) / tam_pagina;     // quantidade de quadros na memoria
    
    int qtPaginas = 1u << (32 - s);
    tabelaPaginas = (int *) malloc(qtPaginas * sizeof(int));
    if(tabelaPaginas == NULL){
        printf("Erro ao alocar tabela de páginas! \n"); 
        exit(1); 
    }
    for (int i = 0; i < qtPaginas; i++)
        tabelaPaginas[i] = -1;

    quadros = (Quadro *) malloc(nframes * sizeof(Quadro));
    for (int i = 0; i < nframes; i++) {
        quadros[i].ocupado = 0;
        quadros[i].R = 0;
        quadros[i].M = 0;
        quadros[i].ultimo_acesso = 0;
        quadros[i].chegada = 0;
        quadros[i].proximoUso = 0;
    }
    return;
}

unsigned int calculaNumPag(unsigned int endereco) {
    return endereco >> s;
}

int buscaQuadro(unsigned int pagina) {
    return tabelaPaginas[pagina];       // quadro onde a pagina esta, e se nao estiver em nenhum, eh -1
}

void registraAcesso(int quadro, char operacao, unsigned long tempo) {
    quadros[quadro].R = 1;
    quadros[quadro].ultimo_acesso = tempo;

    if (operacao == 'W')
        quadros[quadro].M = 1;

    if (proximo != NULL)
        quadros[quadro].proximoUso = proximo[tempo];
    return;
}

void carregaPagina(int quadro, unsigned int pagina, unsigned long tempo) {
    quadros[quadro].pagina = pagina;
    quadros[quadro].chegada = tempo;
    quadros[quadro].ocupado = 1;
    quadros[quadro].R = 0;
    quadros[quadro].M = 0;
    tabelaPaginas[pagina] = quadro;
    return;
}


int buscaQuadroLivre() {       // devolve o índice do primeiro quadro com ocupado == 0, ou -1 se não há
    for (int i = 0; i < nframes; i++) {
        if (quadros[i].ocupado == 0)
            return i;
    }
    return -1;
}

void liberaQuadro(int quadro) {
    if (quadros[quadro].M == 1) 
        paginasSujas++;
    tabelaPaginas[quadros[quadro].pagina] = -1;
    quadros[quadro].ocupado = 0;
}

void zeraBitsR(void) {
    for (int i = 0; i< nframes ; i++){
        if(quadros[i].ocupado == 1){
            quadros[i].R = 0; 
        }
    }
}