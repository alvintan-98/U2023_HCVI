include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := XSTestBurstEUT.cpp XSTestPatternSystemEUT.cpp
UTSO_SOURCES := \
	XSTestBurstLIB.cpp \
	XSTestFailLogLIB.cpp \
	XSTestPatternSystemLIB.cpp \
	XSTestPeriod.cpp \
	XSTestRFSyncLIB.cpp \
	XSTestSearchLIB.cpp \
	XSTestSyncRefLIB.cpp \
	XSTestTimingResolverLIB.cpp

COPY_FILES   := \
	XSTestBurstEUT.uno         \
	XSTestBurstEUT.err         \
	XSTestPatternSystemEUT.err \
	XSTestPatternSystemEUT.uno \
	PatTestUtil.h              \
	MSDIAllFormat.uno          \
	MSDIAllFormatSearch.uno    \
	MSDIAllFormatJSRI.uno      \
	MSDIAllFormatFail.uno      \
	MSDILong.uno               \
	MSDIPatWithKA.uno	   \
	PatKAPCountUp.uno          \
	PatKAPCountUp2.uno          \
	MFailCapturePins1_CPM.uno  \
	MFailCapturePins1_DPM.uno  \
	MFailCapturePins1_Generic_simple.uno \
	MFailCapturePins1_Generic.uno \
	System_MFailCapturePins1_CPM.uno  \
	System_MFailCapturePins1_DPM.uno  \
	System_MFailCapturePins1_Generic_simple.uno \
	System_MFailCapturePins1_Generic.uno \
	MSDIFlagCounters.uno \
	MSDIFlagCounters_evX2.uno \

CPPDEFS := -DC_PLUSPLUS -DENVISION_TC -DVX6 -DFORCE -DPHASE_EXEC_LIB
CPPINCS := -isystem $(BOOST_DIR)/include -I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include -I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include/user -I/vobs/lc-comp/cosmos,cap,stdf/lib/include} -I/vobs/lc-comp/core -I/vobs/lc-comp/core/{corelib,testerbus}   -I/vobs/ltx_libs  -I/vobs/src/include -I/vobs/ltx_libs -I/vobs/ltx_libs/include -I/vobs/src/include/FX1

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk
