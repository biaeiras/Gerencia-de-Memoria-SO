#ifndef MEMORIA_H
#define MEMORIA_H

typedef struct{
    unsigned int pagina; 
    int R; 
    int M; 
    unsigned long ultimo_acesso; 
    unsigned long chegada; 
    int ocupado; 
    unsigned long proximoUso;   // apenas para o algoritmo otimo
} Quadro; 

extern int *tabelaPaginas;
extern Quadro *quadros;
extern int nframes;
extern int s;
extern long pageFaults;
extern long paginasSujas;
extern unsigned long *proximo;


void inicializa(int tam_pag_kb, int mem_mb);
unsigned int calculaNumPag(unsigned int endereco);
int buscaQuadro(unsigned int pagina);
void registraAcesso(int quadro, char operacao, unsigned long tempo);
void carregaPagina(int quadro, unsigned int pagina, unsigned long tempo);
int buscaQuadroLivre();
void liberaQuadro(int quadro);
void zeraBitsR(void); 

#endif