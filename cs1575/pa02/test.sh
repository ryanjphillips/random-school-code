#!/bin/bash
g++ --std=c++11 .admin_files/mem_test.cpp -o student_code

valgrind --log-file=mem_test_report ./student_code
noleaks=$(grep "no leaks are possible" mem_test_report | wc -l)

if [[ $noleaks -eq 0 ]]; then
custom_test_score=0
echo "memory leaks present!"
else
custom_test_score=100
echo "no leaks, great job!"
fi
