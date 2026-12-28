# the two example solver plugins and one test (Linux and Mac)

CC = cc
CFLAGS = -Wall -O3 -fPIC -I ../../src

all: libccx_direct.so libccx_iterative.so libccx_rigidbody.so

libccx_%.so: %.c ../../src/solverplugin.h
	$(CC) $(CFLAGS) -shared -o $@ $< -lm
