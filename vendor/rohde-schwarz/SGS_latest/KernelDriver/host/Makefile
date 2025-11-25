MAKE=make

MODULENAME=sgshost
obj-m := $(MODULENAME).o
$(MODULENAME)-objs := host.o rfifo.o sgs.o sgt.o



MODDIR        := /lib/modules/$(shell uname -r)
KERNEL_SRC    := ${MODDIR}/build
PWD           := $(shell pwd)
#EXTRA_CFLAGS  := "-Wall -I. -I${PWD}/../include -Wno-error=date-time"
EXTRA_CFLAGS  := "-Wall -I. -I${PWD}/../include -Wno-date-time"
KERNEL_ARCH   ?= ${ARCH}

# SPR186442 for Linux8 - added " -Wno-error=date-time" to EXTRA_CFLAGS above 
# to change these into warnings:
#
# error: macro "__TIME__" might prevent reproducible builds
# error: macro "__DATE__" might prevent reproducible builds


all:
	$(MAKE) -C ${KERNEL_SRC} M=${PWD} EXTRA_CFLAGS=${EXTRA_CFLAGS} C=0 modules

modules_install:
	$(MAKE) -C ${KERNEL_SRC} M=${PWD} EXTRA_CFLAGS=${EXTRA_CFLAGS} C=0 modules_install

clean:
	rm -f *.o *.ko .*.cmd *.mod.c *~;

install: all
	@mkdir -p ${MODDIR}/misc
	@cp sgshost.ko ${MODDIR}/misc
	depmod -a
	@if grep -q "^sgshost " /proc/modules ; then rmmod sgshost ; fi
	@if [ -d /etc/udev/permissions.d ] ; then \
	echo 'sgs[0-9]*:root:root:0666' >/etc/udev/permissions.d/00-sgs.permissions ; \
	fi
	@if [ -d /etc/udev/rules.d ] ; then \
	echo 'KERNEL=="sgs[0-9]*", MODE="0666", GROUP="root"' >/etc/udev/rules.d/99-sgs.rules ; \
	fi

	modprobe sgshost

uninstall:
	@rm ${MODDIR}/misc/sgshost.ko
	@N=1; \
	while [ $$N -lt 32 ]; do \
		rm -f /dev/sgs$$N; \
		N=$$(( $$N+1 )); \
	done
	@depmod -a
	@if grep -q "^sgshost " /proc/modules ; then rmmod sgshost ; fi

