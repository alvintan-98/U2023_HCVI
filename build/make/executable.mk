ifeq "$(OSTYPE)" "linux"
	include /vobs/lc-comp/cosmos/environment/make/executable.mk
else

ifeq ($(origin BIN_DEST), undefined)
ifeq ($(origin RVOBS), undefined)
BIN_DEST := $(VOBS)\release\$(ARCH_NAME)\bin
else
BIN_DEST := $(RVOBS)\release\$(ARCH_NAME)\bin
endif
endif

ifeq ($(origin LIB_PATH), undefined)
ifeq ($(origin RVOBS), undefined)
LIB_PATH := $(VOBS)\release\$(ARCH_NAME)\bin
else
LIB_PATH := $(RVOBS)\release\$(ARCH_NAME)\bin
endif
endif

#build:: $(BIN_DEST)\$(TARGET).exe
#
#$(BIN_DEST)\$(TARGET).exe: $(CPPOBJECTS) $(RESFILES)
#	echo dest $(BIN_DEST)/$(TARGET).exe cppobjects $(CPPOBJECTS) resfiles $(RESFILES)
#	echo $(call slash,$(dir $(BIN_DEST)/$(TARGET).exe))
#	echo link.exe /nologo /debug /libpath:$(LIB_PATH) $(WIN_LINKOPTS) $(WIN_LIBPATHS) $(WIN_LIBS) /out:$@ $(CPPOBJECTS) $(RESOBJECTS)


build:: $(BIN_DEST)/$(TARGET).exe

$(BIN_DEST)/$(TARGET).exe: $(CPPOBJECTS) $(RESFILES)
	if not exist $(call slash,$(dir $@)) md $(call slash,$(dir $@))
	link.exe /nologo /debug /libpath:$(LIB_PATH) $(WIN_LINKOPTS) $(WIN_LIBPATHS) $(WIN_LIBS) /out:$@ $(CPPOBJECTS) $(RESOBJECTS)

clean::
	-del $(call slash,$(BIN_DEST)\$(TARGET).exe)

endif
