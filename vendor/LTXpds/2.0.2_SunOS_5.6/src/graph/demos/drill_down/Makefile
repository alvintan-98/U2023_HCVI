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
#  SCCSID -- @(#)Makefile	4.18 00/03/22 KL Group Inc.
#

CC     = cc $(CPPFLAGS) $(CFLAGS)
LINK   = cc $(CFLAGS) $(LDFLAGS)
RM     = rm -f

# Parameters.

PRODUCT = graph

PROGRAM = drill_down
SOURCES.c = drill_down.c io.c functions.c
SOURCES.h = 
SOURCES.XRT =
TARGETS.h = 
TARGETS.c = 
TARGETS.res = 
TOOLSDIR = $(XRTHOME)/src/tools
XRTLIB = $(XRTHOME)/lib/libxrtm.a

# Derived parameters.

SOURCES =\
	$(SOURCES.XRT) \
	$(SOURCES.c)   \
	$(SOURCES.h)

TARGETS = \
	$(TARGETS.c) \
	$(TARGETS.h) \
	$(TARGETS.res) 

OBJECTS = \
	$(SOURCES.c:.c=.o) \
	$(TARGETS.c:.c=.o)

# Compiler flags

CFLAGS   += -g -Xc -dalign
CPPFLAGS += -DSOLARIS -DSYSV -I$(XRTHOME)/include -I$(TOOLSDIR)
LDFLAGS  += -L$(XRTHOME)/lib -L$(TOOLSDIR)
LDSHAREFLAGS = -R$(XRTHOME)/lib-shared:$(LD_LIBRARY_PATH) \
	           -L$(XRTHOME)/lib-shared -L$(XRTHOME)/lib -L$(TOOLSDIR) -lxrtmstub
LDLIBS   += -ltools -lxrtm -lpdsutil -lXm -lMrm -lXpm -lXt -lX11 -lm -lsocket -lgen -lnsl -ldl -lw
XRT_AUTH = $(XRTHOME)/bin/xrt_auth

# Standard targets

all: $(PROGRAM)

shared:
	@$(MAKE) 'LDFLAGS=$(LDSHAREFLAGS)' 'XRT_AUTH=@echo' all

$(PROGRAM): $(SOURCES.c) $(TARGETS.c) $(TARGETS.h) $(OBJECTS)
	$(LINK) -o $@ $(OBJECTS) $(LDLIBS)
	$(XRT_AUTH) $@

clean:
	$(RM) $(PROGRAM) $(TARGETS) $(OBJECTS) core

install:
	-rm -f $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)
	-rm -f $(XRTHOME)/demo/$(PRODUCT)/drill_down.dat
	-cp $(PROGRAM) $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)
	-cp drill_down.dat $(XRTHOME)/demo/$(PRODUCT)
	-chmod 755 $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)
	-chmod 444 $(XRTHOME)/demo/$(PRODUCT)/drill_down.dat

# Inference rules

.c.o:
	$(CC) -c $<

