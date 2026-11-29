#include <stdio.h> 
#include <stdlib.h> 
#include <string.h> 

int main(int argc, char * agrv[]){

    //verificando se a qtd de argumentos é válida 

    if(argc != 5){
        return 1
    }

    char * algoritmo = argv[1]; 
    char * arq = argv[2]; 
   
    int tamanho_pagina = atoi(argv[3]); 
    int tamanho_memoria = atoi(argv[4]); 

    // verifica os argumentos 
    
    if(strcmp(algoritmo, "FIFO") != 0 && strcmp(algoritmo, "LRU") && strcmp(algoritmo, "NRU") && strcmp(algoritmo, "Otimo") ){
        printf("Algoritmo inválido. \n"); 
        return 1; 
    
    
    }

    // verifica tamanho das páginas 

    if(tamanho_pagina != 4 && tamanho_pagina != 8) {
        printf("Tamanho de página inválido ! \n"); 
        return 1; 
    }
    
    //Verifica memória

    if(tamanho_memoria != 2 && tamanho_memoria != 4) {
        printf("Tamanho de página inválido ! \n"); 
        return 1; 
    }

    inicializa(tamanho_pagina, tamanho_memoria);      // calcula s e nFrames

    //Abrindo o arquivo 

    FILE *arquivo = fopen(arq, "r"); 

    if(arquivo == NULL){
        printf("Erro ao abrir arquivo! \n"); 
        return 1; 
    }

   
    fclose(arquivo);

    return 0;

}
