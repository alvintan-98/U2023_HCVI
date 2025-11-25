ifndef VIEW_ROOT 
  VIEW_ROOT:=$(shell "C:\Program Files\Rational\ClearCase\bin\cleartool.exe" pwv -root)
endif VIEW_ROOT

 include ${VIEW_ROOT}\sapphire\Environment\Makefiles\win_paths.mk

all: libraries

libraries:	${DEST}\bin\boost_regex_vc7_mdi.dll  \
		${DEST}\bin\boost_regex_vc7_mdi.lib  \
		${DEST}\bin\boost_regex_vc7_mdid.dll \
		${DEST}\bin\boost_regex_vc7_mdid.lib

clean:

$(DEST)\bin\%:	%
	$(copy-file)

define copy-file
  ${MKDIR} -p $(dir $@)
  ${CP} -m $< $@
  ${CHMOD} 755 $@
endef
