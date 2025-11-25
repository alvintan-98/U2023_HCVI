# Set PURE_SKIP to any other value or unset if you want this directory
# to be instrumented by Purify/PureCov/Quantify. base.mk must be included
# **after** PURE_SKIP if it's defined because it's used by base.mk

PURE_SKIP := yes

include /vobs/lc-comp/cosmos/environment/make/base.mk

BIN_DEST := $(ARCH_NAME)/bin

TARGET := mksim

CPPINCS := \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/sys \
	-isystem $(BOOST_DIR)/include \

LIBPATHS += -L$(BOOST_LIB_DIR)

LIBS := -lboost_unison_filesystem -lboost_unison_system

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

