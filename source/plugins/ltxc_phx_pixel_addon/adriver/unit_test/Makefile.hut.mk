include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
    pixelHUT.cpp

UTSO_SOURCES := \
    pixelLib.cpp

COPY_FILES := $(wildcard *.uno pixel.una) README.txt

CPPDEFS := \
    -DEXCLUDE_DATACORE

CPPINCS := \
	-I/vobs/source/plugins/include \
	-I/vobs/source \
	-I/vobs/idrivers \

LIBS := -lplugins

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/hut.mk
