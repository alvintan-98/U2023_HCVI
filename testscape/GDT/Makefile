DEFINES+=-DDEBUG_BUILD
MAKERELATIVEPATH=..
include $(MAKERELATIVEPATH)/Makefile.opt
CDEBUG=-g
_AFXDLL=
AFXDLL=
QTDIR=/vobs/testscape/Lib/Qt/3.3.4-solaris-ws6

#CFLAGS+= -L $(QTDIR) -lqt-mt
LIBGPIB=-L ../Lib

CSRC=	\
	AwgHsDemo.cpp	\
	AwgHsIntf.cpp	\
	AwgHsTester.cpp	\
	Widgets.cpp	\
	mocWidgets.cpp	\

OBJECTS=	\
	AwgHsDemo.o	\
	AwgHsIntf.o	\
	AwgHsTester.o	\
	Widgets.o	\
	mocWidgets.o	\


ifdef WS6
QT_INC_DIR=/user/scm/asverlov/qt-x11-commercial-3.3.4-solaris-ws6
LSTD=-library=Cstd,iostream
QTLIB=/user/scm/asverlov/qt-x11-commercial-3.3.4-solaris-ws6/lib
LIBOEM=-lovi_g -lppvi_g -lhvvi_g -lfcs_g -ldsp_g -ldsphr_g -lawghs_g -lawghsb_g -ldsphs_g \
-lhcovi_g -ldighsb_g -lltxgpib -lm -lpthread -lsocket -lnsl \
-lrf16_g -lddp_g -loem_g 
LINUXLIB=
LINUXHSS=
ORIG=-R'$$ORIGIN'
else
QT_INC_DIR=/user/scm/asverlov/qt-x11-commercial-3.3.4-linux
LSTD=-lstdc++
QTLIB=/user/scm/asverlov/qt-x11-commercial-3.3.4-linux/lib
LIBOEM=-lovi_g -lppvi_g -lhvvi_g -lfcs_g -ldsp_g -ldsphr_g -lawghs_g -lawghsb_g -ldsphs_g \
	-lhcovi_g -ldighsb_g -lltxgpib -lm -lpthread -lnsl \
	-lrf16_g -lddp_g -loem_g -lhss
LINUXLIB= -Wl,-z,origin -Wl,-rpath,'$$ORIGIN' -Wl,-rpath,'$$ORIGIN'/../$(LIB) -Wl,-rpath,'$$ORIGIN'/../Extm/extm/ovi/$(LIB)
LINUXHSS= -L ../../ltx_drivers/hss_drivers -lhss -ledt
ORIG=-Wl,-rpath,'$$ORIGIN'
endif

ARCH_NAME:=i686_linux_2.6.9
LDFLAGS+=\
	-L/vobs/release/$(ARCH_NAME)/extm/ovi/lib \
	-L/vobs/release/$(ARCH_NAME)/lib \
	-Wl,-rpath,'$$ORIGIN'/../../../extm/ovi/$(LIB) \
	$(LIBOEM) -lextm_g $(LIBGPIB) -lltxgpib -lstdc++ \

INCDIRS=-I../Source/IDrivers -I$(OEMSRC)/Source/IDrivers/Inventory \
	-I$(OEMSRC)/Source/Core/StepDll -I$(OEMSRC)/Source/Core/SolarisPort -I$(OEMSRC)/Source/Core/StiUtil \
	-I$(OEMSRC)/Source/Core/MathLib -I$(OEMSRC)/Source/Core/DataCore \
	-I$(OEMSRC)/Source/IDrivers/DynamicDigital/Include -I$(OEMSRC) \
	-I$(OEMSRC)/Extm \
	-I/vobs/ltx_sys\
	-I/vobs/ltx_mtp/evx_include\
	-I/vobs/src/include \
	-I$(QT_INC_DIR)/include


all	: gdt

gdt:	$(CSRC:%.cpp=%.o)
	$(CXX)   $(ORIG)  -Bdynamic $(LINUXLIB)  $(LDSTD) -mt -ldl -L ./  $(LIBGPIB) -lltxgpib     -L /vobs/compilers/6.2/SUNWspro/lib  -L /vobs/testscape/Extm/extm/ovi/lib $(LIBOEM) -L $(QTLIB) -lqt-mt -L ../../ltx_drivers/msd/lib -lMsdPattern -lMsdClassUtils -lMsdMemUtils $(LINUXHSS) $(OBJECTS) -o ../Extm/extm/cx/bin/awghs -g




