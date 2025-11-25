#------------------------------------------------------------------------------
# Directory inter-dependencies for the prebuild phase.
# Add any explicit dependencies here.
#------------------------------------------------------------------------------
/vobs/ima/system/src/SubflowSync/prebuild: /vobs/build/conan/prebuild
/vobs/ima/system/src/SubflowSync/prebuild: /vobs/build/conan/prebuild
/vobs/ltx_libs/install/Components/prebuild: /vobs/source/include/user/prebuild
/vobs/diags/instruments/cobt/prebuild: /vobs/idrivers/XDB/prebuild
/vobs/idrivers/XDB/DMD/prebuild: /vobs/idrivers/XDB/Boards/prebuild
/vobs/idrivers/XDB/Phoenix/prebuild: /vobs/idrivers/XDB/DMD/prebuild 
/vobs/idrivers/XDB/Phoenix/prebuild: /vobs/idrivers/XDB/Xseries/prebuild
/vobs/idrivers/XDB/Xseries/prebuild: /vobs/idrivers/XDB/Boards/prebuild
/vobs/lc-comp/csg_platform/unison/faproc/tcs/prebuild: /vobs/build/conan/prebuild
/vobs/ltx_drivers/cbit/prebuild: /vobs/ltx_drivers/prebuild
/vobs/ltx_drivers/msd/etic/prebuild: /vobs/ltx_drivers/prebuild
/vobs/ltx_libs/ce/prebuild: /vobs/ltx_libs/bld_tools/prebuild
/vobs/ltx_ui/ltx2/prebuild: /vobs/ltx_libs/bld_tools/prebuild
/vobs/ltx_ui/prebuild: /vobs/ltx_libs/bld_tools/prebuild
/vobs/ltx_ui/uxi2evxa/prebuild: /vobs/build/conan/prebuild
/vobs/source/plugins/tailor_3p_instruments/ltxc_phx_ucst/diag/prebuild: /vobs/idrivers/XDB/Phoenix/prebuild
/vobs/source/plugins/tailor_3p_instruments/ltxc_phx_viper/diag/prebuild: /vobs/idrivers/XDB/Phoenix/prebuild
/vobs/src/4gl/base/expr/prebuild: /vobs/src/gen_yxx_headers/prebuild
/vobs/src/4gl/object_load/prebuild: /vobs/src/gen_yxx_headers/prebuild
/vobs/src/program_data/containerLib/prebuild: /vobs/source/third_party/boost/prebuild
/vobs/src/tools/MethodCompiler/prebuild: /vobs/src/4gl/object_load/prebuild
/vobs/src/tools/PatternCompile/prebuild: /vobs/src/4gl/object_load/prebuild
/vobs/sys/unison_test/PUT/specifications/prebuild: /vobs/src/tools/MethodCompiler/prebuild
/vobs/ui/char/idl/prebuild: /vobs/build/conan/prebuild
/vobs/ui/unison_tools/engine/prebuild: /vobs/source/third_party/boost/prebuild
/vobs/ui/unison_tools/readers/ascii/prebuild: /vobs/src/4gl/object_load/prebuild
/vobs/ui/uxi/prebuild: /vobs/build/conan/prebuild
/vobs/ui/common/ui/lib/idl/prebuild: /vobs/build/conan/prebuild
/vobs/ui/common/qt/program_events_plugin/idl/prebuild: /vobs/build/conan/prebuild
/vobs/ui/uxi/prebuild: /vobs/source/third_party/python/prebuild
/vobs/src/tools/MethodCompiler/unit_test/prebuild: /vobs/src/tools/MethodCompiler/prebuild
/vobs/src/tools/MethodCompiler/unit_test/staticTestProg/prebuild: /vobs/src/tools/MethodCompiler/prebuild
/vobs/sys/preprocessor/prebuild: /vobs/source/include/user/prebuild
/vobs/ui/common/ui/lib/idl/prebuild: /vobs/build/conan/prebuild
/vobs/vars/uipc/prebuild: /vobs/build/conan/prebuild
/vobs/ui/ubi/prebuild: /vobs/build/conan/prebuild
/vobs/ui/uii/prebuild: /vobs/build/conan/prebuild
/vobs/ui/idl/prebuild: /vobs/build/conan/prebuild
/vobs/src/restricted_file_access/uipc/prebuild: /vobs/build/conan/prebuild
/vobs/stage0/qce/stgcore_qce/prebuild: /vobs/build/conan/prebuild
/vobs/sys/libsys/prebuild: /vobs/build/conan/prebuild
/vobs/ltx_libs/xclasslib/prebuild: /vobs/ltx_doc/help/prebuild
/vobs/sys/preprocessor/prebuild: /vobs/build/conan/prebuild
