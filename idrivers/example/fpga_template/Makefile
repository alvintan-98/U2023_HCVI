include /vobs/lc-comp/cosmos/environment/make/base.mk

PROJECT := $(shell $(CT) lsproj -cview -short)
RELEASE := $(shell cat /vobs/source/include/release_numbers/$(PROJECT)-number)
REVISION := Rev1

EXAMPLE_DEST  := $(TARGET_DEST)/3pdi/$(ARCH_NAME)/example/$(RELEASE)/$(REVISION)/fpga

prebuild:: \
	$(EXAMPLE_DEST)/CdbInstrumentDepends.xml \
	$(EXAMPLE_DEST)/myFpga_255_1_255.svf \

$(EXAMPLE_DEST)/%: %
	$(copy-file)
