CGEM/ASL 1000 - Credence GEM/SECS software package
(ASL 1000 version)
===============================================================================

Version: 1.0
README file updated on 12.06.2004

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
  
  This package is configured to run only on ASL 1000 system with Visual ATE 
  version 5.2 installed. 
  
  This package does not include any source file. It includes only binary and 
  configuration files.

  The current version of CGEM package for ASL 1000 consists of the following 
  components:
  
  C:\ASL_NT\cgemasl
  
    * AslCtrl.dll           ASL 1000 tester interface library.
    
    * AslCtrl.lib           AslCtrl.dll support library.
  
    * cgemapi.dll           CGEM library of classes implementing GEM 
                            capabilities.
    
    * cgemapi.lib           cgemapi.dll support library.
    
    * cgemasl.exe           ASL 1000 GEM/SECS equipment controller.
    
    * cgemasl.tlb           ASL 1000 GEM/SECS equipment controller's 
                            type-library file used for OLE automation.
    
    * cgemasl1000_GS.pdf    ASL 1000 GEM/SECS equipment controller's 
                            Specification document.

    * cgemasl1000_readme.txt A readme file.
    
    * cgemasl1000_UM.pdf    ASL 1000 GEM/SECS equipment controller's 
                            User Manual document.
            
    * hsmslib.dll           CGEM library of classes implementing 
                            HSMS-SS protocol.
                      
    * hsmslib.lib           hsmslib.dll support library.
                        
    * libxml2.dll           XML C free third party library.
    
    * libxml2.lib           libxml2.dll support library.
    
    * pthreadVC.dll         POSIX threads free third party library.
    
    * pthreadVC.lib         pthreadVC.dll support library.
          
    * secsapi.dll           CGEM library of classes implementing 
                            encoding/decoding of SECS II messages.
    
    * secsapi.lib           secsapi.dll support library.  
        
  
  C:\ASL_NT\cgemasl\ecfg\asl1000

    * gemasl.xml            GEM configuration file of equipment controller, 
                            which describes GEM aspects of 
                            particular equipment.
                      
    * rc2asl.ini            cgemasl.exe configuration file.
 
  C:\ASL_NT\cgemasl\ecfg\asl1000\equipPPDir
    
    * GENERIC               An example of ASL 1000 process program.
  

2. Installation instructions
-------------------------------------------------------------------------------

  To install the CGEM package, invoke cgemasl1000_setup.exe and  
  follow the instructions. 
  
3. Running application
-------------------------------------------------------------------------------     

  For the following steps, it is assumed that the package is installed into 
  C:\ASL_NT\cgemasl folder.
  
  After extracting, the following directory tree will be created:
        
      C:\ 
       |
       --ASL_NT
       |    |
       |    ---cgemasl
       .        |
       .        ---ecfg
       .            |
                    ---asl1000
                        |
                        ---equipPPDir           
                        
  In order to run the GEM/SECS engine on particular ASL 1000 system, 
  the following application should be invoked:
    
  C:\ASL_NT\cgemasl\cgemasl.exe
  
  In order to perform remote control of particular ASL 1000 system, 
  the FADemo (GEM Host application) should be installed on the same or 
  another computer and configured appropriately. Third-party software, 
  like GWA SecsimPro (SECS simulator) or another GEM/SECS Host 
  software can be used also. 
  
  By default, CGEM will accept connection from GEM/SECS Host application 
  on 5011 TCP/IP port. In some unusual cases this port can be "occupied" by 
  another application and hence another number should be specified for the 
  NetPort. (see C:\ASL_NT\cgemasl\ecfg\asl1000\gemasl.xml; 
  Device->prm->NetPort value).
  
4. Important notes:
-------------------------------------------------------------------------------
  
    Before running the cgemasl.exe application for the first time, review the
    rc2asl.ini file. This file is used by cgemasl.exe to determine a number 
    of configuration parameters for ASL 1000 tester.
  
    The package contains a predefined "Process Program" 
    (see C:\ASL_NT\cgemasl\ecfg\asl1000\equipPPDir directory). Each Process 
    Program contains the names of ASL 1000 .prg project file and the 
    limit set name separated by semicolon. 
    Process Programs are used to load ASL 1000 test program through 
    GEM/SECS interface.
    
    It is not recommended to modify these files directly by using external
    "text editor" programs. Use GEM/SECS Host application to download 
    Process Programs remotely to GEM equipment or use local Process Programs
    editor provided by cgemasl.exe application to ensure that each 
    Process Program is verified before storing. 