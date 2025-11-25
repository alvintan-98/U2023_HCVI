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

# Parameters.

PRODUCT = gear

PROGRAM  = sampler
#SOURCES  = main.c tab.c 3d.c table.c graph.c
SOURCES  = main.c tab.c
OBJECTS  = $(SOURCES:.c=.o)
TOOLSDIR = $(XRTHOME)/src/tools

OBJECTS = $(SOURCES:.c=.o)

# Compiler flags
CFLAGS   += -g -Xc -dalign
#CPPFLAGS += -DSOLARIS -DSYSV -DINCLUDE_OTHER_XRT -I$(XRTHOME)/include -I$(TOOLSDIR) -I$(XRTHOME)/src/gear/examples -I$(XRTHOME)/src/icons/
CPPFLAGS += -DSOLARIS -DSYSV -I$(XRTHOME)/include -I$(TOOLSDIR) -I$(XRTHOME)/src/gear/examples -I$(XRTHOME)/src/icons/
LDSHAREFLAGS = -R$(XRTHOME)/lib-shared:$(LD_LIBRARY_PATH) \
	           -L$(XRTHOME)/lib-shared -L$(XRTHOME)/lib -L$(TOOLSDIR)
LDFLAGS  = -L$(TOOLSDIR) -L$(XRTHOME)/lib 
LDLIBS   = -ltools -lxrtgear -lpdsutil -lXm -lMrm -lXpm -lXt -lXext -lX11 \
	-lm -lsocket -lgen -lnsl -ldl -lw
XRT_AUTH = $(XRTHOME)/bin/xrt_auth

# Standard targets

all: $(PROGRAM) $(OBJECTS)

shared:
	@$(MAKE) 'LDFLAGS=$(LDSHAREFLAGS)' 'XRT_AUTH=@echo' all

$(TOOLSDIR)/libtools.a:
	cd $(TOOLSDIR); make

$(PROGRAM): $(OBJECTS) $(TOOLSDIR)/libtools.a
	$(CC) $(CFLAGS) -o $@ $(OBJECTS) $(LDFLAGS) $(LDLIBS)
	$(XRT_AUTH) $@

clean:
	$(RM) $(PROGRAM) $(OBJECTS) core

install:
	-rm -f $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)
	-cp $(PROGRAM) $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)
	-chmod 755 $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)

# Inference rules

.c.o:
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $<

