##############################################################################
#
# Copyright (c) 2000, KL GROUP INC.  All Rights Reserved.
# http://www.klgroup.com
#
# This software is the confidential and proprietary information of KL
# Group, Inc. ("Confidential Information").  You shall not disclose such
# Confidential Information and shall use it only in accordance with the
# terms of the license agreement you entered into with KL Group.
#
# KL GROUP MAKES NO REPRESENTATIONS OR WARRANTIES ABOUT THE SUITABILITY
# OF THE SOFTWARE, EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
# TO THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
# PURPOSE, OR NON-INFRINGEMENT. KL GROUP SHALL NOT BE LIABLE FOR ANY
# DAMAGES SUFFERED BY LICENSEE AS A RESULT OF USING, MODIFYING OR
# DISTRIBUTING THIS SOFTWARE OR ITS DERIVATIVES.
#
##############################################################################


#
#  SCCSID -- @(#)Makefile	4.2	00/03/21	KL Group Inc.
#

PCOPY    = cp -p
ICONSDIR = $(XRTHOME)/src/icons
CPPFLAGS = -I. -I$(XRTHOME)/include -I$(ICONSDIR) \
		-I$(OPENWINHOME)/include/pixrect -DMOTIF -DSYSV -DSOLARIS
CFLAGS   = -Xc -dalign $(CCOPTS) $(SHARE_FLAGS)

include Make.src_files

LIBPPOBJ  = $(LIBINVSRC:.c=.o) $(LIBPPSRC:.c=.o)
LIBPP     = xrtmprop
ILIBPP    = lib$(LIBPP).a
SLIBPP    = lib$(LIBPP).so

.PRECIOUS: $(ILIBPP) $(SLIBPP)

all: $(ILIBPP)

$(ILIBPP): $(LIBPPOBJ)
	ar rv $@ $?

shared_part2: $(LIBPPOBJ)
	ld -G -o $(SLIBPP) $(LIBPPOBJ)

shared:
	@$(MAKE) 'SHARE_FLAGS=-KPIC -DXRT_SHARED' shared_part2


$(LIBPPOBJ):  invent.h property.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $<

saber_src: $(LIBINVSRC) $(LIBPPSRC)
	#load $(CPPFLAGS) $(CFLAGS) $(LIBINVSRC) $(LIBPPSRC)

depend:
	maketd $(CPPFLAGS) $(LIBINVSRC) $(LIBPPSRC)

clean:
	rm -f $(ILIBPP) $(SLIBPP) $(LIBPPOBJ) core

include Make.install
