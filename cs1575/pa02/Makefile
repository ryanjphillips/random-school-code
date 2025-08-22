.PHONY = format cppcheck

CC = g++
valgrindFile = valgrind.txt
FLAGS = --std=c++11
SRC = main.cpp 
HPP = MyVector.hpp

make.out: ${SRC}
	$(CC) $(FLAGS) $^ -o $@ 

debug.out: ${SRC}
	$(CC) $(FLAGS) -g $^ -o $@ 

format: ${SRC} ${HPP}
	clang-format -i $^
 
gdb: debug.out 
	gdb --args ./debug.out 

valgrind.txt: debug.out make.out
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --verbose --log-file=${valgrindFile} make.out

valgrind-check: debug.out make.out
	valgrind --log-file=mem_test_report make.out 

cppcheck:
	 cppcheck --enable=all --error-exitcode=1 --language=c++ ./*.cpp ./*.h ./*.hpp
