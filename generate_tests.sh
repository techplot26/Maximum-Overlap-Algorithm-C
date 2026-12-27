
#!/bin/bash

for n in 10 50 100 500 1000
do
    awk -v n="$n" 'BEGIN {
        srand(664 + n)
        alphabet = "ACGT"
        source = ""

        for (i = 0; i < n * 5 + 15; i++)
            source = source substr(alphabet, int(rand() * 4) + 1, 1)

        for (i = 0; i < n; i++)
            print substr(source, i * 5 + 1, 20)
    }' > "perf_${n}.txt"

    echo "Created perf_${n}.txt"
done
