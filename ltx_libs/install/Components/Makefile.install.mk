include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := $(wildcard *.info *.list *.deps *.meta $(RELEASE).dep.exclude *.compatible *postinstall *postin *postun *excludes install fixReadmes)
COPY_DEST    := $(WORKING_DEST)/Components

# makeComp is handled by ../Makefile.install.mk

# Special rule to modify the .list files when copied

$(WORKING_DEST)/Components/%.list: %.list copy-list.pl
	$(RM) -rf $@
	$(MKDIR) -p $(dir $@)
	copy-list.pl $< < $< > $@

prebuild::
	cleartool catcs > $(WORKING_DEST)/Components/ConfigSpec.`date +%Y-%m-%d:%H:%M:%S`

include /vobs/lc-comp/cosmos/environment/make/copy.mk




