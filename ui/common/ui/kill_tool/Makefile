include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := kill_3p_tools

LIBPATHS := -L$(ARCH_DEST)/$(LIB)
LIBS := -lboost_system-unison -lboost_filesystem-unison -lboost_program_options-unison -lsys -lui

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/sys/include \
	-I/vobs/ui/include

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
