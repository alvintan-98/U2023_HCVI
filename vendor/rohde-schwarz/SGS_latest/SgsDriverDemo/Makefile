include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPDEFS:=-DGCC -DV3	-DC_PLUSPLUS=1 -DEXCLUDE_DATACORE	-Wno-deprecated

CPPINCS:=\
	-I$(RSSGS_DIR)/InstrumentDriver \

TARGET:=SgsDriverDemo

LIBPATHS:=-L/vobs/release/$(ARCH_NAME)/lib

LIBS:=-lRssgs -ldl

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
