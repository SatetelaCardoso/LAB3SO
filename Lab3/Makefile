# Makefile
#
# It uses implicit rules to compile .c files using the
# values assigned to macros CC and CFLAGS
#

CC = gcc
CFLAGS = -g -Wall


prodcons: prodcons.o
	gcc -o prodcons prodcons.o -lpthread

clean:
	rm -f *.o prodcons
