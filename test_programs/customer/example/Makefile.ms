
SCCS = "@(#) 1/19/92 5.1 EV_Makefile LTX";

FILES_TO_COPY = \
    example_FT.eva  example_TT.eva  example_DT.eva  example_LT.eva  example_ST.eva

COPY_DIR = trillium/test_programs/example

TASKDIR = test_programs/example

SHELL = /usr/bin/sh

SAR_DIR = $(TO_DIR)/../sar/$(TASKDIR)
FROM_SAR = $(FROM_MASTER)/../sar/$(TASKDIR)

COPY_SOURCES = \
	$(AUTO_TESTS) \
	$(FILES_TO_COPY) \
	$(LIB_C_FILES) \
	$(LIB_CXX_FILES) \
	$(DATA_LIB_C_FILES) \
	$(DATA_LIB_CXX_FILES) \
	$(STATIC_LIB_C_FILES) \
	$(STATIC_LIB_CXX_FILES) \
	$(MODULE_C_FILES) \
	$(MODULE_CXX_FILES) \
	$(TMC_FILES) \
	$(DDS_FILES) \
	$(LOCAL_INCLUDE) \
	$(YACC_FILE) \
	$(LEX_FILE) \
	$(BITMAPS) \
	$(PHOTOS) \
	$(TEST_C_MODULES) \
	$(TEST_CXX_MODULES) \
	$(OTHER_SOURCES)

COPY_SOURCES += EV_Makefile

SAR_S_SOURCES = $(SOURCES:%=$(SAR_DIR)/s.%) 

SAR_P_SOURCES = $(SOURCES:%=$(SAR_DIR)/p.%)

UPDATE_SUBDIRS = $(SUBDIRS:=.update)

ALL_SOURCE = \
	$(UPDATE_SUBDIRS) \
	$(COPY_SOURCES) 

all_source: $(ALL_SOURCE)

$(UPDATE_SUBDIRS): $$(@:%.update=%/EV_Makefile)
	cd $(@:.update=); \
	if ( test -z "$(CUR_DIR)") ; \
		then echo make_ms $(FROM_MASTER) $(TO_DIR) -r5 $(@:.update=) $(CUR_PHASE) ; \
		     make_ms $(FROM_MASTER) $(TO_DIR) -r5 $(@:.update=) $(CUR_PHASE) ; \
		else echo make_ms $(FROM_MASTER) $(TO_DIR) -r5 $(CUR_DIR)/$(@:.update=) $(CUR_PHASE) ; \
		     make_ms $(FROM_MASTER) $(TO_DIR) -r5 $(CUR_DIR)/$(@:.update=) $(CUR_PHASE) ; \
	fi

SUBDIR_MAKE = $(SUBDIRS:%=%/EV_Makefile)

$(SUBDIR_MAKE) : $$(@:%=$(FROM_MASTER)/$(TASKDIR)/%)
	@if (test ! -d $(@:%/EV_Makefile=%)) ; then mkdir -p $(@:%/EV_Makefile=%); fi; \
	if (test ! -d $(SAR_DIR)/$(@:%/EV_Makefile=%)) ; then mkdir -p $(SAR_DIR)/$(@:%/EV_Makefile=%); fi; \
	cd $(@:%/EV_Makefile=%); \
	rm -f EV_Makefile ; rm -f EV_Makefile.orig ; rm -f $(TO_DIR)/../sar/$(TASKDIR)/$(@:%/EV_Makefile=%)/s.EV_Makefile ; ifile="-i"EV_Makefile; echo /usr/sccs/get -k -r5 $(FROM_MASTER)/../sar/$(TASKDIR)/$(@:%/EV_Makefile=%)/s.EV_Makefile ; /usr/sccs/get -k -r5 $(FROM_MASTER)/../sar/$(TASKDIR)/$(@:%/EV_Makefile=%)/s.EV_Makefile ; if (test -r EV_Makefile) ; then echo /usr/sccs/admin -n -r5 $$ifile $(TO_DIR)/../sar/$(TASKDIR)/$(@:%/EV_Makefile=%)/s.EV_Makefile ; /usr/sccs/admin -n -r5 $$ifile $(TO_DIR)/../sar/$(TASKDIR)/$(@:%/EV_Makefile=%)/s.EV_Makefile ; mv EV_Makefile EV_Makefile.orig ; chmod 444 EV_Makefile.orig ; echo /usr/sccs/get $(TO_DIR)/../sar/$(TASKDIR)/$(@:%/EV_Makefile=%)/s.EV_Makefile ; /usr/sccs/get $(TO_DIR)/../sar/$(TASKDIR)/$(@:%/EV_Makefile=%)/s.EV_Makefile ; else echo "ERROR: failed to retrieve" EV_Makefile " from " $(TASKDIR)/$(@:%/EV_Makefile=%) ; exit 1 ; fi; \
	pwd; \
	echo "===> $@"

$(COPY_SOURCES): $$(@:%=$(FROM_SAR)/s.%)
	@rm -f $@ ; rm -f $@.orig ; rm -f $(TO_DIR)/../sar/$(TASKDIR)/s.$@ ; ifile="-i"$@; echo /usr/sccs/get -k -r5 $(FROM_MASTER)/../sar/$(TASKDIR)/s.$@ ; /usr/sccs/get -k -r5 $(FROM_MASTER)/../sar/$(TASKDIR)/s.$@ ; if (test -r $@) ; then echo /usr/sccs/admin -n -r5 $$ifile $(TO_DIR)/../sar/$(TASKDIR)/s.$@ ; /usr/sccs/admin -n -r5 $$ifile $(TO_DIR)/../sar/$(TASKDIR)/s.$@ ; mv $@ $@.orig ; chmod 444 $@.orig ; echo /usr/sccs/get $(TO_DIR)/../sar/$(TASKDIR)/s.$@ ; /usr/sccs/get $(TO_DIR)/../sar/$(TASKDIR)/s.$@ ; else echo "ERROR: failed to retrieve" $@ " from " $(TASKDIR) ; exit 1 ; fi; \
	echo "===> $@"

all_the_time:

