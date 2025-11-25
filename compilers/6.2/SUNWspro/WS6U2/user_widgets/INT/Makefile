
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
# Set INTDIR (to /usr/XintR2.2 ?) here or in your shell environment
#: system Solaris 32bit Workshop4 Compatible C++
#: default c
# No User Defined Widgets configured
GLHOME=0
GL_INCLUDE_PATH=-I$(GL_ROOT)/include
GL_LIBRARY_PATH=-L$(GL_ROOT)/lib
GL_CFLAGS=
GL_LIBRARIES=-L/usr/lib/GLS $(GL_LIBRARY_PATH) -lGLU -lGL
GL_EXTRA_LIBRARIES=
INT_ROOT=$(INTDIR)
INT_INCLUDE_PATH=-I$(INT_ROOT)/
INT_LIBRARY_PATH=-L$(INT_ROOT)/lib
INT_CFLAGS=
INT_LIBRARIES=$(INT_LIBRARY_PATH) -lINT -lINTCGM -lINTC
INT_EXTRA_LIBRARIES=
LINKER=CC -compat=5 -library=Cstd,Crun -staticlib=Cstd,Crun -norunpath
TMPOBJ=,tmp
CC=cc
CFLAGS=-O -D_NO_PROTO -DMOTIF12_HEADERS
XDFLAGS=-R/usr/openwin/lib -R/usr/dt/lib
MOTIFHOME=/usr/dt
MOTIFINCLUDES=-I${MOTIFHOME}/include
MOTIF_LIB_DIR=${MOTIFHOME}/lib${SYSDIR} -R${MOTIFHOME}/lib${SYSDIR}
MOTIFLIB=${MOTIFHOME}/lib/libXm.so.3
XINCLUDES=${MOTIFINCLUDES} -I/usr/openwin/include -I/usr/openwin/include/X11
X11_LIB_DIR=/usr/openwin/lib${SYSDIR} -R/usr/openwin/lib${SYSDIR}
XSYSLIBS=-L${X11_LIB_DIR} -lXmu -lXt -lX11 -lXext -lnsl -lsocket -lgen
UWXSYSLIBS=${XSYSLIBS} -lce -ltt -ldl -liostream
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
COMBINED_INCLUDE_PATH    = $(INT_INCLUDE_PATH) $(GL_INCLUDE_PATH)
COMBINED_LIBRARY_PATH    = $(INT_LIBRARY_PATH) $(GL_LIBRARY_PATH)
COMBINED_CFLAGS          = $(INT_CFLAGS) $(GL_CFLAGS)
COMBINED_LIBRARIES       = $(INT_LIBRARIES) $(GL_LIBRARIES)
COMBINED_EXTRA_LIBRARIES = $(INT_EXTRA_LIBRARIES) $(GL_EXTRA_LIBRARIES)
XD_CONFIG_SAVE       = INT3.4.xdc
XD_CONFIG_CODE       = INT_code.c
XD_CONFIG_CONFIG     = INT_config.c
XD_CONFIG_STUBS      = INT_stubs.c
XD_CONFIG_PATCH      = INT_patch.c
XD_CONFIG_OBJS       = INT_code.o INT_config.o INT_stubs.o INT_patch.o

IFLAGS = -Ibuiltin_bitmaps -Ibitmaps -I${VISUROOT}/user_widgets/hdrs -I. $(COMBINED_INCLUDE_PATH)
XDOBJ  = ${VISUROOT}/user_widgets/obj/visu.o ${VISUROOT}/user_widgets/obj/libXpm.a

.c.o:
	rm -f $@
	${CC} -c $(CFLAGS) $(COMBINED_CFLAGS) $(IFLAGS) ${XINCLUDES} $*.c

all-generic: CHECK_INT_ENVIRONMENT visu.bin

visu.bin:	$(XDOBJ) $(XD_CONFIG_OBJS)
	${LINKER} -o $(TMPOBJ) $(CFLAGS) $(XDOBJ) $(XD_CONFIG_OBJS) ${XDFLAGS} $(COMBINED_LIBRARIES) ${MOTIFLIB} ${UWXSYSLIBS} $(COMBINED_EXTRA_LIBRARIES) -lm -lc
	mv $(TMPOBJ) $@

CHECK_INT_ENVIRONMENT:
	@test -n "$(INTDIR)" || (echo You must set \$$INTDIR in the Makefile or your shell environment; exit 1)

$(XD_CONFIG_CONFIG): $(XD_CONFIG_SAVE)
	@echo "The INT Config file was not found or is out-of-date. (Re-)Generate using visu_config."

$(XD_CONFIG_CODE) : $(XD_CONFIG_SAVE)
	@echo "The INT Code file was not found or is out-of-date. (Re-)Generate using visu_config."

$(XD_CONFIG_STUBS): $(XD_CONFIG_SAVE)
	@echo "The INT Stubs file was not found or is out-of-date. (Re-)Generate using visu_config."

clean:
	-rm -f visu.bin $(XD_CONFIG_OBJS) $(TMPOBJ)


