#------------------------------------------------------------------------------
# Directory inter-dependencies for the library phase.
# Add any explicit dependencies here.
#------------------------------------------------------------------------------

# MethodCompiler depends on static libltx_com.a library
/vobs/objects/method_interface/unit_test/enum_ref_libraries/library:  /vobs/src/tools/MethodCompiler/library
/vobs/diags/common/support/library: /vobs/diags/libdiags/library
/vobs/diags/instruments/library: /vobs/diags/libdiags/library
/vobs/diags/utso/DcvController/library: /vobs/diags/libdiags/library /vobs/diags/DCVDatalog/library
/vobs/idrivers/config/dmd_config/library: /vobs/dmd/distribution/stargen_2.6/lib/library
/vobs/diags/utso/library: /vobs/diags/libdiags/library /vobs/diags/DCVDatalog/library
/vobs/idrivers/digital/apps/library: /vobs/lc-comp/core/corelib/library
/vobs/idrivers/digital/apps/library: /vobs/objects/library
/vobs/idrivers/serdes/diag/library: /vobs/idrivers/vi/apps/library
/vobs/idrivers/system/diag/library:  /vobs/lc-comp/cosmos/cap/worker/library
/vobs/idrivers/system/diag/library: /vobs/lc-comp/cosmos/cap/worker/library
/vobs/ima/system/src/consolidator/library: /vobs/ima/system/src/consolidator/stdf/libstdf4/Sources/library 
/vobs/lc-comp/core/corelib/library:  /vobs/lc-comp/cosmos/cosmlib/library
/vobs/ltx_ui/evxa/library: /vobs/ltx_mtp/mtplib/library /vobs/ltx_libs/xclasslib/library /vobs/ltx_libs/classlib/library /vobs/ltx_libs/util/library
/vobs/ltx_ui/evxaSingle/library: /vobs/ltx_mtp/mtplib/library
/vobs/methods/datalog/library: /vobs/src/tools/MethodCompiler/library
/vobs/methods/system_enums/library: /vobs/src/tools/MethodCompiler/library
/vobs/methods/test/library: /vobs/src/tools/MethodCompiler/library
/vobs/methods/SureTest/library: /vobs/src/tools/MethodCompiler/library
/vobs/methods/bifs/library: /vobs/src/tools/MethodCompiler/library
/vobs/objects/diag_support/methods/library: /vobs/src/tools/MethodCompiler/library
/vobs/source/csg/library: /vobs/ltx_ui/evxa/library
/vobs/src/phase_tpa/library: /vobs/testscape/Source/IDrivers/library
/vobs/src/phase_exec_lib_hw/library: /vobs/src/diags/timecal/FX1/library /vobs/src/diags/patternParser/FX1/library
/vobs/src/tools/MethodCompiler/library: /vobs/src/phase_ltx_com/library
/vobs/sys/unit_test/version1.2/ltx/linux/ltx_util/library: /vobs/ltx_ui/evxa/library
/vobs/sys/unit_test/version1.2/ltx/linux/ltx_util/agut/library: /vobs/sys/unit_test/utils/library
/vobs/sys/unit_test/version1.2/ltx/linux/ltx_util/eut/library: /vobs/sys/unit_test/utils/library
/vobs/sys/unit_test/version1.2/ltx/linux/ltx_util/sut/library: /vobs/sys/unit_test/utils/library
/vobs/idrivers/support_lib/chez_digital/library: /vobs/idrivers/support_lib/chez_config/library
/vobs/idrivers/config/phx_chezpin/library: /vobs/idrivers/support_lib/chez_digital/library
/vobs/idrivers/config/phx_hvvi/library: /vobs/idrivers/config/xseries_hvvi/library
/vobs/idrivers/config/phx_qfvi/library: /vobs/idrivers/config/xseries_qfvi/library
/vobs/ui/DevelopmentTool/library: /vobs/objects/library 
/vobs/ui/DevelopmentTool/Plugin/library: /vobs/objects/library
/vobs/ui/DevelopmentTool/Plugin/library: /vobs/source/plugins/common/manager/library
/vobs/diags/utso/library: /vobs/cx_test_programs/Maintenance/DutSiteCommon/library
/vobs/lc-comp/csg_core/dsp/legacy/dspif/library: /vobs/src/tools/awt/library
/vobs/source/plugins/tailor_3p_instruments/ltxc_phx_ucst/config/library: /vobs/source/plugins/tailor_3p_instruments/ltxc_phx_ucst/support/config/library
/vobs/source/plugins/tailor_3p_instruments/ltxc_phx_ucst/idriver/library: /vobs/source/plugins/tailor_3p_instruments/ltxc_phx_ucst/support/config/library
/vobs/source/plugins/tailor_3p_instruments/ltxc_phx_ucst/adriver/library: /vobs/source/plugins/tailor_3p_instruments/ltxc_phx_ucst/idriver/library
/vobs/source/plugins/tailor_3p_instruments/ltxc_phx_ucst/diag/library: /vobs/source/plugins/tailor_3p_instruments/ltxc_phx_ucst/adriver/library
/vobs/src/tools/awt/library: /vobs/sys/libsys/library
