include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_DEST := $(ARCH_DEST)/sys
COPY_SOURCES := \
	Archive.cfg \
	Archive.mail \
	verification_pathnames \

include /vobs/lc-comp/cosmos/environment/make/copy.mk

ADD_FILES := \
	ArchiveGlobals.pm \
	etcSystem.pl \
	showrevA.pl \

ADD_TOOLS := $(ADD_FILES:%=$(COPY_DEST)/ArchiveScripts/%)

postbuild:: $(ADD_TOOLS)

$(COPY_DEST)/ArchiveScripts/%: %
	$(copy-file)



clean::
	$(RM) -f $(ADD_TOOLS)





