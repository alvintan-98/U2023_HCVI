# Makefile for "Freeway".
#
# "@(#)Makefile	1.5    96/10/08 SMI"
# Copyright 1991, 1994, 1995 Sun Microsystems, Inc.  All Rights Reserved
#

.KEEP_STATE:

CCFLAGS = -g -sb
CPPFLAGS += -I. -I$(MOTIFHOME)/include -I$(OPENWINHOME)/include 
LDFLAGS += -L$(MOTIFHOME)/lib -L$(OPENWINHOME)/lib
LDLIBS += -lXm -lgen -lXt -lX11 -lce -lsocket

PROGRAM = Freeway
SOURCES.c =
SOURCES.cc = main.cc window_ui.cc callbacks.cc traffic.cc\
	vehicle_list.cc vehicle.cc truck.cc\
	sports.cc maniac.cc police.cc 
SOURCES.h = maniac.h police.h sports.h truck.h vehicle.h\
	vehicle_list.h window_ui.h about.h
GUI.icon = traffic.icon
GUI.bitmap = arrow_left.bitmap arrow_over.bitmap arrow_right.bitmap\
	arrow_up.bitmap traffic.mask

OBJECTS = \
	$(SOURCES.c:%.c=%.o) \
	$(SOURCES.cc:%.cc=%.o) 

# Compiler flags.

debug:=CCFLAGS=-g -sb 

# Standard targets.

debug all: $(PROGRAM)
objects: init .WAIT $(OBJECTS)

$(PROGRAM): $(SOURCES.h) $(GUI.icon) $(GUI.bitmap) .WAIT $(OBJECTS)
	LD_RUN_PATH=$(OPENWINHOME)/lib $(LINK.cc) -o $@ $(OBJECTS) $(LDLIBS)

init: $(SOURCES.h) $(GUI.icon) $(GUI.bitmap)


$(SOURCES.h) $(GUI.icon) $(GUI.bitmap):
	@sccs get $(SOURCES.h) $(GUI.icon) $(GUI.bitmap)

clean:
	@-sccs clean
	@-$(RM) -rf .sb $(OBJECTS) $(PROGRAM) \
	  *.BAK *.delta core .prof .nm mon.out \
	  *.tcov *.d tags *~ $(TAG_FILE)

recompile: clean all

build:
	@sccs get SCCS

ctags:
	ctags++ *.cc >/tmp/ctags 2>&1


