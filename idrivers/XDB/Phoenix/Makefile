# Revision history:
#  20110402 Build 1 target per rule to maximize re-use and wink-ins.
#  20110318 Delete leftover output files to prevent interference
#------------------------------------
 
include /vobs/lc-comp/cosmos/environment/make/base.mk

	PERL = /usr/bin/perl

#------------------------------------
# Tester can be DMD, PHX, Xseries, etc.  It is used to keep the deliverable
# documentation in tester-specific sub-dirs under $CUSTOMER_DIR/../inhouse
TESTER_TYPE=PHX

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
# In this Makefile, all of the output filenames are known
# before any command runs.
# foreach-loops and recusive make's are not used.

# Input files:
CPID.pdeng := http://pdeng.ltx.com/projects/Phoenix/Phase_3_-_Design./Engineering/FPGA/CPId/Phx_CPId_FS.doc
CPIN.pdeng := http://pdeng.ltx.com/projects/Phoenix/Phase_3_-_Design./Engineering/FPGA/CPIn/Phx_CPIn_FS.doc
CPIQ.pdeng := http://pdeng.ltx.com/projects/Phoenix/Phase_3_-_Design./Engineering/FPGA/CPIn4./Phx_CPIn4_FS.doc
CPIX.pdeng := http://pdeng.ltx.com/projects/Phoenix/Phase_3_-_Design./Engineering/FPGA/CPIx/Phx_CPIx_FS.doc
EVS.pdeng  := http://pdeng.ltx.com/projects/Phoenix/Phase_3_-_Design./Engineering/FPGA/EVSW/FS_EVSW.doc
SDU.pdeng  := http://pdeng.ltx.com/projects/Phoenix/Phase_3_-_Design./Engineering/FPGA/SDU_IC/Phx_SDU_FS.doc
THC.pdeng  := http://pdeng.ltx.com/projects/Phoenix/Phase_3_-_Design./Engineering/FPGA/THCTL/thc_fpga_spec.doc
HBDIG.pdeng:= http://pdeng.ltx.com/projects/Hummingbird/Phase_3_-_Design/Hummingbird_Phase_1_DIG_FS.doc
HBDIG_CPLD.pdeng:= http://pdeng.ltx.com/projects/Hummingbird/Phase_3_-_Design/Hummingbird_Phase_1_DIGCPLD_FS.doc
MP1.pdeng := http://pdeng.ltx.com/projects/mpt/Phase3_design/Engineering/FPGA/Pattern/mpt_pat_FS.doc
STGPAT.pdeng := http://pdeng.ltx.com/projects/Stinger/phase3/fpga/STGPAT_FS.doc
SPEAR.pdeng := http://pdeng.ltx.com/projects/Stinger/phase3/ASIC/Spear_Spec_Registers.doc
SMTX.pdeng := http://pdeng.ltx.com/projects/Osprey/Hardware_Development/FS_SmartMatrix.doc
VDDS.pdeng  := http://pdeng.ltx.com/projects/Viper/Viper_Phase_3_-_Design/FPGA/Viper_Adaptor_FPGA_FS.doc
VTHAT.pdeng := http://pdeng.ltx.com/projects/Viper/Viper_Phase_3_-_Design/FPGA/Viper_TopHat_FPGA_FS.doc

ifdef TESTRUN
	FUNCSPEC_DIR = ./
else
	FUNCSPEC_DIR = FuncSpec
endif

DOC_PATHS := $(wildcard $(FUNCSPEC_DIR)/*.doc)
DOC_NAMES := $(patsubst $(FUNCSPEC_DIR)/%,%,$(DOC_PATHS))
DOCX_PATHS := $(wildcard $(FUNCSPEC_DIR)/*.docx)
DOCX_NAMES := $(patsubst $(FUNCSPEC_DIR)/%,%,$(DOCX_PATHS))
DOWNLOADS := $(patsubst %,Downloads/%,$(DOC_NAMES))
TXT_DIFFS := $(patsubst %.doc,%_diffs.txt,$(DOC_NAMES))
DOC_UPDATES := $(patsubst %.doc,%.doc_update,$(DOC_NAMES))
DOWNLOAD_TXT := $(patsubst %.doc,%.txt,$(DOWNLOADS))
FUNCSPEC_TXT := $(patsubst %.doc,%.txt,$(DOC_PATHS))
FUNCSPECX_TXT := $(patsubst %.docx,%.docx.txt,$(DOCX_PATHS))
INSTLIST:=  $(wildcard *.xml)
VERSION_NUMS  := $(patsubst $(FUNCSPEC_DIR)/%.doc,$(FUNCSPEC_DIR)/%.version.txt, $(DOC_PATHS)) \
                 $(patsubst $(FUNCSPEC_DIR)/%.docx,$(FUNCSPEC_DIR)/%.docx.version.txt, $(DOCX_PATHS))

# Intermediate files:
MOD_XMLS  := $(patsubst %.doc,Module/%.xml,$(DOC_NAMES)) $(patsubst %.docx,Module/%.xml,$(DOCX_NAMES))

Tools:= /vobs/lc-comp/core/xdb/tools
RegGen:= $(Tools)/RegGen.py
docx2txt:= $(PERL) $(Tools)/docx2txt.pl
DefGen:= $(Tools)/DefGen.py
VerGen:= $(Tools)/VerGen.py
CppGen:= $(Tools)/CppGen.py
PytGen:= $(Tools)/PythGen.py
HtmGen:= $(Tools)/HtmGen.py
HtmMerge:= $(Tools)/HtmMerge.py

# Output files:

# Verilog device     files, used in FPGA sythnesys
# Verilog instrument files, used in verilog instrument test-harness
# Python header files, used in the python debug / test-harness environment
# Cpp header files, used in the system SW
# Html document files, used in the system SW
DEFLIST:= $(patsubst %.doc,derived/verilog_device/%.v,$(DOC_NAMES)) \
          $(patsubst %.docx,derived/verilog_device/%.v,$(DOCX_NAMES))
VERLIST:= $(patsubst %.xml,derived/verilog_instr/%.v ,$(INSTLIST))
CPPLIST:= $(patsubst %.xml,derived/registers/%.h     ,$(INSTLIST))
PYTLIST:= $(patsubst %.xml,derived/python/%.py       ,$(INSTLIST))

HILIST_0:=  $(patsubst %.xml,derived/html/%/index.htm  ,$(INSTLIST))
HTML_EXCLUDE:= derived/html/RDBU
HILIST:=  $(filter-out $(HTML_EXCLUDE), $(HILIST_0))

XSLIST:=  $(notdir $(wildcard $(Tools)/*.xsl))
HTMLIST:= $(XSLIST) $(HILIST)

INDEX_FILES := derived/html/index.htm derived/html/dummy.htm derived/html/LTXCRDB.xsl derived/html/Content.htm

.NO_DO_FOR_SIBLING: %Log.txt

HTML_DIR := derived/html
HTML_DSTDIR := $(TARGET_DEST)/inhouse/XDB/html/$(TESTER_TYPE)

PY_SRCDIR := derived/python
PY_DSTDIR := $(TARGET_DEST)/inhouse/python/$(TESTER_TYPE)

PY_TARGETS := $(patsubst %.xml,$(PY_DSTDIR)/%.py,$(INSTLIST))


#------------------------------------
clean::
	$(RM) -f *.txt
	$(RM) -f $(patsubst %,%.txt,$(DOC_PATHS))
	$(RM) -f $(patsubst %,%.err,$(DOC_PATHS))
	$(RM) -fr Module
	$(RM) -fr derived
	$(RM) -fr Downloads
	$(RM) -fr $(FUNCSPEC_TXT) $(FUNCSPECX_TXT) $(DOWNLOAD_TXT)
	$(RM) -fr $(PY_DSTDIR)
	$(RM) -fr $(HTML_DSTDIR)
	$(RM) -fr $(VERSION_NUMS)

debug_names:
	@echo 'DOC_PATHS =' ; printf '  %s\n' $(DOC_PATHS)
	@echo 'DOC_NAMES =' ; printf '  %s\n' $(DOC_NAMES)
	@echo 'INSTLIST :=' ; printf '  %s\n' $(INSTLIST)
	@echo 'MOD_XMLS  =' ; printf '  %s\n' $(MOD_XMLS)
	@echo 'Tools     =' ; printf '  %s\n' $(Tools)
	@echo 'RegGen    =' ; printf '  %s\n' $(RegGen)
	@echo 'docx2txt  =' ; printf '  %s\n' $(docx2txt)
	@echo 'DefGen    =' ; printf '  %s\n' $(DefGen)
	@echo 'VerGen    =' ; printf '  %s\n' $(VerGen)
	@echo 'CppGen    =' ; printf '  %s\n' $(CppGen)
	@echo 'PytGen    =' ; printf '  %s\n' $(PytGen)
	@echo 'HtmGen    =' ; printf '  %s\n' $(HtmGen)
	@echo 'HtmMerge  =' ; printf '  %s\n' $(HtmMerge)
	@echo 'DEFLIST   =' ; printf '  %s\n' $(DEFLIST)
	@echo 'VERLIST   =' ; printf '  %s\n' $(VERLIST)
	@echo 'CPPLIST   =' ; printf '  %s\n' $(CPPLIST)
	@echo 'PYTLIST   =' ; printf '  %s\n' $(PYTLIST)
	@echo 'HILIST    =' ; printf '  %s\n' $(HILIST)
	@echo 'XSLIST    =' ; printf '  %s\n' $(XSLIST)
	@echo 'HTMLIST   =' ; printf '  %s\n' $(HTMLIST)
	@echo 'INDEX_FILES =' ; printf '  %s\n' $(INDEX_FILES)
	@echo 'ALWAYS_CLEAN_LIST =' ; printf '  %s\n' $(ALWAYS_CLEAN_LIST)
	@echo 'DOWNLOAD_TXT ='            ; printf '  %s\n' $(DOWNLOAD_TXT)
	@echo 'FUNCSPEC_TXT ='            ; printf '  %s\n' $(FUNCSPEC_TXT)
	@echo 'FUNCSPECX_TXT ='           ; printf '  %s\n' $(FUNCSPECX_TXT)
	@echo 'VERSION_NUMS ='            ; printf '  %s\n' $(VERSION_NUMS)
	@echo 'TXT_DIFFS ='               ; printf '  %s\n' $(TXT_DIFFS)
	@echo 'DOC_UPDATES ='             ; printf '  %s\n' $(DOC_UPDATES)
	@echo 'CCASE_MAKE_COMPAT ='       ; printf ' "%s"\n' $(CCASE_MAKE_COMPAT)


WGET = /usr/bin/wget

Downloads:
	mkdir -p Downloads

Downloads/CPID.doc: Downloads
	$(WGET) --output-document=$@ --output-file=$(@:%.doc=%.log) $(CPID.pdeng)

Downloads/CPIN.doc: Downloads
	$(WGET) --output-document=$@ --output-file=$(@:%.doc=%.log) $(CPIN.pdeng)

Downloads/CPIQ.doc: Downloads
	$(WGET) --output-document=$@ --output-file=$(@:%.doc=%.log) $(CPIQ.pdeng)

Downloads/CPIX.doc: Downloads
	$(WGET) --output-document=$@ --output-file=$(@:%.doc=%.log) $(CPIX.pdeng)

Downloads/EVS.doc: Downloads
	$(WGET) --output-document=$@ --output-file=$(@:%.doc=%.log) $(EVS.pdeng)

Downloads/SDU.doc: Downloads
	$(WGET) --output-document=$@ --output-file=$(@:%.doc=%.log) $(SDU.pdeng)

Downloads/THC.doc: Downloads
	$(WGET) --output-document=$@ --output-file=$(@:%.doc=%.log) $(THC.pdeng)

Downloads/HBDIG.doc: Downloads
	$(WGET) --output-document=$@ --output-file=$(@:%.doc=%.log) $(HBDIG.pdeng)

Downloads/MP1.doc: Downloads
	$(WGET) --output-document=$@ --output-file=$(@:%.doc=%.log) $(MP1.pdeng)

Downloads/STGPAT.doc: Downloads
	$(WGET) --output-document=$@ --output-file=$(@:%.doc=%.log) $(STGPAT.pdeng)

Downloads/SPEAR.doc: Downloads
	$(WGET) --output-document=$@ --output-file=$(@:%.doc=%.log) $(SPEAR.pdeng)

Downloads/SMTX.doc: Downloads
	$(WGET) --output-document=$@ --output-file=$(@:%.doc=%.log) $(SMTX.pdeng)

Downloads/VDDS.doc: Downloads
	$(WGET) --output-document=$@ --output-file=$(@:%.doc=%.log) $(VDDS.pdeng)

Downloads/VTHAT.doc: Downloads
	$(WGET) --output-document=$@ --output-file=$(@:%.doc=%.log) $(VTHAT.pdeng)


ifneq (,$(findstring clearmake,$(MAKE)))
# NOTE: gnu make does not seem to like the $$(@:%.txt=%.doc) contructs
# and since these are normally not needed, we just hide them from gnu make

$(DOWNLOAD_TXT) $(DOWNLOAD_DIR)/%.doc.txt: $$(@:%.txt=%.doc)
	ANTIWORDHOME=antiword antiword/antiword -w 100 $(@:%.txt=%.doc) > $@

$(FUNCSPEC_TXT) $(FUNCSPEC_DIR)/%.doc.txt: $$(@:%.txt=%.doc)
	ANTIWORDHOME=antiword antiword/antiword -w 100 $(@:%.txt=%.doc) > $@

$(TXT_DIFFS): $(FUNCSPEC_DIR)/$$(@:%_diffs.txt=%.txt) Downloads/$$(@:%_diffs.txt=%.doc) Downloads/$$(@:%_diffs.txt=%.txt)
	diff $(FUNCSPEC_DIR)/$(@:%_diffs.txt=%.txt) Downloads/$(@:%_diffs.txt=%.txt) > Downloads/$@ || (echo Info: A new $(@:%_diffs.txt=%.doc) XDB file is available for cgmake $(@:_diffs.txt=.doc_update) ; grep '\<Rev\> ' Downloads/$@ | tr -s ' ' | sed -n -e '1,2s/^/Info: /p')

txt_diffs: $(DOWNLOADS) $(ANTIWORD_TXT) $(TXT_DIFFS)

##
## The "doc_update" prints the commands you need to checkin a Download/*.doc file as FuncSpec/*.doc
## For safety, it does not run the commands.  To actually do it, cut-and-paste them into your window.
## Example:
##   cgmake CPID.doc_update
$(DOC_UPDATES): $(FUNCSPEC_DIR)/$$(@:%_update=%) Downloads/$$(@:%_update=%)
	@echo "##" Run these commands manually to update $(FUNCSPEC_DIR)/$(@:%_update=%) from Downloads/$(@:%_update=%)
	@echo "  " cleartool co -nc $(FUNCSPEC_DIR)/$(@:%_update=%)
	@echo "  " cp Downloads/$(@:%_update=%) $(FUNCSPEC_DIR)/$(@:%_update=%)
	@echo "  " cleartool ci -nc $(FUNCSPEC_DIR)/$(@:%_update=%)
	@echo "  " For further details, see http://ca-wiki.ltx.com/twiki/bin/view/Software/XDBDataGenerators#Run_Procedure

endif

##
## cgmake update_check
##   Generates Info messages if the .doc files are out of date
clean_downloads:
	rm -rf Downloads

update_check:   clean_downloads txt_diffs

# These rules are used during "prebuild", to build the header (.h) files.
# This is done before compiling other directories, which depend on the header files.

prebuild:: $(LOCAL_DEST) $(MOD_XMLS) $(DEFLIST) $(VERLIST) $(CPPLIST) $(LOCAL_DEST)/testheaders.txt

# Extract version numbers for each functional spec.
versions::    $(VERSION_NUMS)

$(VERSION_NUMS) : $(FUNCSPEC_TXT) $(FUNCSPECX_TXT)

# Moving these to the doc phase means that users can avoid building this
# by skipping the doc phase (as many already do).  It also moves this to
# a phase after postbuild allowing the build to be usable sooner.
# -brinaldo 2015-03-26

# NO_WINK_IN
# do not wink-in in developer views since winking in take twice as long
# as actually building, there is no point to attempt wink-in
.NO_WINK_IN: $(PYTLIST) $(HTMLIST) $(INDEX_FILES)

doc:: $(PYTLIST) $(HTMLIST) $(INDEX_FILES)

doc:: $(HTML_DSTDIR) $(PY_TARGETS)

##
## The testrun target intended for Hardware engineers
## to test their new ".doc" files before putting them on the project page.
## To use it, copy the ".doc" (the file under test) to the current (/vobs/idrivers/XDB/Phoenix) directory,
## and then build the instrument(s) you care about. Features:
## - Only builds one instrument
## - Does not require a cleartool checkout to test syntax.
## - Output files are not copied to the build target (= build output directory)
## - Runs a short compile to check for syntax errors in the header file
## Example:
##   cp ${HOME}/STGPAT_FS.doc ./STGPAT.doc
##   cgmake INSTLIST=PHX_GX1.xml testrun

testrun:: $(MOD_XMLS)
	$(MAKE) -v -C gnu -k TESTRUN=1 INSTLIST=$(INSTLIST) $(MOD_XMLS)
	$(MAKE) -v -C gnu -k TESTRUN=1 INSTLIST=$(INSTLIST) $(DEFLIST)
	$(MAKE) -v -C gnu -k TESTRUN=1 INSTLIST=$(INSTLIST) $(VERLIST)
	$(MAKE) -v -C gnu -k TESTRUN=1 INSTLIST=$(INSTLIST) $(CPPLIST)
	$(MAKE) -v -C gnu -k TESTRUN=1 INSTLIST=$(INSTLIST) $(LOCAL_DEST)/testheaders.txt
	$(MAKE) -v -C gnu -k TESTRUN=1 INSTLIST=$(INSTLIST) $(PYTLIST)
	$(MAKE) -v -C gnu -k TESTRUN=1 INSTLIST=$(INSTLIST) $(HTMLIST)
	$(MAKE) -v -C gnu -k TESTRUN=1 INSTLIST=$(INSTLIST) $(INDEX_FILES)

$(LOCAL_DEST):
	mkdir -p $@

$(LOCAL_DEST)/testheaders.cpp:
	rm -rf $(LOCAL_DEST)/testheaders.*
	printf '#define INSTALL_REGTABLE 1\n' > $(LOCAL_DEST)/testheaders.cpp
	printf '#include "../derived/registers/%s"\n' $(INSTLIST:%.xml=%.h) >> $(LOCAL_DEST)/testheaders.cpp
	chmod 555 $(LOCAL_DEST)/testheaders.cpp

$(LOCAL_DEST)/testheaders.txt: $(LOCAL_DEST)/testheaders.cpp
	$(CXX) -I/vobs/lc-comp -I/vobs/lc-comp/core -I/vobs/lc-comp/cosmos -c $(LOCAL_DEST)/testheaders.cpp -o $(LOCAL_DEST)/testheaders.o > $(LOCAL_DEST)/testheaders.txt 2>&1 || exit 0
	rm -f $(LOCAL_DEST)/testheaders.o
	test ! -s $(LOCAL_DEST)/testheaders.txt || (head $(LOCAL_DEST)/testheaders.txt | cat -n ; exit 9)

##
## cgmake help
##   Creates a message using Makefile lines starting with "##"
help::
	grep '^##' Makefile

$(HTML_DSTDIR): $(HTML_DIR)
	$(MKDIR) -p $@
	$(RSYNC) -lrpgo $</ $@/

$(PY_DSTDIR)/%.py: $(PY_SRCDIR)/%.py
	$(copy-file)

#------------------------------------
# Individual element build rules. (in order of execution)

Module/%.xml: $(FUNCSPEC_DIR)/%.docx
	$(MKDIR) -p $(@D)
	$(RM) -f $@
	$(docx2txt) $< $<.txt
	$(RegGen) -x -i $<.txt -o $@

Module/%.xml: $(FUNCSPEC_DIR)/%.doc
	$(MKDIR) -p $(@D)
	$(RM) -f $@
	ANTIWORDHOME=antiword $(RegGen) -i $< -o $@

$(FUNCSPEC_DIR)/%.docx.version.txt: $(FUNCSPEC_DIR)/%.docx.txt
	$(RM) -fr $@
	/bin/grep --word-regexp --with-filename Rev $< | /usr/bin/head -1 | sed -e 's/  */ /g' > $@

$(FUNCSPEC_DIR)/%.version.txt: $(FUNCSPEC_DIR)/%.txt
	$(RM) -fr $@
	/bin/grep --word-regexp --with-filename Rev $< | /usr/bin/head -1 | sed -e 's/  */ /g' > $@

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

derived/html/%/index.htm: %.xml $(XSLIST)
	$(RM) -fr $(@D)
	$(MKDIR) -p $(@D)
	$(HtmGen) -i $(patsubst derived/html/%/index.htm,%.xml,$(@)) -o $(@D)

# The index files are created all at once, by a single command
$(INDEX_FILES): $(HILIST) $(XSLIST)
	$(RM) -f $(INDEX_FILES) HtmMergeLog.txt
	$(HtmMerge) -i derived/html

#------------------------------------

