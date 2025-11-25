include /vobs/lc-comp/cosmos/environment/make/base.mk

# Restricted file access
TARGET := stgcore_rfa

CPPINCS := \
	-isystem $(VALGRIND_DIR)/include \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/release/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/src \
	
CPPSOURCES := \
	Fuse.cpp \
	Server.cpp \

LIBS := \
	-lstgcore_restricted_file_access_uipc \
	-lstgcore_fileapi \
	-lstgcore_uipc \

include $(VOBS)/build/make/idl.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk