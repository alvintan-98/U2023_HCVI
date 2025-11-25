include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_DEST := $(ARCH_DEST)/apps_support/faModule_examples
COPY_SOURCES := $(wildcard */*)

include /vobs/lc-comp/cosmos/environment/make/copy.mk

prebuild:: $(COPY_DEST)/parse_wafer_id_faModule/makefile

%/makefile:
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f /opt/ateTools/curi/unison/dev/makeTemplates/makefile.curi $@
