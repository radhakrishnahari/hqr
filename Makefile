CC = gcc
CFLAGS = -Iinclude -Wall -g3
LDFLAGS = -lm
LIBHQR=src/libhqr.a

default: testing_pivgen testing_treewalk testing_treedraw

src/queue.o:           include/queue.h include/common.h
src/libhqr.o:          include/common.h include/libhqr.h
src/libhqr_dbg.o:      include/common.h include/libhqr.h
src/libhqr_systolic.o: include/common.h include/libhqr.h
src/treewalk.o:        include/common.h include/libhqr.h include/queue.h
src/treedraw.o:        include/common.h include/libhqr.h include/libdraw.h

$(LIBHQR): src/libhqr.o src/libhqr_dbg.o src/libhqr_systolic.o src/treewalk.o src/queue.o src/treedraw.o
	ar cr $@ $^

%.o : %.c
	$(CC) -c $< -o $@ $(CFLAGS)

testing_pivgen : testings/testing_pivgen.o ${LIBHQR}
	$(CC) -o $@ $^ $(CFLAGS) $(LDFLAGS)

testing_treewalk : testings/testing_treewalk.c ${LIBHQR}
	$(CC) -o $@ $^ $(CFLAGS) $(LDFLAGS)

testing_treedraw : testings/testing_treedraw.o ${LIBHQR}
	$(CC) -o $@ $^ $(CFLAGS) $(LDFLAGS)

clean :
	rm -f include/*~
	rm -f src/*.o src/*~
	rm -f testings/*.o testings/*~

cleanall: clean
	rm -f ${LIBHQR}
	rm -f testing_pivgen testing_treewalk testing_treedraw tree.svg
