SUCCESS=0
FAIL=0
DIFF_RES=""

echo "Hello World" > test1.txt
echo -e "1\n2\n\n\n3\n\t\n4" > test2.txt
echo -e "   space line\n\nnext line" > test3.txt
echo -n "Last line without newline" > test4.txt

declare -a tests=(
    "test1.txt"
    "test2.txt"
    "-b test2.txt"
    "-e test2.txt"
    "-n test2.txt"
    "-s test2.txt"
    "-t test2.txt"
    "-v test2.txt"
    "-be test2.txt"
    "-nst test2.txt"
    "-b -e -n -s -t -v test2.txt"
    "test1.txt test2.txt test3.txt"
    "-n test4.txt"
    "-s test1.txt test4.txt"
)

declare -a gnu=(
    "--number test2.txt"
    "--number-nonblank test2.txt"
    "--squeeze-blank test2.txt"
)

run_test() {
    param=$1
    ./s21_cat $param > s21_res.log
    cat $param > sys_res.log
    DIFF_RES="$(diff -s s21_res.log sys_res.log)"
    
    if [ "$DIFF_RES" == "Files s21_res.log and sys_res.log are identical" ]
    then
        (( SUCCESS++ ))
        echo -e "[SUCCESS] cat $param"
    else
        (( FAIL++ ))
        echo -e "[FAIL] cat $param"

    fi
    rm s21_res.log sys_res.log
}

echo "--- RUNNING BASIC TESTS ---"
for i in "${tests[@]}"
do
    run_test "$i"
done

echo "--- RUNNING GNU TESTS ---"
for i in "${gnu[@]}"
do
    run_test "$i"
done

echo "--- FINAL RESULT ---"
echo "SUCCESS: $SUCCESS"
echo "FAIL: $FAIL"

rm test1.txt test2.txt test3.txt test4.txt

if [ $FAIL -ne 0 ]; then
    exit 1
fi
