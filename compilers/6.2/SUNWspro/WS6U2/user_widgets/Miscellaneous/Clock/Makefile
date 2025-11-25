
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
# We assume the Quinton Clock is installed in the usual X locations
# Modify the following if this is not the case
# If you have the BlueStone 150 distribution, set BLUE_HOME appropriately
# Otherwise, configure CLOCK_HOME to the root of your Clock distribution
BLUE_ROOT=$(BLUE_HOME)
CLOCK_HOME=$(BLUE_ROOT)/prod/pub/fromNet/Clock
# The Clock in some versions has Obsolewte XmDrawShadow code
# This is rectified through Clock_patch.c, which should be compiled -DOBSOLETE_XMDRAWSHADOW
# Modify CLOCK_INTEGRATION_CFLAGS to suit
CLOCK_INTEGRATION_CFLAGS=-DOBSOLETE_XMDRAWSHADOW
#: system Solaris 32bit Workshop4 Compatible C++
#: default c
# No User Defined Widgets configured
CLOCK_ROOT=$(CLOCK_HOME)
CLOCK_INCLUDE_PATH=-I$(CLOCK_ROOT)/
CLOCK_LIBRARY_PATH=-L$(CLOCK_ROOT)/Clock
CLOCK_CFLAGS=
CLOCK_LIBRARIES=$(CLOCK_LIBRARY_PATH) -lClock
CLOCK_EXTRA_LIBRARIES=-lXmu -lXext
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
XD_CONFIG_SAVE      = Clock.xdc
XD_CONFIG_CODE      = Clock_code.c
XD_CONFIG_CONFIG    = Clock_config.c
XD_CONFIG_STUBS     = Clock_stubs.c
XD_CONFIG_PATCH     = Clock_patch.c
XD_CONFIG_OBJS      = Clock_code.o Clock_config.o Clock_stubs.o
XD_CONFIG_PATCH_OBJ = Clock_patch.o

IFLAGS = -Ibuiltin_bitmaps -Ibitmaps -I${VISUROOT}/user_widgets/hdrs -I. $(CLOCK_INCLUDE_PATH)
XDOBJ  = ${VISUROOT}/user_widgets/obj/visu.o ${VISUROOT}/user_widgets/obj/libXpm.a

.c.o:
	rm -f $@
	${CC} -c $(CFLAGS) $(CLOCK_INTEGRATION_CFLAGS) $(CLOCK_CFLAGS) $(IFLAGS) ${XINCLUDES} $*.c

all-generic: visu.bin

visu.bin:	$(XDOBJ) $(XD_CONFIG_OBJS) $(XD_CONFIG_PATCH_OBJ)
	${LINKER} -o $(TMPOBJ) $(CFLAGS) $(XDOBJ) $(XD_CONFIG_OBJS) ${XDFLAGS} ${MOTIFLIB} ${CLOCK_LIBRARIES} $(XD_CONFIG_PATCH_OBJ) ${UWXSYSLIBS} $(CLOCK_EXTRA_LIBRARIES) -lm -lc
	mv $(TMPOBJ) $@

$(XD_CONFIG_CONFIG): $(XD_CONFIG_SAVE)
	@echo "The Clock Config file was not found or is out-of-date. (Re-)Generate using visu_config."

$(XD_CONFIG_CODE) : $(XD_CONFIG_SAVE)
	@echo "The Clock Code file was not found or is out-of-date. (Re-)Generate using visu_config."

$(XD_CONFIG_STUBS): $(XD_CONFIG_SAVE)
	@echo "The Clock Stubs file was not found or is out-of-date. (Re-)Generate using visu_config."

clean:
	-rm -f visu.bin $(XD_CONFIG_OBJS) $(TMPOBJ) $(XD_CONFIG_PATCH_OBJ)


