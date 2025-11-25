        Welcome to Visual SlickEdit v8.0.1 for Windows
            Copyright (c) 1993-2003 SlickEdit Inc.

	SlickEdit Inc.
	3000 Aerial Center Pkwy
	Suite 120
	Morrisville, NC 27560

	Phone: +1 919.473.0070
	Fax:   +1 919.473.0080

	email: support@slickedit.com
	URL  : http://www.slickedit.com/support/ 

CONTENTS
--------------------------------------------------------------------------------
 1. Additional Documentation
 2. Version 8.0 Major Features
 3. Update and Enhancement History
 4. Known Product Issues
 5. Copyrights & Licenses
 
-----------------------------------------------------------------------
1. Additional Documentation

   The Visual SlickEdit Users Guide, Installation Guide, Slick-C Macro 
   Programming Guide and Quick Reference Sheet (emulations) are available in the 
   docs directory of your Visual SlickEdit installation.  The documents are .pdf
   files, readable through Adobe Acrobat Reader. If you do not have Adobe
   Acrobat Reader, you may download it from the Adobe web site at
   http://www.adobe.com

-----------------------------------------------------------------------
2. Version 8.0 Major Features

   * Apache Ant Support
     Add Ant XML build files or makefiles to your project and the targets appear
     on the Build menu.  Multiple targets can be run in any order and the last
     build that you executed can be remembered as the default "Build" or
     "Rebuild" command for the project.
        
   * JBuilder Support
     Version 8.0 has support for JBuilder v7 and v8 (SE or Enterprise) projects.
     Open your project in Visual SlickEdit and your source files will be context
     tagged.  Your build commands will be configured to use JBuilder's command
     line tools.
     
   * Improved Integration with CVS
     Visual SlickEdit improves support for CVS with the ability to perform
     single and multi-file updates, histories, commits, and file comparisons.
          
   * Improved 3-Way Merge User Interface
     Visual SlickEdit's 3-Way merge user interface now has support for a 3 or
     4 pane view of your 3-Way merges.  This improved user interface makes it
     easier to rectify complex conflicts.
     
   * Java Debugger
     Added support for editing Java source while debugging and continuing the
     debug session (without restarting).
     Improved exception toolbar for debugging Java exceptions.
     
   * GDB Debugger
     Added support for debugging remote processes with GDB.
     Added a memory toolbar for examining memory contents.

   * XML Schema Tagging
     Visual SlickEdit now supports tagging XML schema files.  This allows
     developers to see an auto-list of elements and attributes while editing
     XML files that use an XML schema.
     
   * XML Tree Editing
     XML documents are now displayed in a tree in the Procs tab of the
     Project toolbar.  This tree can be used to navigate in your XML 
     document.  The XML tree can be used to search, add, and remove
     XML elements and attributes.
      
   * Directory Based Project Support
     Wildcards are now allowed in Visual SlickEdit projects.  This enables
     you to have all of the files in a directory tree added to your project and
     tagged.

   * Auto-Updated Distributed Tagging support
     Visual SlickEdit now supports adding additional tag files to your 
     workspace that are owned and maintained by another developer.  This is 
     useful when there are libraries or other sets of source code that you make
     calls into, but you do not have a local copy of the source on your machine.

   * Tag your workspaces from the command line
     The new vsmktags executable is used to create or update the tag file for a
     workspace without having to start the editor.  This makes it possible for
     tag file updates to be scheduled at a convenient time.

   * IBM PowerNP Projects
     Visual SlickEdit supports a new project type for IBM PowerNP development.
     This project type integrates Visual SlickEdit with the IBM PowerNP 
     environment for assembling/compiling and debugging PowerNP code.

   * Improved Programming Language Support
     - SAS
     - IBM PowerNP Assembler
     - Verilog
     - VB.Net
     - LEX and YACC
     - ANTLR
   
   * Secure FTP
     Perform secure FTP operations from Visual SlickEdit's FTP tab.
     Requires the OpenSSH client, version 3.0.2.
        
   * Section 508 accessibility compliance via JAWS compatibility
     Requires JAWS software to be installed before running the
     Visual SlickEdit setup program.  The Visual SlickEdit setup program
     will recognize that you have JAWS installed and present additional
     setup options.

   * Buffer Tabs
     There is a new toolbar called Buffer List ("View", "Toolbars...") that
     displays a tab for each open buffer making it easy to switch between
     buffers.
     
-----------------------------------------------------------------------
3. Update and Enhancement History

Version 8.0.1

Debugger:
  
  * Fixed bug.  Issue where switching active projects
    removed existing breakpoints.
    
  * Fixed bug.  Issue where user attached to a remote
    process, and could not see list of active threads until
    stepping into application.
    
DIFFzilla:
  * (Unix only) Fixed bug.  Visual SlickEdit would hang
    after closing a file from a multi-file diff if using
    KDE 3.1.
    
  * Fixed bug.  Diffing a text and a Unicode (e.g. UTF16)
    file in a path with spaces will give "Path not found"
    on the message line and no diff output.

  * Fixed bug.  Problem with Symbol diff of two symbols in
    same file frequently reports that symbols overlap when
    they do not.

  * Fixed bug. Problem that caused the items under combo boxes
    for paths not to repaint if the combo box was dropped and
    retracted.
    
  * Fixed bug. If only a path was specified for "Path 2", a
    trailing FILESEP (\ or /) was required for it to be
    recognized as a directory.
    
  * Added hotkeys to the "Text Compare" and "Multi-File" radio
    buttons.


Hex Editing:

  * Fixed bug. Editor would stack if "Show info for symbol
    under mouse" is checked and edit window was in hex mode.

  * Fixed bug. Using the mouse and scrolling in hex mode would
    work incorrectly.
  
Make System:

  * (Unix only).  Fixed bug.  Issue where shell commands
    (e.g. cd) on Unix were not recognized in pre/post build
    commands.
    
  * (Unix only).  Fixed bug.  Issue where jarring inner
    classes did not work on Unix due to the $ in the
    class file names.
     
  * Fixed bug.  Issue where post build commands would not
    run if building with Ant or custom 'other' tool.
    
  * Fixed bug.  Problem where Jar command built improperly
    if object (classes) directory was the same as the
    project directory.

Miscellaneous:

  * (Linux only) Fixed bug.  Many GLIBC-related problems on
    Linux were solved by dynamically linking executables.
    These problems included:
    - Crash on NIS/LDAP authenticating systems
    - Crash on GLIBC-2.3 distributions (e.g. Red Hat 9,
      Mandrake 9.1, etc.)

  * Fixed bug. Creating a lot of forms/dialogs under
    Windows 98(9x) would stack or crash the editor.

  * Fixed bug. Slick-C interpreter would stack when you
    edited Color Coding form.

  * Fixed bug. Buffer Tabs: Would not respond when you tried
    to close an unnamed buffer by right click menu.

  * (Unix only) Fixed bug. ALT key: The Alt key would not
    bring up the focus to the menus even if the user had
    the "Alt Menu" configuration option checked.

  * (Unix only) Fixed bug. Scrolling: In large files under
    UNIX, the scroll bar thumb position would disappear and
    scrolling would stop working.

  * (Unix only) Fixed bug.  SBCS characters above ASCII 127
    were not displayed correctly under Unix.
    
  * Fixed bug.  SFTP: Specifying an alternate port for the
    SSH server did not work.

Project:

  * Enhancement.  When adding files to a project, files
    that are already in the project will not be shown in
    the Open dialog.
    
  * Enhancement.  The Java Options dialog can now be
    resized to make it easier to view long classpath
    entries.
  
  * Fixed bug.  SAS projects: Issue where the
    "Submit to SAS" feature causes a crash for some log
    file formats.
    
  * (Unix only) Fixed bug.  Issue where extension specific
    projects support caused a Slick-C stack.
    
  * Fixed bug.  Issue where %i, %ir, %in did not get
    replaced correctly in the project command.

  * Fixed bug. preMacro target setting was not properly upgraded
    from 7.0 projects. The usrprjtemplates.vpt did not have a
    DOCTYPE tag added when created.

  * Fixed bug. Selecting SaveNone in project properties would
    result in all files being saved.

Tagging:

  * Fixed bug. Crash tagging mutually recursive XSD
    (XML Schema) include files.

  * Fixed bug.  Issue if classes declared in a namespace,
    Auto List Members member list did not properly get
    displayed.
    
  * Fixed bug. Issue in HTML tagging where the Auto List
    Members members list would insert in the wrong case
    when doing something like:
    
    <a href=   <-- case inserted wrong here -->
    
  * Fixed bug. Issue where Proc tree was not showing global
    variables for TCL.

  * Fixed bug. Issue where hitting SPACE after quoted string
    value in a JSP tag did not pop up attribute list.

  * Fixed bug. Auto-updated tag files where global tag files could
    not be deleted. Made local copy of auto-updated tag files
    read-only to prevent local modifications that would be lost
    during next update.

  * Fixed bug. Auto-updated tag file copy progress dialog did not
    show its progress bar.
    
  * Fixed several bugs during workspace upgrade to new format.

Verilog:

  * Fixed bugs.  Miscellaneous Verilog related Slick-C
    stacks.

  * Enhancement. Changed color coding settings to
    "Color identifiers followed by '(' as a function"
    for the Verilog color coding lexer.

  * Fixed bug. Crash bug tagging syntactically incomplete Verilog.

Version Control:

  * (CVS only) Fixed bug. Issue where the CVS module list
    would be wrong when you changed your CVSROOT environment
    variable.
    
  * (CVS only) Fixed bug.  Issue where directories with
    spaces caused Update Directory to not recurse into
    subdirectories.

  * (CVS only) Fixed bug. Issue that would cause the
    Checkout Module wizard to switch into the
    "Open Workspace from CVS" if the user expanded a
    module.

  * (CVS only) Fixed bug.  Issue where update did not work
    on a module that exists in a directory with spaces.

  * (CVS only) Fixed bug.  Doing a "Diff" from the Project
    toolbar "Version Control" menu would fail to open local
    copy of file.
    
  * (SourceSafe only) Fixed bug.  Issue where checkout of
    files with foreign characters in the name would fail.

XML:

  * Fixed bug. XML Proctree: Inserting an element with an
    end tag would insert the end tag incorrectly.

  * Fixed bug. The URL Mappings dialog did not restore mappings
    across sessions.


Version 7.0.1

Beautifier:

  * Fixed bug. An extra linebreak could be inserted
    before comments after preprocessing.

  * Fixed bug. "else" statement could be incorrectly
    cuddled to a closing brace from a statement that
    was not an "if" statement.

Debugger:

  * Enhancement. Added the ability to detach a debug session
    from a Java process without closing the Java process.

  * Enhancement. Added support for debugging Java applets
    using appletviewer and the integrated debugger.

  * Enhancement. Upgraded the shipping version of GDB
    to 5.2.

  * Enhancement. Added registers toolbar for viewing the
    content of the program registers in GNU-C/C++
    applications.

  * Enhancement. Add support for expanding argv and argc
    as a special case in C++ code.

  * Fixed bug. If you had a Java project with multiple
    main()'s, and "Build first" was on, you would be
    prompted twice to select which main() to invoke.

  * Fixed bug. When hitting the first breakpoint in a
    new thread, the active thread was not immediately
    highlighted.

  * Fixed bug. The Autos toolbar in the debugger did not
    know how to display argv[].

  * Fixed bug. When attaching to a process using the GDB
    interface, the editor did not show all threads as
    suspended, even though GDB suspends all threads when
    it attaches.

  * Fixed bug. The "Port to connect to vsdebugio using" on the
    "Settings" tab of the Debug Options dialog did not get saved
    when changed.

  * Fixed bug. Java Debugger was sporadically missing breakpoints.

  * Fixed bug. Make use of project tags database to locate
    source files when debugging.  Also improved algorithm for
    finding the right source file when there were multiple
    source files with the same name in different project dirs.


DIFFzilla:

  * Enhancement.  New cleaner and more compact interface.

HTML:

  * Fixed bug. Typing a <script> tag with code after
    it could crash the editor.

Java:

  * Fixed bug. Various issues with the default output path
    for Java projects.  Users can now specify the output
    directory to go anywhere.

  * Fixed bug. A Java project could not execute a main() in
    an inner class.

  * Fixed bug. "Make Jar" tool did not always jar all of
    the files in the project.

  * Fixed bug. Java inner classes were not added to the jar
    file.

  * Fixed bug. CLASSPATH with spaces could cause problems.

  * Fixed bug. Insert virtual function now honors brace style.


Project:

  * Fixed bug. The Java Options dialog and GNU C/C++ Options
    dialog would sometimes show an incorrect output directory.
    This was most likely to happen when viewing the project
    properties for an inactive project.

  * Fixed bug. The EJB Wizard would sometimes generate a
    void ejbCreate method that would try to return int.

  * Fixed bug. Disabled "Generate Makefile" menu item for
    project types that are not supported.

  * Fixed bug. Setting "Beep on completion" caused problems
    building Visual Studio .NET projects.

  * Fixed bug. The Applet wizard did not use the active
    configuration's output directory when generating the
    html file.

  * Fixed bug. Extension specific projects did not work.

  * Fixed bug. Building a Java project with a lot of files
    did not work.

  * Fixed bug. Upgrading a 6.0 project to a 7.0 project did
    not preserve the configurations' output directory.

  * Fixed bug. Opening a C# workspace could crash the editor.

Miscellaneous:

  * Enhancement. Added support for editing and viewing XMLdoc
    comments.

  * Enhancement.  Added full support for FLEXlm's heartbeat
    features, including idle license timeout whereby the
    license manager daemon reclaims licenses from users who
    have either left their Visual SlickEdit session idle beyond
    the timeout period (as configured by the license administrator)
    or whose editing sessions have terminated abnormally. After a
    user loses a Visual SlickEdit license due to an idle timeout,
    Visual SlickEdit attempts to checkout the license again
    for a configurable number of retries (default: 5).  If all
    retry attempts fail, Visual SlickEdit will exit after
    prompting the user to save modified files.

  * Enhancement.  Added ability to save or print the Procs tree or
    Calls/Uses tree.

  * Fixed bug. If you used the "goto-url" command, it would
    not correctly launch Netscape 6 or Mozilla.

  * Fixed bug. Putting a ";;" in the Begin/End pairs for a
    language causes a Slick-C stack when running
    find-matching-paren.

  * Fixed bug. "translate" Slick-C builtin did not work as
    documented. If the second parameter was not specified,
    the input string is returned upcased.

  * Fixed bug. "Go to Error/Include File" could cause a
    Slick-C stack.

Searching:

  * Fixed bug. There was a crash bug when searching a one
    line file larger than 1GB.

Tagging:

  * Enhancement. Added tagging for the SAS language.

  * Enhancement. Made "Properties" available on the right-click
    menu on the Procs tab of the Project toolbar.

  * Enhancement. Added a "Expand" button to the Calls/Uses
    dialog.

  * Fixed bug. Procs tab on Project toolbar would sometimes
    show a new file with a "-", even though the files inside
    of it had not yet been filled in.

  * Fixed bug. If the Tagging toolbar was docked, jumping to
    a tag could cause a tag file to be rebuilt.

  * Fixed bug. Working in a Cobol file could occasionally cause
    a hang.

  * Fixed bug. All C# libraries were not tagged when running
    Autotag.

  * Fixed bug. Derived class feature did not show things
    derived from fully qualified super-classes.

  * Fixed bug. Fixed tagging bug dealing with unnamed unions,
    structs, and enumerated types in C#.

XML:

  * Fixed bug. Typing an XML tag would sometimes cause the tag
    to be cased incorrectly.


Version 7.0

   * Java Debugger Integration
     Perform all debugger operations within Visual SlickEdit - stepping,
     setting breakpoints, stack dumps, watch variables, threading, and more.
     Visual SlickEdit supports Java debugging for any JVM that uses the
     JDWP (Java Debug Wire Protocol), which includes JDK 1.3 and above.

   * XML Support
     A list of tags or attributes, based on your DTD, is automatically displayed
     as you type to assist you in entering valid XML. The DTD can be local or
     automatically downloaded via HTTP. Tags and attributes are automatically
     color coded for easier viewing based on your DTD. When you open an XML
     file, the encoding specification is automatically recognized.

   * Visual Studio .NET Support
     In addition to seamless support for Visual C++ workspaces and projects,
     we have added support for Visual Studio .NET solutions (workspaces) and
     projects. Open your solution from Visual SlickEdit, and your source is
     automatically tagged for all symbols (classes, methods, variables, etc.),
     and your build/compile commands are set up. This further enriches our
     support for C++, C#, and Visual Basic.

   * Unicode Support
     In addition to DBCS character sets, Visual SlickEdit now supports UTF-8,
     UTF-16, UTF-32, and various XML encodings. Files can be saved with or
     without signature, in big or little endian byte-ordering. Encoding is
     automatically recognized when you open a file, or can be set per file type.
     File "Open" and "Save As" dialogs let you specify the encoding. Additional
     Unicode features include:

       - DIFFzilla file differencing - Side-by-side file differences and
         multi-file differencing support Unicode files and file names
       - Unicode or composite character at the cursor is displayed in
         hexadecimal
       - Surrogate character support
       - Level 1 Unicode regular expression support
       - Customizable color coding for Unicode files
       - Unicode-to-UCN and UCN-to-Unicode conversions (e.g. '\u0061' <-> 'a'
         for Java and C#)
       - Unicode file names - File Open and Save and multi-file Find dialogs
         support Unicode file names

   * Reindent source using Tab key
     Our GNU and EMACS emulations have always had this.  We have improved this
     feature and made it available to all emulations.  By default, pressing the
     Tab key when in leading spaces reindents the line only if the line is
     indented further.  If you always want to reindent the source line, turn on
     the "Reindent" option ("Tools", "Configuration", "File Extension Setup...",
     select the Indent Tab).

   * CodeWarrior emulation

   * Project Build and Rebuild tools now support Pre and Post build commands.

   * (Improved) Extension Options dialog reorganized for greater ease-of-use.
     You will now have an easier time navigating through your extension options
     since we have grouped common options onto tabs.
     ("Tools", "Configuration", "File Extension Setup...")

   * (Improved) New option to always bring up the Find and Replace dialogs
     expanded for doing multi-file searches and replaces.
     ("Tools", "Configuration", "General", "Search" tab)

   * (Improved) Color coding dialog reorganized for greater ease-of-use.

   * (Improved) DIFFzilla now supports differencing all symbols in one file
     against another.  This is handy when you want to know what components
     you or someone else has modified.

   * Tagging now supports Java Generics (Template classes in Java)

   * Added preconfigured editing modes for INI files and Makefiles.


Version 6.0c

  * See slickc.doc for information on Slick-C enhancements.

  * Parameter type matching for C, C++, and Java.  When using
    Auto Parameter Info (previously called Auto Function Help), valid
    symbol expressions with matching types are automatically listed.

    Example (C++):

       struct MYSTRUCT {
          int x;
          int y;
       };
       void fun1(MYSTRUCT *pmystruct) {
       }
       void callfun1(MYSTRUCT *pstruct) {
           int notlisted;
           MYSTRUCT mystruct;

           fun1(   <--  When type open param, Auto parameter info
                        displays list with "&mystruct" and "pstruct"
       }

  * The mini-HTML control now supports selecting text and copying to clipboard.
    This allows you to copy sample code or other text from comments displayed
    by Parameter Info.

  * Dialogs for configuring Java JDK project options.
    We have made it even easier to set up your Java build environment. The
    Java Options dialog enables you to easily set the options for your
    build by providing an interface for setting compile, execute, debug,
    javadoc and jar options.

  * DIFFzilla Symbol Diff:
    Choosing a symbol to diff in 2 files is easy. Click on the "Symbols"
    button from the Diff dialog ("Tools", "File Difference...") and either
    choose the symbol from the list, or incrementally search for a matching
    symbol by typing a part of the symbol name into the "Select a Symbol"
    combo box.

  * DIFFzilla enhanced to allow you to difference a range of lines.  This
    allows you to easily diff a section of code which has been moved to another
    file.  You can also diff parts of the same file.

  * The class browser now allows you to add and remove members of
    a C++ class.  Right click on a class in the class browser and select
    one of the menu items "Add Member Function", "Add Member Variable",
    or "Add Virtual Function".

  * Improved Project support for multiple configurations.

  * Option to build your project automatically before a Build command
    (e.g. "Execute" or "Debug"). Check the "Build first" option on the
    Tools tab of the Project Properties dialog.

  * Added ability to add and remove files to a Visual C++ project file
    (.dsp) when you have a Visual C++ workspace(.dsw) open.

  * Context Tagging for HTML improved to include tag and attribute
    documentation.

  * Improved HTML Auto List Members for <A href=<cursor here> case, so that
    it will list all anchors (i.e. <A name=...>) in the current file.

  * CFML Context Tagging support is now separate from HTML. We did this so
    that Context Tagging would not include CFML-specific members when the
    user was writing pure HTML.

  * CFML Beautifier now separates its settings from the HTML Beautifier. We
    did this because CFML has many additional tags that do not occur in pure
    HTML.

  * Tagging and color coding for XML DTD's.

  * Context Tagging for JSP

  * Support for C# (C-Sharp) including Context Tagging, color coding,
    syntax expansion, syntax indenting, and SmartPaste.

  * Support for tagging C# libraries (COM+)

  * C# "main" alias which automatically inserts a Main entry point that uses
    the System namespace. Simply type "main" followed by Space.

  * Beautifier for C# (C-Sharp)

  * Improved Context Tagging for VBScript including Auto Parameter Info.

  * Support for VHDL including Context Tagging, color coding,
    syntax expansion, syntax indenting.

  * Support for Python including Context Tagging, color coding,
    syntax expansion, syntax indenting, and SmartPaste.

  * Context Tagging for PHP

  * Support for CFML including Context Tagging and color coding.

  * Context Tagging for CFScript (Cold Fusion Script)

  * Context Tagging list members and parameter info help windows are now
    sizable.

  * Improved support for Perl.  Context Tagging is faster, Context
    Tagging lists local variables, and color coding has been improved.

  * Context Tagging Auto Parameter Info enhanced to automatically enter
    the prototype argument name.

  * Improved support for Intel assembly (including IA-64)

  * Find, replace, and print dialogs enhanced to support select all
    files in the workspace.

  * Files tab of Project toolbar allows you to check in/out
    all files from the project or workspace.

  * Print preview enhanced to allow for better window sizing.

  * Auto Parameter Info for SAS.

-----------------------------------------------------
4. Known Product Issues

   * JBuilder Limitations
     The project refresh command in JBuilder does not appear to detect changes 
     that Visual SlickEdit has made to the project file (.jpx).  To see any 
     changes that were made from within Visual SlickEdit, the project must be 
     closed and reopened in JBuilder if you have the project open in both 
     programs open at the same time.
     
     Visual SlickEdit supports JBuilder directory views within a project, but 
     only wildcard filters are supported.  Visual SlickEdit does not support 
     JBuilder's regular expression filters or the case-sensitive filter option.

   * There is a known performance issue associated with Java debugger
     initialization of the JVM.  If the CLASSPATH is extremely long,
     startup using the step-into operation will take a long time.  To
     avoid this, limit the project CLASSPATH to include only the necessary
     paths.

   * Inline DTDs in XML documents do not always get tagged properly

   * JSP global variables are not picked up by tagging when declared inside
     .jsp files.

   * XML files that use Schemas do not have their entities picked up
     for color coding when the root tag specifies both xmlns and 
     xsi:schemaLocation attributes. Also, multiple space-delimited values for 
     xsi:schemaLocation do not work.

   * CVS Integration
     Checking out a module from the CVS Integration interface does not work.

   * If you have a Java class that has two local classes with the same name
     you cannot set debug breakpoints on the second class

-------------------------------------------------------------
5. COPYRIGHTS & LICENSES

This product includes software developed by the Apache Software
Foundation (http://www.apache.org/), specifically the Xerces
XML parser.  The software is made available according to the
following license:

/*
 * The Apache Software License, Version 1.1
 *
 *
 * Copyright (c) 1999-2000 The Apache Software Foundation.  All rights
 * reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in
 *    the documentation and/or other materials provided with the
 *    distribution.
 *
 * 3. The end-user documentation included with the redistribution,
 *    if any, must include the following acknowledgment:
 *       "This product includes software developed by the
 *        Apache Software Foundation (http://www.apache.org/)."
 *    Alternately, this acknowledgment may appear in the software itself,
 *    if and wherever such third-party acknowledgments normally appear.
 *
 * 4. The names "Xerces" and "Apache Software Foundation" must
 *    not be used to endorse or promote products derived from this
 *    software without prior written permission. For written
 *    permission, please contact apache@apache.org.
 *
 * 5. Products derived from this software may not be called "Apache",
 *    nor may "Apache" appear in their name, without prior written
 *    permission of the Apache Software Foundation.
 *
 * THIS SOFTWARE IS PROVIDED ``AS IS'' AND ANY EXPRESSED OR IMPLIED
 * WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
 * OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED.  IN NO EVENT SHALL THE APACHE SOFTWARE FOUNDATION OR
 * ITS CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF
 * USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT
 * OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 * ====================================================================
 *
 * This software consists of voluntary contributions made by many
 * individuals on behalf of the Apache Software Foundation and was
 * originally based on software copyright (c) 1999, International
 * Business Machines, Inc., http://www.ibm.com.  For more
 * information on the Apache Software Foundation, please see
 * <http://www.apache.org/>.
 */

----------------------------
For the convenience of our customers, the GNU Project debugger (GDB)
binary is included with the installation of Visual SlickEdit.

The GNU Debugger has the following copyright:

 Copyright (C) 1989, 1991 Free Software Foundation, Inc.
 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA

Please see the gdb tar file for details of the GNU Public License and
copyright information.

In keeping with the GNU Public License, the source code for the version of
GDB included with this installation is available from the SlickEdit web site
at http://www.slickedit.com/gdb

Portions of the code for Visual SlickEdit support of VB.NET and Verilog were
generated using ANTLR (http://www.antlr.org)


