#!/bin/bash

make

echo "Teste MergeSort"
./ordenar.exe merge 5 2 9 1 3

echo "Teste QuickSort"
./ordenar.exe quick 10 7 8 9 1 5