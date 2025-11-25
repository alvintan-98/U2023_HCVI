ifeq "$(OSTYPE)" "linux"

include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := $(wildcard *.txt)
COPY_DEST    := $(TARGET_DEST)/licenses

include /vobs/lc-comp/cosmos/environment/make/copy.mk

else

include ../../../build/make/base.mk

COPY_SOURCES := $(wildcard *.txt)
RVOBS        := ..\..\..
COPY_DEST    := $(RVOBS)\release\$(ARCH_NAME)\bin\licenses

include $(VOBS)/build/make/copy.mk

endif