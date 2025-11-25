ifeq "$(OSTYPE)" "linux"
	include /vobs/lc-comp/cosmos/environment/make/qt.mk
else
#------------------------------------------------------------------------------
#
# Include this makefile if you need to build Qt source files.
#
# The MOCFILES, QRCFILES and UIFILES variables may be set before including
# this makefile in order to process more source files.
#
#------------------------------------------------------------------------------

ifeq ($(origin MOCFILES), undefined)
	MOCFILES := $(wildcard *.moc)
endif
ifeq ($(origin QRCFILES), undefined)
	QRCFILES := $(wildcard *.qrc)
endif
ifeq ($(origin UIFILES), undefined)
	UIFILES  := $(wildcard *.ui)
endif
ifeq ($(origin RESFILES), undefined)
	RESFILES  := $(wildcard *.rc)
endif

SKIP_DEF := true
MOCSOURCES := $(MOCFILES:%.h=$(ARCH_NAME)/%_moc.cpp) \
			  $(PREPROCESS_MOCFILES:%.h=$(ARCH_NAME)\moc_preprocess/%_moc.cpp)
QRCSOURCES := $(QRCFILES:%.qrc=$(ARCH_NAME)/%_qrc.cpp)
UISOURCES  := $(UIFILES:%.ui=%_ui.h)
RESOBJECTS := $(RESFILES:%.rc=%.res)

EXTRADEPS += $(UISOURCES)

CPPSOURCES += $(MOCSOURCES) $(QRCSOURCES)

CPPINCS += \
	/I$(ARCH_NAME) \
	/I$(QT_DIR)\include \
	/I$(QT_DIR)\include\QtWidgets \
	/I$(QT_DIR)\include\QtCore \
	/I$(QT_DIR)\include\QtGui \

# Note, some of these were copied from the compile output of a 
# QtCreator based project. They might not be needed, but it seems
# like a good idea to include them.
WIN_CPPDEFS += \
	-DWIN32 \
	-DWIN64 \
	-DQT_CORE_LIB \
	-DQT_GUI_LIB \
	-DQT_WIDGETS_LIB \
	-DQT_NETWORK_LIB \
	-c -nologo -Zc:wchar_t -FS -Zc:strictStrings -Zc:throwingNew \
	-Z7 -MDd -GR -wd4577 -wd4467 -wd4127 -wd4458 -wd4714 -wd4267 \
	-EHsc


WIN_LIBS += \
	$(QT_DIR)\lib\Qt5Cored.lib \
	$(QT_DIR)\lib\Qt5Guid.lib \
	$(QT_DIR)\lib\Qt5Widgetsd.lib \
	$(QT_DIR)\lib\Qt5Networkd.lib \

WIN_LINKOPTS += /NOLOGO /DYNAMICBASE /SUBSYSTEM:WINDOWS

prebuild:: $(UISOURCES) $(QRCSOURCES) $(MOCSOURCES)

$(ARCH_NAME)/moc_preprocess/%.h: %.h
	#del $@
	if not exist $(call slash,$(dir $@)) md $(call slash,$(dir $@))
	# $(QT_DIR)\bin\moc -E -o $@ $<
	$(PRECXX) $(CXX) -x c++-header -DQ_MOC_RUN -E -m64 -Wall $(CXXFLAGS) $(WOPTIONS) $(OPTIMIZATION_OPTIONS) $(CXX_COVERAGE_OPTIONS) $(CPPDEFS) $(call opt,$(CPPINCS)) $(PCHINC) -o $@ $<

# -p is the prefix of the original .h file
# -f says to use the original .h file instead of the preprocessed version
# in the #include that moc generates
$(ARCH_NAME)\moc_preprocess/%_moc.cpp: $(ARCH_NAME)\moc_preprocess/%.h
	#del $@
	if not exist $(call slash,$(dir $@)) md $(call slash,$(dir $@))
	$(QT_DIR)\bin\moc -p .. -f $*.h -o $@ $< $(WIN_CPPDEFS) $(call switch_include_opt,$(CPPINCS))

$(ARCH_NAME)/%_moc.cpp: %.h
	#del $@
	if not exist $(call slash,$(dir $@)) md $(call slash,$(dir $@))
	$(QT_DIR)\bin\moc $(MOCINCS) -o $@ $<

$(ARCH_NAME)/%_qrc.cpp: %.qrc
	#del $@
	if not exist $(call slash,$(dir $@)) md $(call slash,$(dir $@))
	$(QT_DIR)\bin\rcc -name $(TARGET) -o $@ $<

%_ui.h: %.ui
	#del $@
	if not exist $(call slash,$(dir $@)) md $(call slash,$(dir $@))
	$(QT_DIR)\bin\uic -o $@ $<

%.rc:
	if not exist $(call slash,$(dir $@)) md $(call slash,$(dir $@))
	rc.exe $@ $<
	
# make each cpp file dependent on all of the generated ui files
$(ARCH_NAME)/%.obj: $(UISOURCES)

clean::
	-rd /s /q $(ARCH_NAME)

endif
