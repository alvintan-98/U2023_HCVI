include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_DEST := $(ARCH_DEST)/com
COPY_SOURCES := \
    stop_session \
    stop_sim \

include /vobs/lc-comp/cosmos/environment/make/copy.mk

ADD_FILES := \
	gzip \

COM_TOOLS := $(ADD_FILES:%=$(COPY_DEST)/%)

postbuild:: $(COM_TOOLS)

$(COPY_DEST)/%: linux/%
	$(copy-file)

clean::
	$(RM) -f $(COM_TOOLS)

