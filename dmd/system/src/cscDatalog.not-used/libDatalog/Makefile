include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET    := DMDcscDatalog
AR_TARGET := DMDcscDatalog

CPPINCS := \
	-I../include \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/cscDatalog \
	-I$(XERCES_DIR)/include \


CPPDEFS := -DRHEL4

CPPFLAGS += -Wall

LIBPATHS := \
        -L/vobs/dmd/system/lib_rhel4 \
	-L$(XERCES_DIR)/lib \

LIBS := \
	-ldl \
	-lxerces-c \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
