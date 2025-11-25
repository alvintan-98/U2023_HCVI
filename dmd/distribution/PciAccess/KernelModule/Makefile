#To build the kernel module, we need this
KERNEL ?= $(shell uname -r)
KERNELDIR ?= /lib/modules/$(KERNEL)/build
include $(KERNELDIR)/.config
PWD ?= $(shell pwd) 

# -----------------------------------------------------------------------------
# Additional Suffix Rules
# -----------------------------------------------------------------------------

#EXTRA_CFLAGS += -c -Wall -DLINUX
EXTRA_CFLAGS += -DLINUX

ifdef CONFIG_SMP
 EXTRA_CFLAGS += -D__SMP__ -DSMP
endif

ifneq ($(FLAVOR),debug)
 EXTRA_CFLAGS += -O
else
 FLAVOR = debug
 EXTRA_CFLAGS += -g -DPCI_ACCESS_DEBUG
endif

EXTRA_CFLAGS += -I$(PWD)/../include

# -----------------------------------------------------------------------------
# Building Targets
# -----------------------------------------------------------------------------

#Special build for kernel module

obj-m := pci_access.o

modules :
	@echo "Compiling $(FLAVOR) $(EXTRA_CFLAGS)" 	
	$(MAKE) -C $(KERNELDIR) M=$(PWD) LDDINC=$(PWD)/../include modules
	mkdir -p ../../../setup/drivers/$(KERNEL)/pci_access
	cp -p pci_access.ko ../../../setup/drivers/$(KERNEL)/pci_access/pci_access.ko

clean	:
	rm -f *.o *.ko *mod.c
