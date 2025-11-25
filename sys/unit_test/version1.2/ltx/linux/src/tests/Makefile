include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := TestUnitTest++

CPPFLAGS += -fnon-call-exceptions
CPPINCS := \
	-I/vobs/sys/include/dev/unit_test_plus_plus \
	-I/vobs/sys/include/dev/unit_test_plus_plus/Posix \

LIBS := -lUnitTest++ -lCosmLib

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
