CVIDIR=/opt/cvi

include $(CVIDIR)/samples/common.mak

all: uirview

uirview: bmpfile.c bmpfile.h ctrl.c data.h list.c list.h main.c main.h menu.c pnl.c pnl.h uirview.h utils.c utils.h
	$(CC) $(CFLAGS) bmpfile.c ctrl.c list.c main.c menu.c utils.c pnl.c -o $@ $(LDFLAGS)
