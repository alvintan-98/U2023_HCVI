SPR174046 called for a diag status panel that reflects the calibration status of U1709.  This package delivers that capability.

SOURCE FILES
  Sources are in /vobs/diags/utils/unison-diag-status
  and in /vobs/ltx_libs/install/Packages/unison-diag-status
  See also /vobs/diags/utils/00.README.txt

PACKAGE CREATION

  As of April 9, 2024 packages are now created from within a view.  This is
  normally a nightly build view, but can be any view with the proper config
  spec seeing the correct versions under /vobs/diags/utils/unison-diag-status/.

  As user 'build' run the following:

  cd /vobs/ltx_libs/install/Packages/unison-diag-status/
  ./makerpm -v 10.0 -r 2
  rsync -av /tmp/rpmgen.12485/RPMS/x86_64/unison-diag-status-10.0-2.el7.x86_64.rpm /user/sw-opt/LTXCpkgs/unison-diag-status/

  After testing the RPM, sign the package:

  /user/tools/bld_utils/bin/signPkg /user/sw-opt/LTXCpkgs/unison-diag-status/unison-diag-status-10.0-2.el7.x86_64.rpm
  /user/tools/bld_utils/bin/sendfile /user/sw-opt/LTXCpkgs/unison-diag-status/

  HISTORICAL INFORMATION...

  Packages USED TO BE created in /user/tools/seti/Pkgs/unison-diag-status
  with the makerpm script.  Run "makerpm -h" for full usage.  Copy
  the latest sources to src directory

  For U1709, you will need to create 2 packages.  One for C6 and one for C7.
  The RPMs will be denoted with "el6" or "el7" as part of their name.  This
  means "Enterprise Linux 6(el6)" eg.

PACKAGE INSTALLATION NOTES
  Packages should be installed on a machine with a locally installed OS.
  Make sure that /opt/ltx/releases is *NOT* pointing to the network location
  where all the builds reside.  Best to use a stand-alone installation host
  such as nor-install01-c72 with a local install of Unison.  For example:

  # yum install unison-U1909-release
  # yum install /user/sw-opt/LTXCpkgs/unison-diag-status/unison-diag-status-10.0-2.el7.x86_64.rpm 

PACKAGE INSTALATION ON C6
  Install the most version of unison-pyaddons.  Packages should be located
  in /user/sw-opt/LTXCpkgs/unison-pyaddons
  Example:
  # yum install /user/sw-opt/LTXCpkgs/unison-pyaddons/unison-pyaddons-1.0-1.el6.x86_64.rpm

  Next install the version of unison-diag-panel that is under test:
  Example:
  # yum install /user/sw-opt/LTXCpkgs/unison-diag-status/unison-diag-status-1.0-1.el6.x86_64.rpm

PACKAGE INSTALLATION on C7
  Install the version of unison-diag-panel that is under test:
  Example:
  # yum install /user/sw-opt/LTXCpkgs/unison-diag-status/unison-diag-status-1.0-1.el7.x86_64.rpm

UPGRADE TESTING
  Use rpmrebuild to create a new version of the package to test that upgrades work.  As an
  example, if you were testing unison-diag-status-1.0-1.  You would create unison-diag-status-1.0-2
  by running "rpmrebuild -e -p /path/to/rpm".  This will spawn the editor specified in your
  $EDITOR environment variable.  Edit the rpmspec to change the "1" to "2".

  Test that the original package can be updated by a command similar to:
  # yum update  /path/to/updateRPM

PACKAGE TESTING
  After installation, all releases in /opt/ltx/releases should have the Diag Status entry
  in BuildName/common/defaults/optool.uic.  You should stress test the install script
  to verify that optool.uic does not become corrupt.  The script is located at:
  /opt/ltx/unison-diag-status/install_diag_status_btn
  It keeps copies of altered uic files in /var/ltx/dpanel

