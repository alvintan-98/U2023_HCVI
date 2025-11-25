QuickLogic API read me file
===========================

The QuickLogic API was written by the QuickLogic development team using 
Jungo's WinDriver. These APIs will give you access to the QuickLogic RDKs 
directly from your user mode application. This access code is compatible 
to all operating systems WinDriver supports - currently Windows 2000/NT,
98/95, CE, VxWorks, Linux, Solaris and OS/2. Just use the appropriate
WinDriver kernel module and recompile.

The directory called "ql5064" is for accessing the QL5064 device.

The directory called "ql5232" is build for the QL5232 but is also 
completely compatible to QL5032 and, Other than the DMA functions, 
to the QL5030 and QL5130 devices as well (after changing the DeviceId).  

The samples include project (make) files for easy compilation. 
Please make sure the paths defined there are pointing towards your 
WinDriver directory.

Please contact support@jungo.com with any question or comment you may 
have.
