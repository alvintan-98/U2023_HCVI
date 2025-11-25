CVIDIR=/opt/cvi

include $(CVIDIR)/samples/common.mak

all: fileio

fileio: fileio.c fileio.h
	$(CC) $(CFLAGS) fileio.c -o $@ $(LDFLAGS)
