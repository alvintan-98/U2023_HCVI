PATTERNS:=

CADENCE_TEST_DIR:=.
include $(CADENCE_TEST_DIR)/Makefile.opt
include $(CADENCE_TEST_DIR)/CadenceTest.mak

#CPM_PATTERN_DIR:=patterns/cpm
#include $(CPM_PATTERN_DIR)/cpm.mak
TN:=cpm
$(TN)_DIR:=patterns/$(TN)
include $($(TN)_DIR)/$(TN).mak


TN:=patterns
$(TN)_DIR:=$(TN)
include $($(TN)_DIR)/$(TN).mak

TN:=dpmo
$(TN)_DIR:=patterns/$(TN)
include $($(TN)_DIR)/$(TN).mak

#CPM_PATTERN_DIR:=patterns/cpm
#include $(CPM_PATTERN_DIR)/cpm.mak

all : $(PATTERNS)


clean : 
	-rm -f $(PATTERNS)


#
