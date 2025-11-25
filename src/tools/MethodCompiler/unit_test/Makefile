include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := testMethodCompiler

LIBPATHS := -L$(ARCH_DEST)/$(LIB)
LIBS := -lboost_unison_filesystem -lboost_unison_unit_test_framework

CPPINCS := \
	-isystem$(BOOST_DIR)/include \
	-I/vobs/sys/include

CPPFLAGS += -fmessage-length=0 -Werror -Wall -Wextra -fnon-call-exceptions


include /vobs/lc-comp/cosmos/environment/make/unittest.mk
