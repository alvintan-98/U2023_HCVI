include /vobs/lc-comp/cosmos/environment/make/base.mk

AR_TARGET := stgcore_ev_fuse_lib
TARGET := 

CPPSOURCES := \
	fuselib.cpp \
	operations.cpp \
	context.cpp \

LIB_DEST := $(ARCH_NAME)/$(LIB)

CPPINCS := \
	-isystem $(VALGRIND_DIR)/include \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/sys \
	-I/vobs/src \
	-I/vobs/release/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ui \

LIBS := \
	-lsys \
	-lfuse3 \
	-lboost_unison_filesystem \
	-lstgcore_uipc \
	-lstgcore_rfa \
	-lstgcore_fileapi \
	-lstgcore_crash_handler \
	$(ENCRYPTION_LIBRARY_ARGS) \
	$(LICENSING_LIBRARY_ARGS) \

WOPTIONS += -Wall -Wextra

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/siblings.mk
