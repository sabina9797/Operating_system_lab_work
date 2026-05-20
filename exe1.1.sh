#!/bin/bash

echo "Input marks of Course 1:"
read sub1

echo "Input marks of Course 2:"
read sub2

echo "Input marks of Course 3:"
read sub3

average=$(echo "scale=2; ($sub1 + $sub2 + $sub3)/3" | bc)

echo "Calculated Average = $average"

if (($(echo "$average >= 80" | bc -l) ))
then
    echo "Result Grade: A+"

elif (($(echo "$average >= 60" | bc -l) ))
then
    echo "Result Grade: B"

else
    echo "Result Grade: Fail"
fi