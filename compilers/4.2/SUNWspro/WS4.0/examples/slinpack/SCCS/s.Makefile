h24279
s 00017/00000/00000
d D 1.1 96/05/21 12:47:23 jjw 1 0
c 
e
u
U
f b 
f e 0
t
T
I 1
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
E 1
