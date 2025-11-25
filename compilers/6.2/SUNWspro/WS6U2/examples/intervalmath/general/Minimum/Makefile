#  Copyright 2000, 2001 Sun Microsystems, Inc. All Rights Reserved
#

FLAGS =-xia

.KEEP_STATE:

TARGETS= branin chichinadze griewank2 hump_camel \
      rastrigin ratz 

all:  $(TARGETS)

branin:
	f95 $(FLAGS) -o $(@F) $(@F).f90

chichinadze:
	f95 $(FLAGS) -o $(@F) $(@F).f90

griewank2:
	f95 $(FLAGS) -o $(@F) $(@F).f90

hump_camel:
	f95 $(FLAGS) -o $(@F) $(@F).f90

rastrigin:
	f95 $(FLAGS) -o $(@F) $(@F).f90

ratz:
	f95 $(FLAGS) -o $(@F) $(@F).f90

clean:
	@rm -rf $(TARGETS) tags *~ *%

recompile: clean all
