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
#  SCCSID -- @(#)Makefile	1.4	96/12/10	KL Group Inc.
#

MAKEFILE = Makefile
PRODUCT  = common

SUBDIRS	= \
	spreadsheet \
	iconviewer \
	graph_editor \
	mvc \
	surface_editor \
	profile \
	table_entry

first: all

all clean shared install:
	@for i in ${SUBDIRS}; do \
	(	echo "<<< Descending into directory: $$i >>>"; \
		cd $$i; \
		make  -f $(MAKEFILE) PRODUCT=$(PRODUCT) $@; \
		cd ..; \
	); done
	if [ $@ = "install" ]; then cp README $(XRTHOME)/demo/$(PRODUCT); fi



