include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO_LIBS :=  \
	-ld96_digital_support \


# The rpath is given to find the shared library relative to the unit test
# directory in the build target (e.g. from
# $(TARGET_DEST)/working/i686_linux_2.6.9/Stage3.TRIL.VX6/
# trillium/unit_test/HUT/idrivers/digital/mp_digital/MPPeriodTest)

LIBPATHS +=  \

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := \
        $(wildcard *LIB.cpp)

CPPDEFS :=  \
	-DENVISION_TC \
	-DFORCE \
	-DTESTER_VALUE=FX1 \

CPPINCS := \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/bifs \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/methods/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/methods/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/diags/include \
	-I/vobs/source/include \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-isystem $(BOOST_DIR)/include \

WOPTIONS := -Wno-maybe-uninitialized

COPY_FILES := $(wildcard *.err *.make *.qfc *.uno *.una) README.txt

include /vobs/lc-comp/cosmos/environment/make/hut.mk
