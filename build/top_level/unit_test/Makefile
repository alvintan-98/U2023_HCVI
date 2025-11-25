include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME:= ExecutableTest.ut

CPPSOURCES:= $(wildcard *.cpp)

CPPINCS:= \
    -isystem $(BOOST_DIR)/include \

LIBS:= \
    -lboost_unison_unit_test_framework \
    -lboost_unison_filesystem \
    
include /vobs/lc-comp/cosmos/environment/make/unittest.mk
