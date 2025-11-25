#
# @STARGEN_COPYRIGHT@
#
#
# @(#)$RCSfile: Makefile,v $ $Revision: 1.10 $ (StarGen) $Date: 2004/02/03 21:14:30 $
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

ifeq ($(TARGET),2.4)

KERNELDIR	= /usr/src/linux-2.4/include

OS_DEFINE = LINUX


CFLAGS	=	-D__KERNEL__ -D_LINUX_ -DMODULE -D$(OS_DEFINE) -O -Wall -I$(KERNELDIR)/include
C_FLAGS	=	-I$(FPLDIR) 

SOBJS =	$(DRVRDIR)/starfabric_bus.o $(FPLDIR)/libprims.o

LNOBJS =	sg10xx sg20xx_pci sg20xx_sf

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
	ln -s -f Makefile-2.4 $(DRVRDIR)/Makefile	
	make --file=mkprims.mak SGmode=LINUX -C $(FPLDIR)
	make SGmode=LINUX -C $(DRVRDIR)
	$(LD) -r $(SOBJS) -o starfabric.o
	$(foreach file, $(LNOBJS), ln -s -f $(DRVRDIR)/$(file)_drvr.o $(file).o;)

clean:
	make clean --file=mkprims.mak -C $(FPLDIR)
	make clean -C $(DRVRDIR)
	rm -f *.o *~ core

else

HEADERDIR = /lib/modules
KVERSION = $(shell /bin/uname -r)
KERNELDIR	= $(HEADERDIR)/$(KVERSION)/build
INSTALLDIR = /vobs/dmd/distribution/stargen_2.6/stargen/starfabric
#KERNELDIR	= /usr/src/linux-2.6/include

OS_DEFINE = LINUX


EXTRA_CFLAGS	=	-D__KERNEL__ -D_LINUX_ -DMODULE -D$(OS_DEFINE) -O -Wall -I$(KERNELDIR)/include -I$(INSTALLDIR)/prims
C_FLAGS	=	-I$(FPLDIR) $(EXTRA_CFLAGS)

SOBJS =	$(DRVRDIR)/starfabric_bus.ko $(FPLDIR)/libprims.ko

LNOBJS =	sg10xx sg20xx_pci sg20xx_sf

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
	echo $(INSTALLDIR)
	make SGmode=LINUX -C $(DRVRDIR)
	mkdir -p ../../../../setup/drivers/$(KVERSION)/Starfabric
	$(foreach file, $(LNOBJS), cp -p $(DRVRDIR)/$(file)_drvr.ko ../../../../setup/drivers/$(KVERSION)/Starfabric/$(file).o;)
	cp -p $(DRVRDIR)/starfabric_bus.ko ../../../../setup/drivers/$(KVERSION)/Starfabric/starfabric.o

clean:
	make clean --file=Makefile-2.6 -C $(FPLDIR)
	make clean --file=Makefile-2.6 -C $(DRVRDIR)
	rm -f *.o  *~ core *.ko

endif


# HISTORY
# $Log: Makefile,v $
# Revision 1.10  2004/02/03 21:14:30  dutile
# merge from 1.2.2 release
#
# Revision 1.9.4.4  2004/01/08 18:57:53  dutile
# cleanup before 1.2.2 release
#
# Revision 1.9.4.3  2003/12/12 23:22:14  dutile
# ld -r libprims.o instead of each file in prims, so
# changes to prims can be made without changing this
# makefile.
#
# Revision 1.9.4.2  2003/12/11 22:51:01  dutile
# Change ld -R to use FPL(prims directory) .o's instead of libprims.a archive
# because EXPORT_SYMBOLS not working correctly under libprims.a (only works for
# sgutils.c file, no other file).
#
# Revision 1.9.4.1  2003/12/05 23:13:01  dutile
# Add starfabric_drvr_cfg.c
#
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
