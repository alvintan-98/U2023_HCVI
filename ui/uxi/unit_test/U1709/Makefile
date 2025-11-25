include /vobs/build/make/base.mk
include /vobs/build/make/siblings.mk

ifneq "$(OS_NAME)" "CentOS_6.2"
buildtest:: test_program/AppLib.cpp test_program/test.una 
	/opt/ltx/releases/U1709/$(ARCH_NAME)/bin/MethodCompiler -f test_program/test.una
endif

test_program/AppLib.cpp: ../latest/test_program/AppLib.cpp
	$(copy-file)

test_program/test.una: ../latest/test_program/test.una
	$(copy-file)

clean::
	$(RM) -rf test_program/build
