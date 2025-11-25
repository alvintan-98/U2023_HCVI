include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	UTL_ParSearchTest.cpp

CPPINCS := \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/src/include/FX1 \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/source/{bifsinclude \
	-I/vobs/source/idriversinclude \
	-I/vobs/source/objectsinclude \
	-I/vobs/source/sysinclude \
	-I/vobs/source/vars}/include \
	-I/vobs/source/idrivers/include/dev \
	-I/vobs/source/objects/include/dev \
	-I/vobs/source/sys/include/dev \
	-I/vobs/source/vars/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/source/{bifsinclude/user \
	-I/vobs/source/idriversinclude/user \
	-I/vobs/source/objectsinclude/user \
	-I/vobs/source/sysinclude/user \
	-I/vobs/source/vars}/include/user \
	-I/vobs/lc-comp/cosmos,cap,stdf/lib/include} \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/ltx_libs \
	-I/vobs/src/include \
	-I/vobs/bifs \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/methods/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/diags/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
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
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \


CPPDEFS := -DENVISION_TC -DDNT -DVX6 -DFORCE -DTESTER_VALUE=FX1 -DPHASE_EXEC_LIB -DSTAGE=3

COPY_FILES := \
	ParSearch.una \
	UTL_ParSearchTest_unison_config.dmd \
	Pat1.uno \
	Pat2.uno

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk
