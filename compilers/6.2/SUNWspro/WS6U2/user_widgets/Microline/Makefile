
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
# Set MLHOME to point to the root of your Microline distribution, here or in shell environment
#: system Solaris 32bit Workshop4 Compatible C++
#: default c
# No User Defined Widgets configured
ML_ROOT=$(MLHOME)
ML_INCLUDE_PATH=-I$(ML_ROOT)/include
ML_LIBRARY_PATH=-L$(ML_ROOT)/lib
ML_CFLAGS=
ML_LIBRARIES=$(ML_LIBRARY_PATH) -lXmL
ML_EXTRA_LIBRARIES=
MOTIFHOME=/usr/dt
MOTIFINCLUDES=-I${MOTIFHOME}/include
MOTIF_LIB_DIR=${MOTIFHOME}/lib${SYSDIR} -R${MOTIFHOME}/lib${SYSDIR}
MOTIFLIB=${MOTIFHOME}/lib/libXm.so.3
CFLAGS=-O -D_NO_PROTO -DMOTIF12_HEADERS
LINKER=CC -compat=5 -library=Cstd,Crun -staticlib=Cstd,Crun -norunpath
TMPOBJ=,tmp
CC=cc
XINCLUDES=${MOTIFINCLUDES} -I/usr/openwin/include -I/usr/openwin/include/X11
X11_LIB_DIR=/usr/openwin/lib${SYSDIR} -R/usr/openwin/lib${SYSDIR}
XSYSLIBS=-L${X11_LIB_DIR} -lXmu -lXt -lX11 -lXext -lnsl -lsocket -lgen
UWXSYSLIBS=${XSYSLIBS} -lce -ltt -ldl -liostream
XDFLAGS=-R/usr/openwin/lib -R/usr/dt/lib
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
XD_CONFIG_SAVE   = XmL.xdc
XD_CONFIG_CODE   = XmL_code.c
XD_CONFIG_CONFIG = XmL_config.c
XD_CONFIG_STUBS  = XmL_stubs.c
XD_CONFIG_OBJS   = XmL_code.o XmL_config.o XmL_stubs.o

IFLAGS = -Ibuiltin_bitmaps -Ibitmaps -I${VISUROOT}/user_widgets/hdrs -I. $(ML_INCLUDE_PATH)
XDOBJ  = ${VISUROOT}/user_widgets/obj/visu.o ${VISUROOT}/user_widgets/obj/libXpm.a

.c.o:
	rm -f $@
	${CC} -c $(CFLAGS) $(ML_CFLAGS) $(IFLAGS) ${XINCLUDES} $*.c

all-generic: visu.bin

visu.bin:	CHECK_MICROLINE_ENVIRONMENT $(XDOBJ) $(XD_CONFIG_OBJS)
	${LINKER} -o $(TMPOBJ) $(CFLAGS) $(XDOBJ) $(XD_CONFIG_OBJS) ${XDFLAGS} ${MOTIFLIB} ${ML_LIBRARIES} ${UWXSYSLIBS} $(ML_EXTRA_LIBRARIES) -lm -lc
	mv $(TMPOBJ) $@

CHECK_MICROLINE_ENVIRONMENT:
	@test -n "$(MLHOME)" || (echo You might need to set \$$MLHOME in the Makefile or your shell environment)

$(XD_CONFIG_CONFIG): $(XD_CONFIG_SAVE)
	@echo "The Microline Config file was not found or is out-of-date. (Re-)Generate using visu_config."

$(XD_CONFIG_CODE) : $(XD_CONFIG_SAVE)
	@echo "The Microline Code file was not found or is out-of-date. (Re-)Generate using visu_config."

$(XD_CONFIG_STUBS): $(XD_CONFIG_SAVE)
	@echo "The Microline Stubs file was not found or is out-of-date. (Re-)Generate using visu_config."

clean:
	-rm -f visu.bin $(XD_CONFIG_OBJS) $(TMPOBJ)


