include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := DIGHBEUT.cpp
UTSO_SOURCES := DIGHBLibEUT.cpp

COPY_FILES   := \
	DIGHBLibEUT.utso \
	DIGHB.uno  \
	DIGHBEUT.err \

CPPDEFS := \
	-DGCC \
	-DV3 \
	-DC_PLUSPLUS \
	\
	-DFORCE \
	-DPHASE_EXEC_LIB \
	-DEXCLUDE_DATACORE

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/src/include/FX1 \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk
