#  Copyright (c) 2000, KL GROUP INC.  
#  ALL RIGHTS RESERVED 
# 
#  This file is provided for demonstration and educational uses only.
#  Permission to use, copy, modify and distribute this file for
#  any purpose and without fee is hereby granted, provided that the
#  above copyright notice and this permission notice appear in all
#  copies, and that the name of KL Group not be used in advertising
#  or publicity pertaining to this material without the specific,
#  prior written permission of an authorized representative of
#  KL Group.
# 
#  KL GROUP MAKES NO REPRESENTATIONS AND EXTENDS NO WARRANTIES, EX-
#  PRESS OR IMPLIED, WITH RESPECT TO THE SOFTWARE, INCLUDING, BUT
#  NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND
#  FITNESS FOR ANY PARTICULAR PURPOSE, AND THE WARRANTY AGAINST IN-
#  FRINGEMENT OF PATENTS OR OTHER INTELLECTUAL PROPERTY RIGHTS.  THE
#  SOFTWARE IS PROVIDED "AS IS", AND IN NO EVENT SHALL KL GROUP OR
#  ANY OF ITS AFFILIATES BE LIABLE FOR ANY DAMAGES, INCLUDING ANY
#  LOST PROFITS OR OTHER INCIDENTAL OR CONSEQUENTIAL DAMAGES 
#  RELATING TO THE USE OF THIS SOFTWARE.
#
#  SCCSID -- @(#)Makefile	2.2	00/03/22	KL Group Inc.
#

RM = rm -f
LINK = $(CC) $(CFLAGS) $(LDFLAGS)

PRODUCT = field
PROGRAM = printlocale
SOURCES = printlocale.c
OBJECTS = printlocale.o

# Compiler flags
CFLAGS = -DSOLARIS -DSYSV -DSVR4 -Dsun -Dsparc
CPPFLAGS = -Xc -dalign $(CCOPTS)
LDFLAGS =
LDLIBS = -lm

# Standard targets

all shared: $(PROGRAM) $(OBJECTS) 

$(PROGRAM): $(OBJECTS)
	$(LINK) -o $@ $(OBJECTS) $(LDLIBS)

clean:
	$(RM) $(OBJECTS) $(PROGRAM) core

install:
	-rm -f $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)
	-cp $(PROGRAM) $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)
	-chmod 755 $(XRTHOME)/demo/$(PRODUCT)/$(PROGRAM)

# Inference rules

.c.o:
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $<




