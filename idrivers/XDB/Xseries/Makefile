include /vobs/lc-comp/cosmos/environment/make/base.mk
include include.mk

# This controls the build order and prevents parallelism during prebuild:

Makefile.10_module_xml.mk.prebuild     : Makefile.00_module_txt.mk.prebuild
Makefile.20_verilog_device.mk.prebuild : Makefile.10_module_xml.mk.prebuild
Makefile.30_verilog_instr.mk.prebuild  : Makefile.20_verilog_device.mk.prebuild
Makefile.40_headers.mk.prebuild        : Makefile.30_verilog_instr.mk.prebuild

# This generates the commands to checkin a new .doc file
# which you can cut-and-paste into a shell window,
# Example: cgmake DIGHSB.doc_update
$(DOC_UPDATES):	FuncSpec/$(@:%_update=%) Downloads/$(@:%_update=%)
	@echo "##" Run these commands manually to update FuncSpec/$(@:%_update=%) from Downloads/$(@:%_update=%)
	@echo "  " cleartool co -nc FuncSpec/$(@:%_update=%)
	@echo "  " cp Downloads/$(@:%_update=%) FuncSpec/$(@:%_update=%)
	@echo "  " cleartool ci -nc FuncSpec/$(@:%_update=%)
	@echo ""
	@echo "  " For further details, see http://ca-wiki.ltx.com/twiki/bin/view/Software/XDBDataGenerators#Run_Procedure

include /vobs/lc-comp/cosmos/environment/make/siblings.mk
