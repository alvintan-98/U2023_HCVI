include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := $(wildcard *.info *.list *.deps *.meta $(RELEASE).dep.exclude *.compatible *postinstall *postin *postun *excludes install fixReadmes)
COPY_DEST    := $(WORKING_DEST)/Components

# Special rule for docs-*.list files and the generated docset.meta and docset.info files

$(COPY_DEST)/docset.meta: /user/tools/evx_docs/unison_help/$(PROJECT)_help.tar.gz docset.meta
	$(RM) -rf $@
	$(MKDIR) -p $(dir $@)
	generate-docs-lists.pl $< $@
clean::
	$(RM) -rf $(COPY_DEST)/docset.{info,meta} $(COPY_DEST)/docs-*.{info,list}

# Special rule to modify the .list files when copied

$(COPY_DEST)/%.list: %.list copy-list.pl
	$(RM) -rf $@
	$(MKDIR) -p $(dir $@)
	copy-list.pl $< < $< > $@

prebuild:: $(COPY_DEST)/docset.meta
	cleartool catcs > $(COPY_DEST)/ConfigSpec.`date +%Y-%m-%d:%H:%M:%S`

include /vobs/lc-comp/cosmos/environment/make/copy.mk
