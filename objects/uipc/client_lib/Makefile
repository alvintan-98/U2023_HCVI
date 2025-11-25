include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPFLAGS += -Wall -Wextra

CPPINCS := \
	-I. \
	-I/vobs/lc-comp/cosmos \

TARGET := objects_uipc

LIBS += -Wl,--no-undefined -lstgcore_uipc -pthread

include /vobs/lc-comp/cosmos/environment/make/idl.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk