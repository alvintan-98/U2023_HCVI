#ifndef FILE_SELECT_HXX
#define FILE_SELECT_HXX

#include <Xm/FileSB.h>

extern Widget CreateFileSelectionDialog(Widget parent, const char* classname,
                                        XtCallbackProc cb_proc,
                                        XtPointer client_data,
                                        Boolean use_new_search_proc = True,
                                        Boolean auto_resize = False); //LTXun18146 -phu
extern void setFileSelectOkSensitive(Widget fs, Boolean init = False);

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

