##############################################################################
#
# Copyright (c) 2000, KL GROUP INC.  All Rights Reserved.
# http://www.klg.com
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
#  SCCSID -- @(#)Makefile	2.16	96/12/03	KL Group Inc.
#

CC = cc $(CPPFLAGS) $(CFLAGS)
LINK = cc $(CFLAGS) $(LDFLAGS)
RM = rm -f

# Parameters.

PROGRAM = profile
SOURCES.c = profile.c controls.c
SOURCES.xrt = Profile.XRT
OBJECTS = Profile_xrt.o profile.o controls.o
GEN.used = Profile_xrt.c Profile_xrt.h
GEN.unused = Profile_xrt.res Profile_xrt_main.c Profile_xrt.make

# Directories
TOOLSDIR = $(XRTHOME)/src/tools

# Compiler flags

CFLAGS   = -g -Xc
CPPFLAGS = -I$(XRTHOME)/include -I$(TOOLSDIR) -D_ALL_SOURCE
LDSHAREFLAGS = -R$(XRTHOME)/lib-shared:$(LD_LIBRARY_PATH) \
	           -L$(XRTHOME)/lib-shared -L$(XRTHOME)/lib -L$(TOOLSDIR) -lxrtmstub
LDFLAGS  = -L$(XRTHOME)/lib  -L$(TOOLSDIR)
LDLIBS   = -ltools  -lxrtm -lxrt3d -lpdsutil -lXm -lMrm -lXpm -lXt -lX11 -lm -lsocket -lgen -lnsl -ldl -lw
XRT_AUTH = $(XRTHOME)/bin/xrt_auth

# Standard targets

all: $(PROGRAM)

shared:
	@$(MAKE) 'LDFLAGS=$(LDSHAREFLAGS)' 'XRT_AUTH=@echo' all

$(TOOLSDIR)/libtools.a:
	cd $(TOOLSDIR); make

$(PROGRAM): $(OBJECTS) 
	$(LINK) -o $@ $(OBJECTS) $(LDLIBS)
	$(XRT_AUTH) $@

clean:
	$(RM) $(OBJECTS) $(PROGRAM) $(GEN.used) core

install:
	-rm -f $(XRTHOME)/demo/common/$(PROGRAM)
	-cp $(PROGRAM) $(XRTHOME)/demo/common/$(PROGRAM)
	-chmod 755 $(XRTHOME)/demo/common/$(PROGRAM)

$(GEN.used): $(SOURCES.xrt)
	$(XRTHOME)/bin/xrt_gmf -a $(SOURCES.xrt)
	$(RM) $(GEN.unused)

profile.o: profile.h controls.h
controls.o: profile.h controls.h
Profile_xrt.o: Profile_xrt.h

# Inference rules

.c.o:
	$(CC) -c $<
