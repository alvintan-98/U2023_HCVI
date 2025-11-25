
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
#: system Solaris 32bit Workshop4 Compatible C++
#: default c
# No User Defined Widgets configured
GLG_ROOT=$(GLGHOME)
GLG_INCLUDE_PATH=-I$(GLG_ROOT)/include
GLG_LIBRARY_PATH=-L$(GLG_ROOT)/lib
GLG_CFLAGS=
GLG_LIBRARIES=$(GLG_LIBRARY_PATH) -lglg
GLG_EXTRA_LIBRARIES=-lm
CFLAGS=-O -D_NO_PROTO -DMOTIF12_HEADERS
LINKER=CC -compat=5 -library=Cstd,Crun -staticlib=Cstd,Crun -norunpath
TMPOBJ=,tmp
CC=cc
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
XD_CONFIG_SAVE   = Glg.xdc
XD_CONFIG_CODE   = Glg_code.c
XD_CONFIG_CONFIG = Glg_config.c
XD_CONFIG_STUBS  = Glg_stubs.c
XD_CONFIG_OBJS   = Glg_code.o Glg_config.o Glg_stubs.o

XDOBJ       = $(VISUROOT)/user_widgets/obj/visu.o $(VISUROOT)/user_widgets/obj/libXpm.a
IFLAGS      = -I. -Ibitmaps -Ibuiltin_bitmaps -I$(VISUROOT)/user_widgets/hdrs $(GLG_INCLUDE_PATH)

.c.o:
	rm -f $@
	${CC} -c $(CFLAGS) $(GLG_CFLAGS) $(IFLAGS) $(XINCLUDES) $*.c

all-generic: visu.bin

visu.bin:	$(XDOBJ) $(XD_CONFIG_OBJS)
	${LINKER} -o $(TMPOBJ) $(CFLAGS) $(XDOBJ) $(XD_CONFIG_OBJS) $(XDFLAGS) $(GLG_LIBRARIES) $(MOTIFLIB) $(UWXSYSLIBS) $(GLG_EXTRA_LIBRARIES) -lm -lc
	mv $(TMPOBJ) $@

$(XD_CONFIG_CONFIG): $(XD_CONFIG_SAVE)
	@echo "The GLG Config file was not found or is out-of-date. (Re-)Generate using visu_config."

$(XD_CONFIG_CODE) : $(XD_CONFIG_SAVE)
	@echo "The GLG Code file was not found or is out-of-date. (Re-)Generate using visu_config."

$(XD_CONFIG_STUBS): $(XD_CONFIG_SAVE)
	@echo "The GLG Stubs file was not found or is out-of-date. (Re-)Generate using visu_config."

clean:
	-rm -f visu.bin $(XD_CONFIG_OBJS) $(TMPOBJ)


