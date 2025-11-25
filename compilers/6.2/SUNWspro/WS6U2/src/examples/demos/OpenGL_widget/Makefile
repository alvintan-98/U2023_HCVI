
# Explicit setting of SHELL - beware since this gets inherited
# by commands invoked by Make

SHELL=/bin/sh
TARGET=generic
ABIDIR=
SYSDIR=
ABICFLAGS=
ABICCFLAGS=
ABILDFLAGS=

# Default rule
all: all-${TARGET}


##: system Solaris 32bit Ansi C/C++
##: default cpp
#MOTIFHOME=/usr/dt
#MOTIFINCLUDES=-I${MOTIFHOME}/include
#MOTIF_LIB_DIR=${MOTIFHOME}/lib${SYSDIR} -R${MOTIFHOME}/lib${SYSDIR}
#XINCLUDES=${MOTIFINCLUDES} -I/usr/openwin/include -I/usr/openwin/include/X11
#XLIBS=0
#XSYSLIBS=-L${X11_LIB_DIR} -lXmu -lXt -lX11 -lXext -lnsl -lsocket -lgen
#CCC=CC
#GLLIB=0
#MOTIFLIB=-L${MOTIF_LIB_DIR} -lXm
#ABI2CFLAGS=
#ABI2CCFLAGS=-compat=5 -features=no%conststrings
#ABI2LDFLAGS=
#ABI2ABIDIR=/ansi32
#ABI2SYSDIR=
#ABICFLAGS=${ABI2CFLAGS}
#ABICCFLAGS=${ABI2CCFLAGS}
#ABILDFLAGS=${ABI2LDFLAGS}
#SYSDIR=
#ABIDIR=/ansi32
##: end

##: system Solaris 64bit Ansi C/C++ (sparc)
#MOTIFHOME=/usr/dt
#MOTIFINCLUDES=-I${MOTIFHOME}/include
#MOTIF_LIB_DIR=${MOTIFHOME}/lib${SYSDIR} -R${MOTIFHOME}/lib${SYSDIR}
#XINCLUDES=${MOTIFINCLUDES} -I/usr/openwin/include -I/usr/openwin/include/X11
#XLIBS=0
#XSYSLIBS=-L${X11_LIB_DIR} -lXmu -lXt -lX11 -lXext -lnsl -lsocket -lgen
#CCC=CC
#GLLIB=0
#MOTIFLIB=-L${MOTIF_LIB_DIR} -lXm
#ABI2-64CFLAGS=-xarch=v9
#ABI2-64CCFLAGS=-xarch=v9 -compat=5
#ABI2-64LDFLAGS=
#ABI2-64ABIDIR=/sparcv9
#ABI2-64SYSDIR=/sparcv9
#ABICFLAGS=${ABI2-64CFLAGS}
#ABICCFLAGS=${ABI2-64CCFLAGS}
#ABILDFLAGS=${ABI2-64LDFLAGS}
#SYSDIR=/sparcv9
#ABIDIR=/sparcv9
##: end

#: system Solaris 32bit Workshop4 Compatible C++
#: default c
MOTIFHOME=/usr/dt
MOTIFINCLUDES=-I${MOTIFHOME}/include
MOTIF_LIB_DIR=${MOTIFHOME}/lib${SYSDIR} -R${MOTIFHOME}/lib${SYSDIR}
XINCLUDES=${MOTIFINCLUDES} -I/usr/openwin/include -I/usr/openwin/include/X11
XLIBS=0
XSYSLIBS=-L${X11_LIB_DIR} -lXmu -lXt -lX11 -lXext -lnsl -lsocket -lgen
CCC=CC
GLLIB=0
MOTIFLIB=-L${MOTIF_LIB_DIR} -lXm
ABI1CFLAGS=
ABI1CCFLAGS=-compat=4
ABI1LDFLAGS=
ABI1ABIDIR=/compat-pre5
ABI1SYSDIR=
ABICFLAGS=${ABI1CFLAGS}
ABICCFLAGS=${ABI1CCFLAGS}
ABILDFLAGS=${ABI1LDFLAGS}
SYSDIR=
ABIDIR=/compat-pre5
#: end

##: system Solaris 32/64 Multi-target C/C++ (sparc)
#MOTIFHOME=/usr/dt
#MOTIFINCLUDES=-I${MOTIFHOME}/include
#MOTIF_LIB_DIR=${MOTIFHOME}/lib${SYSDIR} -R${MOTIFHOME}/lib${SYSDIR}
#XINCLUDES=${MOTIFINCLUDES} -I/usr/openwin/include -I/usr/openwin/include/X11
#XLIBS=0
#XSYSLIBS=-L${X11_LIB_DIR} -lXmu -lXt -lX11 -lXext -lnsl -lsocket -lgen
#CCC=CC
#GLLIB=0
#MOTIFLIB=-L${MOTIF_LIB_DIR} -lXm
## Extra ABI targets for solaris2_abi_multiabi
#ABI1CFLAGS=
#ABI1CCFLAGS=-compat=4
#ABI1LDFLAGS=
#ABI1ABIDIR=/compat-pre5
#ABI1SYSDIR=
#
#all-compat-pre5::
#	make -f Makefile TARGET=generic ABICFLAGS="${ABI1CFLAGS}" ABICCFLAGS="${ABI1CCFLAGS}" ABILDFLAGS="${ABI1LDFLAGS}" ABIDIR="/${ABI1ABIDIR}" SYSDIR="${ABI1SYSDIR}" all
#
#server-compat-pre5::
#	make -f Makefile TARGET=generic ABICFLAGS="${ABI1CFLAGS}" ABICCFLAGS="${ABI1CCFLAGS}" ABILDFLAGS="${ABI1LDFLAGS}" ABIDIR="/${ABI1ABIDIR}" SYSDIR="${ABI1SYSDIR}" server
#
#ABI2CFLAGS=
#ABI2CCFLAGS=-compat=5 -features=no%conststrings
#ABI2LDFLAGS=
#ABI2ABIDIR=/ansi32
#ABI2SYSDIR=
#
#all-ansi32::
#	make -f Makefile TARGET=generic ABICFLAGS="${ABI2CFLAGS}" ABICCFLAGS="${ABI2CCFLAGS}" ABILDFLAGS="${ABI2LDFLAGS}" ABIDIR="/${ABI2ABIDIR}" SYSDIR="${ABI2SYSDIR}" all
#
#server-ansi32::
#	make -f Makefile TARGET=generic ABICFLAGS="${ABI2CFLAGS}" ABICCFLAGS="${ABI2CCFLAGS}" ABILDFLAGS="${ABI2LDFLAGS}" ABIDIR="/${ABI2ABIDIR}" SYSDIR="${ABI2SYSDIR}" server
#
#ABI2-64CFLAGS=-xarch=v9
#ABI2-64CCFLAGS=-xarch=v9 -compat=5
#ABI2-64LDFLAGS=
#ABI2-64ABIDIR=/sparcv9
#ABI2-64SYSDIR=/sparcv9
#
#all-sparcv9::
#	make -f Makefile TARGET=generic ABICFLAGS="${ABI2-64CFLAGS}" ABICCFLAGS="${ABI2-64CCFLAGS}" ABILDFLAGS="${ABI2-64LDFLAGS}" ABIDIR="/${ABI2-64ABIDIR}" SYSDIR="${ABI2-64SYSDIR}" all
#
#server-sparcv9::
#	make -f Makefile TARGET=generic ABICFLAGS="${ABI2-64CFLAGS}" ABICCFLAGS="${ABI2-64CCFLAGS}" ABILDFLAGS="${ABI2-64LDFLAGS}" ABIDIR="/${ABI2-64ABIDIR}" SYSDIR="${ABI2-64SYSDIR}" server
#
#compatCFLAGS=
#compatCCFLAGS=
#compatLDFLAGS=
#compatABIDIR=/pre5
#compatSYSDIR=
#
#all-pre5::
#	make -f Makefile TARGET=generic ABICFLAGS="${compatCFLAGS}" ABICCFLAGS="${compatCCFLAGS}" ABILDFLAGS="${compatLDFLAGS}" ABIDIR="/${compatABIDIR}" SYSDIR="${compatSYSDIR}" all
#
#server-pre5::
#	make -f Makefile TARGET=generic ABICFLAGS="${compatCFLAGS}" ABICCFLAGS="${compatCCFLAGS}" ABILDFLAGS="${compatLDFLAGS}" ABIDIR="/${compatABIDIR}" SYSDIR="${compatSYSDIR}" server
#
##: end

##: system HP-UX 10.x
## -Wp,-H900000 recommended if too many cpp defines.
## For K&R code generation use:
## CPPFLAGS=-Wp,-H900000
## For ANSI C code generation use:
#MOTIFHOME=
#MOTIFINCLUDES=-I/usr/include/Motif1.2
#MOTIF_LIB_DIR=/usr/lib/Motif1.2_R6
#XINCLUDES=${MOTIFINCLUDES} -I/usr/include/X11R6 -I/usr/include/X11R6/X11
#XLIBS=-L/usr/lib/X11R6 -L/usr/lib/Motif1.2_R6
#XSYSLIBS=-L${X11_LIB_DIR} -lXt -lX11
#CCC=CC
#GLLIB=0
#MOTIFLIB=-L/usr/lib/Motif1.2_R6 -lXm -L/usr/lib/X11R6 -lXext
##: end

##: system HP-UX 9.x
## -Wp,-H900000 recommended if too many cpp defines.
## For K&R code generation use:
## CPPFLAGS=-Wp,-H900000
## For ANSI C code generation use:
#MOTIFHOME=
#MOTIFINCLUDES=-I/usr/include/Motif1.2
#MOTIF_LIB_DIR=/usr/lib/Motif1.2
#XINCLUDES=${MOTIFINCLUDES} -I/usr/include/X11R5
#XLIBS=-L/usr/lib/X11R5 -L/usr/lib/Motif1.2
#XSYSLIBS=-L${X11_LIB_DIR} -lXt -lX11
#CCC=CC
#GLLIB=0
#MOTIFLIB=-L/usr/lib/Motif1.2 -lXm -L${X11_LIB_DIR} -lXext
##: end

##: system IBM Aix
#MOTIFHOME=
#MOTIFINCLUDES=
#MOTIF_LIB_DIR=/usr/lib
#XINCLUDES=${MOTIFINCLUDES} -I/usr/include/X11
#XLIBS=
#XSYSLIBS=-lXt -lX11
#CCC=xlC -+
#GLLIB=0
#MOTIFLIB=-lXm -lXext -lXmu
##: end

##: system Compaq "Digital Unix"
#MOTIFHOME=
#MOTIFINCLUDES=
#MOTIF_LIB_DIR=/usr/shlib
#XINCLUDES=${MOTIFINCLUDES} -I/usr/include/X11
#XLIBS=-L/usr/shlib
#XSYSLIBS=-lXt -lX11 -ldnet_stub
#CCC=cxx -msg_quiet
#GLLIB=0
#MOTIFLIB=-lXm -lXext -lXmu
##: end

##: system Concurrent (MAXION System 5 Release 4)
#MOTIFHOME=
#MOTIFINCLUDES=
#MOTIF_LIB_DIR=/usr/lib
#XINCLUDES=${MOTIFINCLUDES} -I/usr/include/X11
#XLIBS=
#XSYSLIBS=-lXt -lX11 -lnsl -lsocket -lgen -lresolv
#CCC=/opt/epc/bin/c++ -D__epc
#GLLIB=0
#MOTIFLIB=-lXm -lXext -lXmu
##: end

##: system NCR (System 5 Release 4)
#MOTIFHOME=
#MOTIFINCLUDES=
#MOTIF_LIB_DIR=/usr/lib
#XINCLUDES=${MOTIFINCLUDES} -I/usr/include/X11
#XLIBS=
#XSYSLIBS=-lXt -lX11 -lnsl -lsocket -lgen -lresolv
#CCC=cc -Hcppext=C,cxx
#GLLIB=0
#MOTIFLIB=-lXm -lXext -lXmu
##: end

##: system NEC (System 5 Release 4)
#MOTIFHOME=
#MOTIFINCLUDES=
#MOTIF_LIB_DIR=/usr/lib
#XINCLUDES=${MOTIFINCLUDES} -I/usr/include/X11
#XLIBS=
#XSYSLIBS=-lXt -lX11 -lnsl -lsocket -lgen -lresolv
#CCC=CC
#GLLIB=0
#MOTIFLIB=-lXm -lXext -lXmu
##: end

##: system SCO UnixWare 7 (was Novell)
#MOTIFHOME=
#MOTIFINCLUDES=
#MOTIF_LIB_DIR=/usr/lib
#XINCLUDES=${MOTIFINCLUDES} -I/usr/X/include -I/usr/X/include/X11
#XLIBS=-L/usr/lib -L/usr/ccs/lib
#XSYSLIBS=-L${X11_LIB_DIR} -lXt -lSM -lICE -lX11 -lnsl -lsocket -lgen -lresolv
#CCC=CC
#GLLIB=0
#MOTIFLIB=-lXm
##: end

##: system HAL Solaris 2.x
## For ANSI C code generation use:
## CPPFLAGS=-KV7 -Xa
#MOTIFHOME=/usr/dt
#MOTIFINCLUDES=-I${MOTIFHOME}/include
#MOTIF_LIB_DIR=/usr/dt/lib
#XINCLUDES=${MOTIFINCLUDES} -I/usr/openwin/include -I/usr/openwin/include/X11
#XLIBS=-L/usr/dt/lib -R/usr/dt/lib -L/usr/openwin/lib -R/usr/openwin/lib
#XSYSLIBS=-L/usr/openwin/lib -lXt -lX11 -lce -ltt -lnsl -lsocket -lgen
#CCC=hcc -KV7
#GLLIB=0
#MOTIFLIB=-L/usr/dt/lib @UWEXTRALIBS@ -lXm -lXext -lXmu
##: end

##: system Silicon Graphics (new 32 bit)
#MOTIFHOME=/usr
#MOTIFINCLUDES=-I${MOTIFHOME}/include
#MOTIF_LIB_DIR=${MOTIFHOME}/lib${SYSDIR}
#XINCLUDES=${MOTIFINCLUDES} -I/usr/include/X11
#XLIBS=0
#XSYSLIBS=-L${X11_LIB_DIR} -lXt -lX11 -lXext
#CCC=CC
#GLLIB=0
#MOTIFLIB=-L${MOTIF_LIB_DIR} -lXm
#n32CFLAGS=-n32
#n32CCFLAGS=-n32
#n32LDFLAGS=-n32
#n32ABIDIR=/n32
#n32SYSDIR=32
#ABICFLAGS=${n32CFLAGS}
#ABICCFLAGS=${n32CCFLAGS}
#ABILDFLAGS=${n32LDFLAGS}
#SYSDIR=32
#ABIDIR=/n32
##: end

##: system Silicon Graphics (new 64 bit)
#MOTIFHOME=/usr
#MOTIFINCLUDES=-I${MOTIFHOME}/include
#MOTIF_LIB_DIR=${MOTIFHOME}/lib${SYSDIR}
#XINCLUDES=${MOTIFINCLUDES} -I/usr/include/X11
#XLIBS=0
#XSYSLIBS=-L${X11_LIB_DIR} -lXt -lX11 -lXext
#CCC=CC
#GLLIB=0
#MOTIFLIB=-L${MOTIF_LIB_DIR} -lXm
#n64CFLAGS=-64
#n64CCFLAGS=-64
#n64LDFLAGS=-64
#n64ABIDIR=/n64
#n64SYSDIR=64
#ABICFLAGS=${n64CFLAGS}
#ABICCFLAGS=${n64CCFLAGS}
#ABILDFLAGS=${n64LDFLAGS}
#SYSDIR=64
#ABIDIR=/n64
##: end

##: system Silicon Graphics (old 32 bit)
#MOTIFHOME=/usr
#MOTIFINCLUDES=-I${MOTIFHOME}/include
#MOTIF_LIB_DIR=${MOTIFHOME}/lib${SYSDIR}
#XINCLUDES=${MOTIFINCLUDES} -I/usr/include/X11
#XLIBS=0
#XSYSLIBS=-L${X11_LIB_DIR} -lXt -lX11 -lXext
#CCC=CC
#GLLIB=0
#MOTIFLIB=-L${MOTIF_LIB_DIR} -lXm
#o32CFLAGS=-o32
#o32CCFLAGS=-o32
#o32LDFLAGS=-o32
#o32ABIDIR=/o32
#o32SYSDIR=
#ABICFLAGS=${o32CFLAGS}
#ABICCFLAGS=${o32CCFLAGS}
#ABILDFLAGS=${o32LDFLAGS}
#SYSDIR=
#ABIDIR=/o32
##: end

##: system Silicon Graphics (Irix 6.5 Defaults)
#MOTIFHOME=/usr
#MOTIFINCLUDES=-I${MOTIFHOME}/include
#MOTIF_LIB_DIR=${MOTIFHOME}/lib${SYSDIR}
#XINCLUDES=${MOTIFINCLUDES} -I/usr/include/X11
#XLIBS=0
#XSYSLIBS=-L${X11_LIB_DIR} -lXt -lX11 -lXext
#CCC=CC
#GLLIB=0
#MOTIFLIB=-L${MOTIF_LIB_DIR} -lXm
#dfltCFLAGS=-n32
#dfltCCFLAGS=-n32
#dfltLDFLAGS=-n32
#dfltABIDIR=/n32
#dfltSYSDIR=32
#ABICFLAGS=${dfltCFLAGS}
#ABICCFLAGS=${dfltCCFLAGS}
#ABILDFLAGS=${dfltLDFLAGS}
#SYSDIR=32
#ABIDIR=/n32
##: end

##: system Silicon Graphics (Pre 6.5 Defaults)
#MOTIFHOME=/usr
#MOTIFINCLUDES=-I${MOTIFHOME}/include
#MOTIF_LIB_DIR=${MOTIFHOME}/lib${SYSDIR}
#XINCLUDES=${MOTIFINCLUDES} -I/usr/include/X11
#XLIBS=0
#XSYSLIBS=-L${X11_LIB_DIR} -lXt -lX11 -lXext
#CCC=CC
#GLLIB=0
#MOTIFLIB=-L${MOTIF_LIB_DIR} -lXm
#tradCFLAGS=-o32
#tradCCFLAGS=-o32
#tradLDFLAGS=-o32
#tradABIDIR=/o32
#tradSYSDIR=
#ABICFLAGS=${tradCFLAGS}
#ABICCFLAGS=${tradCCFLAGS}
#ABILDFLAGS=${tradLDFLAGS}
#SYSDIR=
#ABIDIR=/o32
##: end

##: system Silicon Graphics 32/64 Multi-target C/C++
#MOTIFHOME=/usr
#MOTIFINCLUDES=-I${MOTIFHOME}/include
#MOTIF_LIB_DIR=${MOTIFHOME}/lib${SYSDIR}
#XINCLUDES=${MOTIFINCLUDES} -I/usr/include/X11
#XLIBS=0
#XSYSLIBS=-L${X11_LIB_DIR} -lXt -lX11 -lXext
#CCC=CC
#GLLIB=0
#MOTIFLIB=-L${MOTIF_LIB_DIR} -lXm
## Extra ABI targets for sg_irix_abi_multiabi
#o32CFLAGS=-o32
#o32CCFLAGS=-o32
#o32LDFLAGS=-o32
#o32ABIDIR=/o32
#o32SYSDIR=
#
#all-o32::
#	make -f Makefile TARGET=generic ABICFLAGS="${o32CFLAGS}" ABICCFLAGS="${o32CCFLAGS}" ABILDFLAGS="${o32LDFLAGS}" ABIDIR="/${o32ABIDIR}" SYSDIR="${o32SYSDIR}" all
#
#server-o32::
#	make -f Makefile TARGET=generic ABICFLAGS="${o32CFLAGS}" ABICCFLAGS="${o32CCFLAGS}" ABILDFLAGS="${o32LDFLAGS}" ABIDIR="/${o32ABIDIR}" SYSDIR="${o32SYSDIR}" server
#
#n32CFLAGS=-n32
#n32CCFLAGS=-n32
#n32LDFLAGS=-n32
#n32ABIDIR=/n32
#n32SYSDIR=32
#
#all-n32::
#	make -f Makefile TARGET=generic ABICFLAGS="${n32CFLAGS}" ABICCFLAGS="${n32CCFLAGS}" ABILDFLAGS="${n32LDFLAGS}" ABIDIR="/${n32ABIDIR}" SYSDIR="${n32SYSDIR}" all
#
#server-n32::
#	make -f Makefile TARGET=generic ABICFLAGS="${n32CFLAGS}" ABICCFLAGS="${n32CCFLAGS}" ABILDFLAGS="${n32LDFLAGS}" ABIDIR="/${n32ABIDIR}" SYSDIR="${n32SYSDIR}" server
#
#n64CFLAGS=-64
#n64CCFLAGS=-64
#n64LDFLAGS=-64
#n64ABIDIR=/n64
#n64SYSDIR=64
#
#all-n64::
#	make -f Makefile TARGET=generic ABICFLAGS="${n64CFLAGS}" ABICCFLAGS="${n64CCFLAGS}" ABILDFLAGS="${n64LDFLAGS}" ABIDIR="/${n64ABIDIR}" SYSDIR="${n64SYSDIR}" all
#
#server-n64::
#	make -f Makefile TARGET=generic ABICFLAGS="${n64CFLAGS}" ABICCFLAGS="${n64CCFLAGS}" ABILDFLAGS="${n64LDFLAGS}" ABIDIR="/${n64ABIDIR}" SYSDIR="${n64SYSDIR}" server
#
##: end

##: system SCO OpenServer 5
#MOTIFHOME=
#MOTIFINCLUDES=
#MOTIF_LIB_DIR=/usr/lib
#XINCLUDES=${MOTIFINCLUDES} -I/usr/include/X11
#XLIBS=
#XSYSLIBS=-Bdynamic -L/usr/lib -lXt -lX11 -lsocket -lintl -lm
#CCC=CC
#GLLIB=0
#MOTIFLIB=-Bdynamic -lXm -lXext -lXmu
##: end

##: system QNX
#MOTIFHOME=
#MOTIFINCLUDES=
#MOTIF_LIB_DIR=/usr/lib/X11
#XINCLUDES=${MOTIFINCLUDES} 	-I/usr/include/X11
#XLIBS=
#XSYSLIBS=-N 128k -L/usr/lib/X11 -lXt_s -lX11_s -lXqnx_s -lXext -lsocket
#CCC=CC
#GLLIB=0
#MOTIFLIB=-L/usr/lib/X11 -lXm -lXmu
##: end

##: system Lynx Real-Time OS (PPC)
#MOTIFHOME=
#MOTIFINCLUDES=
#MOTIF_LIB_DIR=/usr/lib
#XINCLUDES=${MOTIFINCLUDES} -I/usr/include/X11
#XLIBS=
#XSYSLIBS=-lXt -lX11 -lXext -lSM -lICE -lrpc -lnetinet
#CCC=g++
#GLLIB=0
#MOTIFLIB=-lXm -lXpm
##: end

##: system Linux (x86)
#MOTIFHOME=/usr/X11R6
#MOTIFINCLUDES=-I/usr/X11R6/include
#MOTIF_LIB_DIR=/usr/X11R6/lib
#XINCLUDES=${MOTIFINCLUDES} -I/usr/X11R6/include/X11
#XLIBS=
#XSYSLIBS=-L$(X11_LIB_DIR) -lXt -lX11 -lXext -lXp
#CCC=g++
#GLLIB=0
#MOTIFLIB=-L/usr/X11R6/lib -lXm -lXext -lXmu
##: end

##: system Concurrent Night Hawk (PowerUX3.1)
#MOTIFHOME=
#MOTIFINCLUDES=
#MOTIF_LIB_DIR=/usr/lib
#XINCLUDES=${MOTIFINCLUDES} -I/usr/include/X11
#XLIBS=
#XSYSLIBS=-L/usr/lib -Bdynamic -lXt -lX11 -lnsl -lsocket -lgen
#CCC=c++
#GLLIB=0
#MOTIFLIB=-L/usr/lib -lXm -Bdynamic -lXext -lXmu
##: end


XPMDIR = ${VISUROOT}/src/xpm/lib
LDFLAGS = ${XLIBS} -L${XPMDIR}

CFLAGS=-I. ${XINCLUDES} -I${XPMDIR} -O2
CPPFLAGS=-I$(VISUROOT)/src/xdclass/h
CPPXSYSLIBS=$(VISUROOT)/src/xdclass/lib/libxdclass.a

XD_C_PROGRAMS=\
		OGLapp

XD_C_PROGRAM_OBJECTS=\
		OGLapp.o

XD_C_PROGRAM_SOURCES=\
		OGLapp.c

XD_C_STUB_OBJECTS=\
		oplanes.o

XD_C_STUB_SOURCES=\
		oplanes.c

XD_ALL_C_SOURCES=$(XD_C_PROGRAM_SOURCES) $(XD_C_SOURCES) $(XD_C_STUB_SOURCES) $(XD_C_FOR_UIL_PROGRAM_SOURCES) $(XD_C_FOR_UIL_SOURCES)

XD_ALL_CC_SOURCES=$(XD_CC_PROGRAM_SOURCES) $(XD_CC_SOURCES) $(XD_CC_STUB_SOURCES)

all-generic: CHECKENV $(XD_C_PROGRAMS) $(XD_CC_PROGRAMS) $(XD_C_FOR_UIL_PROGRAMS) $(XD_UIL_OBJECTS)

depend:
	makedepend -- $(CFLAGS) $(CPPFLAGS) -- $(XD_ALL_C_SOURCES)
	makedepend -a -- $(CCFLAGS) $(CPPFLAGS) -- $(XD_ALL_CC_SOURCES)

clean:
	rm -f $(XD_C_PROGRAMS) $(XD_C_PROGRAM_OBJECTS) $(XD_C_OBJECTS)
	rm -f $(XD_CC_PROGRAMS) $(XD_CC_PROGRAM_OBJECTS) $(XD_CC_OBJECTS)
	rm -f $(XD_C_STUB_OBJECTS)
	rm -f $(XD_CC_STUB_OBJECTS)
	rm -f $(XD_C_FOR_UIL_PROGRAMS) $(XD_C_FOR_UIL_PROGRAM_OBJECTS) $(XD_C_FOR_UIL_OBJECTS)
	rm -f $(XD_UIL_OBJECTS)

OGLapp: OGLapp.o $(XD_C_OBJECTS) $(XD_C_STUB_OBJECTS)
	$(CC) $(CFLAGS) $(CPPFLAGS) $(LDFLAGS) -o OGLapp OGLapp.o $(XD_C_OBJECTS) $(XD_C_STUB_OBJECTS) $(MOTIFLIB) $(GLLIB) $(XSYSLIBS)

OGLapp.o: OGLapp.c
	$(CC) $(CFLAGS) $(CPPFLAGS) -c OGLapp.c

oplanes.o: oplanes.c
	$(CC) $(CFLAGS) $(CPPFLAGS) -c oplanes.c

CHECKENV:
	@test -n "$(VISUROOT)" || (echo You must set \$$VISUROOT in the Makefile or your shell environment; exit 1)

