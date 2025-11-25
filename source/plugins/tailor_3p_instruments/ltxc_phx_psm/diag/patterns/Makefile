include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/build/make/revisions.mk

COPY_SOURCES := \
	$(wildcard *.xml *.pat) \

COPY_DEST := \
	$(ARCH_DEST)/plugins/diagnostics/patterns/psm5/$(DIAGNOSTICS_REVISION)

COPY_DEST_FILES := $(addprefix $(COPY_DEST)/, $(COPY_SOURCES))

prebuild:: $(COPY_DEST_FILES)

include /vobs/lc-comp/cosmos/environment/make/copy.mk
