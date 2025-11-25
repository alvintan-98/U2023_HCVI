CVIDIR=/opt/cvi

include $(CVIDIR)/samples/common.mak

CFLAGS += -I$(CVIDIR)/toolslib/toolbox

all: ini list menudemo

ini: ini.c ini.h
	$(CC) $(CFLAGS) ini.c -o $@ $(CVIDIR)/toolslib/toolbox/inifile.o $(CVIDIR)/toolslib/toolbox/toolbox.o $(LDFLAGS)

list: list.c list.h
	$(CC) $(CFLAGS) list.c -o $@ $(CVIDIR)/toolslib/toolbox/toolbox.o $(LDFLAGS)

menudemo: menuutil.c menuutil.h menudemo.c menudemo.h
	$(CC) $(CFLAGS) -o $@ menuutil.c menudemo.c $(CVIDIR)/toolslib/toolbox/inifile.o $(CVIDIR)/toolslib/toolbox/toolbox.o $(LDFLAGS)

intgraph: intgraph.c intgraph.h
	$(CC) $(CFLAGS) -o $@ intgraph.c $(CVIDIR)/toolslib/toolbox/toolbox.o $(LDFLAGS)
