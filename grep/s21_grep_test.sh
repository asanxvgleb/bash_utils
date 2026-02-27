#!/bin/bash

make clean
make
touch test.txt test2.txt
echo -e "error test 1\nError test 1\nhello test 1\nHello test 1" > test.txt
touch test2.txt
echo -e "error test 2\nError test 2\nhello test 2\nHello test 2" > test2.txt
test_file="test.txt"
test_file2="test2.txt"
flags=("" "-e" "-i" "-v" "-c" "-l" "-n" "-iv" "-in") 
patterns=("error")

for flag in "${flags[@]}"; do
  for pattern in "${patterns[@]}"; do
    echo "test with flag '$flag' and pattern '$pattern'"
    if [ -z "$flag" ]; then
      diff <(grep "$pattern" "$test_file") <(./s21_grep "$pattern" "$test_file")
    else
      diff <(grep $flag "$pattern" "$test_file") <(./s21_grep $flag "$pattern" "$test_file")
    fi
    if [ $? -eq 0 ]; then
      echo "passed"
    else
      echo "failed"
    fi
  done
done
echo "test with 2 patterns"
diff <(grep -e error -e hello $test_file) <(./s21_grep -e error -e hello $test_file)
if [ $? -eq 0 ]; then
    echo "test passed"
  else
    echo "test failed"
  fi
echo "test with 2 patterns and 2 files"
diff <(grep -e error -e hello $test_file $test_file2) <(./s21_grep -e error -e hello $test_file $test_file2)
if [ $? -eq 0 ]; then
    echo "test passed"
  else
    echo "test failed"
  fi
echo "test flag -l with 2 files"
diff <(grep -l hello $test_file $test_file2) <(./s21_grep -l hello $test_file $test_file2)
if [ $? -eq 0 ]; then
    echo "test passed"
  else
    echo "test failed"
  fi