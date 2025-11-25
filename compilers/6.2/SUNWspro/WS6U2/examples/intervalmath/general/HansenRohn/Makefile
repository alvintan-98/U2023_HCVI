#  Copyright 2000, 2001 Sun Microsystems, Inc. All Rights Reserved
#


.KEEP_STATE:

all:  hansenrohn

hansenrohn:
	f95 -xia -o $(@F) $(@F).f90

clean:
	@rm -rf hansenrohn tags *.mod *~ *%

recompile: clean all
