# This file defines the variables which are used in the other Makefile's

ifeq "$(OS)" "Windows_NT"
	PY26 = xxx/Win/bin/python2.6
else
	PY26 = /usr/bin/python3
endif

RDBUDIR = /vobs/src/rdbu

# Tester can be DMD, PHX, Xseries, etc.  It is used to keep the deliverable
# documentation in tester-specific sub-dirs under $LATEST_BUILD/../inhouse
TESTER_TYPE=Xseries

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
# Input files:
DIGHSB.pdeng := http://pdeng.ltxc.com/projects/sms_hs3/hsb_dig_fs.doc
AWGHSB.pdeng := http://pdeng.ltxc.com/projects/sms_hs3/bl3_hsb_awg_hw_spec.doc
DOC_PATHS = $(wildcard FuncSpec/*.doc)
DOC_NAMES = $(patsubst FuncSpec/%,%,$(DOC_PATHS))
DOWNLOADS = $(patsubst %,Downloads/%,$(DOC_NAMES))
TXT_DIFFS = $(patsubst %.doc,%.txt_diffs,$(DOC_NAMES))
DOC_UPDATES = $(patsubst %.doc,%.doc_update,$(DOC_NAMES))
ANTIWORD_TXT = $(patsubst %.doc,%.txt,$(DOC_PATHS) $(DOWNLOADS))

DOC_LIST:= $(notdir $(DOC_PATHS))


MOD_LIST_1:= $(patsubst Module/%.txt,%.xml,$(wildcard Module/*.txt))
MOD_LIST:= $(MOD_LIST_1)
INSTLIST_0:= $(wildcard *.xml)
INST_EXCLUDE:= RDBU.xml
INSTLIST:= $(filter-out $(INST_EXCLUDE), $(INSTLIST_0))
RF32MOD_LIST:= $(foreach var,$(wildcard Module_RF32/*.xml),$(notdir $(var)))

# Intermediate files:
DOC_XMLS  = $(patsubst %.doc,Module/%.xml,$(DOC_LIST))

Tools= /vobs/lc-comp/core/xdb/tools
RdbuGen= $(PY26) $(Tools)/RdbuTxt.py
RegGen= $(PY26) $(Tools)/RegGen.py
DefGen= $(PY26) $(Tools)/DefGen.py
VerGen= $(PY26) $(Tools)/VerGen.py
CppGen= $(PY26) $(Tools)/CppGen.py
PytGen= $(PY26) $(Tools)/PythGen.py
HtmGen= $(PY26) $(Tools)/HtmGen.py
HtmMerge= $(PY26) $(Tools)/HtmMerge.py

# These files should always be cleaned (i.e. not just when doing a
# "make clean".  That's because they name obsolete derived objects (or other
# files) that could eclipse a clearcase element, or do other things to mess
# up a regular build.
# 2 cut's are needed to process both elements and soft links
ALWAYS_CLEAN_LIST = $(shell cleartool ls LTXCRDB.xsl | grep eclipsed | cut -d' ' -f1 | cut -d'@' -f 1)
ALWAYS_CLEAN_LIST += derived/html/RDBU

RDBUXMLLIST := $(patsubst %.txt,%.xml,$(wildcard Module/*.txt))

DEFLIST= $(patsubst %.xml,derived/verilog_device/%.v,$(MOD_LIST))
VERLIST= $(patsubst %.xml,derived/verilog_instr/%.v ,$(INSTLIST))
CPPLIST= $(patsubst %.xml,derived/registers/%.h     ,$(INSTLIST))
PYTLIST= $(patsubst %.xml,derived/python/%.py       ,$(INSTLIST))

HILIST := $(patsubst %.xml,derived/html/%/index.htm,$(INSTLIST))
XSLIST = $(notdir $(wildcard $(Tools)/*.xsl))

INDEX_FILES = derived/html/index.htm derived/html/dummy.htm derived/html/LTXCRDB.xsl derived/html/Content.htm

.NO_DO_FOR_SIBLING: %Log.txt

#------------------------------------

debug_names:
	@echo 'Tools     ='               ; printf '  %s\n' $(Tools)
	@echo 'RdbuGen   ='               ; printf '  %s\n' $(RdbuGen)
	@echo 'RegGen    ='               ; printf '  %s\n' $(RegGen)
	@echo 'DefGen    ='               ; printf '  %s\n' $(DefGen)
	@echo 'VerGen    ='               ; printf '  %s\n' $(VerGen)
	@echo 'CppGen    ='               ; printf '  %s\n' $(CppGen)
	@echo 'PytGen    ='               ; printf '  %s\n' $(PytGen)
	@echo 'HtmGen    ='               ; printf '  %s\n' $(HtmGen)
	@echo 'HtmMerge  ='               ; printf '  %s\n' $(HtmMerge)
	@echo 'RDBUXMLLIST ='             ; printf '  %s\n' $(RDBUXMLLIST)
	@echo 'DEFLIST   ='               ; printf '  %s\n' $(DEFLIST)
	@echo 'MOD_LIST   ='              ; printf '  %s\n' $(MOD_LIST)
	@echo 'MODLIST   ='               ; printf '  %s\n' $(MODLIST)
	@echo 'VERLIST   ='               ; printf '  %s\n' $(VERLIST)
	@echo 'CPPLIST   ='               ; printf '  %s\n' $(CPPLIST)
	@echo 'PYTLIST   ='               ; printf '  %s\n' $(PYTLIST)
	@echo 'HILIST    ='               ; printf '  %s\n' $(HILIST)
	@echo 'XSLIST    ='               ; printf '  %s\n' $(XSLIST)
	@echo 'HTMLIST   ='               ; printf '  %s\n' $(HTMLIST)
	@echo 'INDEX_FILES ='             ; printf '  %s\n' $(INDEX_FILES)
	@echo 'ALWAYS_CLEAN_LIST ='       ; printf '  %s\n' $(ALWAYS_CLEAN_LIST)
	@echo 'INSTLIST :='               ; printf '  %s\n' $(INSTLIST)
	@echo 'DOC_XMLS :='               ; printf '  %s\n' $(DOC_XMLS)
	@echo 'Tools    :='               ; printf '  %s\n' $(Tools)
	@echo 'ANTIWORD_TXT ='            ; printf '  %s\n' $(ANTIWORD_TXT)
	@echo 'TXT_DIFFS ='               ; printf '  %s\n' $(TXT_DIFFS)
	@echo 'DOC_UPDATES ='             ; printf '  %s\n' $(DOC_UPDATES)
	@echo 'DOC_PATHS =' ; printf '  %s\n' $(DOC_PATHS)

