# Copyright 2001 Sun Microsystems, Inc.  All Rights Reserved

CCFLAGS= -mt -g -xsb

TARGET=Sort

TTLIBS=
TTFLAGS=
tooltalk:=TTLIBS=-L$(SWHOME)/lib -lswtt -ltt 
tooltalk:=TTFLAGS= -I$(SWHOME)/include -DSW_TOOLTALK

OBJS=Sort.o
#CPPFLAGS += -g -I. -I$(MOTIFHOME)/include
CPPFLAGS += -I. -I$(MOTIFHOME)/include
LDFLAGS += -L$(MOTIFHOME)/lib
#LDLIBS += -lXm -lgen -lXt -lX11 -lsocket
LDLIBS += -lXm -lgen -lXt -lX11 


.KEEP_STATE:

$(TARGET) : $(OBJS)
	  $(LINK.cc) -o $(@F) $(OBJS) $(LDLIBS)

clean:
	@rm -rf $(OBJS) $(TARGET) $(TARGET).prof $(TARGET).nm \
		mon.out *.tcov *.d tags .sb *~ *% core SunWS_cache
