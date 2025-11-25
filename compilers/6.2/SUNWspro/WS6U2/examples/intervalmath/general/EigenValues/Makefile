#  Copyright 2000, 2001 Sun Microsystems, Inc. All Rights Reserved
#


.KEEP_STATE:

all:  eigen_sym

eigen_sym:
	f95 -xia -o $(@F) eigen_sym.f90

clean:
	@rm -rf eigen_sym tags *.mod *~ *%

recompile: clean all
