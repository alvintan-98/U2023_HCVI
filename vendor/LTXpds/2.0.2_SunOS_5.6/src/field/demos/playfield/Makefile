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
#  SCCSID -- @(#)Makefile	2.4 	00/04/25 KL Group Inc.
#

RM = rm -f
PRODUCT=field
TOOLSDIR = $(XRTHOME)/src/tools
XRT_AUTH = $(XRTHOME)/bin/xrt_auth

CFLAGS       = $(CCOPTS) -Xc -dalign
CPPFLAGS     = -I$(XRTHOME)/include -I$(TOOLSDIR) -DSOLARIS -DSYSV
LDFLAGS      = -L$(XRTHOME)/lib -L$(TOOLSDIR)
LDSHAREFLAGS = -R$(XRTHOME)/lib-shared:$(LD_LIBRARY_PATH) \
	           -L$(XRTHOME)/lib-shared -L$(XRTHOME)/lib -L$(TOOLSDIR) -lMrm
LDLIBS       = -ltools -lxrtfield -lXm -lXt -lX11 -lm \
			   -lsocket -lgen -lnsl -ldl -lw

# Parameters

PROGRAM = play_field
SOURCES = main.c toggleBtns.c page.c int_specific.c string_specific.c \
		  float_specific.c currency_specific.c date_specific.c \
		  form_layout.c colour_box.c validation_box.c format_box.c \
		  callbacks.c help_box_tools.c resource_settings.c load_module.c \
		  save_module.c double_adjust.c conv_string.c values_box.c
OBJECTS = main.o toggleBtns.o page.o int_specific.o string_specific.o \
		  float_specific.o currency_specific.o date_specific.o \
		  form_layout.o colour_box.o validation_box.o format_box.o \
		  callbacks.o help_box_tools.o resource_settings.o load_module.o \
		  save_module.o double_adjust.o conv_string.o values_box.o

TARGETS = main 

all:	 $(PROGRAM)

shared:
	@$(MAKE) 'LDFLAGS=$(LDSHAREFLAGS)' 'XRT_AUTH=@echo' all

$(PROGRAM): $(OBJECTS) $(XRTHOME)/lib/libxrtfield.a
	$(CC) $(CFLAGS) $(CPPFLAGS) $(OBJECTS) $(LDFLAGS) $(LDLIBS) -o $@ 
	$(XRT_AUTH) $@

install:
	-rm -f $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)
	-cp $(PROGRAM) $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)
	-chmod 755 $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)

clean:
	$(RM) $(TARGETS) $(SOURCES:.c=.o) core

# Inference rules

.c.o:
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $<
