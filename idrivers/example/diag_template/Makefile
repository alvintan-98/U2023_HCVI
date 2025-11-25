include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/PluginRevs/idrivers.mk

TARGET   := generic
LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/example/diag_template/$(REVISION)

CPPINCS += \
	-I/vobs/idrivers/include\
	-I/vobs/idrivers/include/user\
	-I/vobs/vars/include\
	-I/vobs/vars/include/user\
	-I/vobs/objects/include\
	-I/vobs/objects/include/user\
	-I/vobs/objects/include/object_access\
	-I/vobs/src/ev_com/include\
	-I/vobs/src/include\
	-I/vobs/source/include\
	-I/vobs/source/include/user\
	-I/vobs/bifs\
	-I/vobs/bifs/include/user\

COPY_SOURCES := $(wildcard *.h *.xml)

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
