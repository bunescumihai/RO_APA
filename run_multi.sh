#!/bin/bash

OUTPUT="rez_multi.csv"
> $OUTPUT   # golire fisier

echo "test,2proc,3proc,4proc" >> $OUTPUT

for i in {1..9}
do
    echo "Running test$i..."

    # 2 procese
    r2=$(mpirun -np 2 multi test$i)

    # 3 procese
    r3=$(mpirun -np 3 multi test$i)

    # 4 procese
    # r4=$(mpirun -np 4 multi test$i)

    echo "test$i,$r2,$r3,$r4" >> $OUTPUT
done

echo "Done. Results saved in $OUTPUT"
