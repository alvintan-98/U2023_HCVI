include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	GXSpeedTestSUT.cpp 

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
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
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/ltx_libs \
	-I/vobs/src/include \
	-I/vobs/ltx_libs/include \
	-I/vobs/src/include/FX1 \
	-I/vobs/idrivers/XDB/Phoenix/derived/registers \
	-I/vobs/idrivers/support_lib \
	-I/vobs/idrivers/support_lib/gx_digital/pattern \
	-I/vobs/idrivers/support_lib/gx_digital/waveform_compile \
	-I/vobs/idrivers/support_lib/gx_digital/cal_support \
	-I/vobs/idrivers \
	-I/vobs/methods/include \
	-I/vobs/diags/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \

COPY_FILES := $(wildcard *.una *.uno *.err *.xml)

CPPDEFS := -DENVISION_TC -DDNT -DVX6 -DFORCE -DTESTER_VALUE=FX1 -DPHASE_EXEC_LIB -DSTAGE=3

LIBS := -lgx_digital_support -lutl_digital -lphx_digital_support -lInstrGeneric $(LICENSING_LIBRARY_ARGS)



.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk


