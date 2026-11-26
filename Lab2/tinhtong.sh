#!/bin/sh

echo "Nhap so n (n >= 10):"
read n

while [ "$n" -lt 10 ]; do
 echo "n nho hon 10, vui long nhap lai."
 read n
done

sum=0
i=1

while [ "$i" -lt "$n" ]; do
 sum=$(( $sum + i  ))
 i=$(( $i + 1 ))
done

echo "Tong tu 1 den $n: $sum"
