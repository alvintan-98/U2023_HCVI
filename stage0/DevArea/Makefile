CC42 = /vobs/compilers/4.2/SUNWspro/bin/CC
CC62 = /vobs/compilers/6.2/SUNWspro/bin/CC
GCC3 = /vobs/compilers/gcc-3.3.2/SunOS.5.7/bin/g++
GCC_LINUX = /usr/bin/g++

STRIP_CC42 = /usr/ccs/bin/strip
STRIP_CC62 = /usr/ccs/bin/strip
STRIP_GCC3 = /vobs/compilers/sparc-sun-solaris2.7/bin/strip
STRIP_LINUX = /usr/bin/strip

DEBUG_FLAGS_WS42 =
DEBUG_FLAGS_WS62 = -features=no%conststrings
DEBUG_FLAGS_GCC3 = 
DEBUG_FLAGS_LINUX = -fPIC -DLINUX

OS_FLAGS = -DSYSV -DFLEXLM_VERSION_6
FLEXHOME = ../flexlm
INC_DIR = -I$(FLEXHOME)/v6.1/machind -I/vobs/src/include -I/vobs/ltx_mtp
LINUX_INC_DIR = -I$(FLEXHOME)/v10.8.0.1/machind -I/vobs/src/include -I/vobs/ltx_mtp -I/vobs/ltx_drivers -I/vobs/ltx_sys -I/vobs/ltx_libs -I/vobs/ltx_ui -I/vobs/ltx_mtp/mtplib 

LIBS = -L$(FLEXHOME)/v6.1/sun4_u5 -lsocket -lnsl -lintl -llmgr -R'$$ORIGIN'/../lib
LINUX_LIBS = -L$(FLEXHOME)/v10.8.0.1/i86_re3 $(FLEXHOME)/v10.8.0.1/i86_re3/lm_new.o -Wl,-R'$$ORIGIN'/../lib

prog:	main.o stub.o no_main.o tmauth
	$(CC42) $(OS_FLAGS) $(DEBUG_FLAGS_WS42) $(INC_DIR) stub.o      main.o      $(LIBS) -o main
	$(CC62) $(OS_FLAGS) $(DEBUG_FLAGS_WS62) $(INC_DIR) stub.ws62.o main.ws62.o $(LIBS) -o main.ws62
	$(GCC3) $(OS_FLAGS) $(DEBUG_FLAGS_GCC3) $(INC_DIR) stub.gcc3.o main.gcc3.o $(LIBS) -o main.gcc3

prog_linux:   main.l.o stub.l.o no_main.l.o tmauth.linux $(FLEXHOME)/v10.8.0.1/i86_re3/lm_new.o
	$(GCC_LINUX) $(OS_FLAGS) $(DEBUG_FLAGS_LINUX) $(LINUX_INC_DIR) stub.l.o main.l.o $(LINUX_LIBS) -o main.linux

tmauth:	tmauth.cxx
	$(CC42) $(OS_FLAGS) $(DEBUG_FLAGS_WS42) $(INC_DIR) tmauth.cxx $(LIBS) -o TMauthorize
	$(CC62) $(OS_FLAGS) $(DEBUG_FLAGS_WS62) $(INC_DIR) tmauth.cxx $(LIBS) -o TMauthorize.ws62
	$(GCC3) $(OS_FLAGS) $(DEBUG_FLAGS_GCC3) $(INC_DIR) tmauth.cxx $(LIBS) -o TMauthorize.gcc3

tmauth.linux: tmauth.l.o
	$(GCC_LINUX) $(OS_FLAGS) $(DEBUG_FLAGS_LINUX) $(LINUX_INC_DIR) $< $(LINUX_LIBS) -o TMauthorize.linux

main.o:	main.cxx
	$(CC42) $(OS_FLAGS) $(DEBUG_FLAGS_WS42) $(INC_DIR) main.cxx  -PIC -c -o main.o
	$(CC62) $(OS_FLAGS) $(DEBUG_FLAGS_WS62) $(INC_DIR) main.cxx  -PIC -c -o main.ws62.o
	$(GCC3) $(OS_FLAGS) $(DEBUG_FLAGS_GCC3) $(INC_DIR) main.cxx -fPIC -c -o main.gcc3.o

insure_main.o:	main.cxx
	/user/sw-opt/parasoft/insure++/bin.solaris/insure $(CC42) $(OS_FLAGS) $(DEBUG_FLAGS_WS42) $(INC_DIR) main.cxx  -PIC -g -c -o insure_main.o
	/user/sw-opt/parasoft/insure++/bin.solaris/insure $(CC62) $(OS_FLAGS) $(DEBUG_FLAGS_WS62) $(INC_DIR) main.cxx  -PIC -g -c -o insure_main.ws62.o
	/user/sw-opt/parasoft/insure++/bin.solaris/insure $(CC62) $(OS_FLAGS) $(DEBUG_FLAGS_GCC3) $(INC_DIR) main.cxx -fPIC -g -c -o insure_main.gcc3.o

no_main.o:	no_main.cxx
	$(CC42) $(OS_FLAGS) $(DEBUG_FLAGS_WS42) $(INC_DIR) no_main.cxx  -PIC -c -o no_main.o
	$(CC62) $(OS_FLAGS) $(DEBUG_FLAGS_WS62) $(INC_DIR) no_main.cxx  -PIC -c -o no_main.ws62.o
	$(GCC3) $(OS_FLAGS) $(DEBUG_FLAGS_GCC3) $(INC_DIR) no_main.cxx -fPIC -c -o no_main.gcc3.o

stub.o:	stub.cxx
	$(CC42) $(OS_FLAGS) $(DEBUG_FLAGS_WS42) $(INC_DIR) stub.cxx  -PIC -c -o stub.o
	$(CC62) $(OS_FLAGS) $(DEBUG_FLAGS_WS62) $(INC_DIR) stub.cxx  -PIC -c -o stub.ws62.o
	$(GCC3) $(OS_FLAGS) $(DEBUG_FLAGS_GCC3) $(INC_DIR) stub.cxx -fPIC -c -o stub.gcc3.o

main.l.o: linux_main.cxx
	$(GCC_LINUX) $(OS_FLAGS) $(DEBUG_FLAGS_LINUX) $(LINUX_INC_DIR) $< -fPIC -c -o $@

no_main.l.o: no_main.cxx
	$(GCC_LINUX) $(OS_FLAGS) $(DEBUG_FLAGS_LINUX) $(LINUX_INC_DIR) $< -fPIC -c -o $@

stub.l.o: stub.cxx
	$(GCC_LINUX) $(OS_FLAGS) $(DEBUG_FLAGS_LINUX) $(LINUX_INC_DIR) $< -fPIC -c -o $@

tmauth.l.o: tmauth.cxx
	$(GCC_LINUX) $(OS_FLAGS) $(DEBUG_FLAGS_LINUX) $(LINUX_INC_DIR) -c $< -o $@

install_tmauth:
	cleartool co -nc /vobs/src/LicenseMgr/sun4/TMauthorize
	/bin/rm -f /vobs/src/LicenseMgr/sun4/TMauthorize
	/bin/cp TMauthorize /vobs/src/LicenseMgr/sun4/TMauthorize
	$(STRIP_CC42) /vobs/src/LicenseMgr/sun4/TMauthorize
	cleartool ci -nc /vobs/src/LicenseMgr/sun4/TMauthorize

install_tmauth_linux:
	cleartool co -nc /vobs/src/LicenseMgr/i686/TMauthorize
	/bin/rm -f /vobs/src/LicenseMgr/i686/TMauthorize
	/bin/cp TMauthorize.linux /vobs/src/LicenseMgr/i686/TMauthorize
	$(STRIP_LINUX) /vobs/src/LicenseMgr/i686/TMauthorize
	cleartool ci -nc /vobs/src/LicenseMgr/i686/TMauthorize

clean:
	/bin/rm -f main main.ws62 main.gcc3 main.linux TMauthorize* *.o 

reg_test:
	/bin/rm -f OperatorTool ;
	ln -s ./main OperatorTool ;
	OperatorTool +S 16384   ;
	OperatorTool +S 32768	;
	OperatorTool +S 512     ;
	OperatorTool +H         ;
	/bin/rm -f OperatorTool ;
	ln -s ./main Ev_exec ;







