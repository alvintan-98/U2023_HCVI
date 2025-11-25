include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := tmuDpin96PerformanceHUT.cpp
UTSO_SOURCES := tmuDpin96PerformanceLIB.cpp

UTSO_LIBS := \
	-lUTLSupport 
#

COPY_FILES += ./Patterns/pat1.uno
COPY_FILES += ./Patterns/pat1d.uno 
COPY_FILES += ./Patterns/pat2.uno 
COPY_FILES += ./Patterns/pat2d.uno 
COPY_FILES += ./Patterns/pat3.uno 
COPY_FILES += ./Patterns/pat3d.uno
COPY_FILES += ./Patterns/pat4.uno 
COPY_FILES += ./Patterns/pat4d.uno  
COPY_FILES += ./Patterns/pat5.uno 
COPY_FILES += ./Patterns/pat5d.uno
COPY_FILES += tmuDpin96Performance.una
COPY_FILES += README.txt
COPY_FILES += adapterBoard.uno

CPPDEFS := -DC_PLUSPLUS -DDEBUG_BUILD -DENVISION_TC -DPHASE_EXEC_TOOLS -DDIAMOND_LINUX

CPPINCS := \
	-isystem $(BOOST_DIR)/include 

include /vobs/lc-comp/cosmos/environment/make/hut.mk