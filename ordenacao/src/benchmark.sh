#!/bin/bash

for i in 1000 5000 10000 20000 30000 50000 100000 200000 500000 1000000 2000000 10000000
do
  echo "Teste com $i elementos"
  shuf -i 1-100000 -n $i > dados.txt

  echo "MergeSort:"
  time ./ordenar.exe merge $(cat dados.txt) > /dev/null

  echo "QuickSort:"
  time ./ordenar.exe quick $(cat dados.txt) > /dev/null

  echo "----------------------"
done