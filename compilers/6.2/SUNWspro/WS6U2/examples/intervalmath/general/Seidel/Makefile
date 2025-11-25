#  Copyright 2000, 2001 Sun Microsystems, Inc. All Rights Reserved
#

.KEEP_STATE:

all:  seidel

seidel:
	f95 -xia -o $(@F) $(@F).f90

clean:
	@rm -rf seidel tags *.mod *~ *%

recompile: clean all
