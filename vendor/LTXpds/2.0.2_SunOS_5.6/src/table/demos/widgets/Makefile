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
LINK = $(CC) $(CFLAGS) $(LDFLAGS)

# Parameters.

PRODUCT = table

PROGRAM = widgets
SOURCES = widgets.c
OBJECTS = widgets.o
TOOLSDIR = $(XRTHOME)/src/tools

# Compiler flags

CFLAGS = -g -Xc
CPPFLAGS = -D_NO_PROTO -I$(XRTHOME)/include -I$(TOOLSDIR)
LDSHAREFLAGS = -R$(XRTHOME)/lib-shared:$(LD_LIBRARY_PATH) \
	           -L$(XRTHOME)/lib-shared -L$(XRTHOME)/lib -L$(TOOLSDIR) -lxrtmstub \
				-lxrttablestub -lMrm
LDFLAGS = -L$(XRTHOME)/lib -L$(TOOLSDIR)
LDLIBS = -ltools -lxrtm -lxrt3d  -lxrttable -lpdsutil -lXm -lXpm -lXt -lX11 -lm \
	-lsocket -lgen -lnsl -ldl -lw
XRT_AUTH = $(XRTHOME)/bin/xrt_auth

# Standard targets

all: $(PROGRAM) $(OBJECTS) 

shared:
	@$(MAKE) 'LDFLAGS=$(LDSHAREFLAGS)' 'XRT_AUTH=@echo' all

$(TOOLSDIR)/libtools.a:
	cd $(TOOLSDIR); make

$(PROGRAM): $(OBJECTS)  $(TOOLSDIR)/libtools.a
	$(LINK) -o widgets $(OBJECTS) $(LDLIBS)
	-$(XRT_AUTH) $@

purify: $(OBJECTS) $(XRTHOME)/lib/libxrttable.a
	purify $(LINK) -o widgets $(OBJECTS) $(LDLIBS)
	-$(XRTHOME)/bin/xrt_auth widgets

clean:
	$(RM) $(OBJECTS) $(PROGRAM) core

install:
	-rm -f $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)
	-cp $(PROGRAM) $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)
	-chmod 755 $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)
	-rm -f $(XRTHOME)/demo/$(PRODUCT)/pop.dat
	-cp pop.dat $(XRTHOME)/demo/$(PRODUCT)/pop.dat
	-chmod 755 $(XRTHOME)/demo/$(PRODUCT)/pop.dat
	-rm -f $(XRTHOME)/demo/$(PRODUCT)/shock.dat
	-cp shock.dat $(XRTHOME)/demo/$(PRODUCT)/shock.dat
	-chmod 755 $(XRTHOME)/demo/$(PRODUCT)/shock.dat
	-rm -f $(XRTHOME)/demo/$(PRODUCT)/widgets.res
	-cp widgets.res $(XRTHOME)/demo/$(PRODUCT)/widgets.res
	-chmod 755 $(XRTHOME)/demo/$(PRODUCT)/widgets.res

# Inference rules

.c.o:
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $<
