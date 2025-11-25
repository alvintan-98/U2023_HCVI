CVIDIR=/opt/cvi

include $(CVIDIR)/samples/common.mak

CFLAGS += -I$(CVIDIR)/toolslib/custctrl

all: scrldemo

scrldemo: scrldemo.c scrldemo.h
		$(CC) $(CFLAGS) -o $@ scrldemo.c $(CVIDIR)/toolslib/custctrl/scroll.o $(CVIDIR)/toolslib/toolbox/toolbox.o $(LDFLAGS)
