include /vobs/lc-comp/cosmos/environment/make/base.mk

TEST_EXES	:= TestPhxSerializerEUT.ut TestProperty.ut TestPropertyMT.ut TestVT.ut

CPPSOURCES := TestPhxSerializerEUT.cpp \
			  TestProperty.cpp \
			  TestPropertyMT.cpp \
			  TestVT.cpp 

UTSO_SOURCES := TestPhxSerializerEUTLib.cpp \
				TestPropertyLib.cpp \
				TestPropertyMTLib.cpp \
				TestVTLib.cpp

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
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_libs \
	-I/vobs/src/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/common/unit_test/idrivers/required/g1/apps \
	-I/vobs/methods/include \
	-I/vobs/diags/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/sys/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-isystem $(BOOST_DIR)/include \

COPY_FILES := \
	TestProperty.err \
	TestPhxSerializerEUT.uno \
	TestPhxSerializerEUT.err \
	TestProperty.uno \
	TestPropertyMT.uno \
	TestVT.uno

include /vobs/lc-comp/cosmos/environment/make/eut.mk
