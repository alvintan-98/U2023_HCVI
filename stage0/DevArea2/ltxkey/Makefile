# Comment/uncomment the following line to disable/enable debugging
#DEBUG = y
INSTALLDIR = /vobs/ltx_drivers/linux_drv

KERNELREV:=$(shell uname -r)
KERNELSRC:=/lib/modules/$(KERNELREV)/build

CFLAGS = -I$(KERNELSRC)/include -D__KERNEL__ -Wall

# Add your debugging flag (or not) to CFLAGS
ifeq ($(DEBUG),y)
  DBGFLAGS = -O -g -DDEBUG # "-O" is needed to expand inlines
else
  DBGFLAGS = -O2
endif

CFLAGS += $(DBGFLAGS)

TARGET = ltxkey
OBJS = $(TARGET).o
SRC = ltxkey.c

all: $(TARGET).o

# Handy rule/command if there are multiple SRC files.
#$(TARGET).o: $(SRC:.c=.o)
#	$(LD) -r $^ -o $@

install: all
	cleartool co -nc $(INSTALLDIR)/$(TARGET).o
	/bin/rm -f $(INSTALLDIR)/$(TARGET).o
	/bin/cp $(TARGET).o $(INSTALLDIR)
	cleartool ci -nc -ide $(INSTALLDIR)/$(TARGET).o

clean:
	rm -f *.o *~ core
