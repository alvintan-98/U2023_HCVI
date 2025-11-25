## Process this file with autoake to produce Makefile.in

SUBDIRS = helpers

INCLUDES = @GTK_CFLAGS@ -Wall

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

gtkwave_LDADD = @GTK_LIBS@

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
