include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := $(wildcard *EUT.cpp)

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \

LIBS := -lPhxInfrastruc

include /vobs/lc-comp/cosmos/environment/make/eut.mk

