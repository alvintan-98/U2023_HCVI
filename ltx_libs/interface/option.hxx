/* Revision History
 *
 *  10-Aug-94   alb     added 2nd parameter to create and changed name
 *  29-May-94   alb     added OPTION_FILE_DIR
 *
 */

#ifndef OPTION_HXX
#define OPTION_HXX

#include "entry.hxx"

class OPTION : public ENTRY {
public:
         OPTION (GROUP_DEFN * owner_group, TEXT * initial_token);
         ~OPTION ();

    const char *class_name() { return "OPTION"; };
    Widget create_entry (Widget parent, Boolean = False); 

    void print ();

//private:
    TEXT *          label;
    TEXT *          value;
};

class OPTION_FILE_DIR
    {
    public:
         OPTION_FILE_DIR (Widget parent, TEXT * name);
         ~OPTION_FILE_DIR();

    Widget widget;
    TEXT *label;
    } ;

#endif /* OPTION_HXX */
