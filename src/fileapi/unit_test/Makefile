include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := fileapiTest
CPPINCS := \
	-I/vobs/src \
	-isystem $(BOOST_DIR)/include \

LIBS := \
	-lstgcore_fileapi \
	-lboost_unison_unit_test_framework \
	-lboost_unison_filesystem \
	$(ENCRYPTION_LIBRARY_ARGS) \
	$(LICENSING_LIBRARY_ARGS) \

WOPTIONS += -Wall -Wextra

include /vobs/lc-comp/cosmos/environment/make/unittest.mk
