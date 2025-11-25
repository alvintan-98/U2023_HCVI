ifndef VIEW_ROOT 
  VIEW_ROOT:=$(shell "C:\Program Files\Rational\ClearCase\bin\cleartool.exe" pwv -root)
endif VIEW_ROOT

include ${VIEW_ROOT}\sapphire\Environment\Makefiles\win_paths.mk

ifeq "$(ConfigurationName)" "Debug"
SOURCES = xerces-c_2_6D.dll xerces-depdom_2_6D.dll \
	  xerces-c_2D.lib xerces-depdom_2D.lib \
	  xerces-c_2_6D.pdb xerces-depdom_2_6D.pdb
else
SOURCES = xerces-c_2_6.dll xerces-depdom_2_6.dll \
	  xerces-c_2.lib xerces-depdom_2.lib
endif

OBJECTS = $(addprefix $(DEST)\bin\,$(SOURCES))

all: libraries

libraries:	$(OBJECTS)

clean::
	${RM} -f $(OBJECTS)

$(DEST)\bin\%.dll:	%.dll
	$(copy-file)

$(DEST)\bin\%.lib:	%.lib
	$(copy-file)

$(DEST)\bin\%.pdb:	%.pdb
	$(copy-file)

define copy-file
  ${MKDIR} -p $(dir $@)
  ${CP} -p $< $@
  ${CHMOD} 755 $@
endef

