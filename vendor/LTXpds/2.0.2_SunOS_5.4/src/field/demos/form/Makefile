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

PRODUCT = field
TOOLSDIR = $(XRTHOME)/src/tools
CPPFLAGS = -D_NO_PROTO -I$(XRTHOME)/include -I$(TOOLSDIR) 
CFLAGS = -g -Xc
LDSHAREFLAGS = -R$(XRTHOME)/lib-shared:$(LD_LIBRARY_PATH) \
	           -L$(XRTHOME)/lib-shared -L$(XRTHOME)/lib -L$(TOOLSDIR)
LDFLAGS = -L$(XRTHOME)/lib -L$(TOOLSDIR)
LDLIBS = -lxrtfield -ltools -lXm -lMrm -lXt -lX11 -Bdynamic -lm -lsocket -lgen -lnsl -ldl -lw
XRT_AUTH = $(XRTHOME)/bin/xrt_auth

# Parameters

SOURCES = form.c
PROGRAM = form

all:	 $(PROGRAM)

shared:
	@$(MAKE) 'LDFLAGS=$(LDSHAREFLAGS)' 'XRT_AUTH=@echo' all

form.o:	fallback_resources.h

$(TOOLSDIR)/libtools.a:
	cd $(TOOLSDIR); make

form: form.o $(TOOLSDIR)/libtools.a
	$(CC) $(CFLAGS) form.o $(LDFLAGS) $(LDLIBS) -o $@
	$(XRT_AUTH) $@

clean:
	$(RM) $(PROGRAM) $(SOURCES:.c=.o) core

install:
	-rm -f $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)
	-rm -f $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM).res
	-cp $(PROGRAM) $(PROGRAM).res $(XRTHOME)/demo/$(PRODUCT)
	-chmod 755 $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM).res

# Inference rules

.c.o:
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $<
