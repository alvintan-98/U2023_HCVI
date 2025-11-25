include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PHX_FPGA:= hbdig_top_1_8_6.svf

prebuild:: \
	$(ARCH_DEST)/plugins/config/optional/PHX/dighb/$(RF_REVISION)/fpga/$(PHX_FPGA)

$(ARCH_DEST)/plugins/config/optional/PHX/dighb/$(RF_REVISION)/fpga/$(PHX_FPGA): $(PHX_FPGA)
	$(copy-file)

clean::
	rm -rf $(ARCH_DEST)/plugins/config/optional/PHX/dighb/$(RF_REVISION)/fpga/$(PHX_FPGA)
