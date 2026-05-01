#!/bin/bash

# fisier rezultat
OUTPUT="rez_single.csv"
> $OUTPUT   # golire fisier

for i in {1..9}
do
    echo "Running test$i..."

    result=$(./single test$i)

    echo "test$i,$result" >> $OUTPUT
done

echo "Done. Results saved in $OUTPUT"
