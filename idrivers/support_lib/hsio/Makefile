include /vobs/lc-comp/cosmos/environment/make/base.mk

# Library section
# $(LOCAL_DEST)/hsio/HSIO_Support.o: CPPDEFS:= -DC_PLUSPLUS -DENVISION_TC -DFX1
CPPDEFS:= -DC_PLUSPLUS -DPHASE_TPA -DTPA -DENABLE_DEBUG
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/bifs/include/user \
	-I/vobs/src/include \
	-I/vobs/src/include/FX1 \
	-I/vobs/idrivers \
	-I/vobs/idrivers/config \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/serdes/hsio \
	-I/vobs/idrivers/support_lib/hsio \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/src \

TARGET:= hsio_support

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
