#!/bin/sh

MONHOC="./monhoc.txt"

echo "Nhap ho va ten:"
read hoten

# Tao thu muc mang ten nguoi dung
if [ ! -d "$hoten" ]; then
    mkdir -p "$hoten"
    echo "Tao thu muc nguoi dung: $hoten"
else
    echo "Thu muc nguoi dung da ton tai."
fi

echo "Tao cac thu muc mon hoc: "

while read -r line || [ -n "$line" ]; do
    mamon=$(echo "$line" | tr -d "\r" | xargs)
    
    if [ -n "$mamon" ]; then
        dir="$hoten/$mamon"
        mkdir -p "$dir"
        echo "Tao thu muc: $dir"
    fi
done < "$MONHOC"

echo "Hoan tat tao thu muc cac mon hoc."

exit 0
