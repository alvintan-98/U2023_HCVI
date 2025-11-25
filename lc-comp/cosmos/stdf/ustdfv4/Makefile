include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := ustdfv4

LIBPATHS := -L$(ARCH_DEST)/$(LIB) 
LIBS := \
	-lltxcstdf \
	-lboost_unison_program_options \
	-lboost_unison_iostreams \
	-lboost_unison_filesystem \
	$(LICENSING_LIBRARY_ARGS) \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/cosmos/stdf/ustdfv4/include \
	-I/vobs/src \
	-I/vobs/release/include \
	-I/vobs/sys/include \

CPPFLAGS += -fmessage-length=0 -Werror -Wall -Wextra

PCH := include/PCH.h

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
