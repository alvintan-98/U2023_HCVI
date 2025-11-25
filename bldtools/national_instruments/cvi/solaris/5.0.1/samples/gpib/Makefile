CVIDIR=/opt/cvi

include $(CVIDIR)/samples/common.mak

LDFLAGS += -lsocket -lnsl

all: gpibrw

gpibrw: gpibrw.c gpibrw.h
		$(CC) $(CFLAGS) -o $@ gpibrw.c $(CVIDIR)/bin/gpib.o $(LDFLAGS)
