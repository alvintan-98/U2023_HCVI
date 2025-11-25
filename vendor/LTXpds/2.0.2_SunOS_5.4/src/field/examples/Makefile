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
#  SCCSID -- @(#)Makefile	2.2	00/03/22	KL Group Inc.
#

RM = rm -f

CPPFLAGS = -I$(XRTHOME)/include -DSOLARIS -DSYSV
CFLAGS = -g -Xc -dalign $(CPPFLAGS)
LDFLAGS = -L$(XRTHOME)/lib 
LDSHAREFLAGS = -R$(XRTHOME)/lib-shared:$(LD_LIBRARY_PATH) \
			   -L$(XRTHOME)/lib-shared -L$(XRTHOME)/lib
LDLIBS = -lxrtfield -lXm -lMrm -lXt -lX11 -lm -lsocket -lgen -lnsl -ldl -lw
XRT_AUTH = $(XRTHOME)/bin/xrt_auth

# Parameters

CXXSOURCES = simple_cpp.cxx 
SOURCES = calendar.c combo.c counter.c spin.c datespin.c datespin2.c fields.c simple_uil.c 
TARGETS = calendar combo counter datespin datespin2 fields spin phone password \
		  simple_cpp simple_uil

all:	 $(TARGETS)

shared:
	@$(MAKE) 'LDFLAGS=$(LDSHAREFLAGS)' 'XRT_AUTH=@echo' all

calendar: calendar.o $(XRTHOME)/lib/libxrtfield.a
	$(CC) $(CFLAGS) $@.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

combo: combo.o $(XRTHOME)/lib/libxrtfield.a
	$(CC) $(CFLAGS) $@.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

counter: counter.o $(XRTHOME)/lib/libxrtfield.a
	$(CC) $(CFLAGS) $@.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

datespin: datespin.o $(XRTHOME)/lib/libxrtfield.a
	$(CC) $(CFLAGS) $@.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

datespin2: datespin2.o $(XRTHOME)/lib/libxrtfield.a
	$(CC) $(CFLAGS) $@.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

spin: spin.o $(XRTHOME)/lib/libxrtfield.a
	$(CC) $(CFLAGS) $@.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

fields: fields.o $(XRTHOME)/lib/libxrtfield.a
	$(CC) $(CFLAGS) $@.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

password: password.o $(XRTHOME)/lib/libxrtfield.a
	$(CC) $(CFLAGS) $@.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

phone: phone.o $(XRTHOME)/lib/libxrtfield.a
	$(CC) $(CFLAGS) $@.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

simple_cpp.o: simple_cpp.cxx $(XRTHOME)/include/Xm/XrtField.hxx 
	CC $(CPPFLAGS) -DXTFUNCPROTO -U_NO_PROTO -c simple_cpp.cxx

simple_cpp: simple_cpp.o $(XRTHOME)/lib/libxrtfield.a 
	CC $(CPPFLAGS) simple_cpp.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

simple_uil.uid: simple_uil.uil $(XRTHOME)/include/Xm/XrtField.uil
	uil -I$(XRTHOME)/include/Xm -o simple_uil.uid simple_uil.uil

simple_uil: simple_uil.o $(XRTHOME)/lib/libxrtfield.a simple_uil.uid
	$(CC) $(CFLAGS) $(LDFLAGS) simple_uil.o -lMrm $(LDLIBS) -o $@
	$(XRT_AUTH) $@

clean:
	$(RM) $(TARGETS) $(SOURCES:.c=.o) $(CXXSOURCES:.cxx=.o) simple_uil.uid core


# Inference rules

.c.o:
	$(CC) $(CFLAGS) -c $<
