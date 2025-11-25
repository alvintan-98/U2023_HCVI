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
#  SCCSID -- @(#)Makefile	4.22	00/03/22	KL Group Inc.
#

RM       = rm -f
TOOLSDIR = $(XRTHOME)/src/tools

CPPFLAGS = -DMOTIF -DSOLARIS -DSYSV -I$(XRTHOME)/include
LDSHAREFLAGS = -R$(XRTHOME)/lib-shared:$(LD_LIBRARY_PATH) \
	           -L$(XRTHOME)/lib-shared -L$(XRTHOME)/lib -L$(TOOLSDIR) -lMrm -lxrtmstub
LDFLAGS  = -L $(XRTHOME)/lib
CFLAGS   = -g  -Xc -dalign $(CPPFLAGS)
LDLIBS   = -lxrtm -lpdsutil -lMrm -lXm -lXpm -lXt -lX11 -lm -lsocket -lgen -lnsl -ldl -lw
XRT_AUTH = $(XRTHOME)/bin/xrt_auth

XRTLIB  = $(XRTHOME)/lib/libxrtm.a
SOURCES = plot1.c bar2tran.c common.c panel.c pie.c radar.c slider.c \
		  stock.c scrollgraph.c time.c bubble.c style.c
TARGETS = plot1 bar2tran common panel pie radar slider \
		  stock scrollgraph time bubble style

all:	 $(TARGETS)

shared:
	@$(MAKE) 'LDFLAGS=$(LDSHAREFLAGS)' 'XRT_AUTH=@echo' all

style: style.o 
	cc $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@	

plot1: plot1.o 
	cc $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@	

bar2tran: bar2tran.o
	cc $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@	

common: common.o
	cc $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@	

panel: panel.o
	cc $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@	

pie: pie.o 
	cc $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@	

radar: radar.o
	cc $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@	

slider: slider.o 
	cc $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@	

stock: stock.o 
	cc $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@	

scrollgraph: scrollgraph.o 
	cc $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@	

time: time.o 
	cc $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@	

bubble: bubble.o 
	cc $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@	

bar2tran_cpp: bar2tran_cpp.cxx 
	CC $(CPPFLAGS) -c bar2tran_cpp.cxx
	CC $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@	

simple_uil: simple_uil.o 
	cc $(CFLAGS) $(LDFLAGS) $@.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@	

simple_uil.uid: simple_uil.uil
	uil -I$(XRTHOME)/include/Xm -o $@ $?

clean:	
	$(RM) $(TARGETS) $(SOURCES:.c=.o) \
		bar2tran_cpp bar2tran_cpp.o simple_uil simple_uil.o simple_uil.uid

strip:
	strip $(TARGETS)
