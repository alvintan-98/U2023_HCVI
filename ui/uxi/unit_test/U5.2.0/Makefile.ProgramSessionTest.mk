include /vobs/build/make/clang.mk

UT_NAME := uxiProgramSessionTest.ut

CPPSOURCES := \
	ProgramSessionTest.cpp \
	UxiTestMain.cpp \
	Fixtures.cpp \
	ErrorCallback.cpp \
	ProgramSessionErrorCallback.cpp \

include ../common.mk

ifneq "$(OS_NAME)" "CentOS_6.2"
SEQUENCER_ARGS := -sim
TESTARGS := --log_level=all -- --release=U5.2.0
else
NO_RUNTEST := YES
endif

include /vobs/lc-comp/cosmos/environment/make/unittest.mk
