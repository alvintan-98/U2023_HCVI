This directory contains the code for the DiamondX (Phoenix) kernel driver.
This does not build as part of the nightly build. It only needs to be built if
there are kernel driver changes.

IMPORTANT NOTE!
Use the command "make" to build this directory. The clearcase make, clearmake, does
NOT build kernel modules correctly.
Before building the RPM (see the files in /vobs/ltx_libs/install/Packages/DMDX),
you must build the driver on each supported Linux platform in the same view so all
the phoenixItf.ko.xxx files exist. The RPM packaging process takes them from this directory.
If they don't exist here in the view used to make the RPM, they won't get included in the finished RPM.
As of this writing, the following Linux kernels are supported.
Centos 7.2 - 3.10.0-327.el7.x86_64
Centos 7.6 - 3.10.0-957.el7.x86_64
Alma 8.3   - 4.18.0-240_x86_64
Alma 9.0   - 5.14.0-70_x86_64

NOTE!
Kernel compilation is in C mode only. Kernel driver files cannot be built with a
C++ compiler. Please study documents on kernel driverprogramming before attempting
any changes. Kernel level programming is very different from user mode programming.
The O'Reilly book "Linux Device Drivers" is a good book to use.
This driver includes the file /vobs/embedded/include/phoenixItf_ioctl.h for the
definition of structs and values that are shared between user mode and kernel
via the ioctl system call. This file must be able to compile in both modes.
