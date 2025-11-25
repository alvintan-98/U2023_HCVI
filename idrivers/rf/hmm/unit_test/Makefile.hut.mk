include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := HmmHUT.cpp
UTSO_SOURCES := HmmLibHUT.cpp
COPY_FILES   := HmmHUT.una README.txt

CPPDEFS := -DC_PLUSPLUS=1

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
