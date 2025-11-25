include /vobs/lc-comp/cosmos/environment/make/base.mk

YACC_CPPSOURCES := MP1DiagPatLex.cpp MP1DiagPatPsr.cpp
CPPSOURCES := $(YACC_CPPSOURCES) $(wildcard *.cpp) $(wildcard */*.cpp)
CXXSOURCES := $(wildcard */*.cxx)

YACCSOURCES := MP1DiagPatParser.yxx
YACC_FILES := MP1DiagPatLex.h MP1DiagPatPsr.h yy_myref.h $(YACC_CPPSOURCES) yy_lex.err
YACC_DIR := /vobs/vendor/Yacc++/Version2.4/linux/ltx

CPPDEFS := -Dyy_assert_disable_

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/vendor/Yacc++/Version2.4/linux/ltx/inc.lnx \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/cosmos \

TARGET := MP1DiagPatternParser

ifeq "$(BUILD_TYPE)" "dbg"
  YACC_OPT := -d -table readable
else
  YACC_OPT := -no_debug -table small
endif

LIBS := -lCosmLib -lCap -lCapWorker

### gnu make alternative (vs. clearmake)
#prebuild:: MP1DiagPatPsr.cpp MP1DiagPaterr.tbl
###
prebuild:: $(YACC_FILES) MP1DiagPaterr.tbl

clean::
	$(RM) -f $(YACC_FILES) MP1DiagPaterr.tbl

### clearmake alternative (vs. gnu make)
#MP1DiagPatPsr.cpp: $(YACCSOURCES)
###
$(YACC_FILES): $(YACCSOURCES)
	$(YACC_DIR)/bin/yxx $< $(YACC_OPT)

# remove warning regarding C vs C++ style unnamed struct
$(LOCAL_DEST)/MP1DiagPatLex.o: CPPFLAGS += -w

MP1DiagPaterr.tbl: yy_errs
	$(YACC_DIR)/bin/yy_etbl -prefix MP1DiagPat $<

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-class-memaccess

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
#include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
