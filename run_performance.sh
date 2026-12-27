
#!/bin/bash

mkdir -p Test_Results

for n in 100 500 1000
do
    for trial in 1 2 3
    do
        echo "Testing $n fragments - Trial $trial"

        time ./test.exe "perf_${n}.txt" \
            > "Test_Results/result_${n}_${trial}.txt"

        grep -E 'Length:|Verified:' \
            "Test_Results/result_${n}_${trial}.txt"
    done
done

####to run this file in terminal type the following command  "bash run_performance.sh"