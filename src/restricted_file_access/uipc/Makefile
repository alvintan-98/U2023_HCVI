include /vobs/lc-comp/cosmos/environment/make/base.mk

# TARGET      := stgcore_fileaccess
AR_TARGET   := stgcore_restricted_file_access_uipc
LIB_DEST    := $(ARCH_NAME)/$(LIB)

CPPINCS := \
    -isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos \

CPPSOURCES := \
	RestrictedFileAccess.cpp \
 

include $(VOBS)/build/make/idl.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk