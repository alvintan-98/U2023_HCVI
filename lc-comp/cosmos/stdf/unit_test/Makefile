include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := testStdf

LIBPATHS := -L$(ARCH_DEST)/$(LIB)
LIBS := -lltxcstdf -lboost_unison_program_options -lboost_unison_iostreams -lboost_unison_filesystem -lboost_unison_unit_test_framework

CPPINCS := \
	-Iinclude \
	-isystem$(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/cosmos/stdf/ustdfv4/include \
	-DBOOST_SPIRIT_USE_PHOENIX_V3=1

CPPFLAGS += -fmessage-length=0 -Werror -Wall -Wextra -fnon-call-exceptions

include /vobs/lc-comp/cosmos/environment/make/unittest.mk
