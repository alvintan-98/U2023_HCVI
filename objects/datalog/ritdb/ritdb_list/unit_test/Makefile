include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := ritdb_list_test

LIBPATHS := -L$(ARCH_DEST)/$(LIB)
LIBS := -lsys -lboost_unison_filesystem -lboost_unison_unit_test_framework

CPPINCS := \
	-I/vobs/sys/include \
	-isystem $(BOOST_DIR)/include \

CPPFLAGS += -fmessage-length=0 -Werror -Wall -Wextra

include /vobs/lc-comp/cosmos/environment/make/unittest.mk