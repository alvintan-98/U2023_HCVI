# Makefile for the toolslib object files
#
#
# OSREV evaluates to '4' or '5' for SunOS and to nothing for HP-UX
#
OSREV:sh = uname -r | awk -F. '{print $1}' | sed -e 's@[a-zA-Z]@@'
#
# OSNAME evaluates to 'sun' for SunOS and to 'hp' for HP-UX
#
OSNAME:sh = uname -s | sed -e 's@SunOS@sun@' -e 's@HP-UX@hp@'
OS = $(OSNAME)$(OSREV)

CC_sun4=acc
CC_sun5=cc
CC_hp  =cc
CC	   =$(CC_$(OS))

#default CFLAGS
CFLAGS_sun4	  =-O2 -cg89 -Xc -vc
CFLAGS_sun5	  =-xO2 -xcg89 -Xc -v -xlibmil -xlibmieee
CFLAGS_hp	  =
CFLAGS		  = $(CFLAGS_$(OS))

CPPFLAGS_sun4 = -D_NI_sparc_=1
CPPFLAGS_sun5 = -D_NI_sparc_=2
CPPFLAGS	  = $(CPPFLAGS_$(OS))

INCLUDES	  = -I../include -I../include/unixansi -Itoolbox -Icustctrl -Icustctrl/custsupp

#------------------------------
# Rule for making .o files from .c files
#------------------------------
.c.o:
		$(CC) $(CFLAGS) $(CPPFLAGS) $(INCLUDES) -o $@ -c $<

OBJS =	custctrl/animate.o \
		custctrl/pwctrl.o \
		custctrl/scroll.o \
		custctrl/toolbar.o \
        custctrl/easytab.o \
        custctrl/movectrl.o \
		custctrl/custsupp/custsupp.o \
		custctrl/custsupp/ckeztab.o \
		printing/prthires.o \
		toolbox/inifile.o \
		toolbox/regexpr.o \
		toolbox/toolbox.o

SRCS =	custctrl/animate.c \
		custctrl/pwctrl.c \
		custctrl/scroll.c \
		custctrl/toolbar.c \
        custctrl/easytab.c \
        custctrl/movectrl.c \
		custctrl/custsupp/custsupp.c \
		custctrl/custsupp/ckeztab.c \
		printing/prthires.c \
		toolbox/inifile.c \
		toolbox/regexpr.c \
		toolbox/toolbox.c


all: $(OBJS)

depend:
		makedepend $(CFLAGS) $(CPPFLAGS) $(INCLUDES) $(SRCS)

clean:
		$(RM) $(OBJS)

# DO NOT DELETE THIS LINE -- make depend depends on it.

custctrl/animate.o: ../include/formatio.h
# ../include/formatio.h includes:
#	cvidef.h
#	cvirte.h
custctrl/animate.o: ../include/cvidef.h ../include/cvirte.h
# ../include/cvirte.h includes:
#	cvidef.h
custctrl/animate.o: ../include/utility.h
# ../include/utility.h includes:
#	cvidef.h
#	cvirte.h
custctrl/animate.o: ../include/ansi_c.h
# ../include/ansi_c.h includes:
#	assert.h
#	ctype.h
#	errno.h
#	float.h
#	limits.h
#	locale.h
#	math.h
#	setjmp.h
#	signal.h
#	stdarg.h
#	stddef.h
#	stdio.h
#	stdlib.h
#	string.h
#	time.h
custctrl/animate.o: ../include/unixansi/assert.h
# ../include/unixansi/assert.h includes:
#	cvidef.h
#	cvirte.h
custctrl/animate.o: ../include/unixansi/ctype.h
# ../include/unixansi/ctype.h includes:
#	cvidef.h
#	cvirte.h
custctrl/animate.o: ../include/unixansi/errno.h
# ../include/unixansi/errno.h includes:
#	cvidef.h
#	cvirte.h
#	sys/errno.h
custctrl/animate.o: /usr/include/sys/errno.h ../include/unixansi/float.h
# ../include/unixansi/float.h includes:
#	cvidef.h
#	cvirte.h
custctrl/animate.o: ../include/unixansi/limits.h
# ../include/unixansi/limits.h includes:
#	cvidef.h
#	cvirte.h
custctrl/animate.o: ../include/unixansi/locale.h
# ../include/unixansi/locale.h includes:
#	cvidef.h
#	cvirte.h
custctrl/animate.o: ../include/unixansi/math.h
# ../include/unixansi/math.h includes:
#	cvidef.h
#	cvirte.h
custctrl/animate.o: ../include/unixansi/setjmp.h
# ../include/unixansi/setjmp.h includes:
#	cvidef.h
#	cvirte.h
custctrl/animate.o: ../include/unixansi/signal.h
# ../include/unixansi/signal.h includes:
#	cvidef.h
#	cvirte.h
custctrl/animate.o: ../include/unixansi/stdarg.h
# ../include/unixansi/stdarg.h includes:
#	cvidef.h
#	cvirte.h
custctrl/animate.o: ../include/unixansi/stddef.h
# ../include/unixansi/stddef.h includes:
#	cvidef.h
#	cvirte.h
custctrl/animate.o: ../include/unixansi/stdio.h
# ../include/unixansi/stdio.h includes:
#	cvidef.h
#	cvirte.h
custctrl/animate.o: ../include/unixansi/stdlib.h
# ../include/unixansi/stdlib.h includes:
#	cvidef.h
#	cvirte.h
custctrl/animate.o: ../include/unixansi/string.h
# ../include/unixansi/string.h includes:
#	cvidef.h
#	cvirte.h
custctrl/animate.o: ../include/unixansi/time.h
# ../include/unixansi/time.h includes:
#	cvidef.h
#	cvirte.h
custctrl/animate.o: ../include/userint.h
# ../include/userint.h includes:
#	cvidef.h
#	cvirte.h
custctrl/animate.o: toolbox/toolbox.h
# toolbox/toolbox.h includes:
#	userint.h
#	ansi_c.h
custctrl/animate.o: custctrl/animate.h
# custctrl/animate.h includes:
#	cvidef.h
custctrl/pwctrl.o: ../include/formatio.h ../include/cvidef.h
custctrl/pwctrl.o: ../include/cvirte.h ../include/utility.h
custctrl/pwctrl.o: ../include/ansi_c.h ../include/unixansi/assert.h
custctrl/pwctrl.o: ../include/unixansi/ctype.h ../include/unixansi/errno.h
custctrl/pwctrl.o: /usr/include/sys/errno.h ../include/unixansi/float.h
custctrl/pwctrl.o: ../include/unixansi/limits.h ../include/unixansi/locale.h
custctrl/pwctrl.o: ../include/unixansi/math.h ../include/unixansi/setjmp.h
custctrl/pwctrl.o: ../include/unixansi/signal.h ../include/unixansi/stdarg.h
custctrl/pwctrl.o: ../include/unixansi/stddef.h ../include/unixansi/stdio.h
custctrl/pwctrl.o: ../include/unixansi/stdlib.h ../include/unixansi/string.h
custctrl/pwctrl.o: ../include/unixansi/time.h ../include/userint.h
custctrl/pwctrl.o: toolbox/toolbox.h custctrl/pwctrl.h
# custctrl/pwctrl.h includes:
#	cvidef.h
custctrl/scroll.o: ../include/userint.h ../include/cvidef.h
custctrl/scroll.o: ../include/cvirte.h ../include/ansi_c.h
custctrl/scroll.o: ../include/unixansi/assert.h ../include/unixansi/ctype.h
custctrl/scroll.o: ../include/unixansi/errno.h /usr/include/sys/errno.h
custctrl/scroll.o: ../include/unixansi/float.h ../include/unixansi/limits.h
custctrl/scroll.o: ../include/unixansi/locale.h ../include/unixansi/math.h
custctrl/scroll.o: ../include/unixansi/setjmp.h ../include/unixansi/signal.h
custctrl/scroll.o: ../include/unixansi/stdarg.h ../include/unixansi/stddef.h
custctrl/scroll.o: ../include/unixansi/stdio.h ../include/unixansi/stdlib.h
custctrl/scroll.o: ../include/unixansi/string.h ../include/unixansi/time.h
custctrl/scroll.o: custctrl/scroll.h
# custctrl/scroll.h includes:
#	userint.h
custctrl/toolbar.o: ../include/utility.h ../include/cvidef.h
custctrl/toolbar.o: ../include/cvirte.h ../include/ansi_c.h
custctrl/toolbar.o: ../include/unixansi/assert.h ../include/unixansi/ctype.h
custctrl/toolbar.o: ../include/unixansi/errno.h /usr/include/sys/errno.h
custctrl/toolbar.o: ../include/unixansi/float.h ../include/unixansi/limits.h
custctrl/toolbar.o: ../include/unixansi/locale.h ../include/unixansi/math.h
custctrl/toolbar.o: ../include/unixansi/setjmp.h ../include/unixansi/signal.h
custctrl/toolbar.o: ../include/unixansi/stdarg.h ../include/unixansi/stddef.h
custctrl/toolbar.o: ../include/unixansi/stdio.h ../include/unixansi/stdlib.h
custctrl/toolbar.o: ../include/unixansi/string.h ../include/unixansi/time.h
custctrl/toolbar.o: ../include/userint.h toolbox/toolbox.h custctrl/toolbar.h
# custctrl/toolbar.h includes:
#	cvidef.h
#	toolbox.h
custctrl/easytab.o: ../include/utility.h ../include/cvidef.h
custctrl/easytab.o: ../include/cvirte.h ../include/userint.h
custctrl/easytab.o: toolbox/toolbox.h ../include/ansi_c.h
custctrl/easytab.o: ../include/unixansi/assert.h ../include/unixansi/ctype.h
custctrl/easytab.o: ../include/unixansi/errno.h /usr/include/sys/errno.h
custctrl/easytab.o: ../include/unixansi/float.h ../include/unixansi/limits.h
custctrl/easytab.o: ../include/unixansi/locale.h ../include/unixansi/math.h
custctrl/easytab.o: ../include/unixansi/setjmp.h ../include/unixansi/signal.h
custctrl/easytab.o: ../include/unixansi/stdarg.h ../include/unixansi/stddef.h
custctrl/easytab.o: ../include/unixansi/stdio.h ../include/unixansi/stdlib.h
custctrl/easytab.o: ../include/unixansi/string.h ../include/unixansi/time.h
custctrl/easytab.o: custctrl/easytab.h
# custctrl/easytab.h includes:
#	userint.h
#	toolbox.h
custctrl/movectrl.o: ../include/userint.h ../include/cvidef.h
custctrl/movectrl.o: ../include/cvirte.h toolbox/toolbox.h
custctrl/movectrl.o: ../include/ansi_c.h ../include/unixansi/assert.h
custctrl/movectrl.o: ../include/unixansi/ctype.h ../include/unixansi/errno.h
custctrl/movectrl.o: /usr/include/sys/errno.h ../include/unixansi/float.h
custctrl/movectrl.o: ../include/unixansi/limits.h
custctrl/movectrl.o: ../include/unixansi/locale.h ../include/unixansi/math.h
custctrl/movectrl.o: ../include/unixansi/setjmp.h
custctrl/movectrl.o: ../include/unixansi/signal.h
custctrl/movectrl.o: ../include/unixansi/stdarg.h
custctrl/movectrl.o: ../include/unixansi/stddef.h ../include/unixansi/stdio.h
custctrl/movectrl.o: ../include/unixansi/stdlib.h
custctrl/movectrl.o: ../include/unixansi/string.h ../include/unixansi/time.h
custctrl/movectrl.o: custctrl/movectrl.h
# custctrl/movectrl.h includes:
#	cvidef.h
custctrl/movectrl.o: toolbox/inifile.h
# toolbox/inifile.h includes:
#	toolbox.h
custctrl/movectrl.o: custctrl/custsupp/custsupp.h
# custctrl/custsupp/custsupp.h includes:
#	inifile.h
#	toolbox.h
custctrl/custsupp/custsupp.o: ../include/utility.h ../include/cvidef.h
custctrl/custsupp/custsupp.o: ../include/cvirte.h ../include/ansi_c.h
custctrl/custsupp/custsupp.o: ../include/unixansi/assert.h
custctrl/custsupp/custsupp.o: ../include/unixansi/ctype.h
custctrl/custsupp/custsupp.o: ../include/unixansi/errno.h
custctrl/custsupp/custsupp.o: /usr/include/sys/errno.h
custctrl/custsupp/custsupp.o: ../include/unixansi/float.h
custctrl/custsupp/custsupp.o: ../include/unixansi/limits.h
custctrl/custsupp/custsupp.o: ../include/unixansi/locale.h
custctrl/custsupp/custsupp.o: ../include/unixansi/math.h
custctrl/custsupp/custsupp.o: ../include/unixansi/setjmp.h
custctrl/custsupp/custsupp.o: ../include/unixansi/signal.h
custctrl/custsupp/custsupp.o: ../include/unixansi/stdarg.h
custctrl/custsupp/custsupp.o: ../include/unixansi/stddef.h
custctrl/custsupp/custsupp.o: ../include/unixansi/stdio.h
custctrl/custsupp/custsupp.o: ../include/unixansi/stdlib.h
custctrl/custsupp/custsupp.o: ../include/unixansi/string.h
custctrl/custsupp/custsupp.o: ../include/unixansi/time.h ../include/userint.h
custctrl/custsupp/custsupp.o: toolbox/toolbox.h custctrl/custsupp/custsupp.h
custctrl/custsupp/custsupp.o: toolbox/inifile.h
printing/prthires.o: ../include/userint.h ../include/cvidef.h
printing/prthires.o: ../include/cvirte.h ../include/ansi_c.h
printing/prthires.o: ../include/unixansi/assert.h ../include/unixansi/ctype.h
printing/prthires.o: ../include/unixansi/errno.h /usr/include/sys/errno.h
printing/prthires.o: ../include/unixansi/float.h ../include/unixansi/limits.h
printing/prthires.o: ../include/unixansi/locale.h ../include/unixansi/math.h
printing/prthires.o: ../include/unixansi/setjmp.h
printing/prthires.o: ../include/unixansi/signal.h
printing/prthires.o: ../include/unixansi/stdarg.h
printing/prthires.o: ../include/unixansi/stddef.h ../include/unixansi/stdio.h
printing/prthires.o: ../include/unixansi/stdlib.h
printing/prthires.o: ../include/unixansi/string.h ../include/unixansi/time.h
printing/prthires.o: printing/prthires.h
# printing/prthires.h includes:
#	cvidef.h
toolbox/inifile.o: ../include/ansi_c.h ../include/unixansi/assert.h
toolbox/inifile.o: ../include/cvidef.h ../include/cvirte.h
toolbox/inifile.o: ../include/unixansi/ctype.h ../include/unixansi/errno.h
toolbox/inifile.o: /usr/include/sys/errno.h ../include/unixansi/float.h
toolbox/inifile.o: ../include/unixansi/limits.h ../include/unixansi/locale.h
toolbox/inifile.o: ../include/unixansi/math.h ../include/unixansi/setjmp.h
toolbox/inifile.o: ../include/unixansi/signal.h ../include/unixansi/stdarg.h
toolbox/inifile.o: ../include/unixansi/stddef.h ../include/unixansi/stdio.h
toolbox/inifile.o: ../include/unixansi/stdlib.h ../include/unixansi/string.h
toolbox/inifile.o: ../include/unixansi/time.h ../include/userint.h
toolbox/inifile.o: ../include/utility.h ../include/formatio.h
toolbox/inifile.o: toolbox/toolbox.h toolbox/inifile.h
toolbox/regexpr.o: ../include/ansi_c.h ../include/unixansi/assert.h
toolbox/regexpr.o: ../include/cvidef.h ../include/cvirte.h
toolbox/regexpr.o: ../include/unixansi/ctype.h ../include/unixansi/errno.h
toolbox/regexpr.o: /usr/include/sys/errno.h ../include/unixansi/float.h
toolbox/regexpr.o: ../include/unixansi/limits.h ../include/unixansi/locale.h
toolbox/regexpr.o: ../include/unixansi/math.h ../include/unixansi/setjmp.h
toolbox/regexpr.o: ../include/unixansi/signal.h ../include/unixansi/stdarg.h
toolbox/regexpr.o: ../include/unixansi/stddef.h ../include/unixansi/stdio.h
toolbox/regexpr.o: ../include/unixansi/stdlib.h ../include/unixansi/string.h
toolbox/regexpr.o: ../include/unixansi/time.h toolbox/toolbox.h
toolbox/regexpr.o: ../include/userint.h toolbox/regexpr.h
# toolbox/regexpr.h includes:
#	toolbox.h
toolbox/toolbox.o: ../include/ansi_c.h ../include/unixansi/assert.h
toolbox/toolbox.o: ../include/cvidef.h ../include/cvirte.h
toolbox/toolbox.o: ../include/unixansi/ctype.h ../include/unixansi/errno.h
toolbox/toolbox.o: /usr/include/sys/errno.h ../include/unixansi/float.h
toolbox/toolbox.o: ../include/unixansi/limits.h ../include/unixansi/locale.h
toolbox/toolbox.o: ../include/unixansi/math.h ../include/unixansi/setjmp.h
toolbox/toolbox.o: ../include/unixansi/signal.h ../include/unixansi/stdarg.h
toolbox/toolbox.o: ../include/unixansi/stddef.h ../include/unixansi/stdio.h
toolbox/toolbox.o: ../include/unixansi/stdlib.h ../include/unixansi/string.h
toolbox/toolbox.o: ../include/unixansi/time.h ../include/userint.h
toolbox/toolbox.o: ../include/utility.h ../include/formatio.h
toolbox/toolbox.o: toolbox/toolbox.h
