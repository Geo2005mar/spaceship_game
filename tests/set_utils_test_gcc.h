gcc -Wall -Werror -g -I../include -c -o set_utils_test.o set_utils_test.c
gcc set_utils_test.o ../modules/set_utils.o ../lib/k08.a ../lib/libraylib.a -o set_utils_test -lm -ldl -lpthread -lGL
./set_utils_test