#  Copyright 2000, 2001 Sun Microsystems, Inc. All Rights Reserved
#

.KEEP_STATE:

all:  hull

hull:
	f95 -xia -o $(@F) $(@F).f90

clean:
	@rm -rf hull tags *.mod *~ *%

recompile: clean all
