# Linux build instruction:
#   Build evPPLdc.l485.o     on CentOS 7.2 (gcc 4.8.5)
#   Build evPPLdc.l446.o     on CentOS 6.2 (gcc 4.4.6)
#   Build all other binaries on CentOS 4.6 (gcc 3.4.6)

CC62 = /vobs/compilers/6.2/SUNWspro/bin/CC
GCC3 = /vobs/compilers/sparc-sun-solaris2.7/gcc-3.3.2/bin/g++
GCC_LINUX = /usr/bin/g++

STRIP_CC62 = /usr/ccs/bin/strip
STRIP_GCC3 = /vobs/compilers/sparc-sun-solaris2.7/bin/strip
STRIP_LINUX = /usr/bin/strip

DEBUG_FLAGS = 
DEBUG_FLAGS_CC42 = -DSYSV -noex -PIC -xwe +w
DEBUG_FLAGS_CC62 = -features=no%conststrings
DEBUG_FLAGS_GCC3 = -fPIC
DEBUG_FLAGS_LINUX = -fPIC -DLINUX -DGCC -m32
DEBUG_FLAGS_LINUX_M64 = -fPIC -DLINUX -DGCC -m64

INC_DIR = -I/vobs/src/include

LINUX_OBJS = \
	evPPLdc.l.o \
	glic.l.o \

linux_PPLicense: $(LINUX_OBJS)
	$(GCC_LINUX) $(OS_FLAGS) $(DEBUG_FLAGS_LINUX) $(INC_DIR) $(LINUX_OBJS) -o $@ -lnsl
	$(STRIP_LINUX) $@

PPLicense:	evPPLdc.62.o glic.o
	$(CC62) $(OS_FLAGS) $(DEBUG_FLAGS_CC62) $(INC_DIR) evPPLdc.62.o glic.o -o PPLicense -lsocket -lnsl
	$(STRIP_CC62) PPLicense

evPPLdc.62.o:	ddecode.cxx
	$(CC62) $(OS_FLAGS) $(DEBUG_FLAGS_CC62) $(INC_DIR) -c ddecode.cxx -o evPPLdc.62.o 
	$(STRIP_CC62) -x evPPLdc.62.o
	$(GCC3) $(OS_FLAGS) $(DEBUG_FLAGS_GCC3) $(INC_DIR) -c ddecode.cxx -o evPPLdc.gcc.o 
	$(STRIP_GCC3) -x evPPLdc.gcc.o

evPPLdc.l.o:  ddecode.cxx
	$(GCC_LINUX) $(OS_FLAGS) $(DEBUG_FLAGS_LINUX) $(INC_DIR) -c ddecode.cxx -o evPPLdc.l.o 
	$(STRIP_LINUX) -x $@

evPPLdc.l446.o:  ddecode.cxx
	$(GCC_LINUX) $(OS_FLAGS) $(DEBUG_FLAGS_LINUX) $(INC_DIR) -c ddecode.cxx -o evPPLdc.l446.o 
	$(STRIP_LINUX) -x $@
	$(GCC_LINUX) $(OS_FLAGS) $(DEBUG_FLAGS_LINUX_M64) $(INC_DIR) -c ddecode.cxx -oevPPLdc.l446_m64.o
	$(STRIP_LINUX) -x evPPLdc.l446_m64.o

evPPLdc.l485.o:  ddecode.cxx
	$(GCC_LINUX) $(OS_FLAGS) $(DEBUG_FLAGS_LINUX) $(INC_DIR) -c ddecode.cxx -o evPPLdc.l485.o 
	$(STRIP_LINUX) -x $@
	$(GCC_LINUX) $(OS_FLAGS) $(DEBUG_FLAGS_LINUX_M64) $(INC_DIR) -c ddecode.cxx -oevPPLdc.l485_m64.o
	$(STRIP_LINUX) -x evPPLdc.l485_m64.o

glic.o:	glic.cxx
	$(CC62) $(OS_FLAGS) $(DEBUG_FLAGS_CC62) $(INC_DIR) -c glic.cxx -o glic.o
	$(STRIP_CC62) -x $@

glic.l.o:	glic.cxx
	$(GCC_LINUX) $(OS_FLAGS) $(DEBUG_FLAGS_LINUX) $(INC_DIR) -c glic.cxx -o glic.l.o
	$(STRIP_LINUX) -x $@

hwid:	hwk.cxx lhid.cxx
	$(CC62) $(OS_FLAGS) $(DEBUG_FLAGS_CC62) $(INC_DIR) -o hwid hwk.cxx -lsocket -lnsl
	$(STRIP_CC62) hwid
	$(CC62) $(OS_FLAGS) $(DEBUG_FLAGS_CC62) $(INC_DIR) -o sol_lhostid lhid.cxx -lsocket -lnsl
	$(STRIP_CC62) sol_lhostid

linux_hwid:	hwk.cxx lhid.cxx
	$(GCC_LINUX) $(OS_FLAGS) $(DEBUG_FLAGS_LINUX) $(INC_DIR) -o $@ hwk.cxx -lnsl
	$(STRIP_LINUX) $@
	$(GCC_LINUX) $(OS_FLAGS) $(DEBUG_FLAGS_LINUX) $(INC_DIR) -o lhostid lhid.cxx -lnsl
	$(STRIP_LINUX) lhostid

install_pp:
	cleartool co -nc /vobs/src/include/PricePerformance.hxx
	/bin/rm -f /vobs/src/include/PricePerformance.hxx
	/bin/cp pp.hxx /vobs/src/include/PricePerformance.hxx
	cleartool ci -nc -ide /vobs/src/include/PricePerformance.hxx

install_hwid: hwid
	cleartool co -nc /vobs/src/tools/scripts/hwid
	/bin/rm -f /vobs/src/tools/scripts/hwid
	/bin/cp hwid /vobs/src/tools/scripts/hwid
	cleartool ci -nc -ide /vobs/src/tools/scripts/hwid
	cleartool co -nc /vobs/src/tools/scripts/sol_lhostid
	/bin/rm -f /vobs/src/tools/scripts/sol_lhostid
	/bin/cp sol_lhostid /vobs/src/tools/scripts/sol_lhostid
	cleartool ci -nc -ide /vobs/src/tools/scripts/sol_lhostid

install_hwid_linux: linux_hwid
	cleartool co -nc /vobs/src/tools/scripts/linux_hwid
	/bin/rm -f /vobs/src/tools/scripts/linux_hwid
	/bin/cp linux_hwid /vobs/src/tools/scripts/linux_hwid
	cleartool ci -nc -ide /vobs/src/tools/scripts/linux_hwid
	cleartool co -nc /vobs/src/tools/scripts/lhostid
	/bin/rm -f /vobs/src/tools/scripts/lhostid
	/bin/cp lhostid /vobs/src/tools/scripts/lhostid
	cleartool ci -nc -ide /vobs/src/tools/scripts/lhostid

install_evPPLdc: PPLicense
	cleartool co -nc /vobs/src/4gl/init/ws6/evPPLdc.o
	/bin/rm -f /vobs/src/4gl/init/ws6/evPPLdc.o
	/bin/cp evPPLdc.62.o /vobs/src/4gl/init/ws6/evPPLdc.o
	cleartool ci -nc -ide /vobs/src/4gl/init/ws6/evPPLdc.o
	cleartool co -nc /vobs/src/4gl/init/gcc/evPPLdc.o
	/bin/rm -f /vobs/src/4gl/init/gcc/evPPLdc.o
	/bin/cp evPPLdc.gcc.o /vobs/src/4gl/init/gcc/evPPLdc.o
	cleartool ci -nc -ide /vobs/src/4gl/init/gcc/evPPLdc.o

install_evPPLdc_linux: linux_PPLicense
	cleartool co -nc /vobs/src/4gl/init/linux/gcc412/evPPLdc.o
	/bin/rm -f /vobs/src/4gl/init/linux/gcc412/evPPLdc.o
	/bin/cp evPPLdc.l.o /vobs/src/4gl/init/linux/gcc412/evPPLdc.o
	cleartool ci -nc -ide /vobs/src/4gl/init/linux/gcc412/evPPLdc.o
	cleartool co -nc /vobs/src/4gl/init/linux/gcc4.4.6/evPPLdc.o
	/bin/rm -f /vobs/src/4gl/init/linux/gcc4.4.6/evPPLdc.o
	/bin/cp evPPLdc.l446.o /vobs/src/4gl/init/linux/gcc4.4.6/evPPLdc.o
	cleartool ci -nc -ide /vobs/src/4gl/init/linux/gcc4.4.6/evPPLdc.o
	cleartool co -nc /vobs/src/4gl/init/linux/gcc4.4.6_m64/evPPLdc.o
	/bin/rm -f /vobs/src/4gl/init/linux/gcc4.4.6_m64/evPPLdc.o
	/bin/cp evPPLdc.l446_m64.o /vobs/src/4gl/init/linux/gcc4.4.6_m64/evPPLdc.o
	cleartool ci -nc -ide /vobs/src/4gl/init/linux/gcc4.4.6_m64/evPPLdc.o
	cleartool co -nc /vobs/src/4gl/init/linux/gcc4.8.5/evPPLdc.o
	/bin/rm -f /vobs/src/4gl/init/linux/gcc4.8.5/evPPLdc.o
	/bin/cp evPPLdc.l485.o /vobs/src/4gl/init/linux/gcc4.8.5/evPPLdc.o
	cleartool ci -nc -ide /vobs/src/4gl/init/linux/gcc4.8.5/evPPLdc.o
	cleartool co -nc /vobs/src/4gl/init/linux/gcc4.8.5_m64/evPPLdc.o
	/bin/rm -f /vobs/src/4gl/init/linux/gcc4.8.5_m64/evPPLdc.o
	/bin/cp evPPLdc.l485_m64.o /vobs/src/4gl/init/linux/gcc4.8.5_m64/evPPLdc.o
	cleartool ci -nc -ide /vobs/src/4gl/init/linux/gcc4.8.5_m64/evPPLdc.o

install_all: install_pp install_hwid install_evPPLdc

install_all_linux: install_pp install_hwid_linux install_evPPLdc_linux
