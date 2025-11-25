include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := DcvApi

CPPSOURCES := \
	DcvApiGenericDlog.cpp \
	DcvApiMeter.cpp \
	DcvApiPmu.cpp \
#	DcvApiDiagSupport.cpp  \

CPPDEFS := \
	-DENVISION_TC \
	-DPHASE_EXEC_LIB \
	\
	\
	-DC_PLUSPLUS \
	-DUNISON \
	-DEXCLUDE_DATACORE

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/objects/include \
	-I/vobs/objects/include/dev \
	-I/vobs/objects/include/user \
	-I/vobs/diags \
	-I/vobs/diags/include \
	-I/vobs/src/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/vars/include \
	-I/vobs/vars/include/dev \
	-I/vobs/bifs/include/user \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_mtp/ \

LIBS:= \
	-lDCVDatalog \
	-lTesterBus \
	-lexec \
	-ldiags \

LIBPATHS:= \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
