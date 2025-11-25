ARCH=$(shell uname -i)
KARCH=$(shell uname -r)
MODULE_NAME=ltxkey
KTYPE=$(findstring hugemem,$(KARCH))
ifeq ($(KTYPE),)
KTYPE=$(findstring PAE,$(KARCH))
endif
ifeq ($(KTYPE),)
ifeq ($(KARCH), 2.6.32-220.el6.x86_64)
KTYPE=x86_64
else
KTYPE=centos7
endif
endif

INSTALLDIR := /vobs/ltx_drivers/linux_drv/$(KTYPE)

ifneq ($(KERNELRELEASE),)

obj-m := $(MODULE_NAME).o

else

KDIR	:= /lib/modules/$(shell uname -r)/build
PWD	:= $(shell pwd)

all:
	echo $(VMIINCPATH)
	echo $(INSTALLDIR)
	$(MAKE) -C $(KDIR) SUBDIRS=$(PWD) modules

clean:
	$(MAKE) -C $(KDIR) SUBDIRS=$(PWD) modules clean

install: all
	$(MAKE) -C $(KDIR) SUBDIRS=$(PWD) modules
	cleartool co -nc $(INSTALLDIR)/$(MODULE_NAME).ko
	/bin/rm -f $(INSTALLDIR)/$(MODULE_NAME).ko
	/bin/cp $(MODULE_NAME).ko $(INSTALLDIR)
	cleartool ci -nc -ide $(INSTALLDIR)/$(MODULE_NAME).ko
	@echo
	@echo "******************************************************************"
	@echo "If you made any changes, Be sure to rebuild the driver under the 2.4.x kernel as well."
	@echo "******************************************************************"

uninstall: clean

default:
	$(MAKE) -C $(KDIR) SUBDIRS=$(PWD) modules

endif
