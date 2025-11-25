MODULENAME=nrpzmodule
obj-m := $(MODULENAME).o

#KVER         := "/usr/src/linux"
KVER          := $(shell uname -r)
KDIR          := "/lib/modules/$(KVER)/build"
PWD           := $(shell pwd)

INSTALLDIR=/lib/modules/$(KVER)/misc

EXTRA_CFLAGS := "-Wall -I$(PWD)"

.PHONY : $(MODULENAME)

all: $(MODULENAME)

$(MODULENAME):
	$(MAKE) -C $(KDIR) SUBDIRS=$(PWD) EXTRA_CFLAGS="${EXTRA_CFLAGS}" modules

install:
	mkdir -p $(INSTALLDIR)
	cp $(PWD)/${MODULENAME}.ko $(INSTALLDIR)
	depmod -A

clean:
	rm -f *.o *.ko .*.cmd *.mod.c *~

# this should be run before uninstall
uninstall: 
	rm -f $(INSTALLDIR)/${MODULENAME}.ko
