#
# Makefile for a blank, standalone tool 
#
## ARCH is an environment variable on both Solaris (sun4)  and Linux (i686)
## expects gmake not make!
SAUILIB = ..

## Solaris (sun4) macros
SUN_CCFLAGS=-DENABLE_DEBUG -DSYSV -DWS6 -features=no%conststrings -library=iostream -DNEED_C_LINKAGE
SUN_OPTIONS=-DDEBUG_BUILD -DTRIL -DSUN_TARGET=1 -DENVISION   -DTC  -Dsun4  -DFORCE  -g -xildoff -DUNIFIED_BUILD  -PIC -mt -DNARROWPROTO -DXTFUNCPROTO -xwe +w -Qoption ccfe -expand=420   -DC_PLUSPLUS -I.  -DNARROWPROTO -DXTFUNCPROTO
SUN_CC =/vobs/compilers/6.2/SUNWspro/bin/CC

## Linux (i686) macros
LINUX_CCFLAGS=-DDEBUG_BUILD -DLINUX  -DENABLE_DEBUG -Wwrite-strings -DV3  -DTRIL -DLINUX_TARGET -DENVISION -DTC -Di686  -DFORCE  -DUNIFIED_BUILD  -fPIC -pthread  -DNARROWPROTO -DXTFUNCPROTO -Werror   -Wno-error -DC_PLUSPLUS -I. -DNARROWPROTO -DXTFUNCPROTO
LINUX_OPTIONS=
LINUX_CC = /usr/bin/g++

## based on our architecture
ifneq ("$(ARCH)",  "i686")
CC = $(SUN_CC)
CCOPTIONS = $(SUN_OPTIONS)
CCFLAGS = -g -DDO_SAUILIB  $(SUN_CCFLAGS) 
LDLIBS = $(SAUILIB)/$(ARCH)/libs/sauilib.a  $(SAUILIB)/$(ARCH)/libs/libXpm.a
LIBS= -lXm -lXt -lX11 -lXext -lm -liostream -lexpat -lnsl -lsocket -ldl -lintl -lrt
else
CC = $(LINUX_CC)
CCOPTIONS =  $(LINUX_OPTIONS)
CCFLAGS = -g -DDO_SAUILIB  $(LINUX_CCFLAGS) 
LDLIBS = $(SAUILIB)/$(ARCH)/libs/sauilib.a  
LIBS= -lXm -lXt -lX11 -lXext -lm -lexpat -lXpm
endif


CFLAGS= -I. -I$(SAUILIB)/$(ARCH)/include  -I/usr/include -I/usr/dt/include -I/usr/openwin/include -I/usr/openwin/share/include/portable
LDFLAGS= -L/usr/lib -L/usr/X11R6/lib -L/usr/lib/Xm  -L/usr/dt/lib -L/usr/openwin/lib -L$(SAUILIB)/$(ARCH)/libs


## standard files here
SRC = \
      callbacks.o creation.o tool_frames.o  \
      bxutils.o main.o diagram_ops.o toolbars.o

## object names of our standard files here
OBJ= $(SRC:%.cxx=%.o)

.SUFFIXES: .c .cxx .o
.c.o:
	$(CC) $(CCOPTIONS) $(CFLAGS) -c $*.c
 
.cxx.o:
	$(CC) -c  $(@:%.o=%.cxx) $(CCFLAGS) $(CFLAGS) -o $@
        
ALL: $(OBJ)
	
## tell make where it should get the object files from
$(OBJ):$(SRC:%.o=%.cxx)

gdtedit : $(OBJ)
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJ) $(LDLIBS) -o $@ $(LIBS)


