include /vobs/lc-comp/cosmos/environment/make/base.mk

REVISION := 1.0

CPPSOURCES := \
    pixelEUT.cpp

UTSO_SOURCES := \
    pixelLib.cpp

COPY_FILES := $(wildcard *.err *.uno pixelEUT.una)

CPPDEFS := \
    -DEXCLUDE_DATACORE

CPPINCS := \
	-I/vobs/source/plugins/include \
	-I/vobs/source \
	-I/vobs/idrivers \

LIBS := -lplugins

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk
