h41429
s 00009/00007/00052
d D 1.5 96/10/08 16:38:59 emk 6 5
c Tweak dependencies to workaround init not-up-to-date after successful build.
e
s 00002/00001/00057
d D 1.4 96/10/07 13:26:59 tor 5 4
c Set MOTIFHOME to /usr/dt -- compile under CDE
e
s 00001/00001/00057
d D 1.3 95/07/19 19:21:05 kts 4 3
c Intermediate save: file and about pop-ups
e
s 00002/00000/00056
d D 1.2 95/07/18 17:40:41 kts 3 1
c Setting speeds in speed zones
e
s 00000/00000/00000
d R 1.2 95/07/17 14:34:37 Codemgr 2 1
c SunPro Code Manager data about conflicts, renames, etc...
c Name history : 1 0 Makefile
e
s 00056/00000/00000
d D 1.1 95/07/17 14:34:36 kts 1 0
c date and time created 95/07/17 14:34:36 by kts
e
u
U
f e 0
t
T
I 1
# Makefile for "Freeway".
#
# "%W%    %E% SMI"
# Copyright 1991, 1994, 1995 Sun Microsystems, Inc.  All Rights Reserved
#

I 3
.KEEP_STATE:

E 3
D 5
CCFLAGS = -g -sb
E 5
I 5
D 6
MOTIFHOME = /usr/dt
CCFLAGS = -sb -g
E 6
I 6
CCFLAGS = -g -sb
E 6
E 5
CPPFLAGS += -I. -I$(MOTIFHOME)/include -I$(OPENWINHOME)/include 
LDFLAGS += -L$(MOTIFHOME)/lib -L$(OPENWINHOME)/lib
LDLIBS += -lXm -lgen -lXt -lX11 -lce -lsocket

PROGRAM = Freeway
SOURCES.c =
SOURCES.cc = main.cc window_ui.cc callbacks.cc traffic.cc\
	vehicle_list.cc vehicle.cc truck.cc\
	sports.cc maniac.cc police.cc 
SOURCES.h = maniac.h police.h sports.h truck.h vehicle.h\
D 4
	vehicle_list.h window_ui.h 
E 4
I 4
	vehicle_list.h window_ui.h about.h
E 4
GUI.icon = traffic.icon
GUI.bitmap = arrow_left.bitmap arrow_over.bitmap arrow_right.bitmap\
	arrow_up.bitmap traffic.mask

OBJECTS = \
	$(SOURCES.c:%.c=%.o) \
	$(SOURCES.cc:%.cc=%.o) 

D 6

E 6
# Compiler flags.

debug:=CCFLAGS=-g -sb 

# Standard targets.

debug all: $(PROGRAM)
D 6
objects: init $(OBJECTS)
E 6
I 6
objects: init .WAIT $(OBJECTS)
E 6

D 6
$(PROGRAM): init $(OBJECTS)
E 6
I 6
$(PROGRAM): $(SOURCES.h) $(GUI.icon) $(GUI.bitmap) .WAIT $(OBJECTS)
E 6
	LD_RUN_PATH=$(OPENWINHOME)/lib $(LINK.cc) -o $@ $(OBJECTS) $(LDLIBS)

D 6
init: $(SOURCES.h) $(GUI.icon) $(GUI.bitmap) 
E 6
I 6
init: $(SOURCES.h) $(GUI.icon) $(GUI.bitmap)
E 6

I 6

$(SOURCES.h) $(GUI.icon) $(GUI.bitmap):
	@sccs get $(SOURCES.h) $(GUI.icon) $(GUI.bitmap)

E 6
clean:
	@-sccs clean
	@-$(RM) -rf .sb $(OBJECTS) $(PROGRAM) \
	  *.BAK *.delta core .prof .nm mon.out \
D 6
	  *.tcov *.d tags *~ 
E 6
I 6
	  *.tcov *.d tags *~ $(TAG_FILE)
E 6

recompile: clean all

build:
	@sccs get SCCS

ctags:
	ctags++ *.cc >/tmp/ctags 2>&1


E 1
