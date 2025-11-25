include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := TpraTest.ut

CPPINCS += \
        -I/vobs/sys/include \
        -I/vobs/sys \
        -I/vobs/sys/tpra \
        -isystem $(BOOST_DIR)/include \


LIBPATHS := \

LIBS := \
        -lboost_unison_unit_test_framework \
        -lboost_unison_filesystem \

LIBS +=  -Wl,--Bdynamic -Wl,--no-whole-archive
LIBS += -ldl -ltpra


COPY_SOURCES := options.cfg TpraTest.tpra TpraTest2.tpra TpraTest.3.4.tpra LatestBuild.tpra TpraTest.ut.err_gold TpraTestEnc.tpra
COPY_DEST := /vobs/sys/tpra/unit_test/$(ARCH_NAME)_$(BUILD_BITS)

include /vobs/lc-comp/cosmos/environment/make/copy.mk
include /vobs/lc-comp/cosmos/environment/make/unittest.mk
