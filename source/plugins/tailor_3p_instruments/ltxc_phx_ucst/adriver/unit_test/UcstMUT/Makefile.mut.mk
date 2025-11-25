include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
    UcstMUT.cpp 

UTSO_SOURCES := \
    UcstMUTLib.cpp

COPY_FILES := $(wildcard *.uno *.una) README.txt

CPPDEFS := \
    -DEXCLUDE_DATACORE

CPPINCS := \
	-I/vobs/source/plugins/include \
	-I/vobs/source \
	-I/vobs/idrivers \

LIBS := -lplugins

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/mut.mk
