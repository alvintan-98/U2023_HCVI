# Revision history:
#  20110402 Build 1 target per rule to maximize re-use and wink-ins.
#  20110318 Delete leftover output files to prevent interference
#------------------------------------
 
include /vobs/lc-comp/cosmos/environment/make/base.mk

	PY26 = /user/tools/Linux/bin/python2.6

#------------------------------------
# Tester can be DMD, PHX, Xseries, etc.  It is used to keep the deliverable
# documentation in tester-specific sub-dirs under $CUSTOMER_DIR/../inhouse
TESTER_TYPE=DMD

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

#------------------------------------
## Custom rules: (OS independent).
# In this Makefile, all of the output filenames are known
# before any command runs.
# foreach-loops and recusive make's are not used.

RDLDIR = RDL
MDLDIR = Module
# Input files:
MOD_LIST:= $(patsubst %.rdl,%.xml,$(notdir $(wildcard $(RDLDIR)/*.rdl)))
INSTLIST:= $(wildcard *.xml)
RDLLIST := $(notdir $(wildcard $(RDLDIR)/*.rdl))

Tools= /vobs/lc-comp/core/xdb/tools
DmdGen= $(Tools)/DmdTxt.py
RegGen= $(Tools)/RegGen.py
DefGen= $(Tools)/DefGen.py
VerGen= $(Tools)/VerGen.py
CppGen= $(Tools)/CppGen.py
PytGen= $(Tools)/PythGen.py
HtmGen= $(Tools)/HtmGen.py
HtmMerge= $(Tools)/HtmMerge.py

# Output files:
RDLTXTLIST = $(patsubst %.rdl,$(RDLDIR)/%.txt,$(RDLLIST))
RDLXMLLIST = $(patsubst %.rdl,$(MDLDIR)/%.xml,$(RDLLIST))

# Verilog device     files, used in FPGA sythnesys
# Verilog instrument files, used in verilog instrument test-harness
# Python header files, used in the python debug / test-harness environment
# Cpp header files, used in the system SW
# Html document files, used in the system SW
DEFLIST= $(patsubst %.xml,derived/verilog_device/%.v,$(MOD_LIST))
VERLIST= $(patsubst %.xml,derived/verilog_instr/%.v ,$(INSTLIST))
CPPLIST= $(patsubst %.xml,derived/registers/%.h     ,$(INSTLIST))
PYTLIST= $(patsubst %.xml,derived/python/%.py       ,$(INSTLIST))

HILIST=  $(patsubst %.xml,derived/html/%/index.htm  ,$(INSTLIST))
XSLIST=  $(notdir $(wildcard $(Tools)/*.xsl))
HTMLIST= $(XSLIST) $(HILIST)

INDEX_FILES = derived/html/index.htm derived/html/dummy.htm derived/html/LTXCRDB.xsl derived/html/Content.htm

.NO_DO_FOR_SIBLING: %Log.txt

HTML_DIR := derived/html

PY_SRCDIR := derived/python
PY_DSTDIR := $(TARGET_DEST)/inhouse/python/$(TESTER_TYPE)

PY_TARGETS := $(patsubst %.xml,$(PY_DSTDIR)/%.py,$(INSTLIST))

#------------------------------------
clean::
	$(RM) -f $(RDLTXTLIST)
	$(RM) -f $(RDLXMLLIST)
	$(RM) -f *.txt
	$(RM) -fr derived

# These rules are used during "prebuild", to build the header (.h) files.
# This is done before compiling other directories, which depend on the header files.
# It also builds the ".xml" files which are used in the XDB/Phoenix prebuild

prebuild:: $(RDLTXTLIST) $(RDLXMLLIST) $(DEFLIST) $(VERLIST) $(CPPLIST)

# Moving these to the doc phase means that users can avoid building this
# by skipping the doc phase (as many already do).  It also moves this to
# a phase after postbuild allowing the build to be usable sooner.
# -brinaldo 2015-03-26

# NO_WINK_IN
# do not wink-in in developer views since winking in take twice as long
# as actually building, there is no point to attempt wink-in
.NO_WINK_IN: $(PYTLIST) $(HTMLIST) $(INDEX_FILES)

doc:: $(PYTLIST) $(HTMLIST) $(INDEX_FILES) $(PY_TARGETS)

doc:: $(TARGET_DEST)/inhouse/XDB/html/DMD

$(TARGET_DEST)/inhouse/XDB/html/$(TESTER_TYPE): $(HTML_DIR) $(INSTLIST)
	$(MKDIR) -p $@
	$(RSYNC) -lrpgo $</* $@

$(PY_DSTDIR)/%.py: $(PY_SRCDIR)/%.py
	$(copy-file)

# The index files are created all at once, by a single command
$(INDEX_FILES) :
	$(RM) -f $(INDEX_FILES) HtmMergeLog.txt
	$(HtmMerge) -i derived/html

#------------------------------------
# Individual element build rules.
derived/verilog_device/%.v: Module/%.xml
	$(RM) -f $@
	$(MKDIR) -p $(@D)
	$(DefGen) -i $< -o $@

derived/verilog_instr/%.v: %.xml
	$(RM) -f $@
	$(MKDIR) -p $(@D)
	$(VerGen) -i $< -o $@

derived/registers/%.h: %.xml
	$(RM) -f $@
	$(MKDIR) -p $(@D)
	$(CppGen) -i $< -o $@

derived/python/%.py: %.xml
	$(RM) -f $@
	$(MKDIR) -p $(@D)
	$(PytGen) -i $< -o $@

derived/html/%/index.htm: %.xml
	$(RM) -fr $(@D)
	$(MKDIR) -p $(@D)
	$(HtmGen) -i $< -o $(@D)

$(RDLDIR)/%.txt: $(RDLDIR)/%.rdl
	$(RM) -f $@
	$(DmdGen) -i $< -o $@

$(MDLDIR)/%.xml: $(RDLDIR)/%.txt
	$(RM) -f $@
	$(RegGen) -d -i $< -o $@

#------------------------------------
