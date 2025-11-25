include /vobs/lc-comp/cosmos/environment/make/base.mk

# NOTE: The "-" preceding every command here ensures that they will all be run even if one fails.
# See SPR181655 for details. -brinaldo 2020-09-17

runtest::
	-check-unassigned-component-files-top-level -build $(TARGET_NAME) -buildNumber $(UTL_TPRA_BUILD_NUMBER) -runtest
	-check-unassigned-component-files -build $(TARGET_NAME) -buildNumber $(UTL_TPRA_BUILD_NUMBER) -runtest
	-check-sorted-files               -build $(TARGET_NAME) -runtest
	-check-calibration_revision       -build $(TARGET_NAME)  -buildNumber $(UTL_TPRA_BUILD_NUMBER) -runtest
	-check-include-vobs-path          -build $(TARGET_NAME) -runtest
	-check-bad-ltx-references         -build $(TARGET_NAME) -runtest

autocheck::
	-check-bad-files-in-component-lists -build $(TARGET_NAME)
	-check-calibration_revision         -build $(TARGET_NAME) -buildNumber $(UTL_TPRA_BUILD_NUMBER)
	-check-cdb-depends                  -build $(TARGET_NAME) -buildNumber $(UTL_TPRA_BUILD_NUMBER)
	-check-doxygen-stripped             -build $(TARGET_NAME) -buildNumber $(UTL_TPRA_BUILD_NUMBER)
	-check-instrument-headers           -build $(TARGET_NAME)
	-check-lib-bitsize                  -build $(TARGET_NAME) -buildNumber $(UTL_TPRA_BUILD_NUMBER)
	-check-library-and-executable-rpath -build $(TARGET_NAME) -buildNumber $(UTL_TPRA_BUILD_NUMBER)
	-check-plugin-info                  -build $(TARGET_NAME)
	-check-plugin-remnants              -build $(TARGET_NAME)
	-check-release-number               -build $(TARGET_NAME)
	-check-sorted-files                 -build $(TARGET_NAME)
	-check-symbolic-links               -build $(TARGET_NAME)
	-check-unassigned-component-files   -build $(TARGET_NAME) -buildNumber $(UTL_TPRA_BUILD_NUMBER)
	-check-using-namespace              -build $(TARGET_NAME)
	-check-bad-ltx-references           -build $(TARGET_NAME)
	-check-doc-xref-links               -build $(TARGET_NAME)
	-check-sqa-tests-rpath              -build $(TARGET_NAME)
	-check-unison-minor-version         -build $(TARGET_NAME)
	-check-python-shebangs              -build $(TARGET_NAME)
