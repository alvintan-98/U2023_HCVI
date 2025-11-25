include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := AppsLibExampleLib.cpp AppsLibExampleEUT.cpp AppsLibExampleHUT.cpp AppsLibExample.una unison_config
COPY_DEST    := $(TARGET_DEST)/3pdi/AppsLibExample/plugin/unit_test

include /vobs/lc-comp/cosmos/environment/make/copy.mk

prebuild::  $(COPY_DEST)/Makefile

$(COPY_DEST)/Makefile: Makefile.3pdi
	$(copy-file)

# This is a temporary solution to disable licensing unless XCerra decides
# should they purchase x86_64 libs of FlexLM or should the switch to some
# other licensing. Wherever M64BIT_LICENSING_DISABLED is used, must be 
# reviewed when licensing is restored. 
ifeq "$(BUILD_BITS)" "64"
ARG64 = M64BIT_LICENSING_DISABLED=1
else
ARG64=
endif


runtest::
	$(GMAKE) CUSTOMER_DIR=$(ARCH_DEST) BUILD_BITS=$(BUILD_BITS) $(ARG64) --directory=$(COPY_DEST) all

clean::
	$(RM) -rf $(COPY_DEST)

