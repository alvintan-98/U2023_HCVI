FFLAGS =-xF -g -sb -silent
F90FLAGS =-g -db

.KEEP_STATE:

all:  slinpack slinpackf90

slinpack:
	$(LINK.f) -o $(@F) slinpack.f

slinpackf90:
	$(LINK.f90) -o slinpackf90 slinpack.f

clean:
	@rm -rf slinpack slinpackf90 tags .sb *.T *~ *%

recompile: clean all
