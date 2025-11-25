include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := ewrite
MY_EXTRA_TARGETS := dutwrite

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap/area \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/sys/include

WOPTIONS := -Wno-unused-variable

LIBS := \
	-lTesterBus -lCosmLib -lCap \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

MY_EXTRA_EXECUTABLES:= $(patsubst %,$(BIN_DEST)/%,$(MY_EXTRA_TARGETS))

executable:: $(MY_EXTRA_EXECUTABLES)

$(MY_EXTRA_EXECUTABLES): $(BIN_DEST)/$(TARGET)
	$(RM) -f $@
	$(LN) -s $(notdir $<) $@

clean::
	$(RM) -f $(MY_EXTRA_EXECUTABLES)
