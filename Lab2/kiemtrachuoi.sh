#!/bin/sh

echo "Nhap chuoi can tim:"
read str

match_files=0

for file in *.txt; do
    if [ ! -f "$file" ]; then
        continue
    fi

    if grep -q "$str" "$file"; then
        echo "Ket qua: Chuoi '$str' TON TAI trong file $file."
	match_files=1
    fi
done

if [ "$match_files" -eq 0 ]; then
    echo "Khong co file .txt nao trong thu muc chua chuoi: '$str'."
    exit 1
fi

exit 0
