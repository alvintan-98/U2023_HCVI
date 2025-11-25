CGEM/Kalos II - Credence GEM/SECS software package
(KALOS II version)
===============================================================================

Version: 1.1
README file updated on 04.24.2005

(c) Copyright Credence Systems Corporation. All Rights Reserved.

Table of Contents
-------------------------------------------------------------------------------

  1. Introduction
  2. Installation instructions
  3. Running application
  4. Important notes

1. Introduction
-------------------------------------------------------------------------------

  The CGEM software is a universal implementation of SEMI 
  (Semiconductor Equipment and Materials International) GEM/SECS factory 
  automation protocols for Credence production testers and other equipments.
  
  This package is configured to run only on KALOS II system with  
  KITE version 2.2.4 or higher installed. 
  
  This package does not include any source file. It includes only binary and 
  configuration files.

  The current version of CGEM package for KALOS II consists of the following 
  components:
  
  C:\cgem\bin
    
    * cgemapi.dll           CGEM library of classes implementing GEM 
                            capabilities.
                
    * hsmslib.dll           CGEM library of classes implementing 
                            HSMS-SS protocol.
                      
    * libxml2.dll           XML C free third party library.
    
    * pthreadVC.dll         POSIX threads free third party library.
          
    * secsapi.dll           CGEM library of classes implementing 
                            encoding/decoding of SECS II messages.      
  
  C:\cgem\cgemkalos
  
    * cgemkalos.exe         KALOS II GEM/SECS equipment controller.  
    
    * cgemkalos2_GS.pdf     KALOS II GEM/SECS equipment controller's 
                            Specification document.

    * cgemkalos2_readme.txt A readme file.
    
    * cgemkalos2_UM.pdf     KALOS II GEM/SECS equipment controller's 
                            User Manual document.
  
  C:\cgem\cgemkalos\ecfg\kalos2

    * gemkalos2.xml         GEM configuration file of equipment controller, 
                            which describes GEM aspects of 
                            particular equipment.
    
    * rc2kalos2.ini         cgemkalos.exe configuration file.
   
   
2. Installation instructions
-------------------------------------------------------------------------------

  To install the CGEM package, invoke cgem_setup.exe and  
  follow the instructions. 
  
  
3. Running application
-------------------------------------------------------------------------------           

  For the following steps, it is assumed that the package is installed into 
  C:\cgem\cgemkalos folder.
  
  After extracting, the following directory tree will be created:
        
      C:\ 
       |
       --cgem
       |    |
       |    ---cgemkalos
       .        |
       .        ---ecfg
       .            |
                    ---kalos2
                        |
                        ---equipPPDir     
            
  
  In order to run the GEM/SECS engine on particular KALOS II system, 
  the following application should be invoked:
    
  C:\cgem\cgemkalos\cgemkalos.exe         
    
  In order to perform remote control of particular KALOS II system, 
  the FADemo (GEM Host application) should be installed on the same or 
  another computer and configured appropriately. Third-party software, like
  GWA SecsimPro (SECS simulator) or another GEM/SECS Host software can be 
  used also. 
  
  By default, CGEM will accept connection from GEM/SECS Host application 
  on 5010 TCP/IP port. In some unusual cases this port can be "occupied" by 
  another application and hence another number should be specified for the 
  NetPort. (see C:\cgem\cgemkalos\ecfg\kalos2\gemkalos2.xml; 
  Device->prm->NetPort value).
     
4. Important notes:
-------------------------------------------------------------------------------
  
    Before running the cgemkalos.exe application for the first time, review the
    rc2kalos2.ini file. This file is used by CGEM/Kalos II to determine how 
    many modules comprise the Kalos II tester. The comments in the file help
    to define correct value for the ActiveModuleMask parameter. The
    default value for ActiveModuleMask parameter is:
    80000000 00000000 00000000 00000000, which means that there is 
    ONLY 1 module (A0) in Kalos 2 system.
  
    The package contains a predefined "Process Program" 
    (see C:\cgem\cgemkalos\ecfg\kalos2\equipPPDir directory). Each Process Program
    contains the names of Kalos .kpj project file and the test program
    separated by semicolon. Process Programs are used to load KALOS II
    test program through GEM/SECS interface.
    
    It is not recommended to modify these files directly by using external
    "text editor" programs. Use GEM/SECS Host application to download 
    Process Programs remotely to GEM equipment or use local Process Programs
    editor provided by cgemkalos.exe application to ensure that each 
    Process Program is verified before storing. 
