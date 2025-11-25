# Makefile.in generated automatically by automake 1.4-p5 from Makefile.am

# Copyright (C) 1994, 1995-8, 1999, 2001 Free Software Foundation, Inc.
# This Makefile.in is free software; the Free Software Foundation
# gives unlimited permission to copy and/or distribute it,
# with or without modifications, as long as this notice is preserved.

# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY, to the extent permitted by law; without
# even the implied warranty of MERCHANTABILITY or FITNESS FOR A
# PARTICULAR PURPOSE.


SHELL = /bin/sh

srcdir = .
top_srcdir = ..

prefix = /vobs/testscape/Source/DdpTools/WaveViewer/gtkwave/linux
exec_prefix = /vobs/testscape/Source/DdpTools/WaveViewer/gtkwave/linux

bindir = ${exec_prefix}/bin
sbindir = ${exec_prefix}/sbin
libexecdir = ${exec_prefix}/libexec
datadir = ${prefix}/share
sysconfdir = ${prefix}/etc
sharedstatedir = ${prefix}/com
localstatedir = ${prefix}/var
libdir = ${exec_prefix}/lib
infodir = ${prefix}/info
mandir = ${prefix}/man
includedir = ${prefix}/include
oldincludedir = /usr/include

DESTDIR =

pkgdatadir = $(datadir)/gtkwave
pkglibdir = $(libdir)/gtkwave
pkgincludedir = $(includedir)/gtkwave

top_builddir = ..

ACLOCAL = aclocal-1.6
AUTOCONF = autoconf
AUTOMAKE = automake-1.6
AUTOHEADER = autoheader

INSTALL = /usr/bin/install -c
INSTALL_PROGRAM = ${INSTALL} $(AM_INSTALL_PROGRAM_FLAGS)
INSTALL_DATA = ${INSTALL} -m 644
INSTALL_SCRIPT = ${INSTALL}
transform = s,x,x,

NORMAL_INSTALL = :
PRE_INSTALL = :
POST_INSTALL = :
NORMAL_UNINSTALL = :
PRE_UNINSTALL = :
POST_UNINSTALL = :
host_alias = 
host_triplet = i686-pc-linux-gnu
AS = @AS@
CC = gcc
DLLTOOL = @DLLTOOL@
ECHO = echo
EXEEXT = 
GLIB_CFLAGS = -I/vobs/vendor/gnu/glib/linux/include/glib-1.2 -I/vobs/vendor/gnu/glib/linux/lib/glib/include
GLIB_CONFIG = /vobs/vendor/gnu/glib/linux/bin/glib-config
GLIB_LIBS = -L/vobs/vendor/gnu/glib/linux/lib -rdynamic -lgmodule -lglib -ldl
GTK_CFLAGS = -I/vobs/vendor/gnu/gtk+/linux/include/gtk-1.2 -I/usr/include/glib-1.2 -I/usr/lib/glib/include -I/usr/X11R6/include
GTK_CONFIG = /vobs/vendor/gnu/gtk+/linux/bin/gtk-config
GTK_LIBS = -L/vobs/vendor/gnu/gtk+/linux/lib -L/usr/X11R6/lib -lgtk -lgdk -L/usr/lib -rdynamic -lgmodule -lglib -ldl -lXext -lX11 -lm
LIBTOOL = $(SHELL) $(top_builddir)/libtool
LN_S = ln -s
MAKEINFO = makeinfo
OBJDUMP = @OBJDUMP@
OBJEXT = o
PACKAGE = gtkwave
RANLIB = ranlib
STRIP = strip
VERSION = 2.0.0pre1-20020705

SUBDIRS = helpers

INCLUDES = -I/vobs/vendor/gnu/gtk+/linux/include/gtk-1.2 -I/usr/include/glib-1.2 -I/usr/lib/glib/include -I/usr/X11R6/include -Wall

bin_PROGRAMS = gtkwave

lib_LTLIBRARIES = libgtkwavedrvlxt.la libgtkwavedrvout.la libgtkwavedrvvcd.la

EXTRA_DIST = .indent.pro

libgtkwavedrvlxt_la_SOURCES = lxt.c \
	lxt.h utils.h bsearch.h reader.h log.h alloc.h analyzer.h \
	currenttime.h debug.h tree.h rc.h fileio.h

libgtkwavedrvlxt_la_LDFLAGS = -module

libgtkwavedrvout_la_SOURCES = out.c \
	out.h utils.h bsearch.h reader.h log.h alloc.h analyzer.h \
	currenttime.h debug.h tree.h rc.h fileio.h

libgtkwavedrvout_la_LDFLAGS = -module

libgtkwavedrvvcd_la_SOURCES = vcd.c \
	vcd.h utils.h bsearch.h reader.h log.h alloc.h analyzer.h \
	currenttime.h debug.h tree.h rc.h fileio.h

libgtkwavedrvvcd_la_LDFLAGS = -module

gtkwave_LDADD = -L/vobs/vendor/gnu/gtk+/linux/lib -L/usr/X11R6/lib -lgtk -lgdk -L/usr/lib -rdynamic -lgmodule -lglib -ldl -lXext -lX11 -lm

gtkwave_SOURCES = \
	alloc.h \
	analyzer.c analyzer.h \
	bitvec.c \
	bsearch.c bsearch.h \
	color.c color.h \
	currenttime.c currenttime.h \
	debug.c debug.h \
	draw.c draw.h \
	fgetdynamic.c fgetdynamic.h \
	fileio.c fileio.h \
	fileselector.c \
	fonts.c fonts.h \
	gnu_regex.c gnu_regex.h \
	gui_cb.c gui_cb.h \
	gui_if.c gui_if.h \
	gui_support.c gui_support.h \
	help.c help.h \
	log.h \
	main.c main.h \
	print.c print.h \
	rc.c rc.h \
	reader.h \
	regex.c \
	rgb.c \
	showchange.c \
	signalwindow.c \
	simplereq.c \
	status.c \
	strace.c strace.h \
	timeentry.c \
	tree.c tree.h \
	utils.c utils.h \
	wavewindow.c

mkinstalldirs = $(SHELL) $(top_srcdir)/mkinstalldirs
CONFIG_HEADER = ../config.h
CONFIG_CLEAN_FILES = 
LTLIBRARIES =  $(lib_LTLIBRARIES)


DEFS = -DHAVE_CONFIG_H -I. -I$(srcdir) -I..
CPPFLAGS = 
LDFLAGS = 
LIBS = -lbz2 -lz 
libgtkwavedrvlxt_la_LIBADD = 
libgtkwavedrvlxt_la_OBJECTS =  lxt.lo
libgtkwavedrvout_la_LIBADD = 
libgtkwavedrvout_la_OBJECTS =  out.lo
libgtkwavedrvvcd_la_LIBADD = 
libgtkwavedrvvcd_la_OBJECTS =  vcd.lo
bin_PROGRAMS =  gtkwave$(EXEEXT)
PROGRAMS =  $(bin_PROGRAMS)

gtkwave_OBJECTS =  analyzer.$(OBJEXT) bitvec.$(OBJEXT) bsearch.$(OBJEXT) \
color.$(OBJEXT) currenttime.$(OBJEXT) debug.$(OBJEXT) draw.$(OBJEXT) \
fgetdynamic.$(OBJEXT) fileio.$(OBJEXT) fileselector.$(OBJEXT) \
fonts.$(OBJEXT) gnu_regex.$(OBJEXT) gui_cb.$(OBJEXT) gui_if.$(OBJEXT) \
gui_support.$(OBJEXT) help.$(OBJEXT) main.$(OBJEXT) print.$(OBJEXT) \
rc.$(OBJEXT) regex.$(OBJEXT) rgb.$(OBJEXT) showchange.$(OBJEXT) \
signalwindow.$(OBJEXT) simplereq.$(OBJEXT) status.$(OBJEXT) \
strace.$(OBJEXT) timeentry.$(OBJEXT) tree.$(OBJEXT) utils.$(OBJEXT) \
wavewindow.$(OBJEXT)
gtkwave_DEPENDENCIES = 
gtkwave_LDFLAGS = 
CFLAGS = -g -O2
COMPILE = $(CC) $(DEFS) $(INCLUDES) $(AM_CPPFLAGS) $(CPPFLAGS) $(AM_CFLAGS) $(CFLAGS)
LTCOMPILE = $(LIBTOOL) --mode=compile $(CC) $(DEFS) $(INCLUDES) $(AM_CPPFLAGS) $(CPPFLAGS) $(AM_CFLAGS) $(CFLAGS)
CCLD = $(CC)
LINK = $(LIBTOOL) --mode=link $(CCLD) $(AM_CFLAGS) $(CFLAGS) $(LDFLAGS) -o $@
DIST_COMMON =  Makefile.am Makefile.in


DISTFILES = $(DIST_COMMON) $(SOURCES) $(HEADERS) $(TEXINFOS) $(EXTRA_DIST)

TAR = gtar
GZIP_ENV = --best
SOURCES = $(libgtkwavedrvlxt_la_SOURCES) $(libgtkwavedrvout_la_SOURCES) $(libgtkwavedrvvcd_la_SOURCES) $(gtkwave_SOURCES)
OBJECTS = $(libgtkwavedrvlxt_la_OBJECTS) $(libgtkwavedrvout_la_OBJECTS) $(libgtkwavedrvvcd_la_OBJECTS) $(gtkwave_OBJECTS)

all: all-redirect
.SUFFIXES:
.SUFFIXES: .S .c .lo .o .obj .s
$(srcdir)/Makefile.in: Makefile.am $(top_srcdir)/configure.in $(ACLOCAL_M4) 
	cd $(top_srcdir) && $(AUTOMAKE) --gnu --include-deps src/Makefile

Makefile: $(srcdir)/Makefile.in  $(top_builddir)/config.status
	cd $(top_builddir) \
	  && CONFIG_FILES=$(subdir)/$@ CONFIG_HEADERS= $(SHELL) ./config.status


mostlyclean-libLTLIBRARIES:

clean-libLTLIBRARIES:
	-test -z "$(lib_LTLIBRARIES)" || rm -f $(lib_LTLIBRARIES)

distclean-libLTLIBRARIES:

maintainer-clean-libLTLIBRARIES:

install-libLTLIBRARIES: $(lib_LTLIBRARIES)
	@$(NORMAL_INSTALL)
	$(mkinstalldirs) $(DESTDIR)$(libdir)
	@list='$(lib_LTLIBRARIES)'; for p in $$list; do \
	  if test -f $$p; then \
	    echo "$(LIBTOOL)  --mode=install $(INSTALL) $$p $(DESTDIR)$(libdir)/$$p"; \
	    $(LIBTOOL)  --mode=install $(INSTALL) $$p $(DESTDIR)$(libdir)/$$p; \
	  else :; fi; \
	done

uninstall-libLTLIBRARIES:
	@$(NORMAL_UNINSTALL)
	list='$(lib_LTLIBRARIES)'; for p in $$list; do \
	  $(LIBTOOL)  --mode=uninstall rm -f $(DESTDIR)$(libdir)/$$p; \
	done

.c.o:
	$(COMPILE) -c $<

# FIXME: We should only use cygpath when building on Windows,
# and only if it is available.
.c.obj:
	$(COMPILE) -c `cygpath -w $<`

.s.o:
	$(COMPILE) -c $<

.S.o:
	$(COMPILE) -c $<

mostlyclean-compile:
	-rm -f *.o core *.core
	-rm -f *.$(OBJEXT)

clean-compile:

distclean-compile:
	-rm -f *.tab.c

maintainer-clean-compile:

.c.lo:
	$(LIBTOOL) --mode=compile $(COMPILE) -c $<

.s.lo:
	$(LIBTOOL) --mode=compile $(COMPILE) -c $<

.S.lo:
	$(LIBTOOL) --mode=compile $(COMPILE) -c $<

mostlyclean-libtool:
	-rm -f *.lo

clean-libtool:
	-rm -rf .libs _libs

distclean-libtool:

maintainer-clean-libtool:

libgtkwavedrvlxt.la: $(libgtkwavedrvlxt_la_OBJECTS) $(libgtkwavedrvlxt_la_DEPENDENCIES)
	$(LINK) -rpath $(libdir) $(libgtkwavedrvlxt_la_LDFLAGS) $(libgtkwavedrvlxt_la_OBJECTS) $(libgtkwavedrvlxt_la_LIBADD) $(LIBS)

libgtkwavedrvout.la: $(libgtkwavedrvout_la_OBJECTS) $(libgtkwavedrvout_la_DEPENDENCIES)
	$(LINK) -rpath $(libdir) $(libgtkwavedrvout_la_LDFLAGS) $(libgtkwavedrvout_la_OBJECTS) $(libgtkwavedrvout_la_LIBADD) $(LIBS)

libgtkwavedrvvcd.la: $(libgtkwavedrvvcd_la_OBJECTS) $(libgtkwavedrvvcd_la_DEPENDENCIES)
	$(LINK) -rpath $(libdir) $(libgtkwavedrvvcd_la_LDFLAGS) $(libgtkwavedrvvcd_la_OBJECTS) $(libgtkwavedrvvcd_la_LIBADD) $(LIBS)

mostlyclean-binPROGRAMS:

clean-binPROGRAMS:
	-test -z "$(bin_PROGRAMS)" || rm -f $(bin_PROGRAMS)

distclean-binPROGRAMS:

maintainer-clean-binPROGRAMS:

install-binPROGRAMS: $(bin_PROGRAMS)
	@$(NORMAL_INSTALL)
	$(mkinstalldirs) $(DESTDIR)$(bindir)
	@list='$(bin_PROGRAMS)'; for p in $$list; do \
	  if test -f $$p; then \
	    echo " $(LIBTOOL)  --mode=install $(INSTALL_PROGRAM) $$p $(DESTDIR)$(bindir)/`echo $$p|sed 's/$(EXEEXT)$$//'|sed '$(transform)'|sed 's/$$/$(EXEEXT)/'`"; \
	    $(LIBTOOL)  --mode=install $(INSTALL_PROGRAM) $$p $(DESTDIR)$(bindir)/`echo $$p|sed 's/$(EXEEXT)$$//'|sed '$(transform)'|sed 's/$$/$(EXEEXT)/'`; \
	  else :; fi; \
	done

uninstall-binPROGRAMS:
	@$(NORMAL_UNINSTALL)
	list='$(bin_PROGRAMS)'; for p in $$list; do \
	  rm -f $(DESTDIR)$(bindir)/`echo $$p|sed 's/$(EXEEXT)$$//'|sed '$(transform)'|sed 's/$$/$(EXEEXT)/'`; \
	done

gtkwave$(EXEEXT): $(gtkwave_OBJECTS) $(gtkwave_DEPENDENCIES)
	@rm -f gtkwave$(EXEEXT)
	$(LINK) $(gtkwave_LDFLAGS) $(gtkwave_OBJECTS) $(gtkwave_LDADD) $(LIBS)

# This directory's subdirectories are mostly independent; you can cd
# into them and run `make' without going through this Makefile.
# To change the values of `make' variables: instead of editing Makefiles,
# (1) if the variable is set in `config.status', edit `config.status'
#     (which will cause the Makefiles to be regenerated when you run `make');
# (2) otherwise, pass the desired values on the `make' command line.



all-recursive install-data-recursive install-exec-recursive \
installdirs-recursive install-recursive uninstall-recursive  \
check-recursive installcheck-recursive info-recursive dvi-recursive:
	@set fnord $(MAKEFLAGS); amf=$$2; \
	dot_seen=no; \
	target=`echo $@ | sed s/-recursive//`; \
	list='$(SUBDIRS)'; for subdir in $$list; do \
	  echo "Making $$target in $$subdir"; \
	  if test "$$subdir" = "."; then \
	    dot_seen=yes; \
	    local_target="$$target-am"; \
	  else \
	    local_target="$$target"; \
	  fi; \
	  (cd $$subdir && $(MAKE) $(AM_MAKEFLAGS) $$local_target) \
	   || case "$$amf" in *=*) exit 1;; *k*) fail=yes;; *) exit 1;; esac; \
	done; \
	if test "$$dot_seen" = "no"; then \
	  $(MAKE) $(AM_MAKEFLAGS) "$$target-am" || exit 1; \
	fi; test -z "$$fail"

mostlyclean-recursive clean-recursive distclean-recursive \
maintainer-clean-recursive:
	@set fnord $(MAKEFLAGS); amf=$$2; \
	dot_seen=no; \
	rev=''; list='$(SUBDIRS)'; for subdir in $$list; do \
	  rev="$$subdir $$rev"; \
	  test "$$subdir" != "." || dot_seen=yes; \
	done; \
	test "$$dot_seen" = "no" && rev=". $$rev"; \
	target=`echo $@ | sed s/-recursive//`; \
	for subdir in $$rev; do \
	  echo "Making $$target in $$subdir"; \
	  if test "$$subdir" = "."; then \
	    local_target="$$target-am"; \
	  else \
	    local_target="$$target"; \
	  fi; \
	  (cd $$subdir && $(MAKE) $(AM_MAKEFLAGS) $$local_target) \
	   || case "$$amf" in *=*) exit 1;; *k*) fail=yes;; *) exit 1;; esac; \
	done && test -z "$$fail"
tags-recursive:
	list='$(SUBDIRS)'; for subdir in $$list; do \
	  test "$$subdir" = . || (cd $$subdir && $(MAKE) $(AM_MAKEFLAGS) tags); \
	done

tags: TAGS

ID: $(HEADERS) $(SOURCES) $(LISP)
	list='$(SOURCES) $(HEADERS)'; \
	unique=`for i in $$list; do echo $$i; done | \
	  awk '    { files[$$0] = 1; } \
	       END { for (i in files) print i; }'`; \
	here=`pwd` && cd $(srcdir) \
	  && mkid -f$$here/ID $$unique $(LISP)

TAGS: tags-recursive $(HEADERS) $(SOURCES)  $(TAGS_DEPENDENCIES) $(LISP)
	tags=; \
	here=`pwd`; \
	list='$(SUBDIRS)'; for subdir in $$list; do \
   if test "$$subdir" = .; then :; else \
	    test -f $$subdir/TAGS && tags="$$tags -i $$here/$$subdir/TAGS"; \
   fi; \
	done; \
	list='$(SOURCES) $(HEADERS)'; \
	unique=`for i in $$list; do echo $$i; done | \
	  awk '    { files[$$0] = 1; } \
	       END { for (i in files) print i; }'`; \
	test -z "$(ETAGS_ARGS)$$unique$(LISP)$$tags" \
	  || (cd $(srcdir) && etags $(ETAGS_ARGS) $$tags  $$unique $(LISP) -o $$here/TAGS)

mostlyclean-tags:

clean-tags:

distclean-tags:
	-rm -f TAGS ID

maintainer-clean-tags:

distdir = $(top_builddir)/$(PACKAGE)-$(VERSION)/$(subdir)

subdir = src

distdir: $(DISTFILES)
	@for file in $(DISTFILES); do \
	  d=$(srcdir); \
	  if test -d $$d/$$file; then \
	    cp -pr $$d/$$file $(distdir)/$$file; \
	  else \
	    test -f $(distdir)/$$file \
	    || ln $$d/$$file $(distdir)/$$file 2> /dev/null \
	    || cp -p $$d/$$file $(distdir)/$$file || :; \
	  fi; \
	done
	for subdir in $(SUBDIRS); do \
	  if test "$$subdir" = .; then :; else \
	    test -d $(distdir)/$$subdir \
	    || mkdir $(distdir)/$$subdir \
	    || exit 1; \
	    chmod 777 $(distdir)/$$subdir; \
	    (cd $$subdir && $(MAKE) $(AM_MAKEFLAGS) top_distdir=../$(top_distdir) distdir=../$(distdir)/$$subdir distdir) \
	      || exit 1; \
	  fi; \
	done
aet.o: aet.c aet.h alloc.h ../config.h analyzer.h debug.h fileio.h \
	currenttime.h tree.h vcd.h bsearch.h
analyzer.o: analyzer.c utils.h alloc.h ../config.h analyzer.h debug.h \
	fileio.h currenttime.h tree.h reader.h rc.h bsearch.h log.h
bitvec.o: bitvec.c analyzer.h alloc.h ../config.h debug.h fileio.h \
	utils.h currenttime.h tree.h bsearch.h reader.h rc.h draw.h
bsearch.o: bsearch.c analyzer.h alloc.h ../config.h debug.h fileio.h \
	currenttime.h utils.h tree.h bsearch.h strace.h
color.o: color.c color.h debug.h
currenttime.o: currenttime.c currenttime.h analyzer.h alloc.h \
	../config.h debug.h fileio.h utils.h tree.h
debug.o: debug.c debug.h
discardbuttons.o: discardbuttons.c currenttime.h analyzer.h alloc.h \
	../config.h debug.h fileio.h pixmaps.h
draw.o: draw.c draw.h analyzer.h alloc.h ../config.h debug.h fileio.h \
	currenttime.h bsearch.h color.h
entry.o: entry.c debug.h
fetchbuttons.o: fetchbuttons.c currenttime.h analyzer.h alloc.h \
	../config.h debug.h fileio.h pixmaps.h
fgetdynamic.o: fgetdynamic.c fgetdynamic.h alloc.h ../config.h debug.h
fileio.o: fileio.c debug.h fileio.h ../config.h
fileselector.o: fileselector.c debug.h
fonts.o: fonts.c currenttime.h analyzer.h alloc.h ../config.h debug.h \
	fileio.h fonts.h
gnu_regex.o: gnu_regex.c
gtkwave_cb.o: gtkwave_cb.c ../config.h gtkwave_cb.h gtkwave_if.h \
	support.h
gtkwave_if.o: gtkwave_if.c ../config.h gtkwave_cb.h gtkwave_if.h \
	support.h
gtkwavegui_cb.o: gtkwavegui_cb.c ../config.h gtkwavegui_cb.h \
	gtkwavegui_if.h gtkwavegui_support.h help.h currenttime.h \
	analyzer.h alloc.h debug.h fileio.h strace.h bsearch.h utils.h \
	tree.h log.h main.h print.h fgetdynamic.h
gtkwavegui_if.o: gtkwavegui_if.c ../config.h gtkwavegui_cb.h \
	gtkwavegui_if.h gtkwavegui_support.h
gtkwavegui_support.o: gtkwavegui_support.c ../config.h \
	gtkwavegui_support.h
gui_cb.o: gui_cb.c ../config.h gui_cb.h gui_if.h gui_support.h help.h \
	currenttime.h analyzer.h alloc.h debug.h fileio.h strace.h \
	bsearch.h utils.h tree.h log.h main.h print.h fgetdynamic.h \
	reader.h rc.h draw.h
gui_if.o: gui_if.c ../config.h gui_cb.h gui_if.h gui_support.h
gui_support.o: gui_support.c ../config.h gui_support.h
help.o: help.c debug.h utils.h alloc.h ../config.h analyzer.h fileio.h \
	currenttime.h tree.h help.h
hiersearch.o: hiersearch.c analyzer.h alloc.h ../config.h debug.h \
	fileio.h aet.h currenttime.h tree.h vcd.h
lxt.lo lxt.o : lxt.c utils.h alloc.h ../config.h analyzer.h debug.h \
	fileio.h currenttime.h tree.h lxt.h bsearch.h reader.h rc.h \
	log.h
main.o: main.c ../config.h utils.h alloc.h analyzer.h debug.h fileio.h \
	currenttime.h tree.h main.h fgetdynamic.h rc.h log.h bsearch.h \
	reader.h gui_cb.h gui_support.h
markerbox.o: markerbox.c debug.h analyzer.h alloc.h ../config.h fileio.h \
	currenttime.h
menu.o: menu.c menu.h currenttime.h analyzer.h alloc.h ../config.h \
	debug.h fileio.h fgetdynamic.h strace.h bsearch.h aet.h tree.h \
	main.h vcd.h
out.lo out.o : out.c fileio.h ../config.h out.h utils.h alloc.h \
	analyzer.h debug.h currenttime.h tree.h log.h gui_cb.h reader.h \
	rc.h
pagebuttons.o: pagebuttons.c currenttime.h analyzer.h alloc.h \
	../config.h debug.h fileio.h pixmaps.h
pixmaps.o: pixmaps.c pixmaps.h ../pixmaps/larrow.xpm \
	../pixmaps/rarrow.xpm ../pixmaps/zoom_out.xpm \
	../pixmaps/zoom_in.xpm ../pixmaps/zoom_fit.xpm \
	../pixmaps/zoom_undo.xpm ../pixmaps/zoom_begin.xpm \
	../pixmaps/zoom_end.xpm
print.o: print.c alloc.h ../config.h currenttime.h analyzer.h debug.h \
	fileio.h utils.h tree.h bsearch.h strace.h print.h
rc.o: rc.c analyzer.h alloc.h ../config.h debug.h fileio.h currenttime.h \
	utils.h tree.h fgetdynamic.h main.h color.h rc.h gui_cb.h log.h
regex.o: regex.c
renderopt.o: renderopt.c currenttime.h analyzer.h alloc.h ../config.h \
	debug.h fileio.h print.h
rgb.o: rgb.c rc.h log.h
search.o: search.c analyzer.h alloc.h ../config.h debug.h fileio.h aet.h \
	currenttime.h tree.h vcd.h
search_cb.o: search_cb.c ../config.h search_cb.h search_if.h analyzer.h \
	alloc.h debug.h fileio.h aet.h currenttime.h tree.h vcd.h
search_if.o: search_if.c ../config.h search_cb.h search_if.h support.h
shiftbuttons.o: shiftbuttons.c currenttime.h analyzer.h alloc.h \
	../config.h debug.h fileio.h pixmaps.h
showchange.o: showchange.c analyzer.h alloc.h ../config.h debug.h \
	fileio.h utils.h currenttime.h tree.h
signalwindow.o: signalwindow.c currenttime.h analyzer.h alloc.h \
	../config.h debug.h fileio.h utils.h tree.h log.h
simplereq.o: simplereq.c debug.h
status.o: status.c utils.h alloc.h ../config.h analyzer.h debug.h \
	fileio.h currenttime.h tree.h log.h reader.h rc.h
strace.o: strace.c strace.h debug.h analyzer.h alloc.h ../config.h \
	fileio.h currenttime.h bsearch.h log.h
timeentry.o: timeentry.c
tree.o: tree.c tree.h debug.h utils.h alloc.h ../config.h analyzer.h \
	fileio.h currenttime.h
treesearch.o: treesearch.c analyzer.h alloc.h ../config.h debug.h \
	fileio.h tree.h aet.h currenttime.h vcd.h
utils.o: utils.c utils.h alloc.h ../config.h analyzer.h debug.h fileio.h \
	currenttime.h tree.h bsearch.h
vcd.lo vcd.o : vcd.c vcd.h utils.h alloc.h ../config.h analyzer.h \
	debug.h fileio.h currenttime.h tree.h gui_cb.h log.h reader.h \
	rc.h
wavewindow.o: wavewindow.c currenttime.h analyzer.h alloc.h ../config.h \
	debug.h fileio.h utils.h tree.h bsearch.h color.h strace.h \
	gui_cb.h draw.h
zoombuttons.o: zoombuttons.c pixmaps.h currenttime.h analyzer.h alloc.h \
	../config.h debug.h fileio.h vcd.h aet.h tree.h

info-am:
info: info-recursive
dvi-am:
dvi: dvi-recursive
check-am: all-am
check: check-recursive
installcheck-am:
installcheck: installcheck-recursive
install-exec-am: install-libLTLIBRARIES install-binPROGRAMS
install-exec: install-exec-recursive

install-data-am:
install-data: install-data-recursive

install-am: all-am
	@$(MAKE) $(AM_MAKEFLAGS) install-exec-am install-data-am
install: install-recursive
uninstall-am: uninstall-libLTLIBRARIES uninstall-binPROGRAMS
uninstall: uninstall-recursive
all-am: Makefile $(LTLIBRARIES) $(PROGRAMS)
all-redirect: all-recursive
install-strip:
	$(MAKE) $(AM_MAKEFLAGS) AM_INSTALL_PROGRAM_FLAGS=-s install
installdirs: installdirs-recursive
installdirs-am:
	$(mkinstalldirs)  $(DESTDIR)$(libdir) $(DESTDIR)$(bindir)


mostlyclean-generic:

clean-generic:

distclean-generic:
	-rm -f Makefile $(CONFIG_CLEAN_FILES)
	-rm -f config.cache config.log stamp-h stamp-h[0-9]*

maintainer-clean-generic:
mostlyclean-am:  mostlyclean-libLTLIBRARIES mostlyclean-compile \
		mostlyclean-libtool mostlyclean-binPROGRAMS \
		mostlyclean-tags mostlyclean-generic

mostlyclean: mostlyclean-recursive

clean-am:  clean-libLTLIBRARIES clean-compile clean-libtool \
		clean-binPROGRAMS clean-tags clean-generic \
		mostlyclean-am

clean: clean-recursive

distclean-am:  distclean-libLTLIBRARIES distclean-compile \
		distclean-libtool distclean-binPROGRAMS distclean-tags \
		distclean-generic clean-am
	-rm -f libtool

distclean: distclean-recursive

maintainer-clean-am:  maintainer-clean-libLTLIBRARIES \
		maintainer-clean-compile maintainer-clean-libtool \
		maintainer-clean-binPROGRAMS maintainer-clean-tags \
		maintainer-clean-generic distclean-am
	@echo "This command is intended for maintainers to use;"
	@echo "it deletes files that may require special tools to rebuild."

maintainer-clean: maintainer-clean-recursive

.PHONY: mostlyclean-libLTLIBRARIES distclean-libLTLIBRARIES \
clean-libLTLIBRARIES maintainer-clean-libLTLIBRARIES \
uninstall-libLTLIBRARIES install-libLTLIBRARIES mostlyclean-compile \
distclean-compile clean-compile maintainer-clean-compile \
mostlyclean-libtool distclean-libtool clean-libtool \
maintainer-clean-libtool mostlyclean-binPROGRAMS distclean-binPROGRAMS \
clean-binPROGRAMS maintainer-clean-binPROGRAMS uninstall-binPROGRAMS \
install-binPROGRAMS install-data-recursive uninstall-data-recursive \
install-exec-recursive uninstall-exec-recursive installdirs-recursive \
uninstalldirs-recursive all-recursive check-recursive \
installcheck-recursive info-recursive dvi-recursive \
mostlyclean-recursive distclean-recursive clean-recursive \
maintainer-clean-recursive tags tags-recursive mostlyclean-tags \
distclean-tags clean-tags maintainer-clean-tags distdir info-am info \
dvi-am dvi check check-am installcheck-am installcheck install-exec-am \
install-exec install-data-am install-data install-am install \
uninstall-am uninstall all-redirect all-am all installdirs-am \
installdirs mostlyclean-generic distclean-generic clean-generic \
maintainer-clean-generic clean mostlyclean distclean maintainer-clean


# Tell versions [3.59,3.63) of GNU make to not export all variables.
# Otherwise a system limit (for SysV at least) may be exceeded.
.NOEXPORT:
