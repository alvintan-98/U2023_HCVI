CGEM/ASL - Credence GEM/SECS software package
(ASL Series tester version)
===============================================================================

Version: 1.2
README file updated on May 24, 2006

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
  
  This package is configured to run only on ASL Series tester with Visual ATE 
  version 5.2.3 or higher installed. 
  
  This package does not include any source file. It includes only binary and 
  configuration files.

  The current version of CGEM package for ASL Series Tester consists of the following 
  components:
  
  C:\cgem\bin
    
    * AslCtrl2.dll          ASL Series tester interface library.
          
    * cgemapi.dll           CGEM library of classes implementing GEM 
                            capabilities.
                
    * hsmslib.dll           CGEM library of classes implementing 
                            HSMS-SS protocol.
                      
    * libxml2.dll           XML C free third party library.
    
    * pthreadVC.dll         POSIX threads free third party library.
          
    * secsapi.dll           CGEM library of classes implementing 
                            encoding/decoding of SECS II messages.

  C:\cgem\cgemasl2    
  
    * cgemasl.exe           ASL Series tester GEM/SECS equipment controller.  
    
    * cgemASL_GS.pdf        ASL Series tester GEM/SECS equipment controller's 
                            Specification document.

    * cgemASL_readme.txt    A readme file.
    
    * cgemASL_UM.pdf        ASL Series tester GEM/SECS equipment controller's 
                            User Manual document.
  
  C:\cgem\cgemasl2\ecfg\asl

    * gemasl.xml            GEM configuration file of equipment controller, 
                            which describes GEM aspects of 
                            particular equipment.

2. Installation instructions
-------------------------------------------------------------------------------

  To install the CGEM package, invoke cgem_setup.exe and  
  follow the instructions. 
  
3. Running application
-------------------------------------------------------------------------------     

  For the following steps, it is assumed that the package is installed into 
  C:\cgem\cgemasl2 folder.
  
  After extracting, the following directory tree will be created:
        
      C:\ 
       |
       --cgem
       |    |
       |    ---cgemasl2
       .        |
       .        ---ecfg
       .            |
                    ---asl
                        |
                        ---equipPPDir           
                        
  In order to run the GEM/SECS engine on particular ASL Series tester, 
  the following application should be invoked:
    
  C:\cgem\cgemasl2\cgemasl2.exe
  
  In order to perform remote control of particular ASL Series tester, 
  the FADemo (GEM Host application) should be installed on the same or 
  another computer and configured appropriately. Third-party software, 
  like GWA SecsimPro (SECS simulator) or another GEM/SECS Host 
  software can be used also. 
  
  By default, CGEM will accept connection from GEM/SECS Host application 
  on 5011 TCP/IP port. In some unusual cases this port can be "occupied" by 
  another application and hence another number should be specified for the 
  NetPort. (see C:\cgem\cgemasl2\ecfg\asl\gemasl.xml; 
  Device->prm->NetPort value).
  
4. Important notes:
-------------------------------------------------------------------------------
  
    The package contains a predefined "Process Program" 
    (see C:\cgem\cgemasl2\ecfg\asl\equipPPDir directory). Each Process 
    Program contains the names of ASL Series tester .prg project file and the 
    limit set name separated by semicolon. 
    Process Programs are used to load ASL Series tester test program through 
    GEM/SECS interface.
    
    It is not recommended to modify these files directly by using external
    "text editor" programs. Use GEM/SECS Host application to download 
    Process Programs remotely to GEM equipment or use local Process Programs
    editor provided by cgemasl.exe application to ensure that each 
    Process Program is verified before storing. 