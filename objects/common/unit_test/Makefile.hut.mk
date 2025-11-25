include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	ObjectsTestHUT.cpp \

UTSO_SOURCES := \
	ObjectsTestHUTLib.cpp \

UTSO_LIBS += -lstgcore_licensing_client

include /vobs/lc-comp/cosmos/environment/make/hut.mk
