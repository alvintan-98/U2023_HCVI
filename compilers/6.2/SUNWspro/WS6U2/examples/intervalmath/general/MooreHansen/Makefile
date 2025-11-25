#  Copyright 2000, 2001 Sun Microsystems, Inc. All Rights Reserved
#

FLAGS =-xia

.KEEP_STATE:

all:  dennis multiple multiple_x3 shacham 

dennis:
	f95 $(FLAGS) -o $(@F) dennis.f90

multiple:
	f95 $(FLAGS) -o $(@F) multiple.f90

multiple_x3:
	f95 $(FLAGS) -o $(@F) multiple_x3.f90

shacham:
	f95 $(FLAGS) -o $(@F) shacham.f90

clean:
	@rm -rf dennis multiple multiple \
		multiple_x3 shacham tags *~ *%

recompile: clean all
