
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
VISUROOT=../../..
# We assume Outline is installed in the usual X locations
# Modify the following if this is not the case
#: system Solaris 32bit Workshop4 Compatible C++
#: default c
# No User Defined Widgets configured
OLINE_ROOT=$(OLINEHOME)
OLINE_INCLUDE_PATH=-I$(OLINE_ROOT)/
OLINE_LIBRARY_PATH=-L$(OLINE_ROOT)/
OLINE_CFLAGS=
OLINE_LIBRARIES=$(OLINE_LIBRARY_PATH) -lXoline -lXmu -lXext
OLINE_EXTRA_LIBRARIES=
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
XD_CONFIG_SAVE   = Outline.xdc
XD_CONFIG_CODE   = Outline_code.c
XD_CONFIG_CONFIG = Outline_config.c
XD_CONFIG_STUBS  = Outline_stubs.c
XD_CONFIG_OBJS   = Outline_code.o Outline_config.o Outline_stubs.o

IFLAGS = -Ibuiltin_bitmaps -Ibitmaps -I${VISUROOT}/user_widgets/hdrs -I. $(OLINE_INCLUDE_PATH)
XDOBJ  = ${VISUROOT}/user_widgets/obj/visu.o ${VISUROOT}/user_widgets/obj/libXpm.a

.c.o:
	rm -f $@
	${CC} -c $(CFLAGS) $(OLINE_CFLAGS) $(IFLAGS) ${XINCLUDES} $*.c

all-generic: visu.bin

visu.bin:	$(XDOBJ) $(XD_CONFIG_OBJS)
	${LINKER} -o $(TMPOBJ) $(CFLAGS) $(XDOBJ) $(XD_CONFIG_OBJS) ${XDFLAGS} ${MOTIFLIB} ${OLINE_LIBRARIES} ${UWXSYSLIBS} $(OLINE_EXTRA_LIBRARIES) -lm -lc
	mv $(TMPOBJ) $@

$(XD_CONFIG_CONFIG): $(XD_CONFIG_SAVE)
	@echo "The Outline Config file was not found or is out-of-date. (Re-)Generate using visu_config."

$(XD_CONFIG_CODE) : $(XD_CONFIG_SAVE)
	@echo "The Outline Code file was not found or is out-of-date. (Re-)Generate using visu_config."

$(XD_CONFIG_STUBS): $(XD_CONFIG_SAVE)
	@echo "The Outline Stubs file was not found or is out-of-date. (Re-)Generate using visu_config."

clean:
	-rm -f visu.bin $(XD_CONFIG_OBJS) $(TMPOBJ)


