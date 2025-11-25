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
# SCCSID -- @(#)Makefile	1.3 00/03/22      KL Group Inc.
#

RM = rm -f
LINK = $(CC) $(CFLAGS) $(LDFLAGS)

# Parameters.

PRODUCT = gauge

PROGRAM  = flight
SOURCES  = flight.c airspeed.c vspeed.c vacHorizon.c compass.c oil.c fuel.c \
		altimeter.c tachometer.c efis.c mcp.c
OBJECTS  = $(SOURCES:.c=.o)
TOOLSDIR = $(XRTHOME)/src/tools

# Compiler flags
CFLAGS    += $(CCOPTS)
CPPFLAGS  += -DSOLARIS -DSYSV -I$(XRTHOME)/include -I$(TOOLSDIR) \
			 -I$(XRTHOME)/src/gauge/examples -I$(XRTHOME)/src/icons
LDFLAGS    = -L$(TOOLSDIR) -L$(XRTHOME)/lib 
LDSHAREFLAGS = -R$(XRTHOME)/lib-shared:$(LD_LIBRARY_PATH) \
	           -L$(XRTHOME)/lib-shared -L$(XRTHOME)/lib -L$(TOOLSDIR)
LDLIBS     = -ltools -lxrtgauge -lpdsutil -lXm -lXpm -lXt -lXext -lX11 \
	 		 -lMrm -lm -lsocket -lgen -lnsl -ldl -lw
 
# Standard targets

all: $(PROGRAM) $(OBJECTS)

shared:
	@$(MAKE) 'LDFLAGS=$(LDSHAREFLAGS)' 'XRT_AUTH=@echo' all

$(TOOLSDIR)/libtools.a:
	cd $(TOOLSDIR); make

$(PROGRAM): $(OBJECTS)
	$(LINK) -o flight $(OBJECTS) $(LDLIBS)
	-$(XRTHOME)/bin/xrt_auth $@

clean:
	$(RM) $(PROGRAM) $(OBJECTS) core

install:
	-rm -f $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)
	-cp $(PROGRAM) $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)
	-chmod 755 $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)

# Inference rules

.c.o:
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $<

