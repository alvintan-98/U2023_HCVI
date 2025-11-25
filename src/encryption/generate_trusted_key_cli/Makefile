include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET  := GenerateTrustedKey

CPPINCS := \
	-I/vobs/src \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos \

LIBS += \
	-Bsymbolic \
	-lboost_unison_program_options \
	-lboost_unison_filesystem \
	-lCosmLib \
	-lstgcore_comm_utils \
	$(ENCRYPTION_LIBRARY_ARGS) \
	$(LICENSING_LIBRARY_ARGS) \

OPTIMIZATION_LEVEL := -O3

CXXFLAGS += -fvisibility=hidden -fvisibility-inlines-hidden

CPPSOURCES := main.cpp

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
