include /vobs/lc-comp/cosmos/environment/make/base.mk

# Library section
CPPDEFS:=  -DC_PLUSPLUS -DEXCLUDE_DATACORE

CPPINCS := \
    -isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/idrivers \
	-I/vobs/idrivers/support_lib/include/system \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/source/include/user \
	-I/vobs/vars/include/user \

TARGET:= scpi_support

LIBS := \
	-lboost_unison_regex \

WOPTIONS := -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk


