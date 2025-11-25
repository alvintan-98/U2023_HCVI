#------------------------------------------------------------------------------
#
# Include this makefile if you need to build an SUT.
#
#------------------------------------------------------------------------------

LIBS := $(LIBS) -lLTXsoftwareUT 
TEST_TYPE := SUT

include /vobs/lc-comp/cosmos/environment/make/e_or_sut.mk
