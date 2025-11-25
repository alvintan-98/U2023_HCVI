#  Copyright 2000, 2001 Sun Microsystems, Inc. All Rights Reserved
#

.KEEP_STATE:

all:  rump

rump:
	f95 -xia -o $(@F) $(@F).f90

clean:
	@rm -rf rump tags *.mod *~ *%

recompile: clean all
