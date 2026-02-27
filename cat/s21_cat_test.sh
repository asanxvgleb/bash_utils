#!/bin/bash
rm test.txt
touch test.txt
test_file="test.txt"
make clean
make
echo -e "test\thello\n\n\ntext" > $test_file
flags=("" "-b" "-e" "-n" "-s" "-t" "-T" "-E" "-nb" "-sE" "-nbsET")

for i in "${!flags[@]}"; do
  flag="${flags[$i]}"
  echo "test $((i+1)) with flag '$flag'"
  diff <(cat $flag "$test_file") <(./s21_cat $flag "$test_file")
  if [ $? -eq 0 ]; then
    echo "test $((i+1)) passed"
  else
    echo "test $((i+1)) failed"
  fi
done
