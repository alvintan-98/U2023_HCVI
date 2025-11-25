# !!! Please, keep all LTX modifications tagged with '_LTX_' -> helps on upgrades !!!
#
# LTX Modifications Revision History:
#
# 01-06-19   yux  Changed its name and now it is for build .st only
# 01-04-25   bkd  converted mcp750 makefile to new ltx format
#
######################################################################################################
# Makefile - makefile for bsp/config/mcp750
#
# Copyright 1984-1999 Wind River Systems, Inc.
# Copyright 1997,1998,1999 Motorola, Inc. All Rights Reserved
#
# modification history
# --------------------
# 01d,29mar99,tm   changed RAM_HIGH_ADRS to 0x00300000 (SPR 25757)
# 01c,01mar99,tm   Removed BSP-specific i8250Sio.o from MACH_EXTRA (SPR 25355)
# 01b,13jan98,srr  updated copyright dates to 1998.
# 01a,11nov97,srr  created from mv2604, version 01e.
#
# DESCRIPTION
# This file contains rules for building VxWorks for the
# Motorola MCP750 board with a PowerPC Arthur processor.
#
# INCLUDES
#     makeTarget
#*/

CPU              = PPC604
TOOL             = gnu

TGT_DIR=$(WIND_BASE)/target
include $(TGT_DIR)/h/make/defs.bsp
include $(TGT_DIR)/h/make/make.$(CPU)$(TOOL)
include $(TGT_DIR)/h/make/defs.$(WIND_HOST_TYPE)

## Only redefine make definitions below this point, or your definitions will
## be overwritten by the makefile stubs above.

include /vobs/ltx_drivers/PowerPCsupport/common.defs # _LTX_

# _LTX_ TARGET_DIR  = mcp750
TARGET_DIR  = mcp750.dpro_plus
CONFIG_ALL  = $(TGT_DIR)/config/all.dpro
VENDOR      = Motorola
BOARD       = MCP750

DPRO_ST     = dsp_rcv_plus.blf

#EXTRA_DEFINE    = -g -DMCP750 -DTARGET_DIR="\"$(TARGET_DIR)\""
EXTRA_DEFINE    = -g -DMCP750 -DTARGET_DIR="\"$(TARGET_DIR)\""

USR_ENTRY       = usrInit

#
# The constants ROM_TEXT_ADRS, ROM_SIZE, and RAM_HIGH_ADRS are defined
# in config.h, MakeSkel, Makefile, and Makefile.*
# All definitions for these constants must be identical.
#

ROM_TEXT_ADRS   = fff00100 # ROM entry address
ROM_SIZE    = 00100000 # number of bytes of ROM space

RAM_LOW_ADRS    = 00100000 # RAM text/data address
RAM_HIGH_ADRS   = 00500000 # RAM text/data address

HEX_FLAGS   = -a 100

MACH_EXTRA  = sysSpeed.o evAMCC.o evBdTest.o evClk.o evBoardStuff.o evMain.o \
              libdpro_plus.o


## Only redefine make definitions above this point, or the expansion of 
## makefile target dependencies may be incorrect.

include $(TGT_DIR)/h/make/rules.bsp
include $(TGT_DIR)/h/make/rules.$(WIND_HOST_TYPE)


###### start of _LTX_ rules

ltxclean : 
	- $(RM) $(DPRO_ST)

ltx : cleanlib $(MCP750_VXWORKS_ST)

cleanlib :
	rm -f sysLib.o

$(MCP750_VXWORKS): vxWorks
	cp vxWorks $@

$(MCP750_VXWORKS_LIB) : depend.$(BSP_NAME) $(LIBS)
	$(AR) crus $@ $(TGT_DIR)/lib/obj$(CPU)$(TOOL)vx/*.o

$(MCP750_VXWORKS_BSP) : dataSegPad.o sysALib.o sysLib.o version.o ltxConfig.o $(MACH_EXTRA)
	$(LD) -X -N -r -o $@  dataSegPad.o sysALib.o sysLib.o version.o ltxConfig.o $(MACH_EXTRA)

$(MCP750_VXWORKS_ST) : vxWorks.st
	mv vxWorks.st $(DPRO_ST)

ltxConfig.o : depend.$(BSP_NAME) $(USRCONFIG)
	- @ $(RM) $@
	$(CC) $(CFLAGS) -DINCLUDE_USER_APPL -c $(USRCONFIG) -o $@

version.o :
	$(CC) $(CFLAGS) -c $(CONFIG_ALL)/version.c -o version.o

libdpro_plus.o :
	@ $(ECHO) "$@: Copied over from envision build!"


#$(PPC_SUPPORT_O_FILES) : $(PPC_SUPPORT_DIR)/$($@:.o=.c)
#	$(CC) $(CFLAGS) -c $(PPC_SUPPORT_DIR)/$*.c -o $@

###### end of _LTX_ rules
