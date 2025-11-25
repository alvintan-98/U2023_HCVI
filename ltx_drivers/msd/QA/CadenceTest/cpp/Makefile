#
DIAG=FxSwChecker
VOBSRELPATH:=../../../../..

MAKERELATIVEPATH:=$(VOBSRELPATH)/testscape
include $(MAKERELATIVEPATH)/Makefile.opt
include $(VOBSRELPATH)/testscape/Maintenance/common.mak
INCDIRS+=-I$(VOBSRELPATH)/src/include \
	-I$(VOBSRELPATH)/ltx_mtp \
	-I$(VOBSRELPATH)/ltx_mtp/mtplib

ifdef LTX_DIR
LIBDIR=$(LTX_DIR)/extm/ovi/lib
else
LIBDIR=$(VOBSRELPATH)/testscape/Extm/extm/ovi/lib
endif

ifdef LTX_DIR
INCDIRS+=-I$(LTX_DIR)/customer/include -I$(LTX_DIR)/customer/include/FX1
else
INCDIRS+=-I$(VOBSRELPATH)/testscape/Source/Envision/WinInclude/rdbu
endif

DEFINES+=-DPHASE_EXEC_LIB -DVX6 -DFX1 -DVX6_TEMPNT -DTESTER_VALUE=FX1
LDFLAGS+=-L$(VOBSRELPATH)/ltx_drivers/msd/lib/FX1 -lmsdETIC_hw

INCDIRS+=-I$(VOBSRELPATH)/testscape/Source/IDrivers \
	-I$(VOBSRELPATH)/testscape/Source/IDrivers/Inventory \
	-I$(VOBSRELPATH)/testscape/Source/Core/SolarisPort \
	-I$(VOBSRELPATH)/testscape/Source/Core/StiUtil \
	-I$(VOBSRELPATH)/ltx_drivers/msd/etic \
	-I$(VOBSRELPATH)/ltx_drivers/msd/etic/Solaris \
	-I$(VOBSRELPATH)/ltx_drivers/msd/etic/FXSys \
	-I$(VOBSRELPATH)/ltx_drivers/msd/etic/FXSys/Solaris 



DIGITAL_TARGET=-target fx1

CSRC:= 	FxSwChecker.cpp 	\
	FxSqaCommon.cpp	\
	TestExecApi.cpp \
	RegCacheTest.cpp \
	TmpPgidTest.cpp \
	ChannelIteratorTest.cpp \
	SitePinIteratorTest.cpp \
	PatternInterfaceTest.cpp

PSRC:=	cpm_all_opcode.ds \
	DPMSplit.ds \
	CPM_DVMBurstTest.ds


POBJ=$(PSRC:%.ds=%.do)


all:	$(DIAG) $(POBJ)

clean:	
	rm -f $(CSRC:%.cpp=%.o)
	rm -f $(DIAG)
	rm -f $(POBJ)

$(DIAG):	$(CSRC:%.cpp=%.o) 
	$(CXX) -o $@ $^  $(LDFLAGS) 

DDAS:=/ltx/com/DDas
%.do: %.ds
	$(DDAS) -fx1 -o $@ $<

# DO NOT DELETE

