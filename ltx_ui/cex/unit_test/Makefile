include /vobs/build/make/base.mk
UT_NAME := CexTest.ut
SERIALTEST_PHASE:= YES


CPPINCS := \
	-I/vobs/release/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ui \
	-I/vobs/sys \
	-isystem $(BOOST_DIR)/include

LIBPATHS += \
	-L$(ARCH_NAME)/$(LIB) \
	-L$(BOOST_DIR)/$(LIB)

LIBS := \
	-Wl,--whole-archive \
	-lstgcore_uxi \
	-lstgcore_uipc \
	-lstgcore_comm_utils \
	-lstgcore_tpra \
	-Wl,--no-whole-archive \
    -lboost_unison_unit_test_framework \
	-lboost_unison_filesystem \
	-lboost_unison_program_options \

CPPSOURCES := CexTest.cpp \
	ErrorCallback.cpp \
	StateCallback.cpp \

TESTARGS := -- ${TARGET_NAME}
# TESTARGS := --log_level=all -- ${TARGET_NAME}

COPY_SOURCES := CexTest.ut.err_gold LimitTable.csv AppLib.cpp Binmap.uno
COPY_DEST := /vobs/ltx_ui/cex/unit_test/$(ARCH_NAME)_$(BUILD_BITS)
include /vobs/lc-comp/cosmos/environment/make/copy.mk

GOOD_UNA := $(COPY_DEST)/SimpleTest.una
GOOD_LIBRARY := \
	$(COPY_DEST)/$(ARCH_NAME)/libAppLib.un.so

$(GOOD_LIBRARY): $(GOOD_UNA)
	/vobs/release/$(ARCH_NAME)/bin/MethodCompiler -force -f $^
	touch $(GOOD_LIBRARY)

buildtest:: $(GOOD_LIBRARY)

.NO_WINK_IN: $(GOOD_UNA)
include /vobs/lc-comp/cosmos/environment/make/unittest.mk
