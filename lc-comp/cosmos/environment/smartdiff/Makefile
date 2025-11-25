include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := $(sort $(wildcard *.cpp) regref.cpp regcmp.cpp)
CPPINCS := \
	-I. \
	-isystem $(BOOST_DIR)/include \

CPPDEFS := -DYY_NO_UNISTD_H

LIBPATHS := \
	-Wl,-rpath='$$ORIGIN'/../../../$(ARCH_NAME)/lib64/vendor

#-L$(BOOST_DIR)/lib64

LIBS := -lboost_unison_regex

# There are unused functions in the code that flex generates
CPPFLAGS += -Wno-unused-function

TARGET   := SmartDiff
BIN_DEST := $(INHOUSE)/bin

WOPTIONS := -Wno-sign-compare

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

prebuild:: regref.cpp regcmp.cpp

regref.cpp:	$(LOCAL_DEST)/lex.yy.c
	$(RM) -f $@
	$(SED) -e s/yy/yref/g $< > $@

regcmp.cpp: $(LOCAL_DEST)/lex.yy.c
	$(RM) -f $@
	$(SED) -e s/yy/ycmp/g $< > $@

$(LOCAL_DEST)/lex.yy.c:	regexp.lex
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(LEX) -o$@ $<

unistd.h:
	$(TOUCH) $@

clean:: clean_obsolete
	$(RM) -f $(LOCAL_DEST)/lex.yy.c regcmp.cpp regref.cpp

## "clean_obsolete" deletes old leftover derived objects which interfere with the build.
## The derived objects are not used anymore,
clean_obsolete:
	$(RM) -f lex.yy.c

# Override the default

#LIBPATHS :=

