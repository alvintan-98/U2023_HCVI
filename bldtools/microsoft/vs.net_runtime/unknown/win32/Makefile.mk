ifndef VIEW_ROOT 
  VIEW_ROOT:=$(shell "C:\Program Files\Rational\ClearCase\bin\cleartool.exe" pwv -root)
endif VIEW_ROOT

include ${VIEW_ROOT}\sapphire\Environment\Makefiles\win_paths.mk

SOURCE_DLLS := $(wildcard *.dll)
# the following source NEED to be copied, even when using purify
PURE_SOURCE_DLLS := dbghelp.dll
DEST_DLLS := $(addprefix $(DEST)\bin\,$(SOURCE_DLLS))
PURE_DEST_DLLS := $(addprefix $(DEST)\bin\,$(PURE_SOURCE_DLLS))

rebuild:	clean all

all: libraries

# Do not copy most libraries into bin if we are using purify.

ifneq "$(UsePurify)" ""
libraries: $(PURE_DEST_DLLS)
else
libraries:	$(DEST_DLLS)
endif

clean:
	${RM} -rf $(DEST_DLLS)

$(DEST)\bin\%.dll:	%.dll
	$(copy-file)

define copy-file
  ${MKDIR} -p $(dir $@)
  ${CP} -m $< $@
  ${CHMOD} 755 $@
endef

