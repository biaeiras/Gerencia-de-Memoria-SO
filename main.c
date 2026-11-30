#include <stdio.h> 
#include <stdlib.h> 
#include <string.h> 
#include "memoria.h"
#include "algoritmos.h"
#define INTERVALO_NRU 1000

int main(int argc, char * argv[]){

    //verificando se a qtd de argumentos é válida 

    if(argc != 5){
        printf("Quantidade de argumentos deve ser 4.\n");
        return 1;
    }

    char * algoritmo = argv[1]; 
    char * arq = argv[2]; 
   
    int tamanho_pagina = atoi(argv[3]); 
    int tamanho_memoria = atoi(argv[4]); 

    // verifica os argumentos 
    
    if(strcmp(algoritmo, "FIFO") && strcmp(algoritmo, "LRU") && strcmp(algoritmo, "NRU") && strcmp(algoritmo, "Otimo") ){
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
        printf("Tamanho de memória inválido ! \n"); 
        return 1; 
    }

    inicializa(tamanho_pagina, tamanho_memoria);      // calcula s e nFrames, inicializa vetor de quadros e tabela de paginas

    pageFaults = 0; 
    paginasSujas = 0; 
    
    //Abrindo o arquivo 

    FILE *arquivo = fopen(arq, "r"); 

    if(arquivo == NULL){
        printf("Erro ao abrir arquivo! \n"); 
        return 1; 
    }

    if (strcmp(algoritmo, "Otimo") == 0)        // Le o arquivo inteiro antes de fazer o algoritmo otimo
        preparaOtimo(arquivo);

    printf("Executando o simulador...\n");
    unsigned long tempo = 0;
    unsigned int endereco;
    char operacao;
    while (fscanf(arquivo, "%x %c", &endereco, &operacao) == 2) {
        unsigned int pagina = calculaNumPag(endereco);      // calcular o numero da pagina necessaria
        int quadro = buscaQuadro(pagina);                   // buscar se a pagina ja esta em um quadro na memoria 

        if (quadro == -1) {         // page fault
            pageFaults++;
            quadro = buscaQuadroLivre();        // busca se existe quadro livre para alocar

            if (quadro == -1) {                 // vai precisar eliminar algum, de acordo com o algoritmo
                if (strcmp(algoritmo, "FIFO") == 0)
                    quadro = fifo();
                else if (strcmp(algoritmo, "LRU") == 0)
                    quadro = lru();
                else if (strcmp(algoritmo, "NRU") == 0)
                    quadro = nru();
                else
                    quadro = otimo();
                liberaQuadro(quadro);
            }
            carregaPagina(quadro, pagina, tempo);
        }
        registraAcesso(quadro, operacao, tempo);

        tempo++;

        if(strcmp(algoritmo, "NRU") == 0 && tempo % INTERVALO_NRU == 0){
            zeraBitsR(); 
        }
        
    }

    fclose(arquivo);
    printf("Arquivo de entrada: %s\n", arq);
    printf("Tamanho da memoria fisica: %d MB\n", tamanho_memoria);
    printf("Tamanho das paginas: %d KB\n", tamanho_pagina); 
    printf("Algoritmo de substituicao: %s\n", algoritmo); 
    printf("Numero de Faltas de Paginas: %ld\n", pageFaults); 
    printf("Numero de Paginas Escritas: %ld\n", paginasSujas); //variavel global de memoria

    free(tabelaPaginas); 
    free(quadros);
    free(proximo); 

    return 0;

}
