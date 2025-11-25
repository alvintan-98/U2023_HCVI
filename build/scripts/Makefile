include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := cgmakep status purify_suppressions
COPY_DEST := $(TARGET_DEST)/inhouse/$(ARCH_NAME)/bin

$(TARGET_BASE)/inhouse: $(TARGET_DEST)/inhouse
	$(LN) -s $< $@

# Included to provide smooth creation of valgrind/gcov dirs
%/:
	$(MKDIR) -p $@

include /vobs/lc-comp/cosmos/environment/make/copy.mk

prebuild:: $(TARGET_BASE)/inhouse $(COPY_DEST_FILES)
