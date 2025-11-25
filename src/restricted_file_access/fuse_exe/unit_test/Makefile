include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME   := fuseTest

CPPINCS := \
	-isystem $(VALGRIND_DIR)/include \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/src \
	-I/vobs/release/include \
	-I/vobs/lc-comp/cosmos \

LIBS := \
	-lfuse3 \
	-lstgcore_comm_utils \
	-lstgcore_ev_fuse_lib \
	-lboost_unison_unit_test_framework \
	-lboost_unison_filesystem \

WOPTIONS := -Wall -Wextra

include /vobs/lc-comp/cosmos/environment/make/unittest.mk

.NO_CONFIG_REC: runtest
