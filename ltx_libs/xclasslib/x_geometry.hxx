#ifndef X_GEOMETRY_HXX
#define X_GEOMETRY_HXX

#include <iostream>

#include "X11/Intrinsic.h"
#include "classlib/hstring.hxx"

// Called by tools to save the their current geometry.
// 1) Takes the calling widget and the appClassName if needed.
//      The calling widget will be the save_geometry button widget for tools
//      using BX. For UIC tools it will be the toplevel widget of the tool.
// 2) Tahes the appClassName if needed. The only tool that needs to do
//      this currently is LED.

std::string save_position(Widget toplevel, char* appClassName = NULL);

// Called internally by save_position()

// Finds the actually position of the tool
int find_position(Widget toplevel, HString &pos_str, char* toolname);

// Makes the app-defaults directory inside the user home directory if
//      there already is not one.
int make_apps_dir(HString &user_home_dir);

// Makes the actual app-defaults file for the tool if there is not one.
//    If there is one, it will comment out the current geometry in the file
//    if there, and will add the new geometry string.
int make_app_file(HString user_home_dir, HString pos_str,
		  const char* toolname, HString &app_file_str, Widget shell,
		  const char* toolstring = NULL);


#endif
