include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := cmac_key_splitter
BIN_DEST := $(ARCH_NAME)/bin

CPPSOURCES := main.cpp

CPPINCS := \
	-isystem $(BOOST_DIR)/include \

LIBPATHS += -L$(BOOST_DIR)/lib64/static

LIBS := -Wl,-Bstatic -lboost_unison_filesystem -Wl,-Bdynamic

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
