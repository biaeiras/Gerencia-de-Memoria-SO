#!/bin/bash

#compila o simulador 

gcc -O2 -Wall  -std=c11 main.c memoria.c fifo.c lru.c nru.c otimo.c -o sim-virtual || exit 1

#criando o csv com cabeçalho 

echo "programa,algoritmo,pagina_KB,memoria_MB,page_faults,paginas_sujas" > resultados.csv

#excutadando as combinações

for log in compilador compressor matriz simulador;do

    [ -f "$log.log" ] || {
        echo "Arquivo $log.log nao encontrado!"
        continue
    }

    for alg in LRU NRU FIFO Otimo; do 
        for pg in 4 8;do
            for mem in 2 4; do

                echo ""
                echo "Executando: $log.log - $alg - ${pg}KB - ${mem}MB"
                out=$(./sim-virtual "$alg" "$log.log" "$pg" "$mem")

                # Mostra os prints do simulador no terminal
                echo "$out"

                # Extrai os resultados
                pf=$(echo "$out" | grep "Faltas de Paginas" | awk '{print $NF}')
                wr=$(echo "$out" | grep "Paginas Escritas" | awk '{print $NF}')

                # Salva no CSV
                echo "$log,$alg,$pg,$mem,$pf,$wr" >> resultados.csv

            done
        done
    done
done
echo ""
echo "Simulacoes concluidas!"