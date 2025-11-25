#  Copyright 2000, 2001 Sun Microsystems, Inc. All Rights Reserved
#

.KEEP_STATE:

all:  pi_gauss

pi_gauss:
	f95 -xia -o $(@F) $(@F).f90

clean:
	@rm -rf pi_gauss tags *.mod *~ *%

recompile: clean all
