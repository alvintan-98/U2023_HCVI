include /vobs/lc-comp/cosmos/environment/make/base.mk

AR_TARGET := UnitTest++

CPPSOURCES:= $(wildcard *.cpp Posix/*.cpp)
CPPFLAGS += -fnon-call-exceptions
CPPINCS := \
	-I/vobs/sys/include/dev/unit_test_plus_plus \
	-I/vobs/sys/include/dev/unit_test_plus_plus/Posix \
	-I/vobs/sys \

LIBS := -lCosmLib

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
