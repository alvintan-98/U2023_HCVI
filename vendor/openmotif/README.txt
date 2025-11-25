README.txt for openmotif-2.3.3-5.ltx

This directory contains the sources and modifications to build an updated
openmotif RPM which includes a bug fix which affects Unison.  This file
guides the user in how to build the RPMs.  

1. This must be run on a CentOS 6.2 32-bit machine like 'presto' in Milpitas:

   rlogin presto

2. Become user 'build':

   rau -u build -c tcsh

3. Make sure the xorg-x11-xbitmaps package is installed:

   rpm -qa | grep xorg-x11-xbitmaps

   If not, install it (as root) like this:

   rpm -ivh /path/to/dvd2/Packages/xorg-x11-xbitmaps-1.0.1-9.1.el6.i686.rpm

4. Install openmotif-2.3.3-5.el6_3.src.rpm:

   rpm -ivh openmotif-2.3.3-5.el6_3.src.rpm

   This will create /u/build/rpmbuild/SOURCE and /u/build/rpmbuild/SPECS

5. Copy the patch file and updated spec file to their proper locations:

   cp openmotif-2.3.3-ltxc_145827.patch /u/build/rpmbuild/SOURCE
   cp openmotif-ltxc.spec /u/build/rpmbuild/SPECS

6. Build the RPMs:

   cd /u/build/rpmbuild/SPECS
   rpmbuild -bb openmotif-ltxc.spec

7. Test, Test, Test

   To install the RPMs for testing on a CentOS 6.2 64-bit machine, install
   them like this:

   rpm -ivh /u/build/rpmbuild/RPMS/i686/openmotif-2.3.3-5.ltx.i686.rpm /u/build/rpmbuild/RPMS/i686/openmotif-devel-2.3.3-5.ltx.i686.rpm

   If other versions had already been installed on the machine, conflict error
   messages will appear and the packages will not be installed.  In that
   situation, upgrade the packages this way:

   rpm -Uvh /u/build/rpmbuild/RPMS/i686/openmotif-2.3.3-5.ltx.i686.rpm /u/build/rpmbuild/RPMS/i686/openmotif-devel-2.3.3-5.ltx.i686.rpm

8. Copy the RPMs to their final resting place:

   mkdir -p /user/tools/LINUX/System/install/CentOS-6.2_64bit/ltxc/Packages
   cp /u/build/rpmbuild/RPMS/i686/openmotif-2.3.3-5.ltx.i686.rpm \
      /u/build/rpmbuild/RPMS/i686/openmotif-devel-2.3.3-5.ltx.i686.rpm \
      /user/tools/LINUX/System/install/CentOS-6.2_64bit/ltxc/Packages

9. Do the same on a CentOS 6.2 64-bit machine as these will be needed when
   we finally do a 64-bit version of Unison.

   cp /u/build/rpmbuild/RPMS/x86_64/openmotif-2.3.3-5.ltx.x86_64.rpm \
      /u/build/rpmbuild/RPMS/x86_64/openmotif-devel-2.3.3-5.ltx.x86_64.rpm \
      /user/tools/LINUX/System/install/CentOS-6.2_64bit/ltxc/Packages

10. Finally, when you're convinced that this is it, check the final RPMs
    in under the RPMS directory:


