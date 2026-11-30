#include "algoritmos.h"

int nru(void){
    int menorClasse = 4 ; //as classes possíveis são de 0 a 3 
    int quadroEscolhido = -1; 

    for(int i = 0 ; i < nframes; i++){
        //ocupado == 1 significa que o quadro está ocupado
        if(quadros[i].ocupado == 1){
            //calcula a classe
            int classe = 2 *quadros[i].R + quadros[i].M; 

            if(classe < menorClasse){
                menorClasse = classe; 
                quadroEscolhido = i; 

            }

        }
    }

    return quadroEscolhido; 
; 

}