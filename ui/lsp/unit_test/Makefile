include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := lspTest
CPPINCS := \
	-I/vobs/ui \
	-isystem $(BOOST_DIR)/include \
	-isystem $(RAPIDJSON_DIR) \
	-isystem $(VALGRIND_DIR)/include \

LIBS := \
	-lstgcore_lsp \
	-lboost_unison-unit_test_framework \
	-lboost_unison-filesystem \

WOPTIONS += -Wall -Wextra

include /vobs/lc-comp/cosmos/environment/make/unittest.mk
