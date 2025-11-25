#
# @STARGEN_COPYRIGHT@
#
#
# @(#)$RCSfile: Makefile,v $ $Revision: 1.1 $ (StarGen) $Date: 2002/02/25 23:48:25 $
#
# makefile for Linux StarFabric bus driver
#

# Needed for prims/FPL compilation

FPLDIR	=	../prims

VPATH	=	FPLDIR

INCLUDEDIR	= /usr/include

OS_DEFINE =	_LINUX_
SGmode	=	LINUX
CFLAGS	=	-D__KERNEL__ -DMODULE -D$(OS_DEFINE) -O -Wall -I$(INCLUDEDIR)
C_FLAGS	=	-ggdb -I$(FPLDIR) 

OBJS	=	plxr_mcast.o

.c.o:		sgcommon.h Makefile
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
# Revision 1.1  2002/02/25 23:48:25  dutile
# First rev.
#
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
