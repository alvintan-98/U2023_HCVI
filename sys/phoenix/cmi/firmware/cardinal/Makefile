include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

FPGA:= cardinal_top_0_0_8.svf

prebuild:: \
	$(ARCH_DEST)/plugins/config/optional/Xseries/cardinal/$(RF_REVISION)/fpga/$(FPGA)
  
$(ARCH_DEST)/plugins/config/optional/Xseries/cardinal/$(RF_REVISION)/fpga/$(FPGA): $(FPGA)
	$(copy-file)

iclean::
	rm -rf $(ARCH_DEST)/plugins/config/optional/Xseries/cardinal/$(RF_REVISION)/fpga/$(FPGA)

include /vobs/lc-comp/cosmos/environment/make/copy.mk

