#
# @STARGEN_COPYRIGHT@
#
# makefile for fabric primitives library for 2.6 kernel
#
# set this by default
DJGPPOBJS=

#
# "SGmode" is exported variable in upper level
# directory's makefile to determine how
# the library will be built -- user-level applic
# or kernel-level support functions.
#
# define some kind of mode if none defined;
# useful if building libprims.a standalone
#
HEADERDIR = /lib/modules
KVERSION = $(shell /bin/uname -r)
KERNELDIR	= $(HEADERDIR)/$(KVERSION)/build
INSTALLDIR = /vobs/dmd/distribution/stargen_2.6/stargen/starfabric
ifneq (_USERMODE_, $(SGmode))
ifndef $(SGmode)
SGmode = NOMODE
endif
endif
ifndef $(SGopt)
SGopt = -O0
endif
# include DJGPP-only objects
ifeq (DJMODE, $(SGmode))
DJGPPOBJS = cdpmi.o sim.o
DJGPPINC = ../main
endif

ifeq (LINUX, $(SGmode))
EXTRA_CFLAGS	= -Wall -O2 -DMODULE -DLINUX -D_LINUX_ -D__KERNEL__ -DEXPORT_SYMTAB -I$(KERNELDIR)/include -I$(INSTALLDIR)/prims -I$(INSTALLDIR)/linux/include
endif

COMMON_HEADERS = sgprims.h common.h 

ifneq ($(KERNELRELEASE), )

obj-m	:= libprims.o

libprims-objs	:= sgfabric.o sgdevgen.o sgdeva.o sgdevb.o sgresrc.o sgbw.o \
	sgconn.o sgutils.o sggraph.o sgmcast.o sgsgf.o sgevent.o ../framework/reg_access.o $(DJGPPOBJS)

else
HEADERDIR = /lib/modules
KVERSION = $(shell /bin/uname -r)
KERNELDIR	= $(HEADERDIR)/$(KVERSION)/build
KDIR	:= $(KERNELDIR)
PWD	:= $(shell pwd)

default:
	$(MAKE)  -C $(KDIR)   SUBDIRS=$(PWD) modules

endif

#SOURCES = ${OBJS:.o=.c}

#C_FLAGS = -Wall $(SGopt) -I$(DJGPPINC) -D$(SGmode)
#CC = gcc

# for Alpha...
# C_FLAGS	= -Wall -Wstrict-prototypes -O2 -fomit-frame-pointer -fno-strict-aliasing -fno-common -Wno-unused -pipe -mno-fp-regs -Wa,-mev6 -mcpu=ev5 -ffixed-8 -O2 -DMODULE -DLINUX -D_LINUX_ -D__KERNEL__ -DEXPORT_SYMTAB -I../../../usr/src/linux-2.4/include -I/usr/src/linux-2.4/include
# CC = kgcc

#
# add to C_FLAGS for UNIX/LINUX kernel-level builds
#
# Need to change optimization to 01 or else in-line
# functions don't get expanded.

#all:		libprims.a libprims.o

#libprims.a:	$(OBJS)
#		ar rcs libprims.a $(OBJS)

#libprims.o:     $(OBJS)
#		ld -r $(OBJS) -o libprims.o

#.cpp.o:		
#		gcc -c $(CFLAGS) $(C_FLAGS) $<
#.c.o:		
#		$(CC) -c $(CFLAGS) $(C_FLAGS) $<

clean:		
		rm -f *.o *.mod.c libprims.a libprims.o libprims.ko *~ 





