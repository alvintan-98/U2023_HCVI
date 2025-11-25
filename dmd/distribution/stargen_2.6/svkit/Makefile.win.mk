#############################################################################
# Makefile for building StarView on Windows 2000
#############################################################################

####### Compiler, tools and options

QTLIBS	=	$(QTDIR)\lib\qt.lib /NODEFAULTLIB:msvcrt.lib
QTDLLS	=	
QTLIBD	=	$(QTDIR)\lib\qt-mt230nc.lib $(QTDIR)\lib\qtmain.lib /NODEFAULTLIB:msvcrt.lib
QTDLLD	=	-DQT_DLL

###### Change to QTLIBD/QTDLLD for dynamic libraries and QTLIBS/QTDLLS for static libraries
QTLIB	=	$(QTLIBD)
QTDLL	=	$(QTDLLD)

WIN2KDEF=	
WIN98NTDEF=	-DCLIENT_ONLY

##### Change to WIN2KDEF for Windows 2000 and to WIN98NTDEF for Windows 98 and Windows NT V4
##### Set FPLDIR to FPL Directory
WINDEF 	=	$(WIN2KDEF)

CC	=	cl
CXX	=	cl
CFLAGS	=	-nologo -W3 -MT -O2 -DQT_THREAD_SUPPORT -DNO_DEBUG $(QTDLL) $(WINDEF)
CXXFLAGS=	-nologo -W3 -MT -O2 -DQT_THREAD_SUPPORT -DNO_DEBUG $(QTDLL) $(WINDEF)
INCPATH	=	-I$(QTDIR)\include -I"$(FPLDIR)\stargen\prims" -I"$(FPLDIR)\stargen\linux\include\linux" -I"$(FPLDIR)\stargen\win2k"
LINK	=	link
LFLAGS	= 	/NOLOGO /SUBSYSTEM:windows	
LIBS	=	setupapi.lib $(QTLIB) kernel32.lib user32.lib gdi32.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib imm32.lib winmm.lib wsock32.lib
MOC	=	$(QTDIR)\bin\moc.exe
UIC	=	$(QTDIR)\bin\uic.exe

####### Files

HEADERS =	application.h \
		chip.h \
		cmdline.h \
		frame.h \
		view.h \
		ioctldevice.h \
		svrom.h \
		usergui.h
SOURCES =	application.cpp \
		chip.cpp \
		cmdsrom.cpp \
		frame.cpp \
		initchips.cpp \
		ioctl.cpp \
		usergui.cpp
OBJECTS =	application.obj \
		chip.obj \
		cmdsrom.obj \
		frame.obj \
		initchips.obj \
		ioctl.obj \
		usergui.obj

SRCMOC	=	moc_application.cpp \
		moc_cmdline.cpp \
		moc_frame.cpp \
		moc_view.cpp \
		moc_ioctldevice.cpp \
		moc_usergui.cpp
OBJMOC	=	moc_application.obj \
		moc_cmdline.obj \
		moc_frame.obj \
		moc_view.obj \
		moc_ioctldevice.obj \
		moc_usergui.obj
DIST	=
TARGET	=	starview.exe

####### Implicit rules

.SUFFIXES: .cpp .cxx .cc .C .c

.cpp.obj:
	$(CXX) -c $(CXXFLAGS) $(INCPATH) -Fo$@ $<

.cxx.obj:
	$(CXX) -c $(CXXFLAGS) $(INCPATH) -Fo$@ $<

.cc.obj:
	$(CXX) -c $(CXXFLAGS) $(INCPATH) -Fo$@ $<

.C.obj:
	$(CXX) -c $(CXXFLAGS) $(INCPATH) -Fo$@ $<

.c.obj:
	$(CC) -c $(CFLAGS) $(INCPATH) -Fo$@ $<

####### Build rules

all: $(TARGET)

$(TARGET): $(UICDECLS) $(OBJECTS) $(OBJMOC) 
	$(LINK) $(LFLAGS) /OUT:$(TARGET) $(OBJECTS) $(OBJMOC) $(LIBS)

moc: $(SRCMOC)

clean:
	-del $(OBJECTS) -del $(OBJMOC) -del $(SRCMOC) -del $(TARGET)

####### Compile

application.obj: application.cpp \
		application.h

chip.obj: chip.cpp \
		chip.h

cmdsrom.obj: cmdsrom.cpp \
		cmdline.h \
		ioctldevice.h \
		svrom.h

frame.obj: frame.cpp \
		frame.h \
		usergui.h \
		view.h \
		chip.h \
		ioctldevice.h \
		application.h

initchips.obj: initchips.cpp \
		view.h \
		chip.h \
		ioctldevice.h \
		application.h

ioctl.obj: ioctl.cpp \
		ioctldevice.h

usergui.obj: usergui.cpp \
		cmdline.h \
		ioctldevice.h \
		svrom.h \
		usergui.h \
		view.h \
		chip.h \
		application.h

moc_application.obj: moc_application.cpp \
		application.h

moc_cmdline.obj: moc_cmdline.cpp \
		cmdline.h \
		ioctldevice.h \
		svrom.h

moc_frame.obj: moc_frame.cpp \
		frame.h \
		usergui.h \
		view.h \
		chip.h \
		ioctldevice.h \
		application.h

moc_view.obj: moc_view.cpp \
		view.h \
		chip.h \
		ioctldevice.h \
		application.h

moc_ioctldevice.obj: moc_ioctldevice.cpp \
		ioctldevice.h

moc_usergui.obj: moc_usergui.cpp \
		usergui.h \
		view.h \
		chip.h \
		ioctldevice.h \
		application.h

moc_application.cpp: application.h
	$(MOC) application.h -o moc_application.cpp

moc_cmdline.cpp: cmdline.h
	$(MOC) cmdline.h -o moc_cmdline.cpp

moc_frame.cpp: frame.h
	$(MOC) frame.h -o moc_frame.cpp

moc_view.cpp: view.h
	$(MOC) view.h -o moc_view.cpp

moc_ioctldevice.cpp: ioctldevice.h
	$(MOC) ioctldevice.h -o moc_ioctldevice.cpp

moc_usergui.cpp: usergui.h
	$(MOC) usergui.h -o moc_usergui.cpp
