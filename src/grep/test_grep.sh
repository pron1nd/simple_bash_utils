#!/bin/bash

GREEN="\033[0;32m"
RED="\033[0;31m"
RESET="\033[0m"

COUNTER_SUCCESS=0
COUNTER_FAIL=0
DIFF_RES=""

echo "Apple" > file1.txt
echo "banana" >> file1.txt
echo "APPLE pie" >> file1.txt
echo "cherry" >> file1.txt
echo "banana split" >> file1.txt

echo "banana" > file2.txt
echo "Grape" >> file2.txt
echo "Melon" >> file2.txt

flags=("-i" "-v" "-c" "-l" "-n")

echo "=== STARTING S21_GREP TESTS ==="

run_grep_test() {
    local options="$1"
    local pattern="$2"
    local files="$3"
    
    ./s21_grep $options "$pattern" $files > s21_res.txt
    grep $options "$pattern" $files > sys_res.txt
    
    DIFF_RES=$(diff s21_res.txt sys_res.txt)
    
    if [ -z "$DIFF_RES" ]; then
        ((COUNTER_SUCCESS++))
        echo -e "Flags '$options' Pattern '$pattern' Files '$files': ${GREEN}SUCCESS${RESET}"
    else
        ((COUNTER_FAIL++))
        echo -e "Flags '$options' Pattern '$pattern' Files '$files': ${RED}FAIL${RESET}"
        echo "Difference:"
        echo "$DIFF_RES"
    fi
    rm -f s21_res.txt sys_res.txt
}

run_grep_test "" "banana" "file1.txt"
run_grep_test "" "Apple" "file1.txt"

for flag in "${flags[@]}"; do
    run_grep_test "$flag" "banana" "file1.txt"
    run_grep_test "$flag" "Apple" "file1.txt"
done

run_grep_test "" "banana" "file1.txt file2.txt"
run_grep_test "-i" "apple" "file1.txt file2.txt"
run_grep_test "-v" "banana" "file1.txt file2.txt"
run_grep_test "-c" "banana" "file1.txt file2.txt"
run_grep_test "-l" "banana" "file1.txt file2.txt"
run_grep_test "-n" "banana" "file1.txt file2.txt"

run_grep_test "-in" "apple" "file1.txt file2.txt"
run_grep_test "-cv" "banana" "file1.txt file2.txt"
run_grep_test "-iv" "apple" "file1.txt"
run_grep_test "-cl" "banana" "file1.txt file2.txt"

run_grep_test "-e banana -e cherry" "" "file1.txt"
run_grep_test "-e Apple -i" "" "file1.txt file2.txt"

rm -f file1.txt file2.txt

echo "=============================="
echo -e "Total Success: ${GREEN}$COUNTER_SUCCESS${RESET}"
echo -e "Total Failures: ${RED}$COUNTER_FAIL${RESET}"
echo "=============================="

if [ $COUNTER_FAIL -ne 0 ]; then
    exit 1
fi
