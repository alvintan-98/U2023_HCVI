include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET  := DecryptProgram

CPPINCS := \
	-I/vobs/src \
	-I/vobs/lc-comp \
	-I/vobs/sys/include \
	-I/vobs/src/program_data \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/release/include \
	-isystem $(BOOST_DIR)/include \


LIBS += \
	-Bsymbolic \
	-lstgcore_program_data \
	-lstgcore_ascii_io \
	-lTestProgramUtils \
	-lboost_unison_filesystem \
	-lboost_unison_program_options \
	-lstgcore_fileapi \
	-lstgcore_comm_utils \
	$(LICENSING_LIBRARY_ARGS) \
	$(ENCRYPTION_LIBRARY_ARGS) \

OPTIMIZATION_LEVEL := -O3

CXXFLAGS += -fvisibility=hidden -fvisibility-inlines-hidden

CPPSOURCES := main.cpp

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
