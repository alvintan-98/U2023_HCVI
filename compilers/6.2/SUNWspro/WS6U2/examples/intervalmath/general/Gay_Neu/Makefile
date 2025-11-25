#  Copyright 2000, 2001 Sun Microsystems, Inc. All Rights Reserved
#

.KEEP_STATE:

all:  gay_neu

gay_neu:
	f95 -xia -o $(@F) gay_neu.f

clean:
	@rm -rf gay_neu tags *.mod *~ *%

recompile: clean all
