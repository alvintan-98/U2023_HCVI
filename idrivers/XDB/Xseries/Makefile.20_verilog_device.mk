include /vobs/lc-comp/cosmos/environment/make/base.mk
include include.mk

# This Makefile generates derived/verilog_device/*.v

prebuild:: $(DEFLIST) 20_verilog_device.done

#------------------------------------
clean::
	$(RM) -f  20_verilog_device.done
	$(RM) -fr derived/verilog_device

# This rule makes $(DEFLIST), one at a time
derived/verilog_device/%.v: Module/%.xml
	$(RM) -f $@
	$(MKDIR) -p $(@D)
	$(DefGen) -i $< -o $@

20_verilog_device.done: $(DEFLIST)
	wc -l derived/verilog_device/*.v > $@
