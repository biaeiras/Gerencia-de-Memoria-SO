
#include <stdio.h>
#include "algoritmos.h"

int main() {

    // Simulando uma memória com 4 quadros
    nframes = 4;

   Quadro memoriaTeste[4] = {
    {10, 1, 0, 2,  1, 1},
    {20, 1, 0, 12, 2, 1},
    {30, 1, 0, 3,  3, 1},
    {40, 1, 0, 8,  4, 1}
    };

    // Usando a memória de teste
    quadros = memoriaTeste;

    int escolhido = lru();

    printf("Quadro escolhido: %d\n", escolhido);
    printf("Pagina removida: %u\n", quadros[escolhido].pagina);

    return 0;
}
