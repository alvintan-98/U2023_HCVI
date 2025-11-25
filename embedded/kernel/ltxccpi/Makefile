obj-m = ltxcCpi.o
KVERSION = $(shell /bin/uname -r)
KDIR = ${KVERSION}_$(shell uname -m)
HEADERDIR = /lib/modules
MINORC = $(subst -, ,$(subst ., ,${KVERSION}))
MINORK = $(word 1,${MINORC}).$(word 2,${MINORC}).$(word 3,${MINORC})-$(word 4,${MINORC})_$(shell uname -m)
MINORV = $(word 3,$(MINORC))

EXTRAFLAGS=-O
LDFLAGS=-O -T
EXTRA_CFLAGS := $(EXTRAFLAGS) -DLTXCCPI -I/vobs/lc-comp/core/testerbus/hwaccess -I/vobs/embedded/include
all: ltxcCpi.c
	make -C $(HEADERDIR)/$(KVERSION)/build M=$(PWD) modules
	cp -p -f ltxcCpi.ko ltxcCpi.ko.$(MINORK)

clean:
	rm -f ltxcCpi.mod.c ltxcCpi.ko ltxcCpi.mod.o ltxcCpi.o

install: ltxcCpi.ko.$(MINORK)
ifeq ($(MINORV),9)
	cp -p -f 99-ltxc.permissions /etc/udev/permissions.d/99-ltxc.permissions
else
	cp -p -f 99-ltxc.rules /etc/udev/rules.d/99-ltxc.rules
endif
	cp -p -f ltxc /etc/init.d/ltxc
	ln -s -f ../init.d/ltxc /etc/rc5.d/S99ltxc
	mkdir -p /lib/modules/$(KVERSION)/kernel/drivers/ltxc
	cp -p -f ltxcCpi.ko.$(MINORK) /lib/modules/$(KVERSION)/kernel/drivers/ltxc/ltxcCpi.ko
	depmod -a
	@echo "**** Reboot the workstation to make sure the driver is loaded ****"

uninstall:
	./rmfiles
