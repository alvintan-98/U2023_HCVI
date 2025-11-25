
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

# Build the IlogViews widget
#: system Solaris 32bit Workshop4 Compatible C++
#: default c
# No User Defined Widgets configured
ILOG_ROOT=$(ILVHOME)
ILOG_INCLUDE_PATH=-I$(ILOG_ROOT)/include -I$(VISUROOT)/user_widgets/IlogViews/include
ILOG_CFLAGS=
CFLAGS=-O -D_NO_PROTO -DMOTIF12_HEADERS
TMPOBJ=,tmp
MOTIFHOME=/usr/dt
MOTIFINCLUDES=-I${MOTIFHOME}/include
MOTIF_LIB_DIR=${MOTIFHOME}/lib${SYSDIR} -R${MOTIFHOME}/lib${SYSDIR}
XINCLUDES=${MOTIFINCLUDES} -I/usr/openwin/include -I/usr/openwin/include/X11
CCC=CC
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

ILOG_WIDGET_SOURCE   = IlogViews.c IlogViewsCplus.c scrollhook.c
ILOG_WIDGET_OBJECTS  = IlogViews.o IlogViewsCplus.o scrollhook.o
ILOG_LIBRARY_NAME    = libilvwidget.a
IFLAGS               = $(ILOG_INCLUDE_PATH) -I../include $(XINCLUDES)

all-generic: ILOG_CHECK_ENVIRONMENT $(ILOG_LIBRARY_NAME)

ILOG_CHECK_ENVIRONMENT:
	@test -n "$(ILVHOME)" || (echo You must set \$$ILVHOME in the Makefile or your shell environment; exit 1)

IlogViews.o: IlogViews.c
	$(CC) -c $(CFLAGS) $(ILOG_CFLAGS) $(IFLAGS) IlogViews.c

IlogViewsCplus.o: IlogViewsCplus.cc
	$(CCC) -c $(CCFLAGS) $(ILOG_CFLAGS) $(IFLAGS) IlogViewsCplus.cc

scrollhook.o: scrollhook.cc
	$(CCC) -c $(CCFLAGS) $(ILOG_CFLAGS) $(IFLAGS) scrollhook.cc

$(ILOG_LIBRARY_NAME): $(ILOG_WIDGET_OBJECTS)
	-rm -rf $(ILOG_LIBRARY_NAME)
	ar cr $(ILOG_LIBRARY_NAME) $(ILOG_WIDGET_OBJECTS)
	-rm -f $(ILOG_WIDGET_OBJECTS)

clean:
	-rm -f $(ILOG_LIBRARY_NAME) $(ILOG_WIDGET_OBJECTS)


