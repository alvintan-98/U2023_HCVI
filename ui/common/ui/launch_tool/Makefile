include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := launch_3p_tool

LIBPATHS := -L$(ARCH_DEST)/$(LIB)
LIBS := -lboost_system-unison -lboost_filesystem-unison -lsys -lui

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/sys/include \
	-I/vobs/ui/include

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
