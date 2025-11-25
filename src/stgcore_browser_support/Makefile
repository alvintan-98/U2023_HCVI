include /vobs/lc-comp/cosmos/environment/make/base.mk


CPPINCS := \
	-isystem $(BOOST_DIR)/include \

LIBS := \
	-lboost_unison_filesystem \


TARGET := stgcore_browser_support

COPY_SOURCES := xdg-open
COPY_DEST := $(ARCH_DEST)/vendor

include /vobs/lc-comp/cosmos/environment/make/copy.mk

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

