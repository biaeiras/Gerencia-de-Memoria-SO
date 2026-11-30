#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "memoria.h"
#include "algoritmos.h"

unsigned long *proximo = NULL;

void preparaOtimo(FILE *arquivo) {
    unsigned long capacidade = 1000000;
    unsigned long n = 0;
    unsigned int *paginas = (unsigned int *) malloc(capacidade * sizeof(unsigned int));

    unsigned int endereco;
    char operacao;

    while (fscanf(arquivo, "%x %c", &endereco, &operacao) == 2) {
        if (n == capacidade) {          // se o vetor estiver cheio, dobra o tamanho
            capacidade *= 2;
            paginas = (unsigned int *) realloc(paginas, capacidade * sizeof(unsigned int));
        }
        paginas[n] = calculaNumPag(endereco);   // guarda a página desse acesso
        n++;
    }

    proximo = (unsigned long *) malloc(n * sizeof(unsigned long));

    long tam = 1u << (32 - s);
    unsigned long *ultimo_visto = (unsigned long *) malloc(tam * sizeof(unsigned long));

    for (long i = 0; i < tam; i++)
        ultimo_visto[i] = ULONG_MAX;

    for (long i = n - 1; i >= 0; i--) {
        proximo[i] = ultimo_visto[paginas[i]];
        ultimo_visto[paginas[i]] = i;
    }

    free(paginas);
    free(ultimo_visto);
    rewind(arquivo);
}

int otimo(void) {
    unsigned long maiorProx = 0;
    int quadro = -1;
    for (int i = 0; i < nframes; i++) {
        if(quadros[i].ocupado == 1 && quadros[i].proximoUso > maiorProx) {
                maiorProx = quadros[i].proximoUso;
                quadro = i;
        }
    }
    return quadro;
}