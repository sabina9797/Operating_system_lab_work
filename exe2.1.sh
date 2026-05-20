#!/bin/bash

# Take input from user
echo "Please enter a positive integer:"
read value

# Check negative number
if [ $value -lt 0 ]
then
    echo "Invalid input! Factorial is not defined for negative numbers."
    exit 1
fi

result=1
counter=1

# Loop for factorial calculation
while [ $counter -le $value ]
do
    result=$((result * counter))
    counter=$((counter + 1))
done

echo "Factorial of $value = $result"