include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_DEST := $(ARCH_DEST)/../common/scripts
COPY_SOURCES := \
    get_revision \
    hostinfo \
    ltx_os_msg \
    set_revision \
    set_revision.csh \
    evxrun \
    system-scan \
    rcrashproc_default \
    toggle_icons \
    sessionexit \
    check_kernel_panic \
    K01ltx.shutdown \
    S94ltx.reboot \
    diff2html \

include /vobs/lc-comp/cosmos/environment/make/copy.mk

ifeq "$(PRODUCT)" "unison-tools"
# copy script into unison_tools where it can be used by PETool
UNISON_TOOLS_SCRIPT := $(UNISON_TOOLS)/common/scripts/diff2html

postbuild:: $(UNISON_TOOLS_SCRIPT)

$(UNISON_TOOLS)/common/scripts/%: %
	$(MKDIR) -p $(dir $@)
	$(copy-file)
endif
