CVIDIR=/opt/cvi

include $(CVIDIR)/samples/common.mak

all: tcpserv tcpclnt

tcpserv: tcpserv.c tcpserv.h
	$(CC) $(CFLAGS) tcpserv.c -o $@ $(LDFLAGS)

tcpclnt: tcpclnt.c tcpserv.h
	$(CC) $(CFLAGS) tcpclnt.c -o $@ $(LDFLAGS)
