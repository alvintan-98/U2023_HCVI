##############################################################################
#
# Copyright (c) 2000, KL GROUP INC.  All Rights Reserved.
# http://www.klgroup.com
#
# This file is provided for demonstration and educational uses only.
# Permission to use, copy, modify and distribute this file for
# any purpose and without fee is hereby granted, provided that the
# above copyright notice and this permission notice appear in all
# copies, and that the name of KL Group not be used in advertising
# or publicity pertaining to this material without the specific,
# prior written permission of an authorized representative of
# KL Group.
#
# KL GROUP MAKES NO REPRESENTATIONS OR WARRANTIES ABOUT THE SUITABILITY
# OF THE SOFTWARE, EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
# TO THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
# PURPOSE, OR NON-INFRINGEMENT. KL GROUP SHALL NOT BE LIABLE FOR ANY
# DAMAGES SUFFERED BY USERS AS A RESULT OF USING, MODIFYING OR
# DISTRIBUTING THIS SOFTWARE OR ITS DERIVATIVES.
#
##############################################################################

#
#  SCCSID -- @(#)Makefile	1.31 00/03/22 KL Group Inc.
#

RM       = rm -f
CXX      = CC
TOOLSDIR = $(XRTHOME)/src/tools

CPPFLAGS     = -DSOLARIS -DSYSV -I$(XRTHOME)/include -I$(TOOLSDIR)
CFLAGS       = -g -Xc -dalign $(CPPFLAGS)
LDFLAGS      = -L$(XRTHOME)/lib -L$(TOOLSDIR)
LDSHAREFLAGS = -R$(XRTHOME)/lib-shared:$(LD_LIBRARY_PATH) \
			   -L$(XRTHOME)/lib-shared -L$(XRTHOME)/lib -L$(TOOLSDIR)
LDLIBS       = -lxrtgauge -lxrtjpeg -lpdsutil -ltools -lXm -lXpm -lMrm -lXt -lX11 -lm \
			   -lsocket -lgen -lnsl -ldl -lw
XRT_AUTH     = $(XRTHOME)/bin/xrt_auth

# Parameters

XRTLIB  = $(XRTHOME)/lib/libxrtgauge.a
CXXSOURCES = simple_cpp.cxx
SOURCES = analyzer.c cdial.c cgauge.c clock.c color.c \
			colorimage.c combo_lock.c digits.c expenses.c flashing.c \
			image.c ldial.c led_icon.c led_num.c led_num_text.c \
			lgauge.c needle.c oven.c percent.c progress.c \
			scoreboard.c simple_uil.c switch.c temperature.c ticks.c

TARGETS = $(SOURCES:.c=) $(CXXSOURCES:.cxx=) 

all: $(TARGETS)

shared:
	@$(MAKE) 'LDFLAGS=$(LDSHAREFLAGS)' 'XRT_AUTH=@echo' all

analyzer: analyzer.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

cdial: cdial.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

cgauge: cgauge.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

clock: clock.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

color: color.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

colorimage: colorimage.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

combo_lock: combo_lock.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

digits: digits.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

expenses: expenses.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

flashing: flashing.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

image: image.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

ldial: ldial.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

led_icon: led_icon.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

led_num: led_num.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

led_num_text: led_num_text.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

lgauge: lgauge.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

needle: needle.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

oven: oven.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

percent: percent.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

progress: progress.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

scoreboard: scoreboard.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

simple_cpp.o:
	$(CXX) $(CFLAGS) $(CPPFLAGS) -DXTFUNCPROTO -U_NO_PROTO -c simple_cpp.cxx

simple_cpp: simple_cpp.o $(XRTHOME)/lib/libxrtgauge.a
	$(CXX) $(CPPFLAGS) simple_cpp.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@
	
simple_uil.uid: simple_uil.uil $(XRTHOME)/include/Xm/XrtGauge.uil
	uil -I$(XRTHOME)/include/Xm -o simple_uil.uid simple_uil.uil

simple_uil: simple_uil.o $(XRTHOME)/lib/libxrtgauge.a simple_uil.uid
	$(CC) $(CFLAGS) simple_uil.o $(LDFLAGS) -lMrm $(LDLIBS) -o $@
	$(XRT_AUTH) $@

switch: switch.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

temperature: temperature.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

ticks: ticks.o $(XRTLIB)
	$(CC) $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@


clean:
	$(RM) $(TARGETS) $(SOURCES:.c=.o) $(CXXSOURCES:.cxx=.o) simple_uil.uid core


# Inference rules

.c.o:
	$(CC) $(CFLAGS) -c $<


