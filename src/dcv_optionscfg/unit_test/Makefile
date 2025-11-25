include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := optionsTest

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/src

LIBPATHS := -L$(ARCH_DEST)/$(LIB)

LIBS := \
	-ldl \
	-rdynamic \
	-lstgcore_optionscfg \
	-lboost_unison_unit_test_framework

include /vobs/lc-comp/cosmos/environment/make/copy.mk
include /vobs/lc-comp/cosmos/environment/make/unittest.mk
