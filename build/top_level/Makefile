include /vobs/lc-comp/cosmos/environment/make/base.mk

postbuild::
	make_top_level.py

runtest::
	make_top_level.py -unit_test

COPY_SOURCES := executable.py
COPY_DEST := $(TARGET_BASE)/common/scripts

include /vobs/lc-comp/cosmos/environment/make/copy.mk
