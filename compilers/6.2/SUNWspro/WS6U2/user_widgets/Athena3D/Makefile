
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
# We assume Athena3D is installed in the usual X locations
# Modify the following if this is not the case
#: system Solaris 32bit Workshop4 Compatible C++
#: default c
# No User Defined Widgets configured
ATHENA3D_ROOT=$(ATHENA3DHOME)
ATHENA3D_INCLUDE_PATH=-I$(ATHENA3D_ROOT)/include
ATHENA3D_LIBRARY_PATH=-L/usr/lib -L$(ATHENA3D_ROOT)/lib
ATHENA3D_CFLAGS=
ATHENA3D_LIBRARIES=$(ATHENA3D_LIBRARY_PATH) -lXaw3d
ATHENA3D_EXTRA_LIBRARIES=-lXmu -lXext
MOTIFHOME=/usr/dt
MOTIFINCLUDES=-I${MOTIFHOME}/include
MOTIF_LIB_DIR=${MOTIFHOME}/lib${SYSDIR} -R${MOTIFHOME}/lib${SYSDIR}
XINCLUDES=${MOTIFINCLUDES} -I/usr/openwin/include -I/usr/openwin/include/X11
X11_LIB_DIR=/usr/openwin/lib${SYSDIR} -R/usr/openwin/lib${SYSDIR}
XSYSLIBS=-L${X11_LIB_DIR} -lXmu -lXt -lX11 -lXext -lnsl -lsocket -lgen
UWXSYSLIBS=${XSYSLIBS} -lce -ltt -ldl -liostream
MOTIFLIB=${MOTIFHOME}/lib/libXm.so.3
CFLAGS=-O -D_NO_PROTO -DMOTIF12_HEADERS
LINKER=CC -compat=5 -library=Cstd,Crun -staticlib=Cstd,Crun -norunpath
TMPOBJ=,tmp
CC=cc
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


# The Athena 3D Widget Set
XD_CONFIG_SAVE   = Athena3D.xdc
XD_CONFIG_CODE   = Athena3D_code.c
XD_CONFIG_CONFIG = Athena3D_config.c
XD_CONFIG_STUBS  = Athena3D_stubs.c
XD_CONFIG_OBJS   = Athena3D_code.o Athena3D_config.o Athena3D_stubs.o

IFLAGS = -Ibitmaps -Ibuiltin_bitmaps -I$(VISUROOT)/user_widgets/hdrs -I. $(ATHENA3D_INCLUDE_PATH)
XDOBJ  = $(VISUROOT)/user_widgets/obj/visu.o $(VISUROOT)/user_widgets/obj/libXpm.a

.c.o:
	rm -f $@
	${CC} -c $(CFLAGS) $(ATHENA3D_CFLAGS) $(IFLAGS) $(XINCLUDES) $*.c

all-generic: visu.bin

visu.bin:	$(XDOBJ) $(XD_CONFIG_OBJS)
	${LINKER} -o $(TMPOBJ) $(CFLAGS) $(XDOBJ) $(XD_CONFIG_OBJS) $(XDFLAGS) $(MOTIFLIB) $(ATHENA3D_LIBRARIES) $(UWXSYSLIBS) $(ATHENA3D_EXTRA_LIBRARIES) -lm -lc
	mv $(TMPOBJ) $@

$(XD_CONFIG_CODE): $(XD_CONFIG_SAVE)
	@echo "Athena3D code bridge file not found or out-of-date. (Re-)Generate using visu_config."

$(XD_CONFIG_CONFIG).c: $(XD_CONFIG_SAVE)
	@echo "Athena3D config bridge file not found or out-of-date. (Re-)Generate using visu_config."

$(XD_CONFIG_STUBS).c: $(XD_CONFIG_SAVE)
	@echo "Athena3D stubs bridge file not found or out-of-date. (Re-)Generate using visu_config."

clean:
	-rm -f visu.bin $(XD_CONFIG_OBJS) $(TMPOBJ)


