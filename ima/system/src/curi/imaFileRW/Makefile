include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET    := imaFileRW
AR_TARGET := imaFileRW

CPPINCS := \
	-I. \
	-I/vobs/ima/system/include \
	-I/vobs/ima/system/include/imaCuri \

CPPDEFS := -D__WXGTK__ -DDIAMOND_LINUX -DRHEL4 
CPPFLAGS += -Werror -Wall -fnon-call-exceptions

ifeq "$(BUILD_TYPE)" "dbg"
    CPPDEFS += -DDEBUG
else
    CPPDEFS := -DNDEBUG -DRELEASE
endif

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
