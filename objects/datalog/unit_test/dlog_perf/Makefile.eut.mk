include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := DLOGPerf32.cpp
CPPDEFS := -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB
CPPINCS := \
	-I/vobs/src/include/FX1 \
	-I/vobs/bifs \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/methods/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/diags/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/third_party/SQLiteCpp/include \


COPY_FILES := GXMultisiteProg32.una DigPatLargeF.uno DigPatLargeP.uno DigPatSmallF.uno DigPatSmallP.uno ScanPatLargeF.uno ScanPatLargeP.uno ScanPatSmallF.uno ScanPatSmallP.uno unison_config

include /vobs/lc-comp/cosmos/environment/make/eut.mk

