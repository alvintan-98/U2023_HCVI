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
#  SCCSID -- @(#)Makefile	4.16	00/03/22	KL Group Inc.
#

# Parameters.

PRODUCT = graph

PROGRAM = vmgraph
SOURCES.c = vmgraph.c vmstat_stuff.c ui.c print.c 
SOURCES.h = 
SOURCES.XRT = cpu.XRT flt.XRT pag.XRT
TOOLSDIR = $(XRTHOME)/src/tools
XRTLIB = $(XRTHOME)/lib/libxrtm.a

# Derived parameters.

SOURCES =\
	$(SOURCES.XRT) \
	$(SOURCES.c)   \
	$(SOURCES.h)

TARGETS.c = \
	$(SOURCES.XRT:%.XRT=%_xrt.c)

TARGETS.h = \
	$(SOURCES.XRT:%.XRT=%_xrt.h)

TARGETS.res = \
	$(SOURCES.XRT:%.XRT=%_xrt.res)

TARGETS = \
	$(TARGETS.c) \
	$(TARGETS.h) \
	$(TARGETS.res) 

OBJECTS = \
	$(SOURCES.c:%.c=%.o) \
	$(TARGETS.c:%.c=%.o) 

# Compiler flags

CFLAGS   += -g -Xc -dalign
CPPFLAGS += -DSOLARIS -Dsun -I$(XRTHOME)/include -I$(TOOLSDIR)
LDSHAREFLAGS = -R$(XRTHOME)/lib-shared:$(LD_LIBRARY_PATH) \
	           -L$(XRTHOME)/lib-shared -L$(XRTHOME)/lib -L$(TOOLSDIR) -lMrm -lxrtmstub
LDFLAGS  += -L$(XRTHOME)/lib  -L$(TOOLSDIR)
LDLIBS   += -ltools -lxrtm -lpdsutil -lXm -lXpm -lXt -lX11 \
			-lm -lsocket -lgen -lnsl -ldl -lw
XRT_AUTH = $(XRTHOME)/bin/xrt_auth

demo := CPPFLAGS += -DDEMO
demo := CFLAGS = -O

# Standard targets

all: beta
shared:
	@$(MAKE) 'LDFLAGS=$(LDSHAREFLAGS)' 'XRT_AUTH=@echo' all
beta demo: $(PROGRAM)
objects: $(SOURCES.c) $(TARGETS.c) $(TARGETS.h) $(OBJECTS)
sources: $(SOURCES)
targets: $(SOURCES) $(TARGETS)

$(TOOLSDIR)/libtools.a:
		cd $(TOOLSDIR); make

$(PROGRAM): $(SOURCES.c) $(TARGETS.c) $(TARGETS.h) $(OBJECTS) \
			$(TOOLSDIR)/libtools.a 
	$(LINK.c) -o $@ $(OBJECTS) $(LDLIBS)
	$(XRT_AUTH) $@

%_xrt.c + %_xrt.h + %_xrt.res + %_xrt_main.c: %.XRT
	$(XRTHOME)/bin/xrt_gmf -a $*

clean:
	$(RM) $(PROGRAM) $(TARGETS) $(OBJECTS) $(SOURCES.XRT:%.XRT=%_xrt_main.c) \
	$(SOURCES.XRT:%.XRT=%_xrt.make) core

install:
	-rm -f $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)
	-cp $(PROGRAM) $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)
	-chmod 755 $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)
