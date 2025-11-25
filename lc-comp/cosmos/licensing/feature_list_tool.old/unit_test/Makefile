include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := featureListTest

LIBPATHS := -L$(ARCH_DEST)/$(LIB)  

LIBS := \
	-lboost_unison_program_options \
	-lboost_unison_unit_test_framework \
	$(LICENSING_LIBRARY_ARGS) \

CPPINCS := \
	-Iinclude \
	-I/vobs/lc-comp/cosmos/licensing \
	-I/vobs/sys/include \
	-I/vobs/lc-comp/cosmos/licensing/lib \
	-I/vobs/lc-comp/cosmos/licensing/feature_list_tool \
    -isystem $(BOOST_DIR)/include \

CPPFLAGS += -fmessage-length=0 -Werror -Wall -Wextra

include /vobs/lc-comp/cosmos/environment/make/copy.mk
include /vobs/lc-comp/cosmos/environment/make/unittest.mk
