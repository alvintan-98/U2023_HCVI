include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := cbitDPS1xHUT.cpp
UTSO_SOURCES := cbitDPS1xLIB.cpp
COPY_FILES := cbitDPS1xHUT.una README.txt

CPPDEFS := -DC_PLUSPLUS=1

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
