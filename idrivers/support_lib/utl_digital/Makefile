include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := utl_digital

# Library section
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \

SUB_DIRS := \
	SAPatCompile 

WOPTIONS := -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk

