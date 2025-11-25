
Welcome to Visual SlickEdit v9.0.1 for Windows
Copyright 1988-2004 SlickEdit Inc.

SlickEdit Inc.
3000 Aerial Center Parkway
Suite 120
Morrisville, NC  27560
USA

+1 919.473.0070
+1.800.934.EDIT (USA)
+1 919.473.0080 fax

http://www.slickedit.com/

Product Support:
support@slickedit.com
http://www.slickedit.com/support
9:00 AM to 6:00 PM EST
Monday through Friday

-----------------------------------------------------------------------

CONTENTS

 1. Additional Documentation
 2. v9.0.1 Fixes
 3. v9.0 New Features
 4  v9.0 Release Notes
 5. Additional Information
 6. Copyrights & Licenses

1. ADDITIONAL DOCUMENTATION

The Visual SlickEdit User Guide, Slick-C Macro Programming Guide, and
emulation charts are available in PDF format from within the online help
once the product is installed. The Getting Started booklet is available
in the docs directory on the CD.

The PDF files are readable using the Adobe Acrobat Reader or a comparable
PDF reader. Download the Adobe Acrobat Reader from http://www.adobe.com.

-------------------------------------------------------------------------
2. v9.0.1 Fixes

 a. C++ Refactoring

    * Fixed large memory leak

    * Numerous enhancements for better speed and less memory use

    * User now prompted for location of included files that cannot be found

    * Tagging updated after refactorings, and after undoing a refactoring

    * List of files sent to the refactoring engine has less false positives

    * Improved parsing
       - Preprocessor now ignores incorrect syntax in #if 0 blocks
       - Improved support for friend classes
       - Improved support for parsing MFC applications
       - Improved support for overloaded operators
       - Improved support for heavily templated code (specifically STL)
       - Improved symbol lookup when using namespaces
       - Added support for typeof() (GNU-specific)
       - Added support for __uselocale() (GNU-specific)

    * Refactoring results dialog improvements
       - File list now sorted alphabetically
       - No longer adds blank line to the end of a file that was refactored

    * Better Visual Studio integration
       - Improved support for getting includes from Visual Studio projects
       - Added support for $(ENVVAR) expansion
       - Added support for Windows DDK compiler suite

    * Improved individual refactorings
       - Rename is now faster and has a better collision detection algorithm
       - Rename will now report errors about potential collisions
       - Move Static Field now automatically finds file to insert the static initializer
       - Create Standard Methods can now be triggered from anywhere within the class
       - Encapsulate Field no longer reorders bit fields

    * Refactoring menu is now always visible in C++ files

 b. Debugger

    * Fixed a problem that would sometimes cause breakpoints to be disabled or
      make a step-into fail to stop in the CLR Debugger

    * Fixed bug where floating point values were displayed incorrectly in
      tooltips in the gdb interface, Java debugger, and CLR debugger

    * Fixed bug where values of reference variables were displayed incorrectly
      in the gdb interface

    * Tooltips now print values of members of structures, classes, and arrays
      in the gdb interface, Java debugger, and CLR debugger

    * Added option to turn off tooltips in in the gdb interface, Java
      debugger, and CLR debugger


 c. DIFFzilla (TM)

    * Fixed a display issue when using vsdiff.exe to do a multi-file diff

    * When running a multi-file diff in a separate process the recursive option
      is respected now

 d. Miscellaneous

    * Fixed bug where backup option "Same directory as *.BAK" was broken.

 e. Tagging

    * Fixed rare tagging crash in C/C++ and C# resulting from enum's with
      extremely long names

    * Fixed tagging crash with VB Script embedded in HTML

 f. Visual Studio Integration

    * Fixed a number of issues when using Visual SlickEdit with Visual Studio
      solution files

 g. VB Script

    * Fixed syntax expansion case when hitting ENTER at beginning of syntax
      indent word (e.g. while, for, etc.). Extra indent was being added.

    * Fixed syntax expansion case when hitting SPACE to expand a clause
      (e.g. while, function, etc.). The end-clause (e.g. "end while",
      "end function", etc.) was being inserted when it was already present.
      The problem only occurred when indenting with tabs.

 h. VI Emulation

    * Fixed a problem where using "cw" in command mode did not remove all of
      the spaces that it should

    * Fixed a problem where using "x" in command mode would put the wrong
      character on the clipboard

-------------------------------------------------------------------------
3. V9.0 NEW FEATURES

Language/Environment Features

 a. C++ Refactoring

    Languages Supported:  C++

    Visual SlickEdit now includes C++ refactoring, an industry first.

    * Rename: Provides the ability to rename variables, methods, and
      classes. Updates the rest of the code to use the changed name.

    * Extract Method:  After selecting a set of lines, Extract Method
      creates a new method with the selected lines as the body.  Any
      undeclared variables are discovered and created as parameters to
      the new method.

    * Encapsulate Field: Generates getter and setter methods for the
      specified variable and makes that variable private.

    * Move Method: Moves a method from one class to another and updates
      references accordingly.

    * Move Static Field: Moves a static data member from one class to
      another and updates references accordingly.

    * Convert Static Method to Instance Method: Changes a static method
      to an instance method and updates any references to change how
      the method is accessed.

    * Convert Global to Static Field: Moves globally declared variables
      into a static field in a class. Updates references to refer to the
      new static variable.

    * Convert Local to Field: Moves a local variable from the body of a
      method to be a class member.  References to the local variable are
      replaced with references to the new data member.

    * Replace Literal with Declared Constant: Replaces the selected
      literal with a constant, replacing use of the literal with the
      new constant.

    * Create Standard Methods: Creates an assignment operator, copy
      constructor, default constructor and destructor for the selected
      class.


 b. Java GUI Builder for Swing and AWT

    Languages Supported:  Java

    The new Java GUI builder in Visual SlickEdit v9 enables developers to
    construct Java GUIs in Swing or AWT while also allowing simultaneous
    code editing. The Java GUI builder provides a toolbar of GUI widgets
    and a design pane for assembling the GUI.  A property window enables
    setting the properties for each element, such as specifying layout
    managers. The GUI builder generates code to implement the screen layout
    and updates the layout mode when the code is edited.


 c. CLR (Common Language Runtime) Debugger for .NET Applications

    Languages Supported:  C#, Visual Basic .NET, C/C++

    The CLR debugger in Visual SlickEdit allows developers to debug any
    .NET program compiled for the CLR environment from the familiar
    Visual SlickEdit debugger window.  By including this capability in
    Visual SlickEdit, developers can now edit, build, run and debug
    .NET CLR applications using Visual SlickEdit.


 d. Code Completion for CLR Applications

    Languages Supported:  C#

    Code completion for CLR applications allows developers to view
    function help and parameter information for CLR library functions
    from within Visual SlickEdit.


 e. Surround With Language-Specific Structures

    Languages Supported:  C/C++, C#, Java, JavaScript, HTML, XML

    The Surround With feature provides the capability to select a code
    block and surround it with language-specific structures.  For example,
    in C/C++ and Java, the developer can now select a number of lines of
    code and surround them with an if, while, for, or do. Developers can
    modify these structures through the existing Visual SlickEdit alias
    capability. Surround With supports the following languages and constructs:

    * C/C++:  case, catch, default, do…while, finally, for, if, if…else,
      ifdef, ifndef, include once - #ifndef (tag) #define (tag) text #endif
      // (tag), struct, switch, try, type struct - typedef struct, type
      union - typedef union, while

    * Java/JavaScript:  case, catch, default, do…while, finally, for, if,
      if else, switch, try, while

    * C#:  case, catch, default, do…while, finally, for, if, if…else,
      ifdef, ifndef, include once - #ifndef (tag) #define (tag) text #endif
      // (tag), struct, switch, try, type struct - typedef struct, type
      union - typedef union, while, foreach

    * HTML:  anchor, blink, bold, definition list, definition list
      definition, definition list term, emphasis, font, general tag
      (prompts for tag name), heading 1, heading 2, heading 3, heading 4,
      heading 5, heading 6, italic, link, list item, ordered list,
      ordered list with li*, paragraph, preformatted*, style, table,
      table data, table row, underline, unordered list, unordered list with lio

    * XML: general tag (prompt for tag name)


 f. Statement Level Tagging

    Languages Supported:  C/C++, Java, Visual Basic .NET, VBScript

    Statement level tagging in Visual SlickEdit provides a detailed view
    of items in the Defs Tab (formerly the Procs Tab) for C/C++, Java, and
    Visual Basic .NET. Along with definitions, developers can now view
    constructs like if, while, and for statements.


 g. Improved VBScript Tagging Recognition

    Languages Supported: VBScript

    VBScript tagging in Visual SlickEdit has been improved and now provides
    more accurate tagging recognition.


 h. Ada Beautifier

    Languages Supported:  Ada

    Ada language support is enhanced in Visual SlickEdit v9 to provide the
    following beautifications:

    * Indentation: Easily change indentation and whether to indent with spaces
      or tabs.

    * Statements or Declarations: Change reserved word case and number of
      statements or declarations per line.

    * Horizontal Spacing: Change padding after binary operators, semicolons,
      commas and parentheses.

    * Vertical Alignment: Align on colon or in/out. Specify a number of blank
      lines after different language constructs.



Cross-Language Features


 a. Dual Monitor Support

    Visual SlickEdit now enables developers to take advantage of the extra real
    estate provided by dual monitors.  Visual SlickEdit remembers window
    locations and, once an item has been moved to a particular monitor, will
    display that item on the correct monitor in future sessions.


 b. Full Screen Editing Mode

    The new full screen editing mode in Visual SlickEdit allows developers to
    expand the edit window to the full size of the screen to provide additional
    coding real estate. Full screen editing is particularly useful when the
    developer is editing large files but does not need Visual SlickEdit toolbars
    and windows at that time.


 c. CodeWright Emulation

    Visual SlickEdit now includes CodeWright emulation, which provides CodeWright
    users with the ability to keep their familiar key bindings and easily migrate
    to Visual SlickEdit.


 d. Softwrap

    The new Softwrap feature Visual SlickEdit enables the developer to easily
    view long lines of code without scrolling. The line is wrapped as though
    a carriage return was inserted, however, the file itself is not modified.


 e. Background Search

    Visual SlickEdit now includes a background search capability, which allows the
    developer to continue editing while the search is being performed.  All of the
    powerful search features in Visual SlickEdit, such as color or regular
    expression search, are available in background searches.


 f. Limit Tag Display

    Large files, particularly XML files, may have a very large number of tags. The
    limit tag display feature in Visual SlickEdit limits the number of tags
    displayed so that the Defs Tab (formerly called the Procs Tab) is not overly
    large.


 g. Backup History

    Visual SlickEdit now provides a backup history, which is a powerful mechanism
    to view and restore previously saved versions of a file.  By using backup
    history, developers can easily revert to a previous version that was not
    checked into version control.


 h. Multiple Last-Recorded Macro

    Visual SlickEdit now includes a new command called execute_last_macro_key()
    to allow developers to quickly bind recorded macros to a set of keys, such as
    Ctl+0 through Ctl+9.

    To use this feature:

        * Bind execute_last_macro_key to the keys that you wish to be
          able to run recorded macros on.  Ctl+0...Ctl+9 are typical.

        * When recording a macro, press the key that you wish to bind it to
          when you stop recording.  For example, when done recording press Ctl+3
          to bind the newly recorded macro to that key.  Subsequent key presses
          of this key will run that macro.


 i. DIFFzilla Retain Settings

    When run from the command line, the DIFFzilla differencing system now retains
    settings for screen size and location as it has done from within Visual SlickEdit.


 j. HTML Help

    Visual SlickEdit is now includes a new help system that displays help using HTML,
    which allows easier navigation.   To ensure that all Visual SlickEdit users can
    use the new Help, the Mozilla browser is provided, if a browser is needed, for
    use on all supported platforms.


 k. Product Tutorial

    Visual SlickEdit now includes an interactive product tutorial, which can be
    launched from Help.  This new tutorial enables developers who are unfamiliar
    with many of the capabilities of Visual SlickEdit to quickly get oriented to
    many of the commonly used features of the product.


 l. Update Manager

    The new Visual SlickEdit Update Manager automatically notifies the developer
    when new patches or versions of the product are available. When a new patch or
    version becomes available, the Update Manager guides the user to the Visual
    SlickEdit download site to view what is in the release and to easily download
    and install the new patch or release.


-----------------------------------------------------------------------
4. V9.0 RELEASE NOTES

 a. Java GUI Builder


     The Java GUI Builder has the following requirements:

      *  Classes to be edited by the GUI Builder must derive from
         JPanel, JFrame, or another container class.

      *  The code to add items to GUI must be placed in a method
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

      * For C/C++, cannot get members, fields, or elements while debugging.


 d. Documentation and Online Help


     Online help:

     The documentation (including online help) has the following limitations:

      *  The Product Update function is not documented.

      *  Word Wrap on Soft Returns is not documented.

-----------------------------------------------------------------------
5. ADDITIONAL INFORMATION

   * JBuilder Limitations
     The project refresh command in JBuilder does not appear to detect changes
     that Visual SlickEdit has made to the project file (.jpx).  To see any
     changes that were made from within Visual SlickEdit, the project must be
     closed and reopened in JBuilder if you have the project open in both
     programs at the same time.

     Visual SlickEdit supports JBuilder directory views within a project, but
     only wildcard filters are supported.  Visual SlickEdit does not support
     JBuilder's regular expression filters or the case-sensitive filter option.

   * There is a known performance issue associated with Java debugger
     initialization
     of the JVM.  If the CLASSPATH is extremely long, startup using the step-into
     operation will take a long time. To avoid this, limit the project CLASSPATH
     to include only the necessary paths.
     paths.

   * Inline DTDs in XML documents do not always get tagged properly.

   * JSP global variables are not picked up by tagging when declared
     inside .jsp files.

   * XML files that use Schemas do not have their entities picked up
     for color coding when the root tag specifies both xmlns and
     xsi:schemaLocation attributes. Also, multiple space-delimited values for
     xsi:schemaLocation do not work.

   * CVS Integration
     Checking out a module from the CVS Integration interface does not work.

   * If you have a Java class that has two local classes with the same
     name you cannot set debug breakpoints on the second class.

-------------------------------------------------------------
6. COPYRIGHTS & LICENSES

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

For the convenience of our customers, the GNU Project debugger (GDB)
binaries are included with the installation of Visual SlickEdit.

The GNU Debugger has the following copyright:

Copyright (C) 1989, 1991 Free Software Foundation, Inc.
59 Temple Place, Suite 330, Boston, MA  02111-1307  USA

Please see the gdb tar file for details of the GNU Public License and
copyright information.

In keeping with the GNU Public License, the source code for the version of
GDB included with this installation is available from the SlickEdit web site
at http://www.slickedit.com/gdb

----------------------------
Portions of the code for Visual SlickEdit support of Visual Basic .NET and
Verilog were generated using ANTLR (http://www.antlr.org)

----------------------------

USE OF MOZILLA BROWSER

The Mozilla browser is licensed under the Mozilla Public License Version 1.1.
Any terms in the SlickEdit Inc. End User License Agreement which differ from the
Mozilla Public License are offered by SlickEdit alone, not by any third parties.






