CVIDIR=/opt/cvi

include $(CVIDIR)/samples/common.mak

all: client server

client: client.c propui.h proputil.h cntlinfo.h
		$(CC) $(CFLAGS) -o $@ client.c proputil.c $(LDFLAGS)

server: server.c propui.h proputil.h cntlinfo.h
		$(CC) $(CFLAGS) -o $@ server.c proputil.c $(LDFLAGS)
