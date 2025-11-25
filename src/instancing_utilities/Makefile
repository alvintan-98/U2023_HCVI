include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := stgcore_instancing_utilities

CPPINCS := \
	-I$(VOBS)/release/include \
	-isystem $(BOOST_DIR)/include \

CXXFLAGS += -fvisibility=hidden -fvisibility-inlines-hidden

CPPSOURCES := SlotsAndSegments.cpp

LIBS := \
	-lstgcore_ascii_io \
	-lstgcore_program_data \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
