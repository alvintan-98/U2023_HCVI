CVIDIR=/opt/cvi

include $(CVIDIR)/samples/common.mak

CFLAGS += -I$(CVIDIR)/toolslib/custctrl -I$(CVIDIR)/toolslib/toolbox

all: movedemo

movedemo: movedemo.c movedemo.h
		$(CC) $(CFLAGS) -o $@ movedemo.c $(CVIDIR)/toolslib/custctrl/movectrl.o $(CVIDIR)/toolslib/toolbox/inifile.o $(CVIDIR)/toolslib/custctrl/custsupp/custsupp.o $(CVIDIR)/toolslib/toolbox/toolbox.o $(LDFLAGS)
