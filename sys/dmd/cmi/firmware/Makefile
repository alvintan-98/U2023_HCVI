include /vobs/lc-comp/cosmos/environment/make/base.mk

#
# For D10 loader to maintain functionality with the FMI area we are
#  are setting up Softlinks for each supported instrument.  This way
#  the legacy ITE loader does not need changed.

COPY_SOURCES := $(wildcard */*) $(wildcard */*/*)  $(wildcard */*/*/*)
COPY_DEST := $(TARGET_DEST)/common/D10-fpga

prebuild:: $(ARCH_DEST)/D10-fpga

$(ARCH_DEST)/D10-fpga:
	$(LN) -sfn ../common/D10-fpga $@

include /vobs/lc-comp/cosmos/environment/make/copy.mk

clean::
	$(RM) -rf $(DEST_FILES)
	$(RM) -rf $(ARCH_DEST)/D10-fpga

