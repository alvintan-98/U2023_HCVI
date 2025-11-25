# Copyright 2001 Sun Microsystems, Inc. All Rights Reserved

# Note, to check HW counter profiling, use the #OPTS that has
#	-DHWC, and the #LLDLIBS that has -lcpc.  Only cksigmask.c cares.
#	This will only work on Solaris 8 and above....

ARCH = -xarch=native
#ARCH = -xarch=v7
#ARCH = -xarch=v8
#ARCH = -xarch=v9

OFLAGS = -g -xF -v -V
#OFLAGS = -g -fast -xF -v -V

OPTS = $(OFLAGS) $(ARCH)
#OPTS = $(OFLAGS) $(ARCH) -DHWC

LLDLIBS = $(LD_OPTS) -ldl -lc
#LLDLIBS = $(LD_OPTS) -ldl -lc -lcpc

TARGETS= synprog so_syn.so so_syx.so

SRCS= \
	synprog.c \
	callso.c \
	callsx.c \
	endcases.c \
	fitos.c \
	iosyn.c \
	pagethrash.c \
	stopwatch.c \
	cksigmask.c \
	$(NULL)

OBJS= \
	synprog.o \
	callso.o \
	callsx.o \
	endcases.o \
	fitos.o \
	iosyn.o \
	pagethrash.o \
	stopwatch.o \
	cksigmask.o \
	$(NULL)

HDRS= \
	inc_body.h \
	inc_brace.h \
	inc_func.h \
	inc_inline.h \
	inc_macro.h \
	stopwatch.h \
	$(NULL)


default all:
	@$(MAKE) $(TARGETS)

synprog: $(SRCS) $(HDRS)
	-cc $(OPTS) -o synprog $(SRCS) $(LLDLIBS)

so_syx.o: so_syx.c
	-cc $(OPTS) -Kpic -c so_syx.c

so_syx.so: so_syx.o
	-ld -G $(LD_OPTS) -o $@ so_syx.o -lc

so_syn.o: so_syn.c
	-cc $(OPTS) -Kpic -c so_syn.c

so_syn.so: so_syn.o
	-ld -G $(LD_OPTS) -o $@ so_syn.o -lc

collect: $(TARGETS)
	collect synprog

clobber: clean
	-rm -f $(TARGETS)
	-er_rm -f *.er
	-rm -rf synprog.acct

clean:
	-rm -f *.o
	-rm -f core*
