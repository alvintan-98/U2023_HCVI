include /vobs/lc-comp/cosmos/environment/make/base.mk

# GDB directory with version.

GDB_VER := gdb-7.8.0

# GDB_DIR is defined in /vobs/lc-comp/cosmos/environment/make/paths.mk

COPY_SRC  := $(GDB_DIR)

# Destination folder to copy GDB stuff to.

COPY_DEST := $(ARCH_DEST)/vendor/$(GDB_VER)

# Copy all the files we can find.

COPY_FILES := $(shell $(FIND) $(GDB_DIR) -type f)
COPY_SOURCES := $(subst $(GDB_DIR)/,,$(COPY_FILES))

include /vobs/lc-comp/cosmos/environment/make/copy.mk

# Create extra symlinks 

GDB_LINK       := $(ARCH_DEST)/bin/gdb
GDB_LIB_LINK   := $(ARCH_DEST)/lib/libinproctrace.so
GDB_SHARE_LINK := $(ARCH_DEST)/share/gdb

prebuild:: $(GDB_LINK) $(GDB_LIB_LINK) $(GDB_SHARE_LINK)

$(GDB_LINK):
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f ../vendor/$(GDB_VER)/bin/gdb $@

$(GDB_LIB_LINK):
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f ../vendor/$(GDB_VER)/lib/libinproctrace.so $@

$(GDB_SHARE_LINK):
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f ../vendor/$(GDB_VER)/share/gdb $@

clean::
	$(RM) -f $(GDB_LINK)
	$(RM) -f $(GDB_SHARE_LINKS)
	$(RM) -f $(GDB_LIB_LINKS)

