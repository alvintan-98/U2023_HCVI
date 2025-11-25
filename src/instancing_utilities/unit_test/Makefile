include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := instancingUtilitiesTest
CPPINCS := \
	-I/vobs/src \
	-isystem $(BOOST_DIR)/include \

LIBS := \
	-lstgcore_instancing_utilities \
	-lboost_unison_unit_test_framework \

WOPTIONS += -Wall -Wextra

include /vobs/lc-comp/cosmos/environment/make/unittest.mk
