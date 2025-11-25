#
# @STARGEN_COPYRIGHT@
#
#
# @(#)$RCSfile: Makefile,v $ $Revision: 1.11.2.3.2.2 $ (StarGen) $Date: 2004/01/08 18:57:48 $

#
# makefile for Linux StarFabric bus driver
#

# Needed for prims/FPL compilation

FPLDIR	=	../prims

SUBDIRS	=	$(FPLDIR)

VPATH	=	FPLDIR

KERNELDIR	= /usr/src/linux-2.4
INCLUDEDIR	= $(KERNELDIR)/include

OS_DEFINE =	_LINUX_

C_FLAGS	=	-ggdb -I$(FPLDIR) 
CFLAGS	=	-D__KERNEL__ -DMODULE -D$(OS_DEFINE) -DEXPORT_SYMTAB -O2 -Wall -I../../../include -I../../..$(INCLUDEDIR) -I$(INCLUDEDIR) 
#
# uncomment the following line if you want to be able to use non-legacy, 
# StarFabric protocol as the control-plane for remote PCI subsystems, 
# i.e., path-routed, (only) memory-mapped PCI device setup/control.
# Read the "README" file in drivers/starfabric (above) directory for
# more details.
#
# CFLAGS	+=	-DPATH_ROUTED_PCI_ONLY_SUPPORTED
CC	=	gcc

# for Alpha...
# CC = kgcc
# CFLAGS	=	-D__KERNEL__ -DMODULE -D$(OS_DEFINE) -DEXPORT_SYMTAB -O -Wall -Wstrict-prototypes -O2 -fomit-frame-pointer -fno-strict-aliasing -fno-common -Wno-unused -pipe -mno-fp-regs -Wa,-mev6 -mcpu=ev5 -ffixed-8 -I../../../include -I../../..$(INCLUDEDIR) -I$(INCLUDEDIR)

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

OBJS      = starfabric.o reg_access.o starfabric_drvr_cfg.o sg20xx_pci.o sg20xx_sf.o sg20xx_sf_pcicfg.o sg10xx.o
SOBJS     = starfabric.o starfabric_drvr_cfg.o reg_access.o
SFPCIOBJS = sg20xx_sf_pcicfg.o sg20xx_sf.o
LDOBJS    = sg10xx sg20xx_pci 

.c.o:		sgcommon.h Makefile
		$(CC) -c -D$(SGmode) $(CFLAGS) $(C_FLAGS) $<

#
# Eventually, split ioctl interface from main driver interface
#
# starfabric:	starfabric.o starfabric_ioctl.o
#

default:	all


all:		$(OBJS)
		$(LD) -r $(SOBJS) -o starfabric_bus.o
		$(LD) -r $(SFPCIOBJS) -o sg20xx_sf_drvr.o
		$(foreach file, $(LDOBJS), $(LD) -r $(file).o -o $(file)_drvr.o;)

clean:
		rm -f *.o *~ core

# HISTORY
# $Log: Makefile,v $
# Revision 1.11.2.3.2.2  2004/01/08 18:57:48  dutile
# cleanup before 1.2.2 release
#
# Revision 1.11.2.3.2.1  2003/12/05 23:13:06  dutile
# Add starfabric_drvr_cfg.c
#
# Revision 1.11.2.3  2003/03/31 21:46:34  dutile
# Update include path to put local include first
#
# Revision 1.11.2.2  2002/12/10 04:53:50  dutile
# Add comments & commented-out CFLAGS to drive inclusion of
# path-routed PCI subsystem support in sg20xx_sf.c; in most cases,
# path-routed PCI subsys support not needed, which requires mods
# to Linux's pci.c and a kernel rebuild.  ifdef-out the code allows
# most customers to just make & load the StarFabric support drivers.
#
# Revision 1.11.2.1  2002/10/31 20:58:01  dutile
# Add ../../include path for relative sb makes;
# eliminates need to copy sf_ioctl.h to /usr/src/linux-2.4/include/linux or
# to /usr/include/linux on a system.
#
# Revision 1.11  2002/05/23 18:03:49  dutile
# change -O to -O2
#
# Revision 1.10  2002/05/09 20:48:58  dutile
# Added -DEXPORT_SYMTAB for 2.4.18 compiles (mandatory)
# Added relative path to kernel includes, in case .o's built in kernel
#    source directory that is not the local system's /usr/src/kernel-2.4
#    directory -- a (new) kernel source tree in a /home/xxx acct, for example.
#
# Revision 1.9  2002/04/29 19:15:38  dutile
# Update INCLUDEDIR spec to /usr/src/linux
#
# Revision 1.8  2002/04/18 20:39:33  dutile
# Added symbol for compiler switching (based on architecture, in future);
# added Alpha compilation support, commented out
#
# Revision 1.7  2002/02/25 23:30:20  dutile
# Change common.h to sgcommon.h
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
