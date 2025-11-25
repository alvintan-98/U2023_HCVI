#
DIAG=FcPattern
HOSTTYPE=unix
OSTYPE=$(shell uname)

DEFINES=-DSOLARIS -DIDRIVERS_EXPORTS -DEXCLUDE_DATACORE -D${HOSTTYPE} -D${OSTYPE}
INCDIRS=-I/vobs/testscape/Source/IDrivers/DynamicDigital/Include \
	-I/vobs/testscape/Source/Core/OemTester \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/Core/StepDll \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Maintenance/DutSiteCommon \
	-I/vobs/testscape/Source/Core/MathLib \
	-I/vobs/testscape/Source/IDrivers/AwgHs \
	-I/vobs/testscape/Source/IDrivers/DspHs \
	-I/vobs/testscape/Source/IDrivers/Dsp \
	-I/vobs/testscape/Source/IDrivers/Fcs \
	-I/vobs/testscape/Source/IDrivers/Hvvi \
	-I/vobs/testscape/Source/IDrivers/Ppvi \
	-I$(DDP_CORE)/Include \
	-I$/vobs/src/include \
	-I/vobs/ltx_mtp/mtplib \
	-I/opt/ltx/releases/$(TARGET_NAME)/FX1/customer/include \
	-I/opt/ltx/releases/$(TARGET_NAME)/FX1/customer/include/FX1 \
	-I/vobs/ltx_drivers/msd/etic \
	-I/vobs/ltx_drivers/msd/etic/FXSys \
	-I/vobs/ltx_drivers/msd/etic/Solaris \
	-I/vobs/ltx_drivers/msd/etic/FXSys/Solaris
	 
DEFINES+=-DSUN_TARGET=1 -DENVISION -DTC -DPHASE_EXEC_LIB -Dsun4 -DFORCE -DNARROWPROTO -DXTFUNCPROTO -DSTAGENAME=Stage3.TRIL.FX1 -DC_PLUSPLUS -DSYSV -DTRIL -DDNT -DVX6 -DFX1 -DVX6_TEMPNT

CINCDEFS= $(INCDIRS) $(DEFINES)
POST=_g
DEBUG_BUILD=1
WS6=1

ifdef GCC_3_3_2
GCC=1
endif

ifdef WS6
CC = /vobs/compilers/6.2/SUNWspro/bin/cc
CXX=/vobs/compilers/6.2/SUNWspro/bin/CC
#GCC = /vobs/compilers/6.2/SUNWspro/bin/cc
# Set compiler defines for pattern library

ifndef NODEBUG
	CDEBUG=-g -xs
endif

ifndef DEBUG_BUILD
	CFLAGS+=-xO2
endif


CFLAGS+= -DWS6  -mt 
LSTD=-library=iostream
SHARED=-G -R'$$ORIGIN' $(LSTD)
CPPFLAGS=$(CDEBUG) ${CFLAGS} -instances=static -features=no%conststrings -library=Cstd,iostream 
LDFLAGS=$(CDEBUG) -mt 
HSSLIB=hss
##########################
else
GCC_HOME=/vobs/compilers/sparc-sun-solaris2.7/gcc-3.3.2
USR_GCC=$(GCC_HOME)/bin
#USR_GNU=/usr/gnu
LIBSTD=$(GCC_HOME)/lib
LIBGCC=libgcc_s.so.1
LSTD=-lstdc++
CC=$(USR_GCC)/gcc
CXX=$(USR_GCC)/g++
#GCC=$(USR_GCC)/gcc
# Set compiler defines for pattern library
DEFINES+=-DV3


ifndef NODEBUG
	CDEBUG=-g
endif

ifndef DEBUG_BUILD
	CFLAGS+=-O3
endif

#not needed anymore
#GMAKE=$(USR_GNU)/make
SHARED=-shared -R'$$ORIGIN' $(LSTD)
CFLAGS+= -fPIC -fno-builtin 

CPPFLAGS=$(CDEBUG) ${CFLAGS} 
LDFLAGS=-fPIC $(CDEBUG)
HSSLIB=hss
endif
################

DDP_CORE=/vobs/ltx_drivers/msd/Core
LIB_DDP_CORE_DIR=/vobs/ltx_drivers/msd/lib
LIB_DDP_CORE=-L$(LIB_DDP_CORE_DIR) -lMsdPattern -lMsdClassUtils

#LIBSTD=$(GCC_HOME)/lib
#LIBSTD=.


ifndef MAKERELATIVEPATH
  MAKERELATIVEPATH=/vobs/testscape
endif

INSTALL=$(MAKERELATIVEPATH)/../ltx_libs/bld_tools/install.ksh
LNR=$(MAKERELATIVEPATH)/../ltx_libs/bld_tools/ln_r.bsh
MKDIRHIER=$(MAKERELATIVEPATH)/../ltx_libs/bld_tools/need_dir
RM=$(MAKERELATIVEPATH)/rm.ksh



.SUFFIXES: .o .cpp
.cpp.o:
	$(CXX) -m32 $(CPPFLAGS) $(CXXFLAGS) $(CINCDEFS) -c -o $@ $<

.SUFFIXES: .o .c
.c.o:
	$(CC) $(CFLAGS) $(CINCDEFS) -c -o $@ $<

 


#
LIBDIR=/vobs/testscape/Extm/extm/ovi/lib
SHRDIR=.

DDAS=/vobs/ltx_drivers/msd/bin/DDas -target fx1
POBJDIR=.

LDFLAGS=$(CDEBUG) -L$(LIBDIR) -lovi$(POST) -lppvi$(POST) -lhvvi$(POST) -ldsp$(POST) -ldsphr$(POST) -ldsphs$(POST) \
-lawghs$(POST) -lrf16$(POST) -lddp$(POST) -loem$(POST) -lfcs$(POST) $(SHARED)


$(POBJDIR)/%.do: %.ds $(POBJDIR) $(LIBGCC)
	LD_LIBRARY_PATH=.:$(LIBDIR):$(LIBSTD):$(LIB_DDP_CORE_DIR) $(DDAS) -o $@ $<

$(POBJDIR):
	mkdir $(POBJDIR)


LDFLAGS+=-L/opt/ltx/releases/$(TARGET_NAME)/FX1/customer/lib/FX1/FX1 -lmsdETIC_hw

CSRC:= 	FcPattern.cpp 	\
	CPM_JmpTest.cpp	\
	CPM_TestFails.cpp	\
	TestExecApi.cpp \
	CPM_TSetTest.cpp \
	CPMBurstTest.cpp \
	CPMLoopCntPattern.cpp \
	CPMRepPattern.cpp \
	DPMO_BurstTest.cpp \
	FAC_ClockTest.cpp \
	PatternCommon.cpp \
	PecFx_Common.cpp \
	PecFx_PatgenPllLockTest.cpp \
	StdAfx.cpp
	
PSRC:=   CPM_BurstTest.ds \
	CPM_FailTest.ds \
	CPM_one_pin.ds \
	CPM_TestFlag.ds \
	CPM_TestJmp.ds \
	CPM_TestLoops.ds \
	CPM_TestPattern.ds \
	CPM_TSetTest.ds \
	CPMLoops.ds \
	CPMRepeat.ds \
	DPMO_BurstTest.ds \
	DPMO_RepTest.ds

POBJ:=$(PSRC:%.ds=$(POBJDIR)/%.do)

all:	$(SHRDIR)/$(DIAG) $(POBJ)

clean:	
	rm -f $(CSRC:%.cpp=%.o) $(POBJ) $(SHRDIR)/$(DIAG)

$(SHRDIR)/$(DIAG):	$(CSRC:%.cpp=%.o) 
	$(CXX) -o $(SHRDIR)/$(DIAG) $^  $(LDFLAGS) 


# DO NOT DELETE

