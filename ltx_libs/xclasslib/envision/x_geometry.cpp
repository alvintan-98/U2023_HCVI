//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Pat Levoshko
// x_geometry.cxx  --
//
// Revision History:
//
//   01/05/2000 : Pal  : Rewrote save_position() and make_spp_file()
//                       to handle LED. Only want one function to do
//                       all the jobs. More robust.
//   11/16/2000 : ming : LTXun14342: save geometry for optool changed.
//   11/01/2000 : Pal  : Added the ability to save the geometry in a file
//                       under a tool name, while using a different string
//                       i.e. The editor uses debugger.geometry in the Led
//                       file.
//   08/30/2000 : Pal  : Created
//
//////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <stdio.h>
#include <pwd.h>
#include <sys/types.h>
#include <unistd.h>
#include <X11/IntrinsicP.h>
#include <x_geometry.hxx>
#include <sys/stat.h>
#include <Xm/Protocols.h>
#include <signal.h>
#include <errno.h>
#include <string.h> // for strerror

#define APPDEFAULTS "unison-defaults"  //130662
const int MAXPATHLEN = 1024;


//-h- char* save_position(char*, Widget, char* appClassName = NULL)
//
// This is used by tools to save their geometry in an app-default
// file.  This method will do the following things.
// 1) Create an app-default directory if it is not there already.
// 2) Get the position and size of the calling tool.
// 3) Create an app-default file of the name toolname, using
//      toolname in the geometry string.  If the app-default
//      file already exists, the geometry will be appended to
//      the end.

std::string save_position(Widget toplevel, char* appClassName)
{

    Widget shell = toplevel; 
    Display  *dsp = XtDisplayOfObject(shell);
    char* appName;
    char* appClass;

    // We need the top level shell of the widget. Find it.
    while (!XtIsTopLevelShell(shell))
	{
	shell = XtParent(shell);
	}

    // All we need here is the appClass.
    XtGetApplicationNameAndClass(dsp, &appName, &appClass);
    
    // Lets see if the app-defaults directory is in the user_name
    // directory. If not, make it.
    HString user_home_dir = "";
    if (make_apps_dir(user_home_dir) == 1)
	return ( std::string(user_home_dir));

    // Lets find the position of the tool
    HString pos_str = "";
    if (find_position(shell, pos_str, appClass) == 1)
    	return ( std::string(pos_str));

    // Append the position to the app-defaults file. Or create a new
    // file if needed.
    HString app_file_str = "";
    if (appClassName)  // Currently only LED uses this.
	{
	if (make_app_file(user_home_dir, pos_str, appClass, app_file_str, shell, appClassName) == 1)
	    return ( std::string(app_file_str));
	}
    else
	{
	if (make_app_file(user_home_dir, pos_str, appClass, app_file_str, shell) == 1)
	    return ( std::string(app_file_str));
	}

    std::string reply("Geometry saved");

    // Return saved string.
    return ( reply );

}

//-h- char* int find_position(Widget, HString &, char*)
//
// This method is used to find the geometry of the tool passed in
// by the Widget.

int find_position(Widget toplevel, HString &pos_str, char* toolname)
{

    XWindowAttributes win_attributes;
    XSizeHints hints;
    Status status;
    Window wmframe, junkwin;
    HString geostring = "";
    
    int dw = DisplayWidth (XtDisplay(toplevel), DefaultScreen(XtDisplay(toplevel)));
    int dh = DisplayHeight (XtDisplay(toplevel), DefaultScreen(XtDisplay(toplevel)));	
    int rx, ry, xright, ybelow;
    int showright = 0, showbelow = 0;
    char temp[10] = "";
    
    long longjunk;
  
    if (!XGetWindowAttributes(XtDisplay(toplevel), XtWindow(toplevel), &win_attributes))
	{
	geostring = "Can't get window attributes.";
	pos_str = geostring;
	return (1);
	}

    (void) XTranslateCoordinates (XtDisplay(toplevel), XtWindow(toplevel), win_attributes.root, 
				  -win_attributes.border_width, -win_attributes.border_width,
				  &rx, &ry, &junkwin);
                                
    xright = (dw - rx - win_attributes.border_width * 2 - win_attributes.width);
    ybelow = (dh - ry - win_attributes.border_width * 2 - win_attributes.height);

    // compute size in appropriate units
    status = XGetWMNormalHints(XtDisplay(toplevel), XtWindow(toplevel), &hints, &longjunk);
    if (status  &&  hints.flags & PResizeInc  && hints.width_inc != 0  &&  hints.height_inc != 0)
	{
	if (hints.flags & (PBaseSize|PMinSize))
	    {
	    if (hints.flags & PBaseSize)
		{
		win_attributes.width -= hints.base_width;
		win_attributes.height -= hints.base_height;
		}
	    else
		{
		// ICCCM says MinSize is default for BaseSize
		win_attributes.width -= hints.min_width;
		win_attributes.height -= hints.min_height;
		}
	    }
	snprintf(temp, sizeof(temp), "%d", win_attributes.width/hints.width_inc);
	geostring += temp;
	geostring += "x";
	snprintf(temp, sizeof(temp), "%d", win_attributes.height/hints.height_inc);
	geostring += temp;
	}
    else
	{
	sprintf(temp, "%d", win_attributes.width);
	geostring += temp;
        geostring += "x";
	sprintf(temp, "%d", win_attributes.height);
	geostring += temp;
	}
	
    if (!(hints.flags&PWinGravity))
	hints.win_gravity = NorthWestGravity;
    // find our window manager frame, if any
    wmframe = XtWindow(toplevel);
    while (True)
	{
	Window root, parent;
	Window *childlist;
	unsigned int ujunk;

	status = XQueryTree(XtDisplay(toplevel), wmframe, &root, &parent, &childlist, &ujunk);
	if (parent == root || !parent || !status)
	    break;
	wmframe = parent;
	if (status && childlist)
	    XFree((char *)childlist);
	}
    if (wmframe != XtWindow(toplevel))
	{
	// WM reparented, so find edges of the frame 
	// Only works if the window has corner gravity.  We would need to
	// know the original width of the window to correctly handle the
	// other gravities. 

	XWindowAttributes frame_attr;

	if (!XGetWindowAttributes(XtDisplay(toplevel), wmframe, &frame_attr))
	    {
	    geostring = "Can't get frame attributes.";
	    pos_str = geostring;
	    return (1);
	    }
	switch (hints.win_gravity)
	    {
	    case NorthWestGravity: case SouthWestGravity:
	    case NorthEastGravity: case SouthEastGravity:
	    case WestGravity:
		rx = frame_attr.x;
	    }
	switch (hints.win_gravity)
	    {
	    case NorthWestGravity: case SouthWestGravity:
	    case NorthEastGravity: case SouthEastGravity:
	    case EastGravity:
		xright = dw - frame_attr.x - frame_attr.width -
		    2*frame_attr.border_width;
	    }
	switch (hints.win_gravity)
	    {
	    case NorthWestGravity: case SouthWestGravity:
	    case NorthEastGravity: case SouthEastGravity:
	    case NorthGravity:
		ry = frame_attr.y;
	    }
	switch (hints.win_gravity)
	    {
	    case NorthWestGravity: case SouthWestGravity:
	    case NorthEastGravity: case SouthEastGravity:
	    case SouthGravity:
		ybelow = dh - frame_attr.y - frame_attr.height -
		    2*frame_attr.border_width;
	    }
	}
  // If edge gravity, offer a corner on that edge, otherwise offer
  // upper left unless some other corner is close to an edge of the screen.
  // (For corner gravity, assume gravity was set by XWMGeometry.
  // For CenterGravity, it doesn't matter.)
  if (hints.win_gravity == EastGravity  ||
      (abs(xright) <= 100  &&  abs(xright) < abs(rx)
        &&  hints.win_gravity != WestGravity))
      showright = 1;
  if (hints.win_gravity == SouthGravity  ||
      (abs(ybelow) <= 100  &&  abs(ybelow) < abs(ry)
        &&  hints.win_gravity != NorthGravity))
      showbelow = 1;
  
  if ( (showright) && (strcmp(toolname, "Optool") != 0) )
      {
      geostring += "-";
      sprintf(temp, "%d", xright);
      geostring += temp;
      }
  else
      {
      geostring += "+";
      sprintf(temp, "%d", rx);
      geostring += temp;
      }
  if ( (showbelow) && (strcmp(toolname, "Optool") != 0) )
      {
      geostring += "-";
      sprintf(temp, "%d", ybelow);
      geostring += temp;
      }
  else
     {
     geostring += "+";
     sprintf(temp, "%d", ry);
     geostring += temp;
     }

  pos_str = geostring;
  return (0);
  
}

//-h- char* int make_apps_dir(HString &)
//
// This method creates the app-defaults directory in the users path
// if there is not already on there.

int make_apps_dir(HString &user_home_dir)
{

    char dir_path[MAXPATHLEN] = "";
    mode_t cur_mask;

    uid_t     uid         = getuid();

    char buf_passw[1024];
    int rc;
    struct passwd password;
    struct passwd *dir_info;

    rc = getpwuid_r(uid, &password, buf_passw, 1024, &dir_info);

    if (dir_info == NULL)
    {
        if (rc != 0)
            errno = rc;
        return(1);
    }

    sprintf (dir_path, "%s/%s", dir_info->pw_dir, APPDEFAULTS);
    if (access (dir_path,F_OK) != 0)
	{
	cur_mask = umask(0);
           if (mkdir(dir_path, 0777) != 0)
	       {
               /* could not mkdir */
               user_home_dir = "Error creating unison-defaults directory";
	       return(1);
	       }
           umask(cur_mask);
	}
    user_home_dir = dir_path;    
    return 0;

}

//-h- char* int make_app_file(HString, HString, char*, HString &, Widget, char*)
//
// make_app_file creates an app-defaults file of the name toolname, with the
// current geometry of the tool. If the file is already there, it will comment
// out the old geometry and append the one onto the file.
//
// Example 1 - Application Shell)
//    For optool the output will be :
//
//    !Geometry of tool added by Envision
//    toolname.geometry: geometry
// or
//    !Geometry of tool added by Envision
//    Optool.geometry: 702x369-4+385
//
// Example 2 - Non Application Shell)
//    For envision tools the output will be :
//
//    !Geometry of tool added by Envision
//    toolname*toplevel.geometry: geometry
// or
//    !Geometry of tool added by Envision
//    AxisTool*axisTool.geometry: 765x307-21+410
//
// Example 3)
//    For LED (or tools of the same type) the output will be :
//
//    !Geometry of tool added by Envision
//    toplevel.geometry: geometry
// or
//    !Geometry of tool added by Envision
//    statusDisplay.geometry: 487x376+642+392
//
//    !Geometry of tool added by Envision
//    debugger.geometry: 607x423+0+0

int make_app_file(HString user_home_dir, HString pos_str, const char* toolname,
		  HString &app_file_str, Widget w, const char* toolstring)
{

    char file_name[MAXPATHLEN] = "";
    FILE *fp = NULL;
    HString contents = "";
    char buf[BUFSIZ];
    HString substring = "";
    HString commentedout = "";
    Widget shell = w;

    if (toolstring)
	{
	substring = toolstring;
	substring += ".geometry: ";

	commentedout = "!";
	commentedout += substring;
	}
    else
	{
	//if (XtIsApplicationShell(shell))
	if (XtParent(shell) == NULL)
	    {
	    substring = toolname;
	    substring += ".geometry: ";
    
	    commentedout = "!";
	    commentedout += substring;
	    }
	else
	    {
	    substring = toolname;
	    substring += "*";
	    substring += XtName(shell);
	    substring += ".geometry: ";
    
	    commentedout = "!";
	    commentedout += substring;
	    }
	}
 
    sprintf (file_name, "%s/%s", user_home_dir.data(), toolname);
    if (access (file_name,F_OK) != 0)
        {
        // Make a new file, write in geometry
        if ((fp = fopen(file_name, "w")) != NULL)
            {
            contents += "!Geometry of tool added by Unison\n";
            contents += substring;
            contents += pos_str;
            contents += "\n";
            fprintf(fp, "%s", contents.data());
            fclose(fp);
            }
        else
            {
            app_file_str = "Error creating unison-defaults file";
            return(1);
            }
        }
    else
        {
        FILE * output = fopen(file_name, "r");
 
        if (output != NULL)
            {
            while (fgets(buf, BUFSIZ, output) != NULL)
                {
                if ( (strstr (buf, substring) == NULL) ||
                     (strstr (buf, commentedout) != NULL) )
                    {
                    contents +=  buf;
                    }
                else
                    {
                    contents += "!Commented out by Unison\n";
                    contents += "!";
                    contents += buf;
                    }
                }
            fclose (output);
            }
	
        // Append the geometry to the buffer
        contents += "\n!Geometry of tool added by Unison\n";
        substring += pos_str;
        substring += "\n";
        contents += substring;
 
        // Make a new file, write buffer
        if ((fp = fopen(file_name, "w")) != NULL) {
            fprintf(fp, "%s", contents.data());
	    fclose(fp);
	}
	else {
      char szError[1024]; 
	  fprintf(stderr, "ERROR: saving geometry file %s err = %s(%d)\n",
		  (const char *)file_name, /* coerce the string object to a const char * for fprintf (otherwise it will attempt an int or agregate conversion */
		  strerror_r(errno, szError, 1024), /* covert errno to something readable */
		  errno) ; /* errno itself */
	}
 
 
        }
    return (0);
}
