
#
# makefile for Linux StarFabric bus driver for 2.6 kernel
#

# Needed for prims/FPL compilation

FPLDIR	=	$(INSTALLDIR)/prims

SUBDIRS	=	$(FPLDIR)

VPATH	=	FPLDIR

INSTALLDIR = /vobs/dmd/distribution/stargen_2.6/stargen/starfabric
EXTRA_CFLAGS = -DLINUX -ggdb  -I$(FPLDIR) -I$(KERNELDIR)/include -I$(INSTALLDIR)/prims -I$(INSTALLDIR)/linux/include
HEADERDIR = /lib/modules
KVERSION = $(shell /bin/uname -r)
KERNELDIR	= $(HEADERDIR)/$(KVERSION)/build
INCLUDEDIR	= $(KERNELDIR)/include

OS_DEFINE =	_LINUX_


#CFLAGS	=	-D__KERNEL__ -DMODULE -D$(OS_DEFINE) -DEXPORT_SYMTAB -O2 -Wall -I../../../include -I../../..$(INCLUDEDIR) -I$(INCLUDEDIR) 
#
# uncomment the following line if you want to be able to use non-legacy, 
# StarFabric protocol as the control-plane for remote PCI subsystems, 
# i.e., path-routed, (only) memory-mapped PCI device setup/control.
# Read the "README" file in drivers/starfabric (above) directory for
# more details.
#
# CFLAGS	+=	-DPATH_ROUTED_PCI_ONLY_SUPPORTED
#CC	=	gcc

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
PATH_ROUTED_OBJS	= sg20xx_sf_path_routed_leaf.o 
SOBJS     = starfabric.o starfabric_drvr_cfg.o reg_access.o
SFPCIOBJS = sg20xx_sf_pcicfg.o sg20xx_sf.o
SF_PCIOBJS_PR = sg20xx_sf_pcicfg_path_routed.o sg20xx_sf_path_routed.o
LDOBJS    = sg10xx sg20xx_pci 
PRIMOBJS  = ../prims/sgfabric.o ../prims/sgdevgen.o ../prims/sgdeva.o ../prims/sgdevb.o ../prims/sgresrc.o ../prims/sgbw.o \
	../prims/sgconn.o ../prims/sgutils.o ../prims/sggraph.o ../prims/sgmcast.o ../prims/sgsgf.o ../prims/sgevent.o  

# sg20xx_sf_path_routed_leaf.o:	sg20xx_sf.c sg20xx_sf_pcicfg.c Makefile
#	$(foreach file, $(SFPCIOBJS), $(CC) -c -D$(SGmode) $(CFLAGS) -DPATH_ROUTED_PCI_ONLY_SUPPORTED $(C_FLAGS) $(file).c -o $(file)_path_routed.o;)

#
# Eventually, split ioctl interface from main driver interface
#
# starfabric:	starfabric.o starfabric_ioctl.o
#

#default:	all

ifneq ($(KERNELRELEASE), )

obj-m	+= starfabric_bus.o
starfabric_bus-objs	:= $(SOBJS) $(PRIMOBJS)

obj-m	+= sg20xx_sf_drvr.o
sg20xx_sf_drvr-objs	:= $(SFPCIOBJS)

obj-m	+= sg10xx_drvr.o
sg10xx_drvr-objs	:= sg10xx.o

obj-m	+= sg20xx_pci_drvr.o
sg20xx_pci_drvr-objs	:= sg20xx_pci.o

#obj-m	+= sg20xx_sf_path_routed_drvr.o
#sg20xx_sf_path_routed_drvr-objs	:= $(SF_PCIOBJS_PR)

#CFLAGS_sg20xx_sf_pcicfg_path_routed.o = -D$(SGmode) -DPATH_ROUTED_PCI_ONLY_SUPPORTED
#CFLAGS_sg20xx_sf_path_routed.o = -D$(SGmode) -DPATH_ROUTED_PCI_ONLY_SUPPORTED

#obj-m	+= sg20xx_sf_pcicfg_path_routed.o
#sg20xx_sf_pcicfg_path_routed-objs := sg20xx_sf_pcicfg.o

#obj-m	+= sg20xx_sf_path_routed.o
#sg20xx_sf_path_routed-objs := sg20xx_sf.o


else
KDIR	:= $(KERNELDIR)
PWD	:= $(shell pwd)

default:
	$(MAKE) -C $(KDIR) SUBDIRS=$(PWD)  modules
endif

#all:		$(OBJS) $(SF_PCIOBJS_PR)
#		$(LD) -r $(SOBJS) -o starfabric_bus.o
#		$(LD) -r $(SFPCIOBJS) -o sg20xx_sf_drvr.o
#		$(foreach file, $(LDOBJS), $(LD) -r $(file).o -o $(file)_drvr.o;)
#		$(LD) -r sg20xx_sf_pcicfg_path_routed.o sg20xx_sf_path_routed.o -o sg20xx_sf_path_routed_drvr.o
#
#$(OBJS):	%.o: %.c starfabric.h sg20xx.h Makefile
#		$(CC) -c -D$(SGmode) $(CFLAGS) $(C_FLAGS) $< -o $@



#$(SF_PCIOBJS_PR): Makefile
#		$(CC) -c -D$(SGmode) $(CFLAGS) $(C_FLAGS)  -DPATH_ROUTED_PCI_ONLY_SUPPORTED sg20xx_sf_pcicfg.c -o sg20xx_sf_pcicfg_path_routed.o
#		$(CC) -c -D$(SGmode) $(CFLAGS) $(C_FLAGS)  -DPATH_ROUTED_PCI_ONLY_SUPPORTED sg20xx_sf.c -o sg20xx_sf_path_routed.o


clean:
		rm -f *.o *~ core *.ko *.mod.c

