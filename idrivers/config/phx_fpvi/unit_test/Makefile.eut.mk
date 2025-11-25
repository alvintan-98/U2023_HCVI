include /vobs/lc-comp/cosmos/environment/make/base.mk
#include /vobs/build/make/revisions.mk

CPPSOURCES := $(wildcard *EUT.cpp)

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \

LIBS := -lPhxInfrastruc

include /vobs/lc-comp/cosmos/environment/make/eut.mk
