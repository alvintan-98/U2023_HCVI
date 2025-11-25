CVIDIR=/opt/cvi

include $(CVIDIR)/samples/common.mak

CFLAGS += -I$(CVIDIR)/toolslib/custctrl

all: pwdemo

pwdemo: pwdemo.c pwdemo.h
		$(CC) $(CFLAGS) -o $@ pwdemo.c $(CVIDIR)/toolslib/custctrl/pwctrl.o $(CVIDIR)/toolslib/toolbox/toolbox.o $(LDFLAGS)


