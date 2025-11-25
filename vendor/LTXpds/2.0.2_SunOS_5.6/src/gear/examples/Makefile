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
# SCCSID -- @(#)Makefile	4.2	00/03/22	KL Group Inc.
#

RM = rm -f

CPPFLAGS = -I$(XRTHOME)/include -I$(XRTHOME)/src/gear/demos/sampler -I$(TOOLSDIR) -I$(XRTHOME)/src/icons -DINTRINSICS -DMOTIF -DSOLARIS -DSYSV
CFLAGS = -g -Xc -dalign $(CPPFLAGS)
LDFLAGS = -L$(XRTHOME)/lib -L$(TOOLSDIR)
LDSHAREFLAGS = -R$(XRTHOME)/lib-shared:$(LD_LIBRARY_PATH) \
	           -L$(XRTHOME)/lib-shared -L$(XRTHOME)/lib -L$(TOOLSDIR)
LDLIBS = -ltools -lxrtgear -lpdsutil -lXm -lMrm -lXpm -lXt -lXext -lX11 \
	     -lsocket -lgen -lnsl -ldl -lw -lm
XRT_AUTH = $(XRTHOME)/bin/xrt_auth

# Parameters

PRODUCT = gear
TOOLSDIR = $(XRTHOME)/src/tools
CXXSOURCES = simple_cpp.cxx  complex_cpp.cxx
SOURCES = aligner.c combo.c combo_play.c label.c paned.c progress.c pushb.c racecar.c toggle.c toolbar.c tabs.c simple_uil.c complex_uil.c outliner.c multicol.c
TARGETS = aligner combo combo_play label paned progress pushb racecar toggle toolbar tabs \
simple_cpp simple_uil complex_cpp complex_uil outliner multicol

all:	 $(TARGETS)

shared:
	@$(MAKE) 'LDFLAGS=$(LDSHAREFLAGS)' 'XRT_AUTH=@echo' all

$(TOOLSDIR)/libtools.a:
	cd $(TOOLSDIR); make

aligner: aligner.o
	$(CC) $(CFLAGS) aligner.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

combo: combo.o
	$(CC) $(CFLAGS) combo.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

combo_play: combo_play.o
	$(CC) $(CFLAGS) combo_play.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

label: label.o
	$(CC) $(CFLAGS) label.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

outliner: outliner.o
	$(CC) $(CFLAGS) outliner.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

multicol: multicol.o
	$(CC) $(CFLAGS) multicol.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

paned: paned.o
	$(CC) $(CFLAGS) paned.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

progress: progress.o
	$(CC) $(CFLAGS) progress.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

pushb: pushb.o
	$(CC) $(CFLAGS) pushb.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

racecar: racecar.o
	$(CC) $(CFLAGS) racecar.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

toggle: toggle.o
	$(CC) $(CFLAGS) toggle.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

toolbar: toolbar.o
	$(CC) $(CFLAGS) toolbar.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

tabs: tabs.o
	$(CC) $(CFLAGS) tabs.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

simple_cpp.o:
	CC $(CFLAGS) $(CPPFLAGS) -DXTFUNCPROTO -U_NO_PROTO -c simple_cpp.cxx

simple_cpp: simple_cpp.o
	CC $(CPPFLAGS) simple_cpp.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

simple_uil.uid: simple_uil.uil $(XRTHOME)/include/Xm/XrtGear.uil
	uil -I$(XRTHOME)/include/Xm -o simple_uil.uid simple_uil.uil

simple_uil: simple_uil.o simple_uil.uid
	$(CC) $(CFLAGS) simple_uil.o $(LDFLAGS) -lMrm $(LDLIBS) -o $@
	$(XRT_AUTH) $@

complex_cpp.o:
	CC $(CFLAGS) $(CPPFLAGS) -DXTFUNCPROTO -U_NO_PROTO -c complex_cpp.cxx

complex_cpp: complex_cpp.o
	CC $(CPPFLAGS) complex_cpp.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

complex_uil.uid: complex_uil.uil $(XRTHOME)/include/Xm/XrtGear.uil
	uil -I$(XRTHOME)/include/Xm -o complex_uil.uid complex_uil.uil

complex_uil: complex_uil.o complex_uil.uid
	$(CC) $(CFLAGS) complex_uil.o $(LDFLAGS) -lMrm $(LDLIBS) -o $@
	$(XRT_AUTH) $@

clean:
	$(RM) $(TARGETS) $(SOURCES:.c=.o) $(CXXSOURCES:.cxx=.o) simple_uil.uid complex_uil.uid core

# Inference rules

.c.o:
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $<
