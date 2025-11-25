
Welcome to SlickEdit v10.0.3
Copyright 1988-2005 SlickEdit Inc.

SlickEdit Inc.
3000 Aerial Center Parkway
Suite 120
Morrisville, NC  27560
USA

1 919.473.0070
1 800.934.EDIT (USA)
1 919.473.0080 fax

http://www.slickedit.com/

Product Support:
support@slickedit.com
http://www.slickedit.com/support
9:00 AM to 6:00 PM EST
Monday through Friday

-----------------------------------------------------------------------

CONTENTS

 1. Additional Documentation
 2. Product Enhancements
 3  Release Notes
 4. Additional Information
 5. Copyrights & Licenses

1. ADDITIONAL DOCUMENTATION

The SlickEdit User Guide, Getting Started Guide, Slick-C Macro Programming 
Guide, and emulation charts are available in PDF format in the "docs" 
directory after the product is installed.

The PDF files are readable using the Adobe Acrobat Reader or a comparable
PDF reader. Download the Adobe Acrobat Reader from http://www.adobe.com.

-------------------------------------------------------------------------
2. Product Enhancements

v10.0.3 Key Bug Fixes and Enhancements

   The following is a list of key bug fixes and enhancements in v10.0.3.
   
   * Assembly: Added support for #if...#endif matching in Assembly files.

   * C#: Fixed problem using context tagging to list members of aliased namespace.
   * C#: Fixed crash bug when editing C# source code.

   * C++: Fixed problem where type of a member could not be resolved exactly
     when using Go To Definition (Ctrl+.).
   * C++: Fixed problem where classes defined outside of their namespace did
     not show up in the class browser.

   * C++ Refactoring: Fixed problem where files that were modified by a refactoring
     were not automatically checked out of version control.
   * C++ Refactoring: Fixed problem where header file path was stored absolute
     instead of relative to the root SlickEdit directory. This would cause
     problems when the product installation location changed (e.g. on upgrade).
   * C++ Refactoring: Fixed various template- and non-template-related parsing
     problems.
   * C++ Refactoring: Fixed parsing problems related to symbols that are
     abstracted with a lot of typedefs.
   * C++ Refactoring: Fixed a problem where 'friend' declarations of sibling
     nested classes cause a crash.
   * C++ Refactoring: Fixed problem handling GNU style variadic macros. Example:
       #define LOG_ERROR(pFmt,...) logError(pFmt,##__VA_ARGS__)
   * C++ Refactoring: Fixed problems related to preprocessor macros that evaluate to
     64-bit integers.
   * C++ Refactoring: Fixed problem with source file that ended '#endif token'
     without a newline. Example:
       #ifndef __SOMEHEADER_H
       #define __SOMEHEADER_H
       ...
       #endif __SOMEHEADER_H
   * C++ Refactoring: Fixed problems related to GCC defining __inline__ as a
     keyword.

   * Color Coding: Fixed problem when attempting to modify the asm390 color coding
     lexer definition.

   * Color Settings: Fixed problem where hitting the Schemes button on the
     Color Settings dialog would cause a Slick-C stack.

   * CVS: Fixed problem where current working directory changed when cvs login
     failed on an operation (e.g. "Compare with CVS").

   * Documentation: Fixed problem with references to "Display" menu which
     should have been "View".

   * Debugging: Fixed problem with some Java JVMs that report malformed source
     file attributes for a class which caused SlickEdit to prompt for a
     filename that was not possible.
   * Debugging: Fixed problem where Java breakpoints were not set when
     attaching to a JVM.
   * Debugging: Fixed problem where the stack frame pointer would occasionally
     disappear.

   * Foreign keyboards (UNIX only): Fixed problem which prevented "dead" keys
     from working. Common examples of this are accents, diaresis, and circumflex
     on European keyboard layouts.
   * Foreign keyboards (UNIX only): Fixed problem which prevented the Euro-sign
     being entered from a European keyboard layout.
     Note: The user must still have a font installed that can correctly
     display the Euro-sign (e.g. "alias-7x13euro").
   * Foreign keyboards (UNIX only): Users no longer have to invoke SlickEdit
     with the '-sua' switch to enable the AltGr (right-Alt) key. SlickEdit
     will now automatically recognize when the right-Alt is to be used as
     AltGr.

   * HTML: Fixed syntax expansion problem where inline end tag was not
     automatically inserted unless at the end of a line. Example:
       <b><i>The end tag for 'i' was not automatically inserted.</b>

   * ISPF emulation: Fixed problem which caused 'a' and 'm' primary commands
     to append file contents to buffer twice.

   * Java: Fixed problems listing members of 'this' and 'super'.
   * Java: Fixed problem where 'finally' did not automatically expand when
     hitting Space.
   * Java: Improved performance finding references.
   * Java: Added ability to jump to file/line of Java stack trace in Build
     window.
   * Java: Fixed problem where Organize Imports incorrectly adds a class in
     the following example case:
       System.out.println("\tEditing Row=" + );
       // Causes import javax.swing.text.ParagraphView.Row to be added

   * Javascript: Added support for color coding Javascript regular expressions.
   * Javascript: Fixed problem tagging local variables in Javascript embedded
     in HTML.

   * Makefiles: Added support for automatically setting Makefile mode for
     extensionless makefiles (e.g. "Makefile").

   * Misc (UNIX only): Added a dialog to prompt user to change file permissions on
     disk when toggling the read-only flag on a file by clicking on the RW/RO
     in the SlickEdit status bar.
   * Misc (UNIX only): Fixed problem which caused printing on UNIX to fail.
   * Misc: Fixed problem which caused select_proc command to fail
     with "Text not selected" message.

   * Perl: Fixed problem displaying signature of perl subroutine with '$$'
     in the argument list.
   * Perl: Fixed problems listing members from 'use' modules.

   * PL/I: Fixed problem with color coding EXEC statements in a Unicode file.

   * Projects: Added support for Visual Studio .NET Link files which are common
     in C# projects.
   * Projects: Fixed problem with recognizing the local path to a .NET-based
     web project (e.g. ASP.NET). The user would get an error message about
     "Failed to save project file 'c:\inetpub\wwwroot...'...Path not found".
     Note: Only locally-hosted web projects are supported.
   * Projects: Fixed problem where calling build/rebuild for a GNU C/C++
     project that used an auto-generated/auto-maintained makefile would cause
     dependent projects to be built twice. This only happened when the user
     had set the Verbose or Beep option on the Build/Rebuild tool.
   * Projects: Fixed problem where user could close the Project Properties
     dialog while the tag file building progress dialog was still up. This
     would cause a Slick-C stack.
   * Projects: Fixed problem for the case of specifying a specific directory
     for output files (e.g. Java class files).
   * Projects: Fixed problem where Visual Studio .NET projects would not
     always have their environment set up properly when opening the project.
   * Projects: Fixed Slick-C stack that occurred when attempting to turn on the /CLR
     option for a Visual C++ Toolkit type project from the Visual C++ Toolkit Options 
     dialog.

   * Search: Fixed problem with Find dialog and "List all occurrences"
     option in some cases where it would fail with message
     "Can not list all occurrences in output window".

   * Surround-with: Fixed a problem with surround-with and macro recording.

   * Tagging: Fixed a rare Slick-C stack problem when moving the mouse inside
     a source file.
   * Tagging: Fixed problem where context tagging did not handle variable
     declarations when the return-type was imported. Example:
       using namespace foo;  // MyClass is defined in namespace foo
       ...
       test::MyClass bar(1); // Context tagging on open-paren works because 'MyClass' is qualified
       MyClass bar2(1);      // Does NOT work because imported type 'MyClass' not recognized
   * Tagging: Fixed rare problem where SlickEdit would hang when you moused over
     a symbol that was defined in the current file.
   * Tagging: Fixed crash that could occur when processing a file that used a very
     large macro.
   * Tagging: Fixed probem where using context tagging function help to fill
     in arguments to a function/method, and operations on user-selected text
     (e.g. delete/replace) are ignored or give unexpected results.
   * Tagging: Fixed problem where Auto List Parameters would incorrectly
     suggest class members when defining a function/method. Example:
       class X {
       public:
          enum T { A, B };
	  void foo(T t);
       }
       ...
       void X::foo(   // <- only "T t" should be suggested here
   * Tagging: Fixed problem where Auto List Params would not fully qualify
     enumerated type values.
   * Tagging: Fixed problem where the destructor was not tagging in the
     following case:
       class A { inline ~A(); };

   * Toolbars: Fixed problem that can cause a tool window to be "orphaned" from
     its tabgroup when switching in and out of Fullscreen/Debug mode.
   * Toolbars: Fixed problem where the Open tool window would not change
     directory when switching between projects unless it was active.
   * Toolbars: Added a "Close" and "Close All" to context menu of File Tabs
     toolbar.
   * Toolbars: Fixed Slick-C stack when activating the Variables tool window
     in debug mode.

   * Verilog: Fixed problem with module instances that have bit replication.
     They did not show up in the Defs tool window.
   * Verilog: Fixed tagging problems after the definition of a range.
   * Verilog: Fixed tagging problems when using compiler directives that start
     with apostrophe (').
   * Verilog: Locally scoped symbols (e.g. signals) are not always picked up
     by tagging so that the user is prompted for symbols that are not the
     correct scope.
   * Verilog: Fixed some difficulties tagging definitions when using preprocessing.

   * VHDL: Fixed error message recognition parsing for the ModelSim VHDL
     compiler.

   * XMLDoc: Fixed problem where the XMLDoc editor did not honor the Softwrap
     settings from the source file window it was called from.

   * XML: Schema tagging does not handle attribute or attributeGroup ref items.
     The user would not see attribute or attributeGroup ref items listed in the
     Defs tool window.

   * JUnit: Fixed problem where, after successfully running a JUnit test,
     clicking either "Run" or "Run with Defects" button would cause a
     Slick-C stack.


v10.0.2 Key Bug Fixes and Enhancements

   The following is a list of key bug fixes and enhancements in v10.0.2.
   
   * Corrected a refresh issue with the Defs and Classes tool windows.
   * Symbol completion did not work properly on a line with tabs.
   * Fixed performance problem with Java Live Errors and large projects.
   * Fixed a performance problem with Java tagging
   * Refactoring - Extract class creates delegate with type of 
     extractee, not extracted class.
   
   * Debug Other Executable: Doesn't work with paths with spaces.
   * Debug Other Executable: Needs to specify working directory.
   * Debugger: "Position cursor at IP" not working as expected.
   * Debugger: Warn if breakpoints are not successfully set.
   * Debugger: Conditional breakpoints with spaces or quotes do not work.
   * Debugger: Java breakpoints defer when set before class is loaded.
   * Debugger: Do not allow setting watchpoints on locals in Java.
   * Debugger: Breakpoints toolbar disabled on startup
   * Debugger: Watch that called function would disable breakpoints
   * Debugger: Breakpoints dialog is constantly refreshed
   * Debugger: Java breakpoints not working in all cases
   
   * Support C# using statement in syntax expansion.
   * Support C# and Ada in edit_associated_file.
   
   * Toolbars: Tool windows that were part of tabgroups 
               not enabled when not the active tab.
   * Toolbars: Users' custom toolbars removed when patching.
   * Toolbars: Open toolbar does not change directory
   
   * Slick-C stack dump when opening some XML files.
   * Slick-C Stack dump when setting environment variables in a workspace.


v10.0.1 Features

  * J2ME Support--a new project type has been added to enable you to create,
    build, run, and debug J2ME projects in SlickEdit.  Select Project > New 
    and choose "Java - J2ME Midlet" from the project type list.  This project 
    depends on having a J2ME-compliant tool chain already installed.  If you 
    do not have one, you can download the J2ME Wireless Tookit from Sun 
    Microsystems to explore this capability (see http://java.sun.com/j2me 
    for more information).

  * Debugger Watchpoints--the capability has been added to break execution
    when a specified variable is modified or read.  To set a watchpoint, select
    a symbol, right-click, and choose "Set Watchpoint".  Specify when to break
    in the breakpoint properties dialog.  The capability to evaluate an expression
    and break execution is provided on normal breakpoints, not on watchpoints.
    Conditions can be specified in the breakpoint properties dialog.

  * Microsoft Visual Studio 2005 project support--SlickEdit provides the 
    capability to open MS Visual Studio solution files.  In v10.0.1 we updated this 
    to be compatible with the beta 2 release of Visual Studio 2005, also known as
    "Whidbey".

  * Debug Other Executable--allows you to start a GDB debugging session to debug 
    an executable independent from your current project.

  * FTP and SFTP Enhancements--
     * SFTP: Authentication support
       Added support for public-key, hostbased authentication.
       Note:
       See the OpenSSH client documentation for instructions on setting up
       and exchanging keys with an ssh server if this is the first time you
       are using these authentication types.
   
     * S/FTP: Auto reconnect
       Added support for auto reconnect after a connection dies.
       Note:
       The reconnect is not attempted until an operation is performed.
   
     * S/FTP: Speed enhanced
       All operations have been speeded up.
   
     * S/FTP: Changing directory now easier
       Changing directory can now be done by typing in the Directory
       drop-down and pressing ENTER.


v10.0.1 Key Bug Fixes and Enhancements
   
   The following is a list of key bug fixes and enhancements in v10.0.1.  This
   list is not comprehensive but covers the commonly reported issues.

   * Missing icons on some systems.
   * Stack trace when Defs tab closed but Classes tab open (cbrowser).
   * Background searches causing crash.
   * System hangs when dragging windows outside of the edit window on UNIX.
   * Java Debugger cannot access value of variables in inner classes.
   * Problems with XML validation.
   * Various issues with subversion support.
   * Problem tagging Java enums.
   * C++ parser enhanced to ignore preprocessing related to class export attributes.
   * C++ context tagging fixed to correctly handle anonymous structs and unions.
   * Mouse selection not creating clipboards.
   * Problem with auto imports in comments and strings.
   * Numerous fixes to C++ Refactoring.
   * Not passing correct arguments to devenv to build a Visual Studio project.
   * Visual Basic tagging issues.
   * Global search in File Manager not working.
   * "typing" a binary file in the process buffer causes windows to open/close.
   * -> does not provide auto-list-members in Perl.
   * Java Debugging: step over all the way through program takes you to Thread.java.
   * Mac key bindings visible on Windows.
   * ISPF Mode: fix handling of I in number field.
   * Improved tagging of Javascript code.
   * Added Auto imports support to JSP.
   * Fixed debugger hot swapping java applets.
   * Improved performance of remote debugging using GDB on Windows.
   * Changing the JDK does not take effect until restarting editor.
   * Disabling and then reenabling all breakpoints displays error.
   * List members not properly filtering out duplicates.
   * Auto-list-members lacking on Friend classes.
   * Editor jumps back to cursor after scrolling when autosave executes.
   * Add virtual function not working.
   * Goto definition does not work for inner classes.
   * Mac: copy from Mac app to SlickEdit broken.
   * Mac: build not working in Mac OS v10.4.
   * Increased default tag file cache size to 32 megabytes.

v10.0 Features

General Features
  * New Product Name--Visual SlickEdit has been renamed "SlickEdit". The
    Windows version will create a new configuration directory called,
    "My SlickEdit Config".  Your existing configuration will be copied to 
    that location and updated for v10.  Each version will have a unique
    subdirectory in the config directory.

  * GUI Improvements--we have eliminated the Project Toolbar and Output Toolbar.
    Windows can now be docked at any location, allowing more flexible GUI 
    customization.  We have added auto-hide windows to maximize screen space.
  
  * Subversion Support--provides support for the Subversion source control
    system.
  
  * Visual Studio Emulation--provides a new emulation for Visual Studio.  
    Visual C++ emulation supports key bindings from earlier versions.
   
  * Support Microsoft Visual C++ Toolkit--enables you to create, build, and run
    projects using the Microsoft Visual C++ Toolkit.
    
  * Support Microsoft .NET Framework SDK--enables you to create, build, run and
    debug projects using the Microsoft .NET Framework SDK using either 
    C# or Visual Basic .NET.
    
  * Contact Product Support--provides a convenient mechanism to contact
    SlickEdit Product Support and send all necessary information for your
    request.
  
  * View Maintenance Expiration Date--displays the expiration date for your
    maintenance and support contract.
  
  * Unattended Install--enables you to fully or partially specify answers 
    to all installation prompts by using command line parameters or a 
    configuration file.  Provides a mechanism to allow installation 
    without a user present on that machine to facilitate distributed 
    installation.
  
C++ Features
  * Improved MS Visual Studio Project Support
  
  * Additional C++ Refactorings--we have added the following refactorings: 
    Modify Parameters, Pull Up, Push Down, Extract Class, Extract Superclass, 
    and a Quick Rename operation that uses the tagging engine for a quicker 
    (but less stringent) rename. 
  
Java Features
  * Java Live Errors--identifies compiler errors while you edit your code.
  
  * Organize Imports--provides operations to add an import for a symbol
    under the cursor, and to generate the required imports for a file.
    Imports are also sorted by package and alphabetically.  Also provides
    an option to automatically add imports as you edit.
  
  * JUnit Support--enables you to run JUnit from within the SlickEdit 
    environment.
  
  * Enhanced Javascript and JSP support
  
Debugger Features
  * Disassembly view--displays source lines with the assembly language 
    interspersed.  Enables stepping at the assembly level.  Buffer is
    read-only in this mode.
  
  * Multi-session debugging--enables you to define multiple debugging sessions
    and attach to different processes.  You can select the session to debug
    and receive notifications of breakpoints in other sessions.

  * Set instruction pointer--enables you to set the next statement to
    be executed when debugging using GDB.
  
  * Hex, Octal, and Binary view--enables you to view and set values in the
    debugger using hexadecimal, octal, or binary values.
  

-----------------------------------------------------------------------
3. RELEASE NOTES

v10.0.1
  * Tagging: the tag file format has been updated in v10.0.1, so each tag file
    will be rebuilt the first time it is accessed.


v10.0
  
  * Pull Up and Push Down--do not handle variables declared in the same
    statement (e.g int a, b;).
    
  * Modify Parameter List--the option to perform this from the class
    browser is currently disabled. 

-----------------------------------------------------------------------
4. ADDITIONAL INFORMATION

 a.  Java GUI Builder
 
     The Java GUI Builder has the following requirements:

      *  Classes to be edited by the GUI Builder must derive from
         JPanel, JFrame, or another container class.

      *  The code to add items to the GUI must be placed in a method
         named "initComponents".

     The Java GUI Builder has the following limitations:

      *  Undo of menu changes is not supported.

      *  Undoing to a vertical BoxLayout results in a horizontal BoxLayout.

      *  Switching from CardLayout to GridBagLayout does not layout the
         components correctly.

      *  Undo of a layout manager change does not always work correctly.

      *  Undo of button belonging to ButtonGroup does not read the button
         to the ButtonGroup.

      *  Switching from CardLayout to GridBagLayout does not layout the
         components correctly.

      *  Selection handles are drawn in the wrong location when the dialog
         is scrolled.

      *  Changing the size of a dialog with a menu bar is not exact.

      *  Removing the "this.setSize(...)" makes the dialog invisible.

      *  Moving components in border layout is not supported.


 b. Refactoring


     The C++ Refactoring feature has the following limitations:

      *  C++ parser for refactoring works only with code that compiles with
         Visual C++ or GNU C++.  C++ Builder and CodeWarrior are not supported.

      *  C++ parser for refactoring does not support K&R style prototypes.

      *  C++ parser for refactoring does not support Microsoft .NET
         extensions to C++, specifically, #using is not supported.

      *  Extract method:

         > Extract method does not check for method name conflicts.

         > Extract method does not support goto to label outside of block.

      *  Rename cannot rename parameters to macros.

      *  Rename preprocessing does not check for conflicts with C++ source
         variable and function names.

      *  The code generated by the refactorings may not be indented or
         formatted properly.

      *  The refactorings may not handle nested-name specifiers properly in
         all cases.

      *  Convert Local to Field and Convert Global to Field do not check
         for symbol name conflicts.

      *  If the field is dependent on a type/typedef/#define that is not
         available to the class the field is added to, then the resulting code
         will not compile.

      *  Non-trivial preprocessor macros in code moved by extract method
         and move method will be left expanded in the resulting output.


 c. CLR Debugger for .NET

     The debugger has the following limitations:

      * For C/C++, you cannot get members, fields, or elements while debugging.

 d. Java Live Errors
 
   * On Solaris Java Live Errors may stop reporting errors when it
     is enabled. Viewing the Live Errors tab on the Java Options dialog and 
     clicking OK in Java options will cause the Live Errors to start reporting
     errors again. 
     
   * Typing the keyword package in a place that it is not supposed to be in a 
     file that does not already contain a package statement can cause a crash.
     
   * When switching off Java Live Errors sometimes the icons for warnings are
     still displayed. Closing SlickEdit removes the stray warning statements.
    
   * Undoing back to an unmodified file will not trigger Live Errors to update.
   
   * Live Errors for a java file that is not a member of a project might not work,
     because the CLASSPATH may not be complete.
   
   * The JDK source jars member in Live Errors is a classpath used by Java Live
     Errors to find information on the JDK classes. This is set automatically
     to point to the proper jar files but may not find them correctly in all
     circumstances.  In the standard Sun distribution this value will contain
     the path to the rt.jar file in the Java installation including the jar file 
     itself. In the IBM distribution rt.jar does not exist, instead there are
     several files that need to be included. Below is a list from one distribution.
      
    charsets.jar
    classes.jar
    dt.jar
    jce.jar
    jsse.jar
    laf.jar
    sunrasign.jar
    ui.jar
 
   * Java Live Errors only supports JDKs 1.4 and later. 

 e. General 

   * JBuilder Limitations
     The project refresh command in JBuilder does not appear to detect changes
     that SlickEdit has made to the project file (.jpx).  To see any
     changes that were made from within SlickEdit, the project must be
     closed and reopened in JBuilder if you have the project open in both
     programs at the same time.

     SlickEdit supports JBuilder directory views within a project, but
     only wildcard filters are supported.  SlickEdit does not support
     JBuilder's regular expression filters or the case-sensitive filter option.

   * There is a known performance issue associated with the Java debugger
     initialization of the JVM.  If the CLASSPATH is extremely long, startup 
     using the step-into operation will take a long time. To avoid this, limit 
     the project CLASSPATH to include only the necessary paths.
     
   * Inline DTDs in XML documents are not always tagged properly.

   * JSP global variables are not picked up by tagging when declared
     inside .jsp files.

   * XML files that use schemas do not have their entities picked up
     for color coding when the root tag specifies both xmlns and
     xsi:schemaLocation attributes. Also, multiple space-delimited values for
     xsi:schemaLocation do not work.

   * If you have a Java class that has two local classes with the same
     name you cannot set debug breakpoints on the second class.

   * JUnit operations are only allowed on items in the active project.
   
   * When building a JAR, any non-source items (such as *.txt files) must reside
     in a location that is relative to the project path.
     
   * For performance reasons, Java Auto Import will only attempt to
     import class names that start with a capital letter.
     This behavior can be changed by setting
     "def_jrefactor_auto_import_lowcase_identifiers" to 1.
     
-------------------------------------------------------------
5. COPYRIGHTS & LICENSES
 
This section lists the copyrights and licenses for 3rd party tools
used in portions of SlickEdit.


---------------------------- 
USE OF ANTLR

Portions of the code for SlickEdit support of Visual Basic .NET and 
Verilog were generated using ANTLR (http://www.antlr.org).

ANTLR 2 License

We reserve no legal rights to the ANTLR--it is fully in the public domain. 
An individual or company may do whatever they wish with source code 
distributed with ANTLR or the code generated by ANTLR, including the 
incorporation of ANTLR, or its output, into commerical software. 

We encourage users to develop software with ANTLR. However, we do ask 
that credit is given to us for developing ANTLR. By "credit", we mean 
that if you use ANTLR or incorporate any source code into one of your 
programs (commercial product, research project, or otherwise) that you 
acknowledge this fact somewhere in the documentation, research report, 
etc... If you like ANTLR and have developed a nice tool with the output, 
please mention that you developed it using ANTLR. In addition, we ask 
that the headers remain intact in our source code. As long as these 
guidelines are kept, we expect to continue enhancing this system and 
expect to make other tools available as they are completed. 
 


---------------------------- 
USE OF ENSCRIPT

Enscript is used to generate PostScript.  It is a GNU package and is available
from the Free Software Foundation under the GNU General Public License, Version
2 or later:

    This program is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 2, or (at your option)
    any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program; if not, write to the Free Software
    Foundation, Inc., 59 Temple Place, Boston, MA 02111.

In keeping with the GNU Public License, the source code for the version of 
Enscript included with this installation is available from the SlickEdit web 
site at http://www.slickedit.com/enscript.  For updated information visit
the enscript website: http://directory.fsf.org/GNU/enscript.html.


---------------------------- 
USE OF GDB

For the convenience of our customers, the GNU Project debugger (GDB) 
binaries are included with the installation of SlickEdit.  

The GNU Debugger has the following copyright: 

Copyright (C) 1989, 1991 Free Software Foundation, Inc.  
59 Temple Place, Suite 330, Boston, MA 02111-1307 USA 

Use of the GNU Debugger is subject to the GNU Public License.  Please see 
the gdb tar file for details of the GNU Public License and 
copyright information.  

In keeping with the GNU Public License, the source code for the version of 
GDB included with this installation is available from the SlickEdit web site 
at http://www.slickedit.com/gdb.  Additional information is available at
http://www.gnu.org/software/gdb/gdb.html.


---------------------------- 
USE OF JIKES

This product includes the Jikes software developed by International Business 
Machines Corporation.  Copyright (c) 2005, International Business Machines 
Corporation and others. All Rights Reserved.

Its use is governed by the IBM Public License:

IBM Public License Version 1.0 
THE ACCOMPANYING PROGRAM IS PROVIDED UNDER THE TERMS OF THIS IBM PUBLIC 
LICENSE ("AGREEMENT").  ANY USE, REPRODUCTION OR DISTRIBUTION OF THE 
PROGRAM CONSTITUTES RECIPIENT'S ACCEPTANCE OF THIS AGREEMENT.  


1. DEFINITIONS 


"Contribution" means: 

a) in the case of International Business Machines Corporation ("IBM"), the 
Original Program, and 
b) in the case of each Contributor, 
i) changes to the Program, and 
ii) additions to the Program; 
where such changes and/or additions to the Program originate from and are 
distributed by that particular Contributor.  A Contribution 'originates' 
from a Contributor if it was added to the Program by such Contributor 
itself or anyone acting on such Contributor's behalf.  Contributions do 
not include additions to the Program which: (i) are separate modules of 
software distributed in conjunction with the Program under their own 
license agreement, and (ii) are not derivative works of the Program.  

"Contributor" means IBM and any other entity that distributes the Program.  


"Licensed Patents " mean patent claims licensable by a Contributor which 
are necessarily infringed by the use or sale of its Contribution alone or 
when combined with the Program.  


"Original Program" means the original version of the software accompanying 
this Agreement as released by IBM, including source code, object code and 
documentation, if any.  


"Program" means the Original Program and Contributions.  


"Recipient" means anyone who receives the Program under this Agreement, 
including all Contributors.  


2.  GRANT OF RIGHTS 

a) Subject to the terms of this Agreement, each Contributor hereby grants 
Recipient a non-exclusive, worldwide, royalty-free copyright license to 
reproduce, prepare derivative works of, publicly display, publicly 
perform, distribute and sublicense the Contribution of such Contributor, 
if any, and such derivative works, in source code and object code form.  
b) Subject to the terms of this Agreement, each Contributor hereby grants 
Recipient a non-exclusive, worldwide, royalty-free patent license under 
Licensed Patents to make, use, sell, offer to sell, import and otherwise 
transfer the Contribution of such Contributor, if any, in source code and 
object code form.  This patent license shall apply to the combination of 
the Contribution and the Program if, at the time the Contribution is added 
by the Contributor, such addition of the Contribution causes such 
combination to be covered by the Licensed Patents.  The patent license 
shall not apply to any other combinations which include the Contribution.  
No hardware per se is licensed hereunder.  
c) Recipient understands that although each Contributor grants the 
licenses to its Contributions set forth herein, no assurances are provided 
by any Contributor that the Program does not infringe the patent or other 
intellectual property rights of any other entity.  Each Contributor 
disclaims any liability to Recipient for claims brought by any other 
entity based on infringement of intellectual property rights or otherwise.  
As a condition to exercising the rights and licenses granted hereunder, 
each Recipient hereby assumes sole responsibility to secure any other 
intellectual property rights needed, if any.  For example, if a third 
party patent license is required to allow Recipient to distribute the 
Program, it is Recipient's responsibility to acquire that license before 
distributing the Program.  
d) Each Contributor represents that to its knowledge it has sufficient 
copyright rights in its Contribution, if any, to grant the copyright 
license set forth in this Agreement.  
3.  REQUIREMENTS 

A Contributor may choose to distribute the Program in object code form 
under its own license agreement, provided that: 

a) it complies with the terms and conditions of this Agreement; and 
b) its license agreement: 
i) effectively disclaims on behalf of all Contributors all warranties and 
conditions, express and implied, including warranties or conditions of 
title and non-infringement, and implied warranties or conditions of 
merchantability and fitness for a particular purpose; 
ii) effectively excludes on behalf of all Contributors all liability for 
damages, including direct, indirect, special, incidental and consequential 
damages, such as lost profits; 
iii) states that any provisions which differ from this Agreement are 
offered by that Contributor alone and not by any other party; and 
iv) states that source code for the Program is available from such 
Contributor, and informs licensees how to obtain it in a reasonable manner 
on or through a medium customarily used for software exchange.  
When the Program is made available in source code form: 

a) it must be made available under this Agreement; and 
b) a copy of this Agreement must be included with each copy of the 
Program.  

Each Contributor must include the following in a conspicuous location in 
the Program: 


Copyright (c) {date here}, International Business Machines Corporation and 
others.  All Rights Reserved.  

In addition, each Contributor must identify itself as the originator of 
its Contribution, if any, in a manner that reasonably allows subsequent 
Recipients to identify the originator of the Contribution.  


4.  COMMERCIAL DISTRIBUTION 

Commercial distributors of software may accept certain responsibilities 
with respect to end users, business partners and the like.  While this 
license is intended to facilitate the commercial use of the Program, the 
Contributor who includes the Program in a commercial product offering 
should do so in a manner which does not create potential liability for 
other Contributors.  Therefore, if a Contributor includes the Program in a 
commercial product offering, such Contributor ("Commercial Contributor") 
hereby agrees to defend and indemnify every other Contributor 
("Indemnified Contributor") against any losses, damages and costs 
(collectively "Losses") arising from claims, lawsuits and other legal 
actions brought by a third party against the Indemnified Contributor to 
the extent caused by the acts or omissions of such Commercial Contributor 
in connection with its distribution of the Program in a commercial product 
offering.  The obligations in this section do not apply to any claims or 
Losses relating to any actual or alleged intellectual property 
infringement.  In order to qualify, an Indemnified Contributor must: a) 
promptly notify the Commercial Contributor in writing of such claim, and 
b) allow the Commercial Contributor to control, and cooperate with the 
Commercial Contributor in, the defense and any related settlement 
negotiations.  The Indemnified Contributor may participate in any such 
claim at its own expense.  


For example, a Contributor might include the Program in a commercial 
product offering, Product X.  That Contributor is then a Commercial 
Contributor.  If that Commercial Contributor then makes performance 
claims, or offers warranties related to Product X, those performance 
claims and warranties are such Commercial Contributor's responsibility 
alone.  Under this section, the Commercial Contributor would have to 
defend claims against the other Contributors related to those performance 
claims and warranties, and if a court requires any other Contributor to 
pay any damages as a result, the Commercial Contributor must pay those 
damages.  


5.  NO WARRANTY 

EXCEPT AS EXPRESSLY SET FORTH IN THIS AGREEMENT, THE PROGRAM IS PROVIDED 
ON AN "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, EITHER 
EXPRESS OR IMPLIED INCLUDING, WITHOUT LIMITATION, ANY WARRANTIES OR 
CONDITIONS OF TITLE, NON-INFRINGEMENT, MERCHANTABILITY OR FITNESS FOR A 
PARTICULAR PURPOSE.  Each Recipient is solely responsible for determining 
the appropriateness of using and distributing the Program and assumes all 
risks associated with its exercise of rights under this Agreement, 
including but not limited to the risks and costs of program errors, 
compliance with applicable laws, damage to or loss of data, programs or 
equipment, and unavailability or interruption of operations.  


6.  DISCLAIMER OF LIABILITY 

EXCEPT AS EXPRESSLY SET FORTH IN THIS AGREEMENT, NEITHER RECIPIENT NOR ANY 
CONTRIBUTORS SHALL HAVE ANY LIABILITY FOR ANY DIRECT, INDIRECT, 
INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING 
WITHOUT LIMITATION LOST PROFITS), HOWEVER CAUSED AND ON ANY THEORY OF 
LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING 
NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OR DISTRIBUTION 
OF THE PROGRAM OR THE EXERCISE OF ANY RIGHTS GRANTED HEREUNDER, EVEN IF 
ADVISED OF THE POSSIBILITY OF SUCH DAMAGES.  


7.  GENERAL 

If any provision of this Agreement is invalid or unenforceable under 
applicable law, it shall not affect the validity or enforceability of the 
remainder of the terms of this Agreement, and without further action by 
the parties hereto, such provision shall be reformed to the minimum extent 
necessary to make such provision valid and enforceable.  


If Recipient institutes patent litigation against a Contributor with 
respect to a patent applicable to software (including a cross-claim or 
counterclaim in a lawsuit), then any patent licenses granted by that 
Contributor to such Recipient under this Agreement shall terminate as of 
the date such litigation is filed.  In addition, If Recipient institutes 
patent litigation against any entity (including a cross-claim or 
counterclaim in a lawsuit) alleging that the Program itself (excluding 
combinations of the Program with other software or hardware) infringes 
such Recipient's patent(s), then such Recipient's rights granted under 
Section 2(b) shall terminate as of the date such litigation is filed.  


All Recipient's rights under this Agreement shall terminate if it fails to 
comply with any of the material terms or conditions of this Agreement and 
does not cure such failure in a reasonable period of time after becoming 
aware of such noncompliance.  If all Recipient's rights under this 
Agreement terminate, Recipient agrees to cease use and distribution of the 
Program as soon as reasonably practicable.  However, Recipient's 
obligations under this Agreement and any licenses granted by Recipient 
relating to the Program shall continue and survive.  


IBM may publish new versions (including revisions) of this Agreement from 
time to time.  Each new version of the Agreement will be given a 
distinguishing version number.  The Program (including Contributions) may 
always be distributed subject to the version of the Agreement under which 
it was received.  In addition, after a new version of the Agreement is 
published, Contributor may elect to distribute the Program (including its 
Contributions) under the new version.  No one other than IBM has the right 
to modify this Agreement.  Except as expressly stated in Sections 2(a) and 
2(b) above, Recipient receives no rights or licenses to the intellectual 
property of any Contributor under this Agreement, whether expressly, by 
implication, estoppel or otherwise.  All rights in the Program not 
expressly granted under this Agreement are reserved.  


This Agreement is governed by the laws of the State of New York and the 
intellectual property laws of the United States of America.  No party to 
this Agreement will bring a legal action under this Agreement more than 
one year after the cause of action arose.  Each party waives its rights to 
a jury trial in any resulting litigation.  

For additional information: http://jikes.sourceforge.net/.


---------------------------- 
USE OF THE MOZILLA BROWSER 

The Mozilla browser is licensed under the Mozilla Public License Version 
1.1.  Any terms in the SlickEdit Inc.  End User License Agreement which 
differ from the Mozilla Public License are offered by SlickEdit alone, not 
by any third parties.  

http://www.mozilla.org/

---------------------------- 
USE OF XERCES

This product includes software developed by the Apache Software Foundation
(http://www.apache.org/), specifically the Xerces XML parser. The software
is made available according to the following license:


The Apache Software License, Version 1.1


Copyright (c) 1999-2000 The Apache Software Foundation.  All rights
reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions
are met:

1. Redistributions of source code must retain the above copyright
   notice, this list of conditions and the following disclaimer.

2. Redistributions in binary form must reproduce the above copyright
   notice, this list of conditions and the following disclaimer in
   the documentation and/or other materials provided with the
   distribution.

3. The end-user documentation included with the redistribution,
   if any, must include the following acknowledgment:

   "This product includes software developed by the
    Apache Software Foundation (http://www.apache.org/)."

   Alternately, this acknowledgment may appear in the software itself,
   if and wherever such third-party acknowledgments normally appear.

4. The names "Xerces" and "Apache Software Foundation" must
   not be used to endorse or promote products derived from this
   software without prior written permission. For written
   permission, please contact apache@apache.org.

5. Products derived from this software may not be called "Apache",
   nor may "Apache" appear in their name, without prior written
   permission of the Apache Software Foundation.


THIS SOFTWARE IS PROVIDED ``AS IS'' AND ANY EXPRESSED OR IMPLIED
WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED.  IN NO EVENT SHALL THE APACHE SOFTWARE FOUNDATION OR
ITS CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF
USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT
OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
SUCH DAMAGE.

====================================================================

This software consists of voluntary contributions made by many individuals
on behalf of the Apache Software Foundation and was originally based on
software copyright (c) 1999, International Business Machines, Inc.,
http://www.ibm.com.  For more information on the Apache Software
Foundation, please see <http://www.apache.org/>.

---------------------------- 
USE OF THE XPM FORMAT

XPM is a format used to store and retrieve X pixmaps.  It is governed by 
the following license:

Copyright (C) 1989-95 GROUPE BULL
Permission is hereby granted, free of charge, to any person obtaining a 
copy of this software and associated documentation files (the "Software"), 
to deal in the Software without restriction, including without limitation 
the rights to use, copy, modify, merge, publish, distribute, sublicense, 
and/or sell copies of the Software, and to permit persons to whom the 
Software is furnished to do so, subject to the following conditions: 

The above copyright notice and this permission notice shall be included 
in all copies or substantial portions of the Software. 

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS 
OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, 
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL 
GROUPE BULL BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER 
IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN 
CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE. 

Except as contained in this notice, the name of GROUPE BULL shall not be 
used in advertising or otherwise to promote the sale, use or other dealings 
in this Software without prior written authorization from GROUPE BULL. 


