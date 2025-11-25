include /vobs/lc-comp/cosmos/environment/make/base.mk

TEST_EXES	:=	TestDelay.ut \
				TestWaitTime.ut \
				UTLDriverSupportSUT.ut	\
				TestDriver.ut	\
				TestWaveform.ut \
				TestRFUserCal.ut
# TestDiagDriver.ut	\



CPPSOURCES := \
	TestDelay.cpp \
	TestDriver.cpp \
	TestDiagDriver.cpp \
	TestCalfile.cpp \
	TestRFUserCal.cpp \
	TestWaveform.cpp \
	TestWaitTime.cpp \
	UTLDriverSupportSUT.cpp \
	TestRFUserCal.cpp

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
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/idrivers \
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
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-isystem $(BOOST_DIR)/include \

COPY_FILES := \
	TestDelay.uno \
	TestCalfile.err \
	TestRFUserCal.uno \
	TestRFUserCal.err \
	RFUserCalSample.s2p \
	RFUserCalSampleKHz.s2p \
	RFUserCalSampleMHz.s2p \
	RFUserCalSampleGHz.s2p \
	TestWaveform.err \
	UTLDriverSupportSUT.err \
	AdapterBoards.uno

include /vobs/lc-comp/cosmos/environment/make/sut.mk
