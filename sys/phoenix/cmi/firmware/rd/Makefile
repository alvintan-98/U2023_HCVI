include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

FPGA:= rd_top_0_0_8.svf

prebuild:: \
	$(ARCH_DEST)/plugins/config/optional/Xseries/rd_brick/$(RF_REVISION)/fpga/$(FPGA)
  
$(ARCH_DEST)/plugins/config/optional/Xseries/rd_brick/$(RF_REVISION)/fpga/$(FPGA): $(FPGA)
	$(copy-file)

iclean::
	rm -rf $(ARCH_DEST)/plugins/config/optional/Xseries/rd_brick/$(RF_REVISION)/fpga/$(FPGA)

include /vobs/lc-comp/cosmos/environment/make/copy.mk

