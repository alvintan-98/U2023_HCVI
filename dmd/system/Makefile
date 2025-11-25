include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := $(wildcard sys/*)
COPY_DEST    := $(ARCH_DEST)/SiteConfig

COPY_DEST_FILES := $(addprefix $(COPY_DEST)/, $(COPY_SOURCES))

prebuild::	$(COPY_DEST_FILES)

$(COPY_DEST)/%: /vobs/release/$(ARCH_NAME)/SiteConfig/%
	$(copy-file-or-directory)

/vobs/release/$(ARCH_NAME)/SiteConfig/%: %
	$(copy-file-or-directory)

clean::
	$(RM) -rf $(COPY_DEST_FILES)

