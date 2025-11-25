include /vobs/lc-comp/cosmos/environment/make/base.mk

# The reason ExprDepWithFails.cpp is not in the SRCS above is because we 
# do not want any failing tests in the unit test suite. This test is here to 
# provide an example of the output of a failing test. So if you want to see
# that you have to make it manually with

CPPSOURCES := \
		AdapterBoard.cpp \
		ErrorHandlerTest.cpp \
		ExprDep2PreSetup.cpp \
		ExprDep2PostSetup.cpp \
		ExprDependents1A.cpp \
		ExprDependents1.cpp \
		ExprDependents2.cpp \
		SoftwareTest.cpp \
		TestSessionDefault.cpp \
		TestSessionLegacy.cpp \
		TestSessionUno.cpp

include /vobs/lc-comp/cosmos/environment/make/sut.mk
