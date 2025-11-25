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
#  SCCSID -- @(#)Makefile	5.2	00/03/22	KL Group Inc.
#

RM = rm -f

CPPFLAGS = -I$(XRTHOME)/include -I$(TOOLSDIR) -DSOLARIS -DSYSV
CFLAGS = -g -Xc -dalign $(CPPFLAGS)
LDSHAREFLAGS = -R$(XRTHOME)/lib-shared:$(LD_LIBRARY_PATH) \
	           -L$(XRTHOME)/lib-shared -L$(XRTHOME)/lib -L$(TOOLSDIR) -lxrttablestub -lMrm
LDFLAGS = -L$(XRTHOME)/lib -L$(TOOLSDIR)
LDLIBS = -lxrttable -lpdsutil -lXm -lXpm -lXt -lX11 \
	-lsocket -lgen -lnsl -ldl -lw -lm
XRT_AUTH = $(XRTHOME)/bin/xrt_auth

# Parameters

PRODUCT = table
TOOLSDIR = $(XRTHOME)/src/tools
CXXSOURCES = simple_cpp.cxx 
SOURCES = simple.c styles_c.c styles_res.c styles_uil.c \
	multiply.c stock_list.c list.c entry.c 
TARGETS = simple simple_cpp styles_c styles_res styles_uil multiply stock_list list entry 

all:	 $(TARGETS)

shared:
	@$(MAKE) 'LDFLAGS=$(LDSHAREFLAGS)' 'XRT_AUTH=@echo' all

$(TOOLSDIR)/libtools.a:
	cd $(TOOLSDIR); make

simple: simple.o 
	$(CC) $(CFLAGS) simple.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

simple_cpp.o:
	CC $(CFLAGS) $(CPPFLAGS) -DXTFUNCPROTO -U_NO_PROTO -c simple_cpp.cxx

simple_cpp: simple_cpp.o 
	CC $(CPPFLAGS) simple_cpp.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

styles_c: styles_c.o 
	$(CC) $(CFLAGS) styles_c.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

styles_res: styles_res.o 
	$(CC) $(CFLAGS) $(LDFLAGS) styles_res.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

styles_uil.uid:
	uil -I$(XRTHOME)/include/Xm -o styles_uil.uid styles_uil.uil

styles_uil: styles_uil.o styles_uil.uid
	$(CC) $(CFLAGS) $(LDFLAGS) styles_uil.o -lMrm $(LDLIBS) -o $@
	$(XRT_AUTH) $@

multiply: multiply.o 
	$(CC) $(CFLAGS) $(LDFLAGS) multiply.o $(LDLIBS) -o $@
	$(XRT_AUTH) $@

stock_list: stock_list.o $(TOOLSDIR)/libtools.a
	$(CC) $(CFLAGS) stock_list.o $(LDFLAGS) $(LDLIBS) -ltools -o $@
	$(XRT_AUTH) $@

list: list.o 
	$(CC) $(CFLAGS) list.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

entry: entry.o $(TOOLSDIR)/libtools.a
	$(CC) $(CFLAGS) entry.o $(LDFLAGS) $(LDLIBS) -ltools -o $@
	$(XRT_AUTH) $@

clean:
	$(RM) $(TARGETS) $(SOURCES:.c=.o) $(CXXSOURCES:.cxx=.o) styles_uil.uid core

# Inference rules

.c.o:
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $<
