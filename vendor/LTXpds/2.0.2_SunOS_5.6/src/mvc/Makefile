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
#  SCCSID -- @(#)Makefile	1.8 00/03/22 KL Group Inc.
#

include Make.src_files

PCOPY    = cp -p
CPPFLAGS = -I. -I$(XRTHOME)/include -I../xpm -I../xrtpw -DSOLARIS -DSYSV

CFLAGS = -Xc -dalign $(CCOPTS)
FILTER_FLAGS = -UOLIT -DMOTIF -U__QNX__

LIBOBJ = ${LIBSRC:.c=.o}
LIB    = xrtmvc
ILIB   = lib$(LIB).a

.PRECIOUS: $(ILIB)

all: $(ILIB)

$(ILIB): $(LIBOBJ)
	ar rv $@ $? 

clean::
	rm -f $(ILIB) $(LIBOBJ) core

include Make.install


tags: $(LIBSRC) $(LIBHDR)
	etags $(LIBSRC) $(LIBHDR)
