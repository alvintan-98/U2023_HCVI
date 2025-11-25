include ../../../../../build/make/base.mk

ifeq "$(OSTYPE)" "linux"

runtest::
	LD_LIBRARY_PATH=/vobs/release/$(ARCH_NAME)/lib $(ARCH_DEST)/bin/ut_sequencer $(LOCAL_DEST)/server

else

RVOBS := ..\..\..\..\..
export Path := $(RVOBS)\release\$(ARCH_NAME)\bin;$(Path)

test::
	server.exe
	
endif

include $(VOBS)/build/make/siblings.mk
