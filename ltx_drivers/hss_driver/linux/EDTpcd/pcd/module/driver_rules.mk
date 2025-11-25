####
#
#   Common parts of (Linux) driver related makefiles
#
###


# Comment/uncomment the following line to disable/enable debugging
#DEBUG = y

# Change it here or specify it on the "make" commandline


# Deal with RedHat 7.1

CONFIG_IA64= $(shell uname -m | grep -i ia64)
CONFIG_X86_64= $(shell uname -m | grep -i x86_64)
CONFIG_SMP= $(shell uname -v | grep -i SMP)
CONFIG_PPC= $(shell uname -m | grep -i ppc)

VER_SERIES=$(shell uname -r | cut -f1-2 -d.)
VER_MINOR=$(shell uname -r | cut -f3 -d.)


# only set KERNELDIR if not set
ifeq ($(KERNELDIR),)

# Kernel source is linked to from source on SuSE, build on most other
# distros
ifneq ($(shell ls -d /lib/modules/`uname -r`/source 2> /dev/null),)
KERNELDIR = /lib/modules/$(shell uname -r)/source
else
KERNELDIR = /lib/modules/$(shell uname -r)/build
endif

INCLUDEDIR = $(KERNELDIR)/include
endif

ifeq ($(INCLUDEDIR),)

ifneq ($(shell ls -d /lib/modules/`uname -r`/source 2> /dev/null),)
INCLUDEDIR=/lib/modules/$(shell uname -r)/source/include
else
INCLUDEDIR=/lib/modules/$(shell uname -r)/build/include
endif

endif

# hack for Ubuntu 10.10+
ifneq ($(shell ls /lib/modules/`uname -r`/build/include/generated/autoconf.h 2> /dev/null),)
EXTRA_CFLAGS += -DGENERATED_AUTOCONF
endif


#hack for Redhat 9
REMAP_VERSION = $(shell grep remap_page_range $(INCLUDEDIR)/linux/mm.h | grep vm_ )

ifneq ($(REMAP_VERSION),)
EXTRA_CFLAGS += -DREMAP2_5 
endif

REMAP_PFN_VERSION = $(shell grep remap_pfn_range $(INCLUDEDIR)/linux/mm.h)
ifneq ($(REMAP_PFN_VERSION),)
EXTRA_CFLAGS += -DREMAP_PFN 
endif


#hack for Redhat Enterprise kernel
ifeq ($(VER_SERIES),"2.4")
IOVEC_SZ = $(shell grep kiovec_sz $(INCLUDEDIR)/linux/iobuf.h )
endif

ifneq ($(IOVEC_SZ),)
EXTRA_CFLAGS += -DUSE_KIOVEC_SZ 
endif

TESTDIR = $(shell ls -d $(KERNELDIR) 2> /dev/null)

DEBFLAGS = -O2 -fno-strict-aliasing -fno-common # "-O" is needed to expand inlines

EXTRA_CFLAGS += -D__KERNEL__ -D_KERNEL -DMODULE -Wall $(DEBFLAGS) -D_LINUX
EXTRA_CFLAGS +=  -I. -I.. -I$(INCLUDEDIR) 


ifneq ($(strip $(CONFIG_SMP)),)
EXTRA_CFLAGS += -D__SMP__ 
AFLAGS += -D__SMP__ 
SMP=_SMP
else 
SMP= 
endif

ifneq ($(strip $(CONFIG_PPC)),)
CPUTYPE=PPC
#EXTRA_CFLAGS += -DBIG_ENDIAN -D_BIG_ENDIAN -D__BIG_ENDIAN -D__BIG_ENDIAN_BITFIELD
EXTRA_CFLAGS += -DBIG_ENDIAN
else  
ifneq ($(strip $(CONFIG_X86_64)),)
CPUTYPE=x86_64
EXTRA_CFLAGS += -mcmodel=kernel -mno-red-zone
else 
CPUTYPE=
endif
endif

ifneq ($(strip $(CONFIG_IA64)),)
CPUTYPE=ia64
endif

# Extract version number from headers.
VER = $(shell uname -r)$(SMP)

TARGETBASE = edt
TARGET = ../$(VER)/$(TARGETBASE).o


GCC_VER=$(shell $(CC) -dumpversion | cut -d. -f1)

DRVDIR=module

PATCHLEVEL= $(shell uname -r | cut -d. -f2)
ifeq ($(PATCHLEVEL),2)
	KLIBDIR= /lib/modules/`uname -r`/misc
else
	KLIBDIR= /lib/modules/`uname -r`/kernel/drivers/misc
endif

DRVLIB_ROOT=_edtdrv$(CPUTYPE)_$(GCC_VER)

DRVLIB=$(DRVDIR)/lib$(DRVLIB_ROOT).a

DRIVERLIB = lib$(DRVLIB_ROOT).a

