CVIDIR=/opt/cvi

include $(CVIDIR)/samples/common.mak

all: serial

serial: serial.c serial.h
	$(CC) $(CFLAGS) serial.c -o $@ $(LDFLAGS)
