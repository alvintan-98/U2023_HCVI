CVIDIR=/opt/cvi
X11DIR=/usr/openwin

include $(CVIDIR)/samples/common.mak

CFLAGS=$(ANSIFLAG) -I$(CVIDIR)/include  -I$(X11DIR)/include
LDFLAGS=-L$(CVIDIR)/misc/lib -L$(X11DIR)/lib

all: xproptime xlibtime

xproptime: xproptime.c
		$(CC) $(CFLAGS) $(LDFLAGS) -o $@ xproptime.c -lxprop -lX11 -lsocket

xlibtime: xlibtime.c
		$(CC) $(CFLAGS) $(LDFLAGS) -o $@ xlibtime.c -lX11 -lsocket

