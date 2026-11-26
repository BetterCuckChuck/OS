#!/bin/sh

MSSV="25521588"

echo "Nhap Ho va Ten: "
read hoTen

echo "Nhap MSSV"
read mssv

while [ "$mssv" != "$MSSV" ]; do
 echo "Sai MSSV. Vui long nhap lai."
 read mssv
done

echo "Ho va Ten: $hoTen"
echo "MSSV: $mssv"
