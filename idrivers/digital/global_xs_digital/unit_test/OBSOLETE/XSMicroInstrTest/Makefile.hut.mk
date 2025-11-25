include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := $(wildcard *LIB.cpp)

CPPINCS := \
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
	-I$(XERCES_DIR)/include \
	-I/vobs/src/include/FX1 \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/digital/global_dmd_digital \
	-I/vobs/idrivers/support_lib/include/d96 \
	-isystem $(BOOST_DIR)/include \

CPPDEFS := -DGCC -DV3 -DC_PLUSPLUS -DFORCE -DPHASE_EXEC_LIB

COPY_FILES := $(wildcard *.err *.make *.qfc *.uno *.una *_config) README.txt

include /vobs/lc-comp/cosmos/environment/make/hut.mk

