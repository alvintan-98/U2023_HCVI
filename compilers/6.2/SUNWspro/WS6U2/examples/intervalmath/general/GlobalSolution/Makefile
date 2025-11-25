#  Copyright 2000, 2001 Sun Microsystems, Inc. All Rights Reserved
#

.KEEP_STATE:

all:  glosol

glosol:
	f95 -xia -o $(@F) $(@F).f90

clean:
	@rm -rf glosol tags *~ *%

recompile: clean all
