# Copyright 2000,2001 Sun Microsystems, Inc. All Rights Reserved
#
# Makefile for Sparc machine
#

# Please choose the right interface, and comment the other one
	THREADS = SOLARIS
#	THREADS = POSIX
#	THREADS = LWP

# Please choose the thread flag BOUND or UNBOUND, and comment the other one
	FLAG = BOUND
#	FLAG = UNBOUND


LIBS_SOLARIS = -mt $(LD_OPTS) -ldl
LIBS_POSIX = -mt $(LD_OPTS) -lposix4 -ldl
LIBS_LWP = $(LD_OPTS) -ldl

LIBS = $(LIBS_$(THREADS))

ARCH = -xarch=native
#ARCH = -xarch=v7
#ARCH = -xarch=v8
#ARCH = -xarch=v9

OFLAGS = -g -xF -v -V
#OFLAGS = -g -xF -fast -v -V

OPTS = $(OFLAGS) $(ARCH)

EXTN =

TARGETS= mttest

SRCS=	mttest.c \
	cksigmask.c \
	$(NULL)

OBJS=	mttest.o \
	cksigmask.o \
	$(NULL)

default all:
	@$(MAKE) $(TARGETS)

mttest: $(SRCS)
	-cc $(OPTS) -o mttest$(EXTN) -D$(THREADS) -D$(FLAG) $(SRCS) $(LIBS)

collect: mttest
	collect -s on -o mttest.1.er mttest
	collect -s on -o mttest.2.er mttest -u

clobber: clean
	-rm -f $(TARGETS)
	-er_rm -f *.er
	-rm -f *.out *.acct

clean:
	-rm -f *.o
	-rm -f core*
