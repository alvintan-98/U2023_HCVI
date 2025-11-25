CVIDIR=/opt/cvi

include $(CVIDIR)/samples/common.mak

CFLAGS += -I$(CVIDIR)/toolslib/printing

all: hires

hires: hires.c hires.h
		$(CC) $(CFLAGS) -o $@ hires.c $(CVIDIR)/toolslib/printing/prthires.o $(LDFLAGS)
