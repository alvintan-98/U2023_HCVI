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

RCSOURCES := $(wildcard *.rc)
ifeq "$(RCOBJECTS)" ""
  RCOBJECTS = $(RCSOURCES:%.rc=%.res)
endif

%.res:	%.rc 
	${RC} ${RCFLAGS} ${RCDEFS} ${RCINCS} $<

all:	executable 

idl:

libraries:	

executable:	${DEST}\bin\fct.exe ${DEST}\fct	

test:

fulltest:

clean::
	${RM} -fr *.obj ${DEST}\fct

${DEST}\bin\fct.exe:	 ${CPPOBJECTS} ${RCOBJECTS}

${DEST}\fct:		fct.tar.gz                      
	${MKDIR} -p ${DEST}\fct
	gunzip -N -f -c fct.tar.gz > ${DEST}\fct\fct.tar
	cd ${DEST}\fct & tar -xf ${DEST}\fct\fct.tar
	del ${DEST}\fct\fct.tar
	touch ${DEST}\fct
		
		


