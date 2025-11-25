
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
# We assume Spinbox/Xmp is installed relative to $(SPINBOX_HOME)
# Modify the following if this is not the case
#: system Solaris 32bit Workshop4 Compatible C++
#: default c
# No User Defined Widgets configured
SPINBOX_ROOT=$(SPINBOX_HOME)
SPINBOX_INCLUDE_PATH=-I$(SPINBOX_ROOT)/src
SPINBOX_LIBRARY_PATH=-L$(SPINBOX_ROOT)/src/.libs
SPINBOX_CFLAGS=
SPINBOX_LIBRARIES=$(SPINBOX_LIBRARY_PATH) -lSpinbox
SPINBOX_EXTRA_LIBRARIES=
XMP_ROOT=$(SPINBOX_HOME)
XMP_INCLUDE_PATH=-I$(XMP_ROOT)/omm
XMP_LIBRARY_PATH=-L$(XMP_ROOT)/omm/.libs
XMP_CFLAGS=
XMP_LIBRARIES=$(XMP_LIBRARY_PATH) -lOMM
XMP_EXTRA_LIBRARIES=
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
XD_CONFIG_SAVE   = Spinbox.xdc
XD_CONFIG_CODE   = Spinbox_code.c
XD_CONFIG_CONFIG = Spinbox_config.c
XD_CONFIG_STUBS  = Spinbox_stubs.c
XD_CONFIG_OBJS   = Spinbox_code.o Spinbox_config.o Spinbox_stubs.o
COMBINED_INCLUDE_PATH    = $(SPINBOX_INCLUDE_PATH) $(XMP_INCLUDE_PATH)
COMBINED_LIBRARY_PATH    = $(SPINBOX_LIBRARY_PATH) $(XMP_LIBRARY_PATH)
COMBINED_CFLAGS          = $(SPINBOX_CFLAGS) $(XMP_CFLAGS)
COMBINED_LIBRARIES       = $(SPINBOX_LIBRARIES) $(XMP_LIBRARIES)
COMBINED_EXTRA_LIBRARIES = $(SPINBOX_EXTRA_LIBRARIES) $(XMP_EXTRA_LIBRARIES)

IFLAGS = -Ibuiltin_bitmaps -Ibitmaps -I${VISUROOT}/user_widgets/hdrs -I. $(COMBINED_INCLUDE_PATH)
XDOBJ  = ${VISUROOT}/user_widgets/obj/visu.o ${VISUROOT}/user_widgets/obj/libXpm.a

.c.o:
	rm -f $@
	${CC} -c $(CFLAGS) $(COMBINED_CFLAGS) $(IFLAGS) ${XINCLUDES} $*.c

all-generic: visu.bin

visu.bin:	$(XDOBJ) $(XD_CONFIG_OBJS)
	${LINKER} -o $(TMPOBJ) $(CFLAGS) $(XDOBJ) $(XD_CONFIG_OBJS) ${XDFLAGS} ${MOTIFLIB} ${COMBINED_LIBRARIES} ${UWXSYSLIBS} $(COMBINED_EXTRA_LIBRARIES) -lm -lc
	mv $(TMPOBJ) $@

$(XD_CONFIG_CONFIG): $(XD_CONFIG_SAVE)
	@echo "The Spinbox Config file was not found or is out-of-date. (Re-)Generate using visu_config."

$(XD_CONFIG_CODE) : $(XD_CONFIG_SAVE)
	@echo "The Spinbox Code file was not found or is out-of-date. (Re-)Generate using visu_config."

$(XD_CONFIG_STUBS): $(XD_CONFIG_SAVE)
	@echo "The Spinbox Stubs file was not found or is out-of-date. (Re-)Generate using visu_config."

clean:
	-rm -f visu.bin $(XD_CONFIG_OBJS) $(TMPOBJ)


