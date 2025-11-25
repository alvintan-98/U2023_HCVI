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
#  SCCSID -- @(#)Makefile	3.3	00/03/22	KL Group Inc.
#

RM = rm -f

# Parameters.

PROGRAM1 = simple
SOURCES1 = simple.c
OBJECTS1 = simple.o

PROGRAM1UIL = simple_uil 
SOURCES1UIL = simple_uil.c
OBJECTS1UIL = simple_uil.o

PROGRAM1CPP = simple_cpp
SOURCES1CPP = simple_cpp.cxx
OBJECTS1CPP = simple_cpp.o

PROGRAM2 = bars
SOURCES2 = bars.c
OBJECTS2 = bars.o

PROGRAM3 = texts
SOURCES3 = texts.c
OBJECTS3 = texts.o

PROGRAM4 = scatter
SOURCES4 = scatter.c
OBJECTS4 = scatter.o

OBJECTS = $(OBJECTS1) $(OBJECTS1UIL) $(OBJECTS1CPP) $(OBJECTS2) $(OBJECTS3) $(OBJECTS4)
PROGRAMS = $(PROGRAM1) $(PROGRAM2) $(PROGRAM3) $(PROGRAM4) $(PROGRAM1UIL) $(PROGRAM1CPP)
XRTLIB = $(XRTHOME)/lib/libxrt3d.a

# Compiler flags

CPPFLAGS = -DSOLARIS -DSYSV -I$(XRTHOME)/include -D_ALL_SOURCE
CFLAGS   = -g  -Xc -dalign $(CPPFLAGS)
LDSHAREFLAGS = -L$(XRTHOME)/lib-shared -L$(XRTHOME)/lib 
LDFLAGS = -L$(XRTHOME)/lib
LDLIBS = -lxrt3d -lpdsutil -lMrm -lXm -lXpm -lXt -lX11 -lm -lsocket -lgen -lnsl -ldl -lw
XRT_AUTH = $(XRTHOME)/bin/xrt_auth

# Standard targets

all: $(PROGRAMS)

shared:
	@$(MAKE) 'LDFLAGS=$(LDSHAREFLAGS)' 'XRT_AUTH=@touch' all

simple_uil.uid : simple_uil.uil
	uil -I$(XRTHOME)/include/Xm -o $@ $?

$(PROGRAM1UIL): simple_uil.uid $(OBJECTS1UIL) 
	$(RM) $@
	$(CC) $(CFLAGS) -o $@ $(OBJECTS1UIL) $(LDFLAGS) $(LDLIBS)
	$(XRT_AUTH) $@

$(PROGRAM1): $(OBJECTS1) 
	$(CC) $(CFLAGS) -o $@ $(OBJECTS1) $(LDFLAGS) $(LDLIBS)
	$(XRT_AUTH) $@

$(PROGRAM1CPP): $(OBJECTS1CPP) 
	$(RM) $@
	CC $(CPPFLAGS) $(OBJECTS1CPP) $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

$(PROGRAM2): $(OBJECTS2) 
	$(CC) $(CFLAGS) -o $@ $(OBJECTS2) $(LDFLAGS) $(LDLIBS)
	$(XRT_AUTH) $@

$(PROGRAM3): $(OBJECTS3) 
	$(RM) $@
	$(CC) $(CFLAGS) -o $@ $(OBJECTS3) $(LDFLAGS) $(LDLIBS)
	$(XRT_AUTH) $@

$(PROGRAM4): $(OBJECTS4) 
	$(CC) $(CFLAGS) -o $@ $(OBJECTS4) $(LDFLAGS) $(LDLIBS)
	$(XRT_AUTH) $@

$(OBJECTS1CPP): $(SOURCES1CPP)
	CC $(CPPFLAGS) -c $(SOURCES1CPP)

clean:
	$(RM) $(OBJECTS) $(PROGRAMS) core

# Inference rules

.c.o:
	$(CC) $(CFLAGS) -c $<
