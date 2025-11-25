# Set PURE_SKIP to any other value or unset if you want this directory
# to be instrumented by Purify/PureCov/Quantify. base.mk must be included
# **after** PURE_SKIP if it's defined because it's used by base.mk

PURE_SKIP := yes

include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := ut_sequencer

CPPINCS := \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/sys \
	-isystem $(BOOST_DIR)/include \

LIBS := -lCosmLib -lboost_unison_filesystem -lstgcore_comm_utils

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

