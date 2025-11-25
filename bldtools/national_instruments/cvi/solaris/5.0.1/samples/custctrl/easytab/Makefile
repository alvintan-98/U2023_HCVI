CVIDIR=/opt/cvi

include $(CVIDIR)/samples/common.mak

CFLAGS += -I$(CVIDIR)/toolslib/custctrl -I$(CVIDIR)/toolslib/toolbox

all: simpdemo tabdemo

simpdemo: simpdemo.c simpdemo.h
		$(CC) $(CFLAGS) simpdemo.c -o $@ $(CVIDIR)/toolslib/custctrl/easytab.o $(CVIDIR)/toolslib/toolbox/toolbox.o $(LDFLAGS)

tabdemo: tabdemo.c tabdemo.h tabprop.c tabprop.h tabprpui.h
		$(CC) $(CFLAGS) tabdemo.c tabprop.c -o $@ $(CVIDIR)/toolslib/custctrl/easytab.o $(CVIDIR)/toolslib/toolbox/toolbox.o $(LDFLAGS)

