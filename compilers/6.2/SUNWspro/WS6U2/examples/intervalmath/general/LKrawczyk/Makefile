#  Copyright 2000, 2001 Sun Microsystems, Inc. All Rights Reserved
#

.KEEP_STATE:

all:  lkrawczyk

lkrawczyk:
	f95 -xia -o $(@F) $(@F).f90

clean:
	@rm -rf lkrawczyk tags *~ *%

recompile: clean all
