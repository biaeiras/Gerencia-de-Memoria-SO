#include "algoritmos.h"

//função de substituição, em memoria.c a função carregaPagina fica responsável por colocar a página no frame, caso esteja cheio, o algoritmo solicitado é chamado e retorna o indice para substituição

int lru(void){
    int indiceMenor = -1 ; //nenhum quadro foi encontrado ainda
    unsigned long menorInstante = 0; 

    for(int i = 0 ; i < nframes; i++){
        //ocupado == 1 significa que o quadro está ocupado
        if(quadros[i].ocupado == 1){

            if(indiceMenor == -1 || quadros[i].ultimo_acesso < menorInstante){
                menorInstante =  quadros[i].ultimo_acesso; 
                indiceMenor = i; 
            }
        }
    }

    return indiceMenor; 

}