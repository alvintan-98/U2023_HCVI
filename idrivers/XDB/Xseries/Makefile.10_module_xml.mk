include /vobs/lc-comp/cosmos/environment/make/base.mk
include include.mk

# This Makefile generates Module/*.xml

prebuild:: $(DOC_XMLS) $(RDBUXMLLIST) 10_module_xml.done

clean::
	$(RM) -f  10_module_xml.done
	$(RM) -fr Module

# This rule makes the $(DOC_XMLS), one at a time. Inputs are FuncSpec/*.doc (vob elements)
Module/%.xml: FuncSpec/%.doc
	$(MKDIR) -p $(@D)
	$(RM) -f $@
	ANTIWORDHOME=../Phoenix/antiword $(RegGen) --big -i $< -o $@

# This rule makes $(RDBUXMLLIST), one at a time
# Inputs are Module.txt files which were created by the previous Makefile
Module/%.xml: Module/%.txt
	$(RM) -f $@
	$(RegGen) -d -i $< -o $@

10_module_xml.done: $(DOC_XMLS) $(RDBUXMLLIST)
	wc -l $(DOC_XMLS) $(RDBUXMLLIST) > $@
