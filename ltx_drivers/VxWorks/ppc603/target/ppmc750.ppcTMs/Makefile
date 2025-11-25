# !!! Please, keep all LTX modifications tagged with '_LTX_' -> helps on upgrades !!!
#
# LTX Modifications Revision History:
#
# 01-03-07   pssm SPR LTXun14139 - all LTX modifications are tagged with '_LTX_' for documentation
#
######################################################################################################
# Makefile - makefile for bsp/config/ppmc750
#
# Copyright 1984-1999 Wind River Systems, Inc.
# Copyright 1996-1999 Motorola, Inc. All Rights Reserved
#
# modification history
# --------------------
# 01b,26aug99,rhv  Incorporating WRS code review changes.
# 01a,10jun99,rhv  Written (from version 01c of mv2400/Makefile).
#
# DESCRIPTION
# This file contains rules for building VxWorks for the
# Motorola PPMC750 board with a PowerPC 750 processor.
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

# _LTX_ #TARGET_DIR      = ppmc750
TARGET_DIR      = ppmc750.ppcTMs
# _LTX_ added line (CONFIG_ALL)
CONFIG_ALL      = $(TGT_DIR)/config/all.ppcTMs
VENDOR          = Motorola
BOARD           = PPMC750

# _LTX_ #EXTRA_DEFINE    = -DPPMC750 -DTARGET_DIR="\"$(TARGET_DIR)\""
EXTRA_DEFINE    = -DPPMC750 -DTARGET_DIR="\"$(TARGET_DIR)\"" -DVXWORKS -DPPC_TARGET

USR_ENTRY       = usrInit

#
# The constants ROM_TEXT_ADRS, ROM_SIZE, and RAM_HIGH_ADRS are defined
# in config.h, and Makefile.
# All definitions for these constants must be identical.
#

ROM_TEXT_ADRS   = fff00100 # ROM entry address
ROM_SIZE        = 00100000 # number of bytes of ROM space

RAM_LOW_ADRS    = 00100000 # RAM text/data address
RAM_HIGH_ADRS   = 00800000 # RAM text/data address

HEX_FLAGS       = -a 100

BOOT_EXTRA      = hawkSmc.o hawkI2c.o sysMotVpdUtil.o sysMotVpdALib.o

# _LTX_ #MACH_EXTRA      = hawkSmc.o hawkI2c.o sysMotVpdUtil.o sysMotVpdALib.o
MACH_EXTRA      = hawkSmc.o hawkI2c.o sysMotVpdUtil.o sysMotVpdALib.o $(PPC_SUPPORT_O_FILES)

EXTRA_INCLUDE   = -I$(PPC_SUPPORT_DIR) -I/vobs/ltx_libs # _LTX_

## Only redefine make definitions above this point, or the expansion of
## makefile target dependencies may be incorrect.

include $(TGT_DIR)/h/make/rules.bsp
include $(TGT_DIR)/h/make/rules.$(WIND_HOST_TYPE)

###### start of _LTX_ rules
#
ltxclean: clean
	- $(RM) stderr
	- $(RM) $(PPMC750_TARGET_FILES)
#
ltx: $(PPMC750_TARGET_FILES)
#
$(PPMC750_VXWORKS): vxWorks
	cp vxWorks $@
#
$(PPMC750_VXWORKS_LIB) : depend.$(BSP_NAME) $(LIBS)
	$(AR) crus $@ $(TGT_DIR)/lib/obj$(CPU)$(TOOL)vx/*.o
#
$(PPMC750_VXWORKS_ROM): bootrom_uncmp
	elfToBin <bootrom_uncmp >$@
#
$(PPMC750_VXWORKS_BSP) : dataSegPad.o sysALib.o sysLib.o version.o ltxConfig.o $(MACH_EXTRA)
	$(LD) -X -N -r -o $@ dataSegPad.o sysALib.o sysLib.o version.o ltxConfig.o $(MACH_EXTRA)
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
