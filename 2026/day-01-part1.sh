sort day-01-big.txt  | uniq -c | sort -r | head -3 | (sed -e 's/ *[0-9]* *\([0-9]*\)$/\1 */'; echo 1) | fmt | bc
