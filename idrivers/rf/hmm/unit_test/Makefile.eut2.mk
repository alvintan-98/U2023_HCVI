include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := HmmEUT2.cpp helpers.cpp

EXTRA_UTSO_OBJECTS := $(LOCAL_DEST)/helpers.o
UTSO_SOURCES := HmmLibEUT2.cpp
COPY_FILES   := HmmEUT2.uno

CPPDEFS := -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
