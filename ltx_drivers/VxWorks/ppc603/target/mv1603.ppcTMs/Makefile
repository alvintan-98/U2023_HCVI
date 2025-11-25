# !!! Please, keep all LTX modifications tagged with '_LTX_' -> helps on upgrades !!!
#
# LTX Modifications Revision History:
#
# 01-03-07   pssm SPR LTXun14139 - all LTX modifications are tagged with '_LTX_' for documentation
#
######################################################################################################
# Makefile - makefile for bsp/config/mv1603
#
# Copyright 1984-1996 Wind River Systems, Inc.
#
# modification history
# --------------------
# 01j,30oct96,tam  changed RAM_LOW_ADRS to 0x00030000 (spr #7416).
# 01i,15aug96,tam  changed RAM_LOW_ADRS to 0x00010000 (spr #7347).
# 01h,08aug96,dat  added TARGET_DIR to EXTRA_DEFINE
# 01g,31jul96,dat  fixed for spr 6141, use of TGT_DIR
# 01f,22jul96,tam  removed -D_GNU_TOOL. 
# 01e,12jun96,tam  added definition of USR_ENTRY (spr #6469). 
# 01d,07mar96,tpr  added RELEASE.
# 01c,06mar96,tpr  replaced -DULTRA by -DMV1600
# 01b,04mar96,tpr  added EXTRA_DEFINE.
# 01a,28nov95,tpr  written from bsp/mv167/Makefile 01h version.
#
# DESCRIPTION
# This file contains rules for building VxWorks for the
# Motorola ultra board with a PowerPC 603 processor.
#
# INCLUDES
#     makeTarget
#*/

CPU		= PPC603
TOOL		= gnu

TGT_DIR=$(WIND_BASE)/target
include $(TGT_DIR)/h/make/defs.bsp
include $(TGT_DIR)/h/make/make.$(CPU)$(TOOL)
include $(TGT_DIR)/h/make/defs.$(WIND_HOST_TYPE)

## Only redefine make definitions below this point, or your definitions will
## be overwritten by the makefile stubs above.

include /vobs/ltx_drivers/PowerPCsupport/common.defs # _LTX_

# _LTX_ #TARGET_DIR	= mv1603
TARGET_DIR      = mv1603.ppcTMs
# _LTX_ added line (CONFIG_ALL)
CONFIG_ALL      = $(TGT_DIR)/config/all.ppcTMs
VENDOR		= Motorola
BOARD		= MVME1600

# _LTX_ #EXTRA_DEFINE	= -DMV1600 -DTARGET_DIR="\"$(TARGET_DIR)\""
EXTRA_DEFINE	= -DMV1600 -DTARGET_DIR="\"$(TARGET_DIR)\"" -DVXWORKS -DPPC_TARGET -DETHERNET_ADR_SET

# _LTX_ #RELEASE		= vxWorks vxWorks.st bootrom_uncmp.hex

USR_ENTRY	= usrInit

#
# The constants ROM_TEXT_ADRS, ROM_SIZE, and RAM_HIGH_ADRS are defined
# in config.h, MakeSkel, Makefile, and Makefile.*
# All definitions for these constants must be identical.
#

ROM_TEXT_ADRS	= fff00100 # ROM entry address
ROM_SIZE	= 00080000 # number of bytes of ROM space

RAM_LOW_ADRS	= 00030000 # RAM text/data address
RAM_HIGH_ADRS	= 00200000 # RAM text/data address

HEX_FLAGS	= -a 100

# _LTX_ #MACH_EXTRA	=
MACH_EXTRA	= $(PPC_SUPPORT_O_FILES)

EXTRA_INCLUDE   = -I$(PPC_SUPPORT_DIR) -I/vobs/ltx_libs # _LTX_

## Only redefine make definitions above this point, or the expansion of 
## makefile target dependencies may be incorrect.

include $(TGT_DIR)/h/make/rules.bsp
include $(TGT_DIR)/h/make/rules.$(WIND_HOST_TYPE)

###### start of _LTX_ rules
#
ltxclean : clean
	- $(RM) stderr
	- $(RM) $(MVME1603_TARGET_FILES)
#
ltx : $(MVME1603_TARGET_FILES)
#
$(MVME1603_VXWORKS): vxWorks
	cp vxWorks $@
#
$(MVME1603_VXWORKS_LIB) : depend.$(BSP_NAME) $(LIBS)
	$(AR) crus $@ $(TGT_DIR)/lib/obj$(CPU)$(TOOL)vx/*.o
#
$(MVME1603_VXWORKS_ROM) : bootrom_uncmp.hex
	cp bootrom_uncmp.hex $@
#
$(MVME1603_VXWORKS_BSP) : dataSegPad.o sysALib.o sysLib.o version.o ltxConfig.o $(MACH_EXTRA)
	$(LD) -X -N -r -o $@  dataSegPad.o sysALib.o sysLib.o version.o ltxConfig.o $(MACH_EXTRA)
#
ltxConfig.o : depend.$(BSP_NAME) $(USRCONFIG)
	- @ $(RM) $@
	$(CC) $(CFLAGS) -DINCLUDE_USER_APPL -c $(USRCONFIG) -o $@
#
version.o :
	$(CC) $(CFLAGS) -c $(CONFIG_ALL)/version.c -o version.o
#
$(PPC_SUPPORT_O_FILES) : $(PPC_SUPPORT_DIR)/$($@:.o=.c)
	$(CC) $(CFLAGS) -c $(PPC_SUPPORT_DIR)/$*.c -o $@
#
###### end of _LTX_ rules
