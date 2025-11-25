# Revision history:
#  20110402 Build 1 target per rule to maximize re-use and wink-ins.
#  20110318 Delete leftover output files to prevent interference
#------------------------------------
 
include /vobs/lc-comp/cosmos/environment/make/base.mk

PY26 = /user/tools/Linux/bin/python2.6

#------------------------------------
# Tester can be DMD, PHX, Xseries, etc.  It is used to keep the deliverable
# documentation in tester-specific sub-dirs under $CUSTOMER_DIR/../inhouse
TESTER_TYPE=Boards/Hdvi
INSTR := HDVI

HTML_DIR = derived/html

INDEX_FILES = $(HTML_DIR)/index.htm $(HTML_DIR)/dummy.htm $(HTML_DIR)/LTXCRDB.xsl $(HTML_DIR)/Content.htm

PY_TARGET = $(TARGET_DEST)/inhouse/python/$(TESTER_TYPE)/$(INSTR)instr.py


prebuild:: derived/verilog_device/$(INSTR).v derived/verilog_instr/$(INSTR)instr.v derived/registers/$(INSTR)instr.h

# NO_WINK_IN
# do not wink-in in developer views since winking in take twice as long
# as actually building, there is no point to attempt wink-in
.NO_WINK_IN: derived/python/$(INSTR)instr.py $(HTML_DIR)/$(INSTR)instr/index.htm $(INDEX_FILES)

doc:: derived/python/$(INSTR)instr.py $(HTML_DIR)/$(INSTR)instr/index.htm $(INDEX_FILES) $(PY_TARGET)

doc:: $(TARGET_DEST)/inhouse/XDB/html/$(TESTER_TYPE)

#------------------------------------
# NOTPARALLEL
# Build all targets within this Makefile serially.
# It applies to all rules in the Makefile.
.NOTPARALLEL:

# SIBLINGS_AFFECT_REUSE
# is required for targets with multiple outputs,
# where some (or most) of the files are not explicit dependencies.
# The rule will be applied if any file is missing.
# It applies to all rules in the Makefile.
.SIBLINGS_AFFECT_REUSE:

Tools= /vobs/lc-comp/core/xdb/tools
InstrGen= $(Tools)/HdviTxt.py
RegGen= $(Tools)/RegGen.py
DefGen=  $(Tools)/DefGen.py
VerGen=  $(Tools)/VerGen.py
CppGen=  $(Tools)/CppGen.py
PytGen=  $(Tools)/PythGen.py
HtmGen=  $(Tools)/HtmGen.py
HtmMerge=  $(Tools)/HtmMerge.py

INSTRDIR = /vobs/dmd/system/include/services

$(INSTR).txt $(INSTR)instr.xml: $(INSTRDIR)/CSC$(INSTR)RegDef.h
	$(RM) -f $(INSTR).txt $(INSTR)instr.xml
	$(InstrGen) -x  -i $(INSTRDIR) -o .

$(INSTR).xml: $(INSTR).txt
	$(RM) -f $@
	$(RegGen) -d -i $(INSTR).txt -o $(INSTR).xml

derived/verilog_device/$(INSTR).v: $(INSTR).xml
	$(RM) -f $@
	$(MKDIR) -p $(@D)
	$(DefGen) -i $< -o $@

derived/verilog_instr/$(INSTR)instr.v: $(INSTR)instr.xml
	$(RM) -f $@
	$(MKDIR) -p $(@D)
	$(VerGen) -i $< -o $@

derived/registers/$(INSTR)instr.h: $(INSTR)instr.xml
	$(RM) -f $@
	$(MKDIR) -p $(@D)
	$(CppGen) -i $< -o $@

derived/python/$(INSTR)instr.py: $(INSTR)instr.xml
	$(RM) -f $@
	$(MKDIR) -p $(@D)
	$(PytGen) -i $< -o $@

$(HTML_DIR)/$(INSTR)instr/index.htm: $(INSTR)instr.xml
	$(RM) -fr $(@D)
	$(MKDIR) -p $(@D)
	$(HtmGen) -i $< -o $(@D)

.NO_DO_FOR_SIBLING: HtmMergeLog.txt

# The index files are created all at once, by a single command
$(INDEX_FILES):
	$(RM) -f $(INDEX_FILES) HtmMergeLog.txt
	$(HtmMerge) -i $(HTML_DIR)

$(TARGET_DEST)/inhouse/XDB/html/$(TESTER_TYPE): $(HTML_DIR) $(INSTR)instr.xml
	$(MKDIR) -p $@
	$(RSYNC) -lrpgo $</* $@

$(PY_TARGET): derived/python/$(INSTR)instr.py
	$(copy-file)


clean::
	$(RM) -f *.xml
	$(RM) -f *.txt
	$(RM) -fr derived

