# !!! Please, keep all LTX modifications tagged with '_LTX_' -> helps with upgrades !!!
#
# LTX Modifications Revision History:
#
# 04-03-10   tyf SPR 84538 - all LTX modifications are tagged with '_LTX_' for documentation
#
######################################################################################################
# Makefile - makefile for bsp/config/prpmc800
#
# Copyright 1984-2001 Wind River Systems, Inc.
# Copyright 1996-2001 Motorola, Inc. All Rights Reserved
#
# modification history
# --------------------
# 01i,16jul02,dtr  Adding bootrom.bin to RELEASE build.
# 01h,25mar02,dtr  Removing HEX_FLAGS.
# 01g,08dec01,dtr  Driver in this release so patch prpmc800Drv.a removed. 
# 01f,29nov01,dtr  Adding fei driver object via prpmc800Drv.a.
# 01e,27nov01,dtr  Removed gei/fei/dec driver objects.
# 01d,15aug01,srr  Included Gigabit Ethernet driver object.
# 01c,11oct00,dmw  Added i8250Sio.o to get latest WRS version.
# 01b,07sep00,dmw  Changed harrierI2c.o to sysMotI2c.o.
# 01a,31jul00,dmw  Written (from version 01b of mcpn765/Makefile).
#
# DESCRIPTION
# This file contains rules for building VxWorks for the
# Motorola PrPMC800 board with a PowerPC 750 or 7400 processor.
#
# INCLUDES
#     makeTarget
#

CPU              = PPC604
TOOL             = gnu

TGT_DIR=$(WIND_BASE)/target
include $(TGT_DIR)/h/make/defs.bsp
#include $(TGT_DIR)/h/make/make.$(CPU)$(TOOL)
#include $(TGT_DIR)/h/make/defs.$(WIND_HOST_TYPE)

## Only redefine make definitions below this point, or your definitions will
## be overwritten by the makefile stubs above.

include /vobs/ltx_drivers/PowerPCsupport/common.defs # _LTX_

# _LTX_ #TARGET_DIR      = prpmc800
TARGET_DIR      = prpmc800.ste

# _LTX_ added line (CONFIG_ALL)
CONFIG_ALL      = $(TGT_DIR)/config/all.prpmc800

VENDOR		= Motorola
BOARD		= PRPMC800

# _LTX_ EXTRA_DEFINE    = -DPRPMC800
EXTRA_DEFINE    = -DPRPMC800 -DTARGET_DIR="\"$(TARGET_DIR)\"" -DVXWORKS -DPPC_TARGET

USR_ENTRY       = usrInit

RELEASE	       += bootrom.bin

#
# The constants ROM_TEXT_ADRS, ROM_SIZE, and RAM_HIGH_ADRS are defined
# in config.h, and Makefile.
# All definitions for these constants must be identical.
#

ROM_TEXT_ADRS	= fff00100 # ROM entry address
ROM_SIZE	= 00100000 # number of bytes of ROM space

RAM_LOW_ADRS	= 00100000 # RAM text/data address
RAM_HIGH_ADRS	= 00800000 # RAM text/data address

BOOT_EXTRA      = harrierSmc.o sysMotI2c.o sysMotVpdUtil.o sysMotVpdALib.o

PRPMC800_STE_FILES         = pps_pc800_utils.c            powerup_pc800_Vpc.c               pps_seq_test800.c          \
							 pps_pm_test_pc800_Vpc.c      pps_seq_debug_pc800_V1.c                                     \
							 pps_alarm_HI_pc800_V1.c      pps_alarm_LO_pc800_V1.c                                      \
							 pps_read_write_pc800_V1.c    pps_rxtx_debugC_pc800_V1.c        pps_rxtx_debugP_pc800_V1.c \
							 pps_rxtx_test_pc800_V1.c     seqMemTestAddr_pc800_V1.c         seqMemTestData_pc800_V1.c


PRPMC800_STE_O_FILES = $(PRPMC800_STE_FILES:.c=.o)


# _LTX_ MACH_EXTRA      = harrierSmc.o sysMotI2c.o sysMotVpdUtil.o sysMotVpdALib.o sysMaxL2Disable.o 
MACH_EXTRA      = harrierSmc.o sysMotI2c.o sysMotVpdUtil.o sysMotVpdALib.o sysMaxL2Disable.o $(PPC_SUPPORT_O_FILES) $(PRPMC800_STE_O_FILES) 
                  
EXTRA_INCLUDE   = -I$(PPC_SUPPORT_DIR) -I/vobs/ltx_libs # _LTX_

## Only redefine make definitions above this point, or the expansion of 
## makefile target dependencies may be incorrect.

include $(TGT_DIR)/h/make/rules.bsp
#include $(TGT_DIR)/h/make/rules.$(WIND_HOST_TYPE)

###### start of _LTX_ rules
#
ltxclean: clean
	- $(RM) stderr
	- $(RM) boot.bin
	- $(RM) $(PRPMC800_TARGET_FILES)
	- $(RM) *.st
#
ltx: $(PRPMC800_TARGET_FILES)
#
$(PRPMC800_VXWORKS): vxWorks 
	cp vxWorks $@
#
$(PRPMC800_VXWORKS_LIB) : depend.$(BSP_NAME) $(LIBS)
	$(AR) crus $@ /vobs/vendor/Tornado221/target/lib/ppc/PPC604/common/objdrv/*.o
	$(AR) crus $@ /vobs/vendor/Tornado221/target/lib/ppc/PPC604/common/objos/*.o
	$(AR) crus $@ /vobs/vendor/Tornado221/target/lib/ppc/PPC604/common/objrpc/*.o
	$(AR) crus $@ /vobs/vendor/Tornado221/target/lib/ppc/PPC604/common/objusb/*.o
	$(AR) crus $@ /vobs/vendor/Tornado221/target/lib/ppc/PPC604/common/objwdb/*.o
#	$(AR) crus $@ $(TGT_DIR)/lib/obj$(CPU)$(TOOL)vx/*.o
#
$(PRPMC800_VXWORKS_ROM): bootrom_uncmp
	elfToBin < bootrom_uncmp > vxWorksBootRom.prpmc800.bin
#
$(PRPMC800_VXWORKS_BSP) : dataSegPad.o sysALib.o sysLib.o version.o ltxConfig.o $(MACH_EXTRA)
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

$(PRPMC800_STE_O_FILES) : $(PRPMC800_STE_FILES)
	$(CC) $(CFLAGS) -g -c $*.c -o $@
#
###### end of _LTX_ rules
