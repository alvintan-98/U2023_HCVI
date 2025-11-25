CVIDIR=/opt/cvi

include $(CVIDIR)/samples/common.mak

all: freqresp life lissa mandel marquee smithdem sigproc tempsys update

freqresp: freqresp.c freqresp.h
	$(CC) $(CFLAGS) freqresp.c -o $@ $(LDFLAGS)

life: life.c life.h
	$(CC) $(CFLAGS) life.c -o $@ $(LDFLAGS)

lissa: lissa.c lissa.h
	$(CC) $(CFLAGS) lissa.c -o $@ $(LDFLAGS)

mandel: mandel.c mandel.h
	$(CC) $(CFLAGS) mandel.c -o $@ $(LDFLAGS)

marquee: marquee.c
	$(CC) $(CFLAGS) marquee.c -o $@ $(LDFLAGS)

smithdem: smithdem.c smithdem.h smith.c smith.h
	$(CC) $(CFLAGS) smithdem.c smith.c -o $@ $(LDFLAGS)

sigproc: sigproc.c sigproc.h
	$(CC) $(CFLAGS) sigproc.c -o $@ $(LDFLAGS)

tempsys: tempsys.c tempsys.h
	$(CC) $(CFLAGS) tempsys.c -o $@ $(LDFLAGS)

update: update.c update.h
	$(CC) $(CFLAGS) update.c -o $@ $(LDFLAGS)
