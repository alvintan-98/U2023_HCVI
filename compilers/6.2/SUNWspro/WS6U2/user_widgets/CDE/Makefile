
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

# The following may be overridden by an equivalent environment variable
# pointing to the root of the WorkShop Visual tree if this Makefile is used
# outside of the WorkShop Visual tree.
VISUROOT=../..
# Set CDEDIR (to /usr/dt ?) here or in your shell environment
#: system Solaris 32bit Workshop4 Compatible C++
#: default c
# No User Defined Widgets configured
CDE_ROOT=$(CDEDIR)
CDE_INCLUDE_PATH=-I$(CDE_ROOT)/include
CDE_LIBRARY_PATH=-L$(CDE_ROOT)/lib -L$(CDE_ROOT)/shlib
CDE_CFLAGS=
CDE_LIBRARIES=$(CDE_LIBRARY_PATH) -lDtWidget -lDtHelp
CDE_EXTRA_LIBRARIES=
LINKER=CC -compat=5 -library=Cstd,Crun -staticlib=Cstd,Crun -norunpath
TMPOBJ=,tmp
CC=cc
CFLAGS=-O -D_NO_PROTO -DMOTIF12_HEADERS
XDFLAGS=-R/usr/openwin/lib -R/usr/dt/lib
MOTIFHOME=/usr/dt
MOTIFINCLUDES=-I${MOTIFHOME}/include
MOTIF_LIB_DIR=${MOTIFHOME}/lib${SYSDIR} -R${MOTIFHOME}/lib${SYSDIR}
XINCLUDES=${MOTIFINCLUDES} -I/usr/openwin/include -I/usr/openwin/include/X11
X11_LIB_DIR=/usr/openwin/lib${SYSDIR} -R/usr/openwin/lib${SYSDIR}
XSYSLIBS=-L${X11_LIB_DIR} -lXmu -lXt -lX11 -lXext -lnsl -lsocket -lgen
UWXSYSLIBS=${XSYSLIBS} -lce -ltt -ldl -liostream
MOTIFLIB=${MOTIFHOME}/lib/libXm.so.3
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


# The following should not require modifications
XD_CONFIG_SAVE   = CDE.xdc
XD_CONFIG_CODE   = CDE_code.c
XD_CONFIG_CONFIG = CDE_config.c
XD_CONFIG_STUBS  = CDE_stubs.c
XD_CONFIG_OBJS   = CDE_code.o CDE_config.o CDE_stubs.o

IFLAGS = -Ibuiltin_bitmaps -Ibitmaps -I${VISUROOT}/user_widgets/hdrs -I. $(CDE_INCLUDE_PATH)
XDOBJ  = ${VISUROOT}/user_widgets/obj/visu.o ${VISUROOT}/user_widgets/obj/libXpm.a

.c.o:
	rm -f $@
	${CC} -c $(CFLAGS) $(CDE_CFLAGS) $(IFLAGS) ${XINCLUDES} $*.c

all-generic: CHECK_CDE_ENVIRONMENT visu.bin

visu.bin:	$(XDOBJ) $(XD_CONFIG_OBJS)
	${LINKER} -o $(TMPOBJ) $(CFLAGS) $(XDOBJ) $(XD_CONFIG_OBJS) ${XDFLAGS} $(CDE_LIBRARIES) ${MOTIFLIB} ${UWXSYSLIBS} $(CDE_EXTRA_LIBRARIES) -lm -lc
	mv $(TMPOBJ) $@

CHECK_CDE_ENVIRONMENT:
	@test -n "$(CDEDIR)" || (echo You must set \$$CDEDIR in the Makefile or your shell environment; exit 1)

$(XD_CONFIG_CONFIG): $(XD_CONFIG_SAVE)
	@echo "The CDE Config file was not found or is out-of-date. (Re-)Generate using visu_config."

$(XD_CONFIG_CODE) : $(XD_CONFIG_SAVE)
	@echo "The CDE Code file was not found or is out-of-date. (Re-)Generate using visu_config."

$(XD_CONFIG_STUBS): $(XD_CONFIG_SAVE)
	@echo "The CDE Stubs file was not found or is out-of-date. (Re-)Generate using visu_config."

clean:
	-rm -f visu.bin $(XD_CONFIG_OBJS) $(TMPOBJ)


