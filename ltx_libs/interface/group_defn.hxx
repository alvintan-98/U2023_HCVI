//  Revision History:
//
// 96-11-05     shm     Added isMultiPanelChild	and setMultiPanelParent and
//         
// 27-Sep-94    alb     added dynamicArgv member and related methods
// 09-Jun-94    alb     changed 4th argument of post to XtPointer
// 03-Jun-94    alb     added leadSyntax member
//      94-May-13   alb         Added padding member and getPad inline
//      93-Oct-05  judd         Updated for new 'post' prototype in order to
//                              handle f.action.
//	91-Sep-18  judd		GROUP_DEFN is derived from HELP_OBJ now to
//                              support -help option.
//	??-???-??  judd		Created.
//
#ifndef GROUP_DEFN_HXX
#define GROUP_DEFN_HXX

#include <Xm/Xm.h>

#include "help_obj.hxx" 
#include "linked_list.hxx"

class ENTRY;

class GROUP_DEFN : public HELP_OBJ {
protected:
        BOOL padding;
public:
            CTOR  GROUP_DEFN (INTERFACE * parent_interface);
    virtual DTOR ~GROUP_DEFN ();

    virtual const char *class_name() { return "GROUP_DEFN"; };

    virtual void post (TEXT * args[], COUNT arg_count, Widget w, XtPointer)=0;
    virtual void    instantiate () = 0; 
    virtual void    print (const char *title);
    virtual void    print ();
    virtual ENTRY * build_entry (TEXT * token); //= 0;(See source for problem)
    virtual VOID    setMultiPanelParent(Widget){};
    virtual BOOL    isMultiPanelChild() {return False;};
    VOID            buildDynamicArgv (TEXT *args[]); 
    VOID            freeDynamicArgv();

    void parse (Boolean skip_add = 0); 
    BOOL getPad()
        { return padding; }

//readable:
    INTERFACE * parent_interface;
    LINKED_LIST entries;
    Widget      instance_widget;

    TEXT name[256];
    TEXT title[256]; 
    TEXT *leadSyntax;  // will store syntax string appearing before f.dialog
                       // in menu definitions
    TEXT **dynamicArgv;  // will store argument list recovered by 
                         // getPopupArgs() in called by list building functions
                         // of dynamic popups. 

    TEXT *extra_arg; 

    TEXT *getArg()
        { return extra_arg; }
};

#endif // GROUP_DEFN_HXX 
