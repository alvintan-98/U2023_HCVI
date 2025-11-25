include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET  := utlrt

CPPINCS := \
	-I/vobs/release \
	-I/vobs/src \
	-isystem $(BOOST_DIR)/include

LIBS += -lboost_unison_filesystem -lstgcore_single_instance

OPTIMIZATION_LEVEL := -O3

CXXFLAGS += -fvisibility=hidden -fvisibility-inlines-hidden

CPPSOURCES := main.cpp

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
