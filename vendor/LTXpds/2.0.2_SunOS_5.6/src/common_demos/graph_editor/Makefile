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
#  SCCSID -- @(#)Makefile	5.3	00/03/22	KL Group Inc.
#

RM = rm -f
LINK = $(CC) $(CFLAGS) $(LDFLAGS)

# Parameters.

PROGRAM = graph_editor
SOURCES = main.c
OBJECTS = main.o
TOOLSDIR = $(XRTHOME)/src/tools

# Compiler flags

CFLAGS   = -g -Xc
CPPFLAGS = -I$(XRTHOME)/include -I$(TOOLSDIR)
LDSHAREFLAGS = -R$(XRTHOME)/lib-shared:$(LD_LIBRARY_PATH) \
	           -L$(XRTHOME)/lib-shared -L$(XRTHOME)/lib -L$(TOOLSDIR) -lxrttablestub -lxrtmstub
LDFLAGS  = -L$(XRTHOME)/lib -L$(TOOLSDIR)
LDLIBS   = -ltools -lxrtm -lxrttable -lpdsutil -lXm -lMrm -lXpm -lXt -lX11 \
	-lm -lsocket -lgen -lnsl -ldl -lw
XRT_AUTH = $(XRTHOME)/bin/xrt_auth

# Standard targets

all: $(PROGRAM) $(OBJECTS) 

shared:
	@$(MAKE) 'LDFLAGS=$(LDSHAREFLAGS)' 'XRT_AUTH=@echo' all

$(TOOLSDIR)/libtools.a:
	cd $(TOOLSDIR); make

$(PROGRAM): $(OBJECTS) $(TOOLSDIR)/libtools.a
	$(LINK) -o graph_editor $(OBJECTS) $(LDLIBS)
	-$(XRT_AUTH) $@

purify: $(OBJECTS) 
	purify $(LINK) -o graph_editor $(OBJECTS) $(LDLIBS)
	-$(XRT_AUTH) graph_editor

clean:
	$(RM) $(OBJECTS) $(PROGRAM) core

install:
	-rm -f $(XRTHOME)/demo/common/$(PROGRAM)
	-cp $(PROGRAM) $(XRTHOME)/demo/common/$(PROGRAM)
	-chmod 755 $(XRTHOME)/demo/common/$(PROGRAM)

# Inference rules

.c.o:
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $<
