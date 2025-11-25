ifndef VIEW_ROOT 
  VIEW_ROOT:=$(shell "C:\Program Files\Rational\ClearCase\bin\cleartool.exe" pwv -root)
endif VIEW_ROOT

include ${VIEW_ROOT}\sapphire\Environment\Makefiles\win_paths.mk

all: libraries

libraries:	${DEST}\python\omniORB\CORBA.py \
		${DEST}\python\omniORB\PortableServer.py \
		${DEST}\python\omniORB\PortableServer__POA.py \
		${DEST}\python\omniORB\URI.py \
		${DEST}\python\omniORB\__init__.py \
		${DEST}\python\omniORB\ir_idl.py \
		${DEST}\python\omniORB\tcInternal.py

clean:
	${RM} -rf ${DEST}\python\omniORB

$(DEST)\python\omniORB\%.py:	$(OMNIHOME)\lib\python\omniORB\%.py
	$(copy-file)

define copy-file
  ${MKDIR} -p $(dir $@)
  ${CP} -m $< $@
  ${CHMOD} 755 $@
endef

