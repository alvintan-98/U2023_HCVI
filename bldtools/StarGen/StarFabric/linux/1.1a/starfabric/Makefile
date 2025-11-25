#
# @STARGEN_COPYRIGHT@
#
#
# @(#)$RCSfile: Makefile,v $ $Revision: 1.9 $ (StarGen) $Date: 2002/04/29 19:15:32 $
#
# makefile for Linux StarFabric bus driver
#

# Needed for prims/FPL compilation
# Note: prims must be (cvs) checked-out under drivers/linux/starfabric

FPLDIR	=	prims
DRVRDIR	=	framework

SUBDIRS	=	$(FPLDIR)
SUBDIRS	+=	$(DRVRDIR)

VPATH	=	FPLDIR

KERNELDIR	= /usr/src/linux-2.4/include

OS_DEFINE = LINUX


CFLAGS	=	-D__KERNEL__ -D_LINUX_ -DMODULE -D$(OS_DEFINE) -O -Wall -I$(KERNELDIR)/include
C_FLAGS	=	-I$(FPLDIR) 

SOBJS =	$(DRVRDIR)/starfabric.o $(DRVRDIR)/reg_access.o $(FPLDIR)/libprims.a 
LDOBJS =	sg10xx.o sg20xx_pci.o sg20xx_sf.o
COBJS = $(DRVRDIR)/sg10xx.o
COBJS += $(DRVRDIR)/sg20xx_pci.o
COBJS += $(DRVRDIR)/sg20xx_sf.o

#
#Extract kernel version number from header file
# -- from the Rubini Linux Device Driver book -- doesn't work!!!!
#    -- the file that has the version number in it is determined
#	by linux/version.h -- either version-up.h or version-smp.h
# VER = $(shell awk -F\" '/REL/ {print $$2}'
# 	$(KERNELDIR)/include/linux/version.h )
#

default:	all

all:
	make --file=mkprims.mak SGmode=LINUX -C $(FPLDIR)
	make SGmode=LINUX -C $(DRVRDIR)
	$(LD) -r $(SOBJS) -o starfabric.o
	$(foreach file, $(LDOBJS), $(LD) -r $(DRVRDIR)/$(file) -o $(file);)

clean:
	make clean --file=mkprims.mak -C $(FPLDIR)
	make clean -C $(DRVRDIR)
	rm -f *.o *~ core


# HISTORY
# $Log: Makefile,v $
# Revision 1.9  2002/04/29 19:15:32  dutile
# Update INCLUDEDIR spec to /usr/src/linux
#
# Revision 1.8  2001/09/06 14:45:57  dutile
# Remove -ggdb from Linux kernel file compilation
#
# Revision 1.7  2001/08/01 21:31:26  dutile
# osdeva split into sg10xx.c, sg20xx_pci.c, sg20xx_sf.c
#
# Revision 1.6  2001/07/17 19:41:42  dutile
# Change DRVDIR DRVRDIR.
#
# Revision 1.5  2001/07/17 18:50:24  mcmaster
# Changed foreach to a more general call to make. Now using
# specific makefile (mkprims.mak)
#
# Revision 1.4  2001/04/30 02:59:04  dutile
# updates for working hw
#
# Revision 1.3  2001/04/20 22:59:14  dutile
# change sgfabric to starfabric
#
# Revision 1.2  2001/03/09 21:51:11  dutile
# first working makefile & driver
#
# Revision 1.1  2001/02/19 23:54:09  dutile
# Add to repository (thought I already did that).
# Add 1st-pass reg-access module.
#
#
# $EndLog$
