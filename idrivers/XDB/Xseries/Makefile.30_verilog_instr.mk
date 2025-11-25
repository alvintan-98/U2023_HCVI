include /vobs/lc-comp/cosmos/environment/make/base.mk
include include.mk

# This Makefile generates derived/verilog_instr/*.v

prebuild:: $(VERLIST) 30_verilog_instr.done

#------------------------------------
clean::
	$(RM) -f  30_verilog_instr.done
	$(RM) -fr derived/verilog_instr

# This rule makes $(VERLIST), one at a time
derived/verilog_instr/%.v: %.xml
	$(RM) -f $@
	$(MKDIR) -p $(@D)
	$(VerGen) -i $< -o $@

30_verilog_instr.done:
	wc -l derived/verilog_instr/*.v > $@
