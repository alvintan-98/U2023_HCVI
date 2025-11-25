include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := ExternalBus

CPPINCS := \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/sys \
	-isystem $(BOOST_DIR)/include

# gnu make compatibility - NOTE: the "sort" macro is needed here because order is important - Ask BillF, Colm or Sean
CPPSOURCES = utils/Utilities.cpp $(sort $(wildcard *.cpp))

LIBS := -lCosmLib -lsys -lusb

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
