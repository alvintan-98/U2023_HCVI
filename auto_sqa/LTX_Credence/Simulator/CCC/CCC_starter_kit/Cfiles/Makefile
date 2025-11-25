##############################################################################
# You may need as many as 5 versions of a Cadence Calling C (CCC) library
# depending on, which LTX OS it will be used with and on which platform (sun/linux)
# it will be executed
#
# If it to be used with any release R12 and higher that is running on a SUN workstation,
# it must be compiled with a sun workshop6 compiler on a workstation running Solaris 8. 
#     Note: It is possible to use the gnu compiler if there are no C++ functions that 
#           are called from Cadence. This means the fftw library cannot be used.
#
# If it is to be used with any release that is running on a Linux platform,
# it must be compiled with the GNU compiler while running on a Linux workstation.
#
# In addition, the LTX_CADENCE_C_STRUCT structure was changed slightly in
# R14.3 to allow for more data types to be passed to a CCC library and to allow 
# a CCC library function to be executed as part of a background Cadence procedure,
# Therefore, you need to compile using a different c_library_h file for libraries
# to be used prior to R14.3 and those used with R14.3.0 and later.
#
# This make file provides for the 4 library versions with 4 targets:
#
#      solaris_r12:   For use with R12.0.0 - R14.2.x on Sun paltform
#      solaris_r14_3: For use with R14.3.0 and beyond on Sun platform
#      linux_r12:     For use with R14.2.0 - R14.2.x on Linux platform
#      linux_14_3:    For use with R14.3 and beyond on Linux platform
#
# By default it will build for Linux, and for R14.3 or higher.
#
# To use this Makefile you must:
#     -change CC, CCL to be paths to your workshop 6, and linux gnu compilers respectively
#     -change SRCFILES to contain all of your source files
#     -change LIB_NAME to the name of your library.
#
# The Makefile will create different libraries named libMyLib with different
# .(dot) extensions to indicate their use.
#
# The verify.tp test program that comes with this package has code to determine
# which OS and Platform it is running on and then opens the appropriate library.
#######################################################################

CC=/user/tools/SUN/compilers/sparc-sun-solaris2.7/SUNWspro-6.2/bin/CC
CCL=/usr/bin/g++

SRCFILES=MyLibrary.c 

C_LIB=/user/tools/SUN/compilers/sparc-sun-solaris2.7/lib
C_LIBLINUX=/usr/lib

FFTW_LIB=/ltx/lib

LTX_INCLUDES=-I/ltx/include -I/ltx/customer/include -Iccc_includes

DEBUG= 
# For debugable build, remove pound sign from following line
DEBUG=-g

C_FLAGS=-G -mt -Bdynamic $(DEBUG)

LIBS=-lm -lltxfftw -lltxrfftw
LIBSLINUX=-lstdc++    -lm 

LIB_NAME = libMyLib

SolarisR12LibName    =  $(LIB_NAME).R12.so.0
SolarisR14_3_LibName =  $(LIB_NAME).R14.3.so.0

LinuxLibName         =  $(LIB_NAME).Linux.so.0
LinuxR14_3_LibName   =  $(LIB_NAME).LinuxR14.3.so.0

all \
linux_r14_3:
	$(CCL) -m32 -o $(LinuxR14_3_LibName) -fPIC -shared -DUSE_NS -DR14_3 -DLINUX_TARGET $(LTX_INCLUDES) -L $(C_LIBLINUX) -L $(FFTW_LIB) $(LIBSLINUX) $(SRCFILES) $(DEBUG)

linux_r12:
	$(CCL) -m32 -o $(LinuxLibName) -fPIC -shared -DUSE_NS -DLINUX_TARGET -L $(C_LIBLINUX) $(LTX_INCLUDES) -L $(FFTW_LIB) $(LIBSLINUX) $(SRCFILES) $(DEBUG) 

solaris_r14_3:
	$(CC) -g -o $(SolarisR14_3_LibName) $(C_FLAGS) -DUSE_NS -DR14_3 -DSUN_TARGET $(LTX_INCLUDES) -L $(FFTW_LIB) $(LIBS)  $(SRCFILES)  

solaris_r12:
	$(CC)  -o $(SolarisR12LibName) $(C_FLAGS) -DUSE_NS -DSUN_TARGET $(LTX_INCLUDES) -L $(FFTW_LIB) $(LIBS)  $(SRCFILES) 

clean:
	rm -rf $(SolarisR12LibName)
	rm -rf $(LinuxLibName)
	rm -rf $(LinuxR14_3_LibName)
	rm -rf $(LinuxR14_3_LinuxLibName)
