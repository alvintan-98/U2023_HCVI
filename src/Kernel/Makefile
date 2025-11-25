# This is the Makefile for the LTXdrv device drivers package.
#
# Note:  This Makefile includes $(BLD_TOOLS)/global_macros.mkf in order to
#        access the script that generates the compile time tc_build_info.c
#        file.
#
#        The $(BLD_TOOLS)/global_macros.mkf file must be created before
#        running this Makefile.  To do this, perform the following:
#
#           % cd /vobs/ltx_libs/bld_tools
#           % make -f makefile.global_macros
#
# Device drivers tc and tcglbif have been moved from the LTXtc package
# to this LTXdrv package.  The LTXtc package is no longer needed.
#
# This Makefile supports Solaris 7 and Solaris 8.  The framework for
# Solaris 9 is already set up, but some minor changes to this Makefile
# will be needed when Solaris 9 support is added.  See comments below.
#
# The LTXdrv package is generated in ./tmp/<OS-version>/LTXdrv in filesystem
# format (subdirectory tree) and then converted to ./<OS-version>/LTXdrv in
# datastream format.  The datastream file is then checked into the vobs.
#
# A 'make clean' does not remove the ./tmp files.  The idea is to leave them
# for easy access.  These ./tmp files are never checked into the vobs.  They
# can be removed manually if desired; they are totally redundant with the
# corresponding package in datastream format.
#
# September 2003 -- Mark W. Snitily

SUB_SYS = Kernel
TASKDIR = Kernel

all: make_all

#################################
#  GLOBAL MACROS MODULE
#################################
include makefile.options
include $(BLD_TOOLS)/global_macros.mkf

COPY_DIR = customer/kernel

TARGET_ARCH = sun4u
CC=/vobs/compilers/6.2/SUNWspro/bin/cc
LD=/usr/ccs/bin/ld
CFLAG_DBG = 
KCFLAGS = -O -c $(CFLAG_DBG) -D_KERNEL -I.
CT=/usr/atria/bin/cleartool

SPARCV9DIR = sparcv9

# The tc and tcglbif device drivers are built differently.
TC_C_FILES = tc.c
TC_H_FILES = tc_ioctl.h
TC_CONF_FILES = tc.conf
TC_OBJECT = $(TC_C_FILES:%.c=%.o)
TC_DRIVER = tc

TC_GLBIF_C_FILES = tcglbif.c
TC_GLBIF_H_FILES = tc_ioctl.h
TC_GLBIF_CONF_FILES = tcglbif.conf
TC_GLBIF_OBJECT = $(TC_GLBIF_C_FILES:%.c=%.o)
TC_GLBIF_DRIVER = tcglbif

LD_DRIVERS = evlbus evss evtlbd evtlbd2_dig evtlbd2_head evtlbd3 evtpat glbif
DRIVERS = $(LD_DRIVERS) $(TC_DRIVER) $(TC_GLBIF_DRIVER)
CONF_FILES = $(DRIVERS:=.conf)

DRIVER_C_FILES = evltx.c glbif.c $(TC_C_FILES) $(TC_GLBIF_C_FILES)

LD_DRIVER_OBJECTS = $(LD_DRIVERS:=.o)
DRIVER_OBJECTS = $(DRIVERS:=.o)

OTHER_INCLUDE_FILES = glbif_ioctl.h $(TC_GLBIF_H_FILES)

DRIVER_SOURCES = $(DRIVER_C_FILES) $(DRIVER_H_FILES) $(OTHER_INCLUDE_FILES)

BUILD_INFO_C_FILE = tc_build_info.c
BUILD_INFO_OBJECT = $(BUILD_INFO_C_FILE:%.c=%.o)

# Set $(OS) to the revision of the operating system, i.e. 5.7, 5.8, 5.9
OS:sh = uname -r

# Set $(OS_SUFFIX) to the minor version number of the OS, i.e. 7, 8, 9
OS_SUFFIX:sh = uname -r | cut -c3-

PKG = LTXdrv$(OS_SUFFIX)
PKG_FILES = pkginfo-$(OS) postinstall preremove prototype-$(OS) request 

make_all: make_dirs $(OS)/$(PKG)
	@ $(ECHO) "$@ : Done"

make_dirs:
	if test ! -d $(OS); then mkdir $(OS); fi;
	if test ! -d ./tmp; then mkdir ./tmp; fi;
	if test ! -d ./tmp/$(OS); then mkdir ./tmp/$(OS); fi;
	if test ! -d $(SPARCV9DIR); then mkdir $(SPARCV9DIR); fi;

$(OS)/$(PKG): $(DRIVERS) $(CONF_FILES) $(PKG_FILES) 
	$(CT) co -nc $(OS)/$(PKG)
	if test -d $(OS)/$(PKG); then \
	    $(RM) -r $(OS)/$(PKG); \
	fi;
	if test -d ./tmp/$(OS)/$(PKG); then \
	    $(RM) -r ./tmp/$(OS)/$(PKG); \
	fi;
	pkgmk -f prototype-$(OS) -o -d ./tmp/$(OS)
	pkgtrans -s ./tmp/$(OS) ../../$(OS)/$(PKG) $(PKG)
	$(CT) ci -nc $(OS)/$(PKG)

#	Note:  If/When Solaris 9 is added, this message will need changing.
	@ if [ $(OS) = "5.7" ]; then \
	    echo; \
	    echo "NOTE:  Be sure to also build the drivers on a Solaris 8 machine."; \
	    echo; \
	else \
	    echo; \
	    echo "NOTE:  Be sure to also build the drivers on a Solaris 7 machine."; \
	    echo; \
	fi

$(LD_DRIVERS): $(LD_DRIVER_OBJECTS)
	$(LD) -r -o $@ $(@:%=%.o)
	$(LD) -r -o $(SPARCV9DIR)/$@ $(SPARCV9DIR)/$(@:%=%.o)

$(TC_DRIVER): $(TC_OBJECT)
	$(LD) -r -o $@ $(TC_OBJECT) $(BUILD_INFO_OBJECT)
	$(LD) -r -o $(SPARCV9DIR)/$@ $(SPARCV9DIR)/$(TC_OBJECT) \
                    $(SPARCV9DIR)/$(BUILD_INFO_OBJECT)

$(TC_GLBIF_DRIVER): $(TC_GLBIF_OBJECT)
	$(LD) -r -o $@ $(TC_GLBIF_OBJECT) $(BUILD_INFO_OBJECT)
	$(LD) -r -o $(SPARCV9DIR)/$@ $(SPARCV9DIR)/$(TC_GLBIF_OBJECT) \
                    $(SPARCV9DIR)/$(BUILD_INFO_OBJECT)
evlbus.o: evltx.c
	$(CC) $(KCFLAGS) -DEVNAME=evlbus -o $@ evltx.c
	$(CC) $(KCFLAGS) -DEVNAME=evlbus -o $(SPARCV9DIR)/$@ -xarch=v9 evltx.c

evss.o: evltx.c
	$(CC) $(KCFLAGS) -DEVNAME=evss -o $@ evltx.c
	$(CC) $(KCFLAGS) -DEVNAME=evss -o $(SPARCV9DIR)/$@ -xarch=v9 evltx.c

evtlbd.o: evltx.c
	$(CC) $(KCFLAGS) -DEVNAME=evtlbd -o $@ evltx.c
	$(CC) $(KCFLAGS) -DEVNAME=evtlbd -o $(SPARCV9DIR)/$@ -xarch=v9 evltx.c

evtlbd2_dig.o: evltx.c
	$(CC) $(KCFLAGS) -DEVNAME=evtlbd2_dig -o $@ evltx.c
	$(CC) $(KCFLAGS) -DEVNAME=evtlbd2_dig -o $(SPARCV9DIR)/$@ -xarch=v9 evltx.c

evtlbd2_head.o: evltx.c
	$(CC) $(KCFLAGS) -DEVNAME=evtlbd2_head -o $@ evltx.c
	$(CC) $(KCFLAGS) -DEVNAME=evtlbd2_head -o $(SPARCV9DIR)/$@ -xarch=v9 evltx.c

evtlbd3.o: evltx.c
	$(CC) $(KCFLAGS) -DEVNAME=evtlbd3 -o $@ evltx.c
	$(CC) $(KCFLAGS) -DEVNAME=evtlbd3 -o $(SPARCV9DIR)/$@ -xarch=v9 evltx.c

evtpat.o: evltx.c
	$(CC) $(KCFLAGS) -DEVNAME=evtpat -o $@ evltx.c
	$(CC) $(KCFLAGS) -DEVNAME=evtpat -o $(SPARCV9DIR)/$@ -xarch=v9 evltx.c

glbif.o: glbif.c glbif_ioctl.h
	$(CC) $(KCFLAGS) $(@:%.o=%.c)
	$(CC) $(KCFLAGS) $(@:%.o=%.c) -o $(SPARCV9DIR)/$@ -xarch=v9

tc.o: $(TC_C_FILES) $(TC_H_FILES) 
	$(BUILD_INFO) $(TC_DRIVER) > $(BUILD_INFO_C_FILE)
	$(CC) $(INC_OPTS) -c -DSUN_TARGET $(BUILD_INFO_C_FILE)
	$(CC) $(INC_OPTS) -c -DSUN_TARGET \
                             -o $(SPARCV9DIR)/$(BUILD_INFO_OBJECT) -xarch=v9 \
                             $(BUILD_INFO_C_FILE)
	$(CC) $(KCFLAGS) -o $@ $(TC_C_FILES) 
	$(CC) $(KCFLAGS) -o $(SPARCV9DIR)/$@ -xarch=v9 $(TC_C_FILES)

tcglbif.o: $(TC_GLBIF_C_FILES) $(TC_GLBIF_H_FILES) 
	$(BUILD_INFO) $(TC_GLBIF_DRIVER) > $(BUILD_INFO_C_FILE)
	$(CC) $(INC_OPTS) -c -DSUN_TARGET $(BUILD_INFO_C_FILE)
	$(CC) $(INC_OPTS) -c -DSUN_TARGET \
                          -o $(SPARCV9DIR)/$(BUILD_INFO_OBJECT) -xarch=v9 \
                          $(BUILD_INFO_C_FILE)
	$(CC) $(KCFLAGS) -o $@ $(TC_GLBIF_C_FILES) 
	$(CC) $(KCFLAGS) -o $(SPARCV9DIR)/$@ -xarch=v9 $(TC_GLBIF_C_FILES)

clean:
	rm -f $(DRIVERS) $(BUILD_INFO_C_FILE) *.o *.~*~ .*make.state $(SPARCV9DIR)/*
	if test -d $(SPARCV9DIR); then rmdir $(SPARCV9DIR); fi;
