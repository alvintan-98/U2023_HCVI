#------------------------------------------------------------------------------
# Directory inter-dependencies for the postbuile phase.
# Add any explicit dependencies here.
#------------------------------------------------------------------------------

/vobs/build/top_level/postbuild: /vobs/ltx_ui/cex/postbuild
/vobs/testscape/toolkit/postbuild: /vobs/testscape/Extm/postbuild
/vobs/ltx_drivers/cx/postbuild: /vobs/testscape/toolkit/postbuild
/vobs/diags/3pdi/postbuild: /vobs/idrivers/example/idrivers/vi_example/postbuild
/vobs/source/plugins/examples/AppsLibExample/unit_test: /vobs/source/plugins/examples/AppsLibExample
/vobs/ui/unison_tools/packages/unit_test/postbuild: /vobs/ui/unison_tools/CUSTOMER_DIR/postbuild
