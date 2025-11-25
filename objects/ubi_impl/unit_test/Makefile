include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := ubi.ut

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/release/include \
	-I/vobs/ui \

LIBPATHS := \
	-L$(UNISON_TOOLS_DEST)/$(LIB) \
	-Wl,-rpath=$(UNISON_TOOLS_DEST)/$(LIB) \

LIBS := \
	-lstgcore_uipc \
	-pthread \
	-lui \
	-lboost_unison_unit_test_framework \
	-lubi \
	-lstgcore_uxi \

	
TESTARGS=--log_level=all

include /vobs/lc-comp/cosmos/environment/make/unittest.mk
