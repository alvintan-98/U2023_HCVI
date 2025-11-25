ifneq ($(KERNELRELEASE),)
obj-m	:=universeII.o

else
KDIR	:= /lib/modules/$(shell uname -r)/build
PWD	:= $(shell pwd)

default:
	$(MAKE) -C $(KDIR) SUBDIRS=$(PWD) modules
endif

clean:
	rm universeII.o

devices:
	mknod /dev/vme_m0  c 70 0
	mknod /dev/vme_m1  c 70 1
	mknod /dev/vme_m2  c 70 2
	mknod /dev/vme_m3  c 70 3
	mknod /dev/vme_m4  c 70 4
	mknod /dev/vme_m5  c 70 5
	mknod /dev/vme_m6  c 70 6
	mknod /dev/vme_m7  c 70 7
	mknod /dev/vme_ctl c 70 8
	mknod /dev/vme_dma c 70 9
	mknod /dev/vme_s0  c 70 10
	mknod /dev/vme_s1  c 70 11
	mknod /dev/vme_s2  c 70 12
	mknod /dev/vme_s3  c 70 13
	mknod /dev/vme_s4  c 70 14
	mknod /dev/vme_s5  c 70 15
	mknod /dev/vme_s6  c 70 16
	mknod /dev/vme_s7  c 70 17
	chown root /dev/vme*
	chgrp users /dev/vme*
	chmod 666 /dev/vme*
