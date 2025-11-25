#############################################################################
# Makefile for building StarView on Linux
#############################################################################

####### Compiler, tools and options
####### Set FPLDIR to FPL Directory
FPLDIR	=	/usr/src
#QTDIR	=	/usr/lib/qt-3.3
QTDIR	=	/u/todnguye/work/qt

CC	=	gcc
CXX	=	g++ 
CFLAGS	=	-pipe -g  -Wall -W -O2 -D_REENTRANT -DQT_THREAD_SUPPORT -DNO_DEBUG
CXXFLAGS=	-pipe -g  -Wall -W -O2 -D_REENTRANT -DQT_THREAD_SUPPORT -DNO_DEBUG
INCPATH	=	-I$(QTDIR)/include -I$(FPLDIR)/stargen/starfabric/prims -I$(FPLDIR)/stargen/starfabric/linux/include/linux
LINK	=	g++
LFLAGS	=	
LIBS	=	-L$(QTDIR)/lib -lqt -lqt-mt -L/usr/X11R6/lib -lpthread -lpng -lGLU -lXmu -lXi -lGL -lz -lXft -lmng -ljpeg -lSM -lICE -ldl -lfreetype -lXrender -lXext -lX11 -lm
MOC	=	$(QTDIR)/bin/moc
UIC	=	$(QTDIR)/bin/uic

####### Files

HEADERS =	application.h \
		chip.h \
		cmdline.h \
		frame.h \
		ioctldevice.h \
		svrom.h \
		usergui.h \
		view.h
SOURCES =	application.cpp \
		chip.cpp \
		cmdsrom.cpp \
		frame.cpp \
		initchips.cpp \
		ioctl.cpp \
		usergui.cpp
OBJECTS =	application.o \
		chip.o \
		cmdsrom.o \
		frame.o \
		initchips.o \
		ioctl.o \
		usergui.o

SRCMOC	=	moc_application.cpp \
		moc_cmdline.cpp \
		moc_frame.cpp \
		moc_ioctldevice.cpp \
		moc_usergui.cpp \
		moc_view.cpp
OBJMOC	=	moc_application.o \
		moc_cmdline.o \
		moc_frame.o \
		moc_ioctldevice.o \
		moc_usergui.o \
		moc_view.o
DIST	=	
TARGET	=	starview
INTERFACE_DECL_PATH = .

####### Implicit rules

.SUFFIXES: .cpp .cxx .cc .C .c

.cpp.o:
	$(CXX) -c $(CXXFLAGS) $(INCPATH) -o $@ $<

.cxx.o:
	$(CXX) -c $(CXXFLAGS) $(INCPATH) -o $@ $<

.cc.o:
	$(CXX) -c $(CXXFLAGS) $(INCPATH) -o $@ $<

.C.o:
	$(CXX) -c $(CXXFLAGS) $(INCPATH) -o $@ $<

.c.o:
	$(CC) -c $(CFLAGS) $(INCPATH) -o $@ $<

####### Build rules


all: $(TARGET)

$(TARGET): $(UICDECLS) $(OBJECTS) $(OBJMOC) 
	$(LINK) $(LFLAGS) -o $(TARGET) $(OBJECTS) $(OBJMOC) $(LIBS)

moc: $(SRCMOC)

clean:
	-rm -f $(OBJECTS) $(OBJMOC) $(SRCMOC) $(UICIMPLS) $(UICDECLS) $(TARGET)

####### Compile

application.o: application.cpp \
		application.h

chip.o: chip.cpp \
		chip.h

cmdsrom.o: cmdsrom.cpp \
		cmdline.h \
		ioctldevice.h \
		svrom.h

frame.o: frame.cpp \
		frame.h \
		usergui.h \
		view.h \
		chip.h \
		ioctldevice.h \
		application.h

initchips.o: initchips.cpp \
		view.h \
		chip.h \
		ioctldevice.h \
		application.h

ioctl.o: ioctl.cpp \
		ioctldevice.h

usergui.o: usergui.cpp \
		cmdline.h \
		ioctldevice.h \
		svrom.h \
		usergui.h \
		view.h \
		chip.h \
		application.h

moc_application.o: moc_application.cpp \
		application.h

moc_cmdline.o: moc_cmdline.cpp \
		cmdline.h \
		ioctldevice.h \
		svrom.h

moc_frame.o: moc_frame.cpp \
		frame.h \
		usergui.h \
		view.h \
		chip.h \
		ioctldevice.h \
		application.h

moc_view.o: moc_view.cpp \
		view.h \
		chip.h \
		ioctldevice.h \
		application.h

moc_ioctldevice.o: moc_ioctldevice.cpp \
		ioctldevice.h

moc_usergui.o: moc_usergui.cpp \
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

moc_ioctldevice.cpp: ioctldevice.h
	$(MOC) ioctldevice.h -o moc_ioctldevice.cpp

moc_usergui.cpp: usergui.h
	$(MOC) usergui.h -o moc_usergui.cpp

moc_view.cpp: view.h
	$(MOC) view.h -o moc_view.cpp

