include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := \
	libnrp.so \
	libnrp.so.0 \
	librsnrpz.so \
	librsnrpz.so.0 \

COPY_SRC  := /vobs/release/$(ARCH_NAME)/$(LIB)/vendor
COPY_DEST := $(ARCH_DEST)/$(LIB)/vendor

include /vobs/lc-comp/cosmos/environment/make/copy.mk

NRPDIR := /vobs/vendor/NrpzModule/NrpLib-C$(shell $(LSB_RELEASE) -rs | $(CUT) -d. -f1).X_m$(BUILD_BITS)

/vobs/release/$(ARCH_NAME)/$(LIB)/vendor/%: $(NRPDIR)/%
	$(copy-file)

