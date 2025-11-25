#
# Makefile for building StarView Agent on Windows 2000
#

####### Compiler, tools and options
##### Set FPLDIR to FPL Directory
CC	=	cl
CXX	=	cl
CFLAGS	=	-nologo -W3 -MT -O2 -DNO_DEBUG
INCPATH	=	-I"$(FPLDIR)\stargen\prims" -I"$(FPLDIR)\stargen\linux\include\linux" -I"$(FPLDIR)\stargen\win2k"
LINK	=	link
LIBS	=	setupapi.lib kernel32.lib user32.lib gdi32.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib imm32.lib winmm.lib wsock32.lib

SOURCES	=	svagent.c
OBJECTS	=	svagent.obj
TARGET	=	svagent.exe

####### Implicit rules

.SUFFIXES: .cpp .cxx .cc .C .c

.cpp.obj:
	$(CXX) -c $(CXXFLAGS) $(INCPATH) -o $@ $<

.cxx.obj:
	$(CXX) -c $(CXXFLAGS) $(INCPATH) -o $@ $<

.cc.obj:
	$(CXX) -c $(CXXFLAGS) $(INCPATH) -o $@ $<

.C.obj:
	$(CXX) -c $(CXXFLAGS) $(INCPATH) -o $@ $<

.c.obj:
	$(CC) -c $(CFLAGS) $(INCPATH) -o $@ $<

####### Build rules

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(LINK) $(LFLAGS) /OUT:$(TARGET) $(OBJECTS) $(LIBS)

clean:
	-del $(OBJECTS) $(TARGET)

svagent.obj: svagent.c
