include /vobs/lc-comp/cosmos/environment/make/base.mk

CLANGD_VERSION := v17.0.4
CLANGD_RESOURCE_VERSION := 17
CLANGD_DIR := /user/tools/LINUX/Development/clang/$(CLANGD_VERSION)/$(KERNEL_RELEASE)

CLANGD_RESOURCE_DIR := $(shell $(CLANGD_DIR)/bin/clang -print-resource-dir)

COPY_SOURCES := \
	bin/clangd \
	bin/clangd-indexer

COPY_SRC := /vobs/release/$(ARCH_NAME)/vendor/lsp_servers
COPY_DEST := $(ARCH_DEST)/vendor/lsp_servers

prebuild:: $(COPY_SRC)/resourcedir $(COPY_DEST)/resourcedir $(COPY_DEST)/lib/clang/$(CLANGD_RESOURCE_VERSION)/include/

# Always rsync from user tools
.PHONY: $(COPY_SRC)/lib/clang/$(CLANGD_RESOURCE_VERSION)/include/

include /vobs/lc-comp/cosmos/environment/make/copy.mk

$(COPY_SRC)/resourcedir: $(COPY_SRC)/lib/clang/$(CLANGD_RESOURCE_VERSION)/include/
	$(MKDIR) -p $(dir $@)
	$(RM) -f $@
	$(LN) -s lib/clang/$(CLANGD_RESOURCE_VERSION)/include/ $@

$(COPY_DEST)/resourcedir: $(COPY_DEST)/lib/clang/$(CLANGD_RESOURCE_VERSION)/include/
	$(MKDIR) -p $(dir $@)
	$(RM) -f $@
	$(LN) -s lib/clang/$(CLANGD_RESOURCE_VERSION)/include/ $@

$(COPY_SRC)/lib/clang/$(CLANGD_RESOURCE_VERSION)/include/: $(CLANGD_RESOURCE_DIR)/include/
	$(MKDIR) -p $@
	$(RSYNC) -a --delete $< $@

$(COPY_DEST)/lib/clang/$(CLANGD_RESOURCE_VERSION)/include/: $(COPY_SRC)/lib/clang/$(CLANGD_RESOURCE_VERSION)/include/
	$(MKDIR) -p $@
	$(RSYNC) -a $< $@

$(COPY_SRC)/bin/clangd: $(CLANGD_DIR)/bin/clangd
	$(copy-file-or-directory-or-link)

$(COPY_SRC)/bin/clangd-indexer: $(CLANGD_DIR)/bin/clangd-indexer
	$(copy-file-or-directory-or-link)
