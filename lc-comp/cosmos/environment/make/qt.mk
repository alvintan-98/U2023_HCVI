#------------------------------------------------------------------------------
#
# Include this makefile if you need to build Qt source files.
#
# The MOCFILES, QRCFILES and UIFILES variables may be set before including
# this makefile in order to process more source files.
#
#------------------------------------------------------------------------------

MOC := /usr/bin/moc-qt5
RCC := /usr/bin/rcc-qt5
UIC := /usr/bin/uic-qt5

MOCFILES += $(wildcard *.moc)
QRCFILES += $(wildcard *.qrc)
UIFILES  += $(wildcard *.ui)

MOCSOURCES := $(MOCFILES:%.h=$(LOCAL_DEST)/%_moc.cpp) \
			  $(PREPROCESS_MOCFILES:%.h=$(LOCAL_DEST)/moc_preprocess/%_moc.cpp)
QRCSOURCES := $(QRCFILES:%.qrc=$(LOCAL_DEST)/%_qrc.cpp)
UISOURCES  := $(UIFILES:%.ui=%_ui.h)

CPPSOURCES += $(MOCSOURCES) $(QRCSOURCES)

# Turn on warnings as errors
CPPFLAGS += -Wall -Wextra \
        -Wno-reorder \
        -Wchar-subscripts \
	-Wmaybe-uninitialized \
	-Wmissing-braces \
	-Wparentheses \
	-Wsign-compare \
	-Wstrict-aliasing \
	-Wswitch \
	-Wuninitialized \
	-Wunknown-pragmas \
	-Wunused-but-set-variable \
	-Wunused-value \
	-Wunused-variable \

#	-Wconversion # can't use this because it flags errors in Qt header files

CPPINCS += \
	-I$(LOCAL_DEST) \

CPPDEFS += -fno-strict-aliasing
# Rules.

prebuild:: $(UISOURCES) $(QRCSOURCES) $(MOCSOURCES)

$(LOCAL_DEST)/moc_preprocess/%.h: %.h
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	# $(MOC) -E -o $@ $<
	$(PRECXX) $(CXX) $(CPPFLAGS) -x c++-header -DQ_MOC_RUN -E -m64 -Wall $(CXXFLAGS) $(OPTIMIZATION_OPTIONS) $(CPPDEFS) $(CPPINCS) $(PCHINC) -o $@ $<

# -p is the prefix of the original .h file
# -f says to use the original .h file instead of the preprocessed version
# in the #include that moc generates
$(LOCAL_DEST)/moc_preprocess/%_moc.cpp: $(LOCAL_DEST)/moc_preprocess/%.h
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(MOC) -p .. -f $*.h -o $@ $<

$(LOCAL_DEST)/%_moc.cpp: %.h
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(MOC) $(MOCINCS) -o $@ $<

$(LOCAL_DEST)/%_qrc.cpp: %.qrc
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(RCC) -name $(TARGET) -o $@ $<

%_ui.h: %.ui
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(UIC) -o $@ $<

clean::
	$(RM) -rf $(LOCAL_DEST)

