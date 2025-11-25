    nspapp Application demonstrates use of

        Intel(R) Signal Processing Library in the kernel mode.


         ==========================================

         Version:         1.5

         Check In $Revision:: 5                   $
                      $Date:: 11.03.00 11:24      $

         ==========================================


  To build 
        + modify path names and names in the nspapp.mak file
        + run "nmake -f nspapp.mak"

  To run 
        + place application and the drivers in one folder, for
        example in the Release folder
                 45056 Feb  1 17:53 nspapp.exe
                 12289 Feb  1 16:11 nspdrv.sys
                465761 Feb  1 16:11 nspexp.sys
                438589 Feb  1 16:11 nspold.sys
        + run nspapp.exe


  NOTE:

    For Windows(R) 98 you need manually to install drivers in the system. 
Use NSPDRV.INF file to do this. In Windows(R) NT the drivers are installed
dynamically when the application starts.

    For Windows(R) NT you need a privilege to create, start, stop and
delete services to run this application successfully.

    Project was created in Microsoft* Developer Studio 6.0, and uses
Microsoft* Foundation Classes Library in shared dll.

