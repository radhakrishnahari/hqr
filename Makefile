CC = gcc
CFLAGS = -Iinclude/ src/*
LDFLAGS = -lm

testing_pivgen :
	$(CC) $(CFLAGS) testings/testing_pivgen.c $(LDFLAGS)

testing_treewalk :
	$(CC) $(CFLAGS) testings/testing_treewalk.c $(LDFLAGS)

clean :
	rm testing_pivgen testing_treewalk
