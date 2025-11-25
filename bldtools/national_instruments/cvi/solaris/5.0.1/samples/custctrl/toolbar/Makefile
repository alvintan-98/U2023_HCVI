CVIDIR=/opt/cvi

include $(CVIDIR)/samples/common.mak

CFLAGS += -I$(CVIDIR)/toolslib/custctrl -I$(CVIDIR)/toolslib/toolbox

all: tooldemo

tooldemo: tooldemo.c tooldemo.h
		$(CC) $(CFLAGS) -o $@ tooldemo.c $(CVIDIR)/toolslib/custctrl/toolbar.o $(CVIDIR)/toolslib/toolbox/toolbox.o $(LDFLAGS)
