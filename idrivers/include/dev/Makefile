include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := $(wildcard *.h)
COPY_DEST    := $(TARGET_DEST)/3pdi/include/dev

WOPTIONS := -Wno-sign-compare

include /vobs/lc-comp/cosmos/environment/make/copy-header.mk

prebuild:: \
	$(TARGET_DEST)/3pdi/include/UnisonDriver.h \
	$(TARGET_DEST)/3pdi/include/UnisonDriverDiag.h \
	/vobs/release/3pdi/include/UnisonDriver.h \
	/vobs/release/3pdi/include/UnisonDriverDiag.h \

$(TARGET_DEST)/3pdi/include/UnisonDriver.h:
	$(LN) -s -f dev/$(notdir $@) $@

$(TARGET_DEST)/3pdi/include/UnisonDriverDiag.h:
	$(LN) -s -f dev/$(notdir $@) $@

/vobs/release/3pdi/include/UnisonDriver.h:
	$(LN) -s -f dev/$(notdir $@) $@

/vobs/release/3pdi/include/UnisonDriverDiag.h:
	$(LN) -s -f dev/$(notdir $@) $@

