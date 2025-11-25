ifndef VIEW_ROOT 
  VIEW_ROOT:=$(shell "C:\Program Files\Rational\ClearCase\bin\cleartool.exe" pwv -root)
endif VIEW_ROOT

include ${VIEW_ROOT}\sapphire\Environment\Makefiles\win_paths.mk

SOURCE_DLLS = $(notdir $(wildcard $(OMNIHOME)\bin\x86_win32\omni*.dll))

all: libraries

libraries:	$(addprefix $(DEST)\bin\,$(SOURCE_DLLS)) \
		$(DEST)\python\_omnipy.pyd

clean:
	${RM} -f ${DEST}\bin\omni*.dll
	${RM} -f $(DEST)\python\_omnipy.pyd

$(DEST)\bin\%.dll:	$(OMNIHOME)\bin\x86_win32\%.dll
	$(copy-file)

$(DEST)\python\_omnipy.pyd:	$(OMNIHOME)\lib\x86_win32\_omnipy.pyd
	$(copy-file)

define copy-file
  ${MKDIR} -p $(dir $@)
  ${CP} -m $< $@
  ${CHMOD} 755 $@
endef

