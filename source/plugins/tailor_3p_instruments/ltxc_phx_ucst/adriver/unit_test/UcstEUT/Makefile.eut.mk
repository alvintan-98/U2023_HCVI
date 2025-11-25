include /vobs/lc-comp/cosmos/environment/make/base.mk

REVISION := 1.0

CPPSOURCES := \
    UcstEUT.cpp

UTSO_SOURCES := \
    UcstEUTLib.cpp

COPY_FILES := $(wildcard *.err *.uno *.una)

CPPDEFS := \
    -DEXCLUDE_DATACORE

CPPINCS := \
	-I/vobs/source/plugins/include \
	-I/vobs/source \
	-I/vobs/idrivers \

LIBS := -lplugins

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk

dumpy:: 
	echo $(ARCH_NAME)
