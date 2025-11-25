ifeq "$(OSTYPE)" "linux"
	include /vobs/lc-comp/cosmos/environment/make/library.mk
else

# this name will switch depending on whether we are a debug build
LIB_NAME := $(TARGET)
ifeq ($(origin LIB_DEST), undefined)
ifeq ($(origin RVOBS), undefined)
LIB_DEST := $(VOBS)\release\$(ARCH_NAME)\bin
else
LIB_DEST := $(RVOBS)\release\$(ARCH_NAME)\bin
endif
endif

ifeq ($(origin WIN_LIBPATHS), undefined)
WIN_LIBPATHS := $(LIB_DEST)
endif

build:: $(LIB_DEST)\$(LIB_NAME).dll

$(LIB_DEST)\$(LIB_NAME).lib $(LIB_DEST)\$(LIB_NAME).dll: $(CPPOBJECTS)
	if not exist $(call slash,$(dir $@)) md $(call slash,$(dir $@))
	del $(LIB_DEST)\$(TARGET).dll > nul 2>&1
	del $(LIB_DEST)\$(TARGET).lib > nul 2>&1
	del $(LIB_DEST)\$(TARGET).pdb > nul 2>&1
	del $(LIB_DEST)\$(TARGET).ilk > nul 2>&1
	del $(LIB_DEST)\$(TARGET).exp > nul 2>&1
ifeq "$(SKIP_DEF)" "true"
	link.exe /dll /debug /LIBPATH:$(WIN_LIBPATHS) $(WIN_LINKOPTS) $(WIN_LIBS) /out:$@ $(CPPOBJECTS)
else
	$(RVOBS)\build\scripts\win-makedef.pl $(LIB_NAME) $(CPPOBJECTS) > $(ARCH_NAME)/$(LIB_NAME).def
	link.exe /nologo /dll /debug /def:$(ARCH_NAME)/$(LIB_NAME).def /LIBPATH:$(WIN_LIBPATHS) $(WIN_LINKOPTS) $(WIN_LIBS) /out:$@ $(CPPOBJECTS)
endif

clean::
	del $(LIB_DEST)\$(TARGET).*

endif
