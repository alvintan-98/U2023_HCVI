obj-m = phoenixItf.o
KVERSION = $(shell /bin/uname -r)
KDIR = ${KVERSION}_$(shell uname -m)
HEADERDIR = /lib/modules
MINORC = $(subst -, ,$(subst ., ,${KVERSION}))
MINORK = $(word 1,${MINORC}).$(word 2,${MINORC}).$(word 3,${MINORC})-$(word 4,${MINORC})_$(shell uname -m)

EXTRAFLAGS=-O
LDFLAGS=-O -T
EXTRA_CFLAGS := $(EXTRAFLAGS) -I/vobs/lc-comp/core/testerbus/hwaccess -I/vobs/embedded/include
all: phoenixItf.c
	make -C $(HEADERDIR)/$(KVERSION)/build M=$(PWD) modules
	cp -p -f phoenixItf.ko phoenixItf.ko.$(MINORK)

clean:
	rm -f phoenixItf.ko phoenixItf.ko.unsigned *.o *~ *.mod.c *.markers *.symvers *.order

install: phoenixItf.ko.$(MINORK)
	mkdir -p /lib/modules/$(KVERSION)/kernel/drivers/ltxc
	cp -p -f phoenixItf.ko.$(MINORK) /lib/modules/$(KVERSION)/kernel/drivers/ltxc/phoenixItf.ko
	cp -p -f 99-ltxc.rules /etc/udev/rules.d/99-ltxc.rules
	cp -p -f ltxc /etc/init.d/ltxc
	ln -s -f ../init.d/ltxc /etc/rc5.d/S99ltxc
	depmod -a
	modprobe phoenixItf

uninstall:
	modprobe -r phoenixItf
	./rmfiles
