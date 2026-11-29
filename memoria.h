#ifndef MEMORIA_H
#ifndef MEMORIA_H

typedef struct{
    unsigned int pagina; 
    int R; 
    int M; 
    unsigned long ultimo_acesso; 
    unsigned long chegada; 
    int ocupado; 
}Quadro; 

#endif

