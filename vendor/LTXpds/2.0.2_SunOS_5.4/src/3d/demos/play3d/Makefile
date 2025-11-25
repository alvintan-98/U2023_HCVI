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

LINK = $(CC) $(CFLAGS) $(LDFLAGS)
RM = rm -f

# Parameters.

PRODUCT = 3d

PROGRAM = play3d
SOURCES.c = play.c file.c extract.c util.c specific.c text_list.c

# Directories
TOOLSDIR = $(XRTHOME)/src/tools

# Derived parameters.

OBJECTS = $(SOURCES.c:.c=.o)

# Compiler flags

CPPFLAGS =  -I$(XRTHOME)/include  -I$(TOOLSDIR) -D_ALL_SOURCE
CFLAGS = -g -Xc
LDSHAREFLAGS = -R$(XRTHOME)/lib-shared:$(LD_LIBRARY_PATH) \
	           -L$(XRTHOME)/lib-shared -L$(XRTHOME)/lib -L$(TOOLSDIR)
LDFLAGS = -L$(XRTHOME)/lib -L$(TOOLSDIR)
LDLIBS = -ltools -lxrt3d -lxrtjpeg -lxrtpng -lz -lpdsutil -lXm -lXpm -lMrm -lXt -lX11 -lm -lsocket -lgen -lnsl -ldl -lw
XRT_AUTH = $(XRTHOME)/bin/xrt_auth

# Standard targets

all: $(PROGRAM)
shared:
	@$(MAKE) 'LDFLAGS=$(LDSHAREFLAGS)' 'XRT_AUTH=@echo' all

$(TOOLSDIR)/libtools.a:
	cd $(TOOLSDIR); make

$(PROGRAM): $(OBJECTS) 
	$(LINK) -o $@ $(OBJECTS) $(LDLIBS)
	-$(XRT_AUTH) $@

clean:
	$(RM) $(PROGRAM) $(OBJECTS) core

saber_src: $(SOURCES.c)
	#load $(CPPFLAGS) $(CFLAGS) $(SOURCES.c) $(LDFLAGS) -lXm -lXt -lX11 -lm

install:
	-rm -f $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)
	-cp $(PROGRAM) $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)
	-chmod 755 $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)
