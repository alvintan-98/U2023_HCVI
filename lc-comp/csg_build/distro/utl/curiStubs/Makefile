include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := curi

CPPDEFS :=

CPPINCS := \
	-I/vobs/lc-comp/csg_core/curi/controller/common/native \

CPPFLAGS += \
	-Wall \
	-pthread \

LIBS := \
	-Wl,--no-undefined \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

library:: $(LIB_DEST)/$(LIB_PREFIX)$(TARGET).so
	cp $(LIB_DEST)/$(LIB_PREFIX)$(TARGET).so $(LIB_DEST)/$(LIB_PREFIX)$(TARGET).so.1
