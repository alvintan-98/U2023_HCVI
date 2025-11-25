 ifndef VIEW_ROOT 
  VIEW_ROOT:=$(shell "C:\Program Files\Rational\ClearCase\bin\cleartool.exe" pwv -root)
endif VIEW_ROOT


include ${VIEW_ROOT}\sapphire\Environment\Makefiles\win_paths.mk

CPPDEFS= ${EXEGUI_CPPFLAGS} /D__WIN32__ /D__x86__ /D__NT__ /D__OSVERSION__=4 /GR /D_SEC /D_SECDLL 
CPPINCS = 

DLLLIBS= 
		  
EXTRALIBS=  
		 
# Standard rules.

NO_UNICODE=TRUE

include ${VIEW_ROOT}\sapphire\Environment\Makefiles\windows.mk

EXEOPTIONS:=${EXEOPTIONS} /SUBSYSTEM:WINDOWS /MACHINE:IX86

RC=rc.exe
RCFLAGS= /D_DEBUG
RCDEFS= /D_AFXDLL
RCINCS= /i ${DEST}\in-house\bin

SOURCEDIR= C:\xTOS_Tools_Delivery_Dir\awt\v2.10.31

RCSOURCES := $(wildcard *.rc)
ifeq "$(RCOBJECTS)" ""
  RCOBJECTS = $(RCSOURCES:%.rc=%.res)
endif

%.res:	%.rc 
	${RC} ${RCFLAGS} ${RCDEFS} ${RCINCS} $<


all:	executable 

idl:

libraries:	

executable:	${DEST}\bin\awt.exe ${DEST}\awt	

test:

fulltest:

clean::
	${RM} -fr *.obj ${DEST}\awt

${DEST}\bin\awt.exe:	 ${CPPOBJECTS} ${RCOBJECTS}

${DEST}\awt: 		awt.tar.gz
	${MKDIR} -p ${DEST}\awt
	gunzip -N -f -c awt.tar.gz > ${DEST}\awt\awt.tar
	cd ${DEST}\awt & tar -xf ${DEST}\awt\awt.tar
	del ${DEST}\awt\awt.tar
	touch ${DEST}\awt	


