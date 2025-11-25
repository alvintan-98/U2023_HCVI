CVIDIR=/opt/cvi

include $(CVIDIR)/samples/common.mak

CFLAGS += -I$(CVIDIR)/toolslib/custctrl -I$(CVIDIR)/toolslib/toolbox

all: animdemo

animdemo: animdemo.c animdemo.h
		$(CC) $(CFLAGS) animdemo.c -o $@ $(CVIDIR)/toolslib/custctrl/animate.o $(CVIDIR)/toolslib/toolbox/toolbox.o $(LDFLAGS)
