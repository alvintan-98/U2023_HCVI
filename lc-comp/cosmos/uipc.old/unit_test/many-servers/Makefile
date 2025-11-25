include ../../../../../build/make/base.mk

ifeq "$(OSTYPE)" "linux"

runtest::
	LD_LIBRARY_PATH=/vobs/release/$(ARCH_NAME)/lib $(ARCH_DEST)/bin/ut_sequencer $(LOCAL_DEST)/client

else

RVOBS := ..\..\..\..\..
export Path := $(RVOBS)\release\$(ARCH_NAME)\bin;$(Path)

test::
	client.exe

endif

include $(VOBS)/build/make/siblings.mk

ifdef DO_GCOV
.NO_CONFIG_REC: runtest
endif
