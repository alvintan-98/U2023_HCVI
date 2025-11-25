include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := CommandLineTest.ut

CPPINCS += \
        -isystem $(BOOST_DIR)/include \


LIBPATHS := \

LIBS := \
        -lboost_unison_unit_test_framework \

LIBS +=  -Wl,--Bdynamic -Wl,--no-whole-archive
LIBS += -ldl


COPY_SOURCES := CommandLineTest.ut.err_gold U1909Old.tpra U1709.tpra U5.2.2.tpra
COPY_DEST := /vobs/ltx_ui/launcher/unit_test/$(ARCH_NAME)_$(BUILD_BITS)

include /vobs/lc-comp/cosmos/environment/make/copy.mk
include /vobs/lc-comp/cosmos/environment/make/unittest.mk
