include /vobs/lc-comp/cosmos/environment/make/base.mk


COPY_DEST := $(ARCH_DEST)/extm/include
COPY_SRC := .
COPY_SOURCES := \
	extm_syntax.h \
	extm_status_page.h \
	extm_wrapper_def.h \
	extm_wrapper_new.h \
	extm_useable_func.h \
	extm_digital_common.h \
#


EXTRA_DIR := /vobs/ltx_libs/include
EXTRA_SOURCES := \
	op_bus.hxx \
	sti_bus.hxx \
	tc_pr.h \
#
EXTRA_DEST := $(ARCH_DEST)/extm/include
EXTRA_COPY_SOURCES := $(EXTRA_SOURCES:%=$(EXTRA_DEST)/%)

# This is a non-typical make file, so we define every make target 
# separately.

OBJS := \
	extm_status_page.o \
	extm_wrapper_common_init.o\
#

EXTM_WRAPPER_OBJS := $(OBJS:%=$(LOCAL_DEST)/%)

EXTM_WRAPPER := extm_wrapper_common.o
EXTM_WRAPPER_VOB := /vobs/release/$(ARCH_NAME)/lib/$(EXTM_WRAPPER)
EXTM_WRAPPER_LIB := $(ARCH_DEST)/extm/lib/$(EXTM_WRAPPER)
EXTM_WRAPPER_LNK1 := linux/$(EXTM_WRAPPER)
EXTM_WRAPPER_LNK2 := $(EXTM_WRAPPER)

prebuild:: $(EXTRA_COPY_SOURCES)
library::  $(EXTM_WRAPPER_OBJS)
library::  $(EXTM_WRAPPER_LIB)
postbuild:: $(EXTM_WRAPPER_LNK1) $(EXTM_WRAPPER_LNK2)

$(EXTRA_DEST)/%: $(EXTRA_DIR)/%
	$(copy-file)

$(LOCAL_DEST)/extm_status_page.o: extm_status_page.cpp $(LOCAL_DEST)/
	$(CXX) $(CPPFLAGS) -pthread $(OPTIMIZATION_OPTIONS) -c -o $@ $<
	
$(LOCAL_DEST)/extm_wrapper_common_init.o: extm_wrapper_common.cpp $(LOCAL_DEST)/
	$(CXX) $(CPPFLAGS) -pthread $(OPTIMIZATION_OPTIONS) -c -o $@ $<


$(EXTM_WRAPPER_LNK1): $(EXTM_WRAPPER_VOB)
	$(LN) -s -f $< $@


$(EXTM_WRAPPER_LNK2): $(EXTM_WRAPPER_VOB)
	$(LN) -s -f $< $@



$(EXTM_WRAPPER_LIB): $(EXTM_WRAPPER_VOB)
	$(copy-file)

$(EXTM_WRAPPER_VOB): $(EXTM_WRAPPER_OBJS)
	$(RM) -f $@
	/usr/bin/ld -r -o $@ $?

$(EXTM_WRAPPER_OBJS): $(LOCAL_DEST)/

%/:
	$(MKDIR) -p $@

clean::
	$(RM) -f $(EXTRA_COPY_SOURCES)
	$(RM) -f $(EXTM_WRAPPER_OBJS)
	$(RM) -f $(EXTM_WRAPPER_LIB) $(EXTM_WRAPPER_VOB)


include /vobs/lc-comp/cosmos/environment/make/copy.mk
