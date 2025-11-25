# Copyright 02/04/2000 Sun Microsystems, Inc. All Rights Reserved
#
# Makefile for Sparc maGchine

ARCH = -xarch=native
#ARCH = -xarch=v8
#ARCH = -xarch=v9

FC     = f95
CC     = cc

TARGET    = cachetest

OBJ    = main.o dgemv.o dgemv_opt.o dgemv_hi.o

TIMERS = wtime.o

default all: 
	@$(MAKE) $(TARGET)

$(TARGET): $(OBJ) $(TIMERS)
	$(FC) -V -g -o $(TARGET) $(OBJ) $(TIMERS)

main.o: main.f90
	$(FC) -c -g -O3 $(ARCH) main.f90

dgemv.o: dgemv.f90
	$(FC) -c -g -O0 $(ARCH) dgemv.f90

dgemv_opt.o: dgemv_opt.f90
	$(FC) -c -g -O3 $(ARCH) dgemv_opt.f90

dgemv_hi.o: dgemv_hi.f90
	$(FC) -c -g -fast $(ARCH) dgemv_hi.f90

wtime.o: wtime.c
	$(CC) -c -g $(ARCH) wtime.c

run:
	time ./$(TARGET)

collect: $(TARGET)
	collect -o cachetest.1.er $(TARGET)
	collect -o cachetest.2.er -h fpadd,,fpmul $(TARGET)
	collect -o cachetest.3.er -h cycles,,insts1 $(TARGET)
	collect -o cachetest.4.er -h dcstall $(TARGET)

clobber: clean
	-rm -f $(TARGET)
	-er_rm -f *.er
	-rm -f *.out *.acct

clean:
	-rm -f *.o
	-rm -f core*
