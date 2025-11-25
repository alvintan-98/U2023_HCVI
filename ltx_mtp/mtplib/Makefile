include /vobs/lc-comp/cosmos/environment/make/base.mk
ifeq "$(PRODUCT)" "uxi2evxa"
MAKESIBLINGS := Makefile.mtp_sun.mk
else
MAKESIBLINGS := $(wildcard Makefile.*.mk)
endif
include /vobs/lc-comp/cosmos/environment/make/siblings.mk

mytest::
	echo $(MAKESIBLINGS)

CPPINCS := \
	-I/vobs/release/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/diags/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core \
	-I/vobs/idrivers \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/src \
	-isystem $(BOOST_DIR)/include \
	-I/user/tools/linux/Development/Qt/v4.5.2/2.6.32/gcc-4.4.6/include \

