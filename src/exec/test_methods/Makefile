include /vobs/lc-comp/cosmos/environment/make/base.mk

GENMFILE := GenerateMFile.pl

MFILE_REAL  := Makefile.x86_64_linux_2.6.32
MFILE_CROSS := Makefile.$(ARCH_NAME)
CROSS_COMPILER := /usr/bin/g++44

MFILE_HELP  := dynamic_link_help.txt 
ALL_MFILES  := Makefile.$(ARCH_NAME) $(MFILE_LINK) $(MFILE_HELP)

VOBS_DIR    := /vobs/release/common/test_methods
TARGET_DIR  := $(TARGET_DEST)/common/test_methods
DEST_MFILES := $(ALL_MFILES:%=$(TARGET_DIR)/%)


prebuild:: $(DEST_MFILES) $(ARCH_DEST)/test_methods /vobs/release/$(ARCH_NAME)/test_methods

$(TARGET_DIR)/%: $(VOBS_DIR)/%
	$(copy-file-or-directory-or-link)

$(VOBS_DIR)/$(MFILE_REAL): $(GENMFILE)
	$(MKDIR) -p $(dir $@)
	$(GENMFILE) -compiler "/vobs/compilers/gcc-4.1.2-test/bin/g++4" -cflags "-m32 -fnon-call-exceptions -fnon-call-exceptions" -oflags "" -mflags "-DLINUX_TARGET -DLINUX -Di686" -iflags "" -share_lib "-fPIC" -share_create "-shared" -unified -make "/usr/atria/bin/clearmake -C gnu" -makefile $@

$(VOBS_DIR)/$(MFILE_CROSS): $(GENMFILE)
	$(MKDIR) -p $(dir $@)
	$(GENMFILE) -compiler "$(CROSS_COMPILER)" -cflags "-m32 -fnon-call-exceptions -fcheck-new -DGCC -DV3 -fnon-call-exceptions" -oflags "" -mflags "-DLINUX_TARGET=1 -DLINUX -Di686" -iflags "" -share_lib "-fPIC" -share_create "-shared" -unified -make "/usr/atria/bin/clearmake -C gnu" -makefile $@

$(VOBS_DIR)/Makefile.%:
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f $(MFILE_REAL) $@

$(VOBS_DIR)/$(MFILE_HELP):	 $(MFILE_HELP)
	$(copy-file)

$(ARCH_DEST)/test_methods:
	$(LN) -s -f ../common/test_methods $@

/vobs/release/$(ARCH_NAME)/test_methods:
	$(LN) -s -f ../common/test_methods $@

clean::
	$(RM) -f $(DEST_MFILES) $(ARCH_DEST)/test_methods

