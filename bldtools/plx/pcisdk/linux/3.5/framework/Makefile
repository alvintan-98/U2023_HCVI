#
# @STARGEN_COPYRIGHT@
#
#
# @(#)$RCSfile: Makefile,v $ $Revision: 1.6 $ (StarGen) $Date: 2001/08/01 21:38:17 $
#
# makefile for Linux StarFabric bus driver
#

# Needed for prims/FPL compilation

FPLDIR	=	../prims

SUBDIRS	=	$(FPLDIR)

VPATH	=	FPLDIR

INCLUDEDIR	= /usr/include

OS_DEFINE =	_LINUX_

CFLAGS	=	-D__KERNEL__ -DMODULE -D$(OS_DEFINE) -O -Wall -I$(INCLUDEDIR)
C_FLAGS	=	-ggdb -I$(FPLDIR) 

#
#Extract kernel version number from header file
# -- from the Rubini Linux Device Driver book -- doesn't work!!!!
#    -- the file that has the version number in it is determined
#	by linux/version.h -- either version-up.h or version-smp.h
# VER = $(shell awk -F\" '/REL/ {print $$2}'
# 	$(INCLUDEDIR)/linux/version.h )
#

#
# Although this code is designed for Linux/Unix,
# make it compiler-friendly for DOS/NT machines,
# so builds can be done.
#
ifdef	OSTYPE
ifeq	($(OSTYPE), Linux)
env = UNIX
endif
else
ifeq ($(OSTYPE), UNIX)
env = UNIX
endif
endif

# OBJS	=	starfabric.o reg_access.o 
OBJS	=	starfabric.o reg_access.o sg20xx_pci.o sg20xx_sf.o sg10xx.o

.c.o:		common.h Makefile
		gcc -c -D$(SGmode) $(CFLAGS) $(C_FLAGS) $<

#
# Eventually, split ioctl interface from main driver interface
#
# starfabric:	starfabric.o starfabric_ioctl.o
#

default:	all


all:		$(OBJS)


clean:
		rm -f *.o *~ core

# HISTORY
# $Log: Makefile,v $
# Revision 1.6  2001/08/01 21:38:17  dutile
# Split osdeva into sg10xx, sg20xx_sf, sg20xx_pci
#
# Revision 1.5  2001/05/05 00:27:24  dutile
# Changes to accomodate Linux 2.4
#
# Revision 1.4  2001/04/30 03:04:44  dutile
# mods for first hw rev
#
# Revision 1.3  2001/04/24 12:41:55  dutile
# changes due to filename changes
#
# Revision 1.2  2001/03/09 21:45:52  dutile
# First working (simulation) version of driver & makefile.
#
# Revision 1.1  2001/01/26 23:51:31  dutile
# First rev. that comples s*f*.c & prims/*.a together
#
#
# $EndLog$
