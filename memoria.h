#ifndef MEMORIA_H
#define MEMORIA_H

typedef struct{
    unsigned int pagina; 
    int R; 
    int M; 
    unsigned long ultimo_acesso; 
    unsigned long chegada; 
    int ocupado; 
} Quadro; 

extern int *tabelaPaginas;
extern Quadro *quadros;
extern int nframes;
extern int s;

void inicializa(int tam_pag_kb, int mem_mb);
unsigned int calculaNumPag(unsigned int endereco);

#endif