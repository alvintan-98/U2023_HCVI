include /vobs/lc-comp/cosmos/environment/make/base.mk

# Library section
CPPDEFS:= -DDEBUG_BUILD -DC_PLUSPLUS -DEXCLUDE_DATACORE

CPPINCS := \
	-I/vobs/lc-comp/{cosmos,core} \
	-I/vobs/idrivers \
	-I/vobs/idrivers/support_lib/include/system \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/source/include/user \
	-I/vobs/vars/include/user \

TARGET:= ecbit_support

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk


