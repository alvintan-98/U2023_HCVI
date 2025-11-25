include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := TestFileSupport
CPPINCS := \
	-I/vobs/lc-comp/cosmos \

LIBS    := -lCosmLib

buildtest:: exampleSelectionDirectoryTree/TypeA/nameA.cod

include /vobs/lc-comp/cosmos/environment/make/unittest.mk
.SIBLINGS_AFFECT_REUSE:

exampleSelectionDirectoryTree/TypeA/nameA.cod : exampleDirs.tarz
	$(MKDIR) -p $(LOCAL_DEST)
	$(TAR) -x -z -f $<

clean::
	$(RM) -rf exampleSelectionDirectoryTree
	$(RM) -rf exampleRevedDataDirectoryTree

