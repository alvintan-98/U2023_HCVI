include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME   := restrictedFileAccessTest

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/src \
	-I/vobs/release/include \
	-I/vobs/lc-comp/cosmos \

LIBS := \
	-lstgcore_fileapi \
	-lboost_unison_unit_test_framework \
	-lstgcore_rfa \
	-lboost_unison_filesystem \

WOPTIONS := -Wall -Wextra

include /vobs/lc-comp/cosmos/environment/make/unittest.mk

.NO_CONFIG_REC: runtest
