include /vobs/lc-comp/cosmos/environment/make/base.mk

BIN_DEST := $(ARCH_NAME)/bin
TARGET := cmiMkMd5sums

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

LIBPATHS := \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \
	-Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB)/vendor

# Library section

postbuild::  \
	$(TARGET_DEST)/common/D10-fpga/D10-CdbMd5sums.bin  \
	$(TARGET_DEST)/common/D10-fpga/D10-CdbInstrumentDepends.properties  \
	$(TARGET_DEST)/common/D10-fpga/D10-CdbReleaseConfigs.properties  \

D10-CdbMd5sums.bin: D10-CdbReleaseConfigs.md5sum D10-CdbInstrumentDepends.md5sum
	$(ARCH_NAME)/bin/cmiMkMd5sums D10-CdbReleaseConfigs.properties 3 `cat D10-CdbReleaseConfigs.md5sum | cut -d' ' -f 1`
	/bin/mv tmpCdbMd5sums.bin $@
	$(ARCH_NAME)/bin/cmiMkMd5sums D10-CdbInstrumentDepends.properties 4 `cat D10-CdbInstrumentDepends.md5sum | cut -d' ' -f 1`
	/bin/mv tmpCdbMd5sums.bin $@

%.md5sum: %.properties
	/usr/bin/md5sum $< > $@

$(TARGET_DEST)/common/D10-fpga/D10-CdbInstrumentDepends.properties: D10-CdbInstrumentDepends.properties 
	$(copy-file)

$(TARGET_DEST)/common/D10-fpga/D10-CdbReleaseConfigs.properties: D10-CdbReleaseConfigs.properties 
	$(copy-file)

$(TARGET_DEST)/common/D10-fpga/D10-CdbMd5sums.bin: D10-CdbMd5sums.bin
	$(copy-file)

clean::
	$(RM) -rf *.md5sum
	$(RM) -rf D10-CdbMd5sums.bin

