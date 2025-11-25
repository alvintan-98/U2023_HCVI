## Process this file with automake to produce Makefile.in

AIXFLAGS = -bmaxdata:0x80000000

INCLUDES = @GTK_CFLAGS@ -Wall

bin_PROGRAMS = vcd2lxt
vcd2lxt_SOURCES = vcd2lxt.c lxt_write.c lxt_write.h \
		  v2l_debug.c v2l_debug.h v2l_analyzer.h
