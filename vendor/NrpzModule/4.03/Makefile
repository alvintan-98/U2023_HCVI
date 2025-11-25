MODULENAME=nrpzmodule
obj-m := $(MODULENAME).o

MODDIR        := /lib/modules/$(shell uname -r)
KDIR          := ${MODDIR}/build
PWD           := $(shell pwd)
EXTRA_CFLAGS  := "-Wall -I${PWD}"

.PHONY : $(MODULENAME)

all: $(MODULENAME)

$(MODULENAME):
	$(MAKE) -C ${KDIR} SUBDIRS=${PWD} EXTRA_CFLAGS=${EXTRA_CFLAGS} modules

clean:
	rm -f *.o *.ko .*.cmd *.mod.c *~

install: all
	@mkdir -p ${MODDIR}/misc
	@cp ./${MODULENAME}.ko ${MODDIR}/misc
	depmod -a
	@if grep -q "^nrpzmodule " /proc/modules ; then rmmod nrpzmodule ; fi
	modprobe nrpzmodule

uninstall:
	@rm ${MODDIR}/misc/${MODULENAME}.ko
	@depmod -a
	@if grep -q "^nrpzmodule " /proc/modules ; then rmmod nrpzmodule ; fi

