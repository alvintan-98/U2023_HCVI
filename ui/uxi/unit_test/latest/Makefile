include /vobs/build/make/base.mk
include /vobs/build/make/siblings.mk

buildtest::
	/vobs/release/$(ARCH_NAME)/bin/MethodCompiler -f $(ARCH_NAME)_$(BUILD_BITS)/test_program/test.una 
	/vobs/release/$(ARCH_NAME)/bin/MethodCompiler -f $(ARCH_NAME)_$(BUILD_BITS)/production/ProductionTest.una 

COPY_SOURCES := SimpleTest.una test_program/test.una test_program/AppLib.cpp production/ProductionTest.una production/AppLib.cpp production/enVisionCoords.def program_session/OverlayTest.uno
COPY_DEST := /vobs/ui/uxi/unit_test/latest/$(ARCH_NAME)_$(BUILD_BITS)

include /vobs/lc-comp/cosmos/environment/make/copy.mk


clean::
	$(RM) -rf test_program/build
	$(RM) -rf production/build
