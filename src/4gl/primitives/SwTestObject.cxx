////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2001 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// Copyright (C) LTX 2004
// Author: Mylene Marquez
// Created: June 4, 2004

#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <math.h>

#include <Xm/Xm.h>
#include <Xm/PushB.h>
#include <Xm/AtomMgr.h>
#include <Xm/Protocols.h>
#include <X11/Intrinsic.h>
#include <X11/cursorfont.h>
#include <Xm/RowColumn.h>
#include <Xm/CascadeB.h>
#include <Xm/ToggleB.h>

#define MAX_RESOURCE_LEN 80

/* End user code block <file_comments> */

/*
 * Motif required Headers
 */
#include <X11/StringDefs.h>
#include <Xm/DialogS.h>
#ifndef _XmMessageBox_h
#include <Xm/MessageB.h>
#endif
#if (XmVersion >= 1002)
#include <Xm/RepType.h>
#endif
#include <Xm/MwmUtil.h>

#include <Xm/ScrolledW.h>
#include <Xm/SelectioB.h>


/*
 * Globally included information.
 */
#include <strings.h>

#include <char_pointer.hxx>
int not_right_verbose = 0;
/*
 * Headers for classes used in this program
 */

#ifndef SW_TEST_OBJ_HXX
#include <SwTestObject.hxx>
#endif


XtIntervalId swto_InputId = (XtIntervalId)0;

GART_ERROR error_table[] =
{
    {GERR_NO_ERROR, "0", "Success"},

    // syntax errors
    {GERR_SYN_WIDGET, "202", "Syntax Error: Unknown widget specified"},
    {GERR_SYN_TEST_OBJ, "203", "Syntax Error: Missing or illegal test object"},
    {GERR_SYN_ID, "204", "Syntax Error: Missing or illegal identity"},
    {GERR_SYN_REQUEST, "206", "Syntax Error: Illegal or unsupported request"},
    {GERR_SYN_INV_ARG, "207", "Syntax Error: Missing or invalid input argument"},
    {GERR_SYN_UNNAMED_WIDGET, "208", "Syntax Error: Unknown name for widget"},

    // operational errors
    {GERR_NOT_VISIBLE, "500", "Target is not visible"},
    {GERR_NOT_SUPPORTED, "501", "Value is not supported by Target"},
    {GERR_NOT_FOUND, "502", "Item or string was not found in Target"},
    {GERR_EMPTY, "503", "Target is empty"},
    {GERR_UNKNOWN, "999", "Internal Error: Unknown error"} // make this the last one ALWAYS!
};

Widget find_widget ( TestData * td, Widget parent);


//
// In practice all C++ implementations use malloc for memory allocation
// and don't do any additional processing on their allocated memory, but
// theoretically, mixing malloc and delete is not allowed.  This is just
// a C++ safe version of strdup.
//
char *safe_str_dup(const char *string)
{
    if (string == NULL)
	{
        string = "";
    }
    char *newStr = new char[strlen(string) + 1];
    strcpy(newStr, string);
    return newStr;
}

char * safe_str_cat(const char *s1, const char *s2)
{
    if (s1 == NULL)
    {
        s1 = "";
    }
    if (s2 == NULL)
    {
       s2 = "";
    }

    int new_len = strlen(s1) + strlen(s2);

    char * tmp_ptr = NULL;

    if (new_len)
    {
        tmp_ptr = new char[new_len+10];
        memset(tmp_ptr, 0, new_len+10);
        if (s1)
        {
            strcat(tmp_ptr, s1);
        }
        if (s2)
        {
            strcat(tmp_ptr, s2);
        }
    }
    return tmp_ptr;
}


// escape a char string - remove &<>" and replace with escape codes
char *XMLEscape(const char *pstr)
{
    const char *p = NULL;
    char *buffer = NULL;
    char dummy[2];
    dummy[0] = '\0';
    dummy[1] = '\0';

    if ( pstr && *pstr )
    {
        int pstr_len = strlen(pstr);
        int buff_len = pstr_len*LARGEST_REPLACE; // multiply by the largest
                                                 // replacement to ensure that
                                                 // we have the buffer space
        buffer = new char[buff_len+10];
        memset(buffer, 0, buff_len+10);

        for ( p = pstr; *p; p++ )
        {
            switch ( *p )
            {
                //case ' ': strcat( buffer, "&nbsp;" ); break;
                case '&': strcat( buffer, "&amp;" ); break;
                case '<': strcat( buffer, "&lt;" ); break;
                case '>': strcat( buffer, "&gt;" ); break;
                case '"': strcat( buffer, "&quot;" ); break;
                default:
                    dummy[0] = *p;
                    strcat( buffer, dummy );
                    break;
            }
        }
    }
    return (buffer);
}


char * perlize_widget_tree( Widget top, Widget start )
{
    WidgetTree tree;

    tree.GetAncestors(top, start);
    char * perl_str = NULL;
    tree.GetPerlStr(&perl_str);
    return perl_str;
}

char * get_widget_tree ( Widget start )
{
    WidgetTree tree;

    tree.GetDecendents(start);

    char * xml_str = NULL;
    tree.GetXMLStr(&xml_str);
    return xml_str;
}

char * get_x_resource_list ( Widget widget )
{
    char * xml_str = NULL;
    if (widget)
    {
        char_pointer * reslist = new char_pointer();
        int matched_sec = False;
        XtResource* res_list = NULL;
        XmSecondaryResourceData *block_array = NULL;
        Cardinal num_blocks=0, ii = 0, jj=0;
        static char real_resname[MAX_RESOURCE_LEN*5]; // we have to add XmN to names
        int index = 0;

        memset( real_resname, 0, sizeof(char) * MAX_RESOURCE_LEN*5 );
        XtGetResourceList( widget->core.widget_class, &res_list, &num_blocks);

        if (res_list)
        {
            for (ii = 0; ii < num_blocks; ii++)
            {
                if (res_list[ii].resource_name && *(res_list[ii].resource_name))
                {
                    sprintf ( real_resname, "XmN%s", res_list[ii].resource_name ); //make real name
                    reslist->insert_string(index, real_resname);
                    index++;
                }
            }
            XtFree((char*)res_list );
            res_list = NULL;
        }

        XtGetConstraintResourceList( widget->core.widget_class, &res_list, &num_blocks );
        if (res_list)
        {
            for (ii = 0; ii < num_blocks; ii++)
            {
                if (res_list[ii].resource_name && *(res_list[ii].resource_name))
                {
                    sprintf ( real_resname, "XmN%s", res_list[ii].resource_name ); //make real name
                    reslist->insert_string(index, real_resname);
                    index++;
                }
            }
            XtFree((char*)res_list );
            res_list = NULL;
        }
        num_blocks = XmGetSecondaryResourceData ( XtClass(widget),&block_array);
        if (num_blocks)
        {
            if (block_array)
            {
                for (ii = 0; ii < num_blocks; ii++)
                {
                   XtResource* block_res_list = block_array[ii]->resources;
                   if (block_res_list)
                   {
                       for (jj = 0; jj < block_array[ii]->num_resources && block_res_list; jj++)
                       {
                           if (block_res_list[jj].resource_name && *(block_res_list[jj].resource_name))
                           {
                               sprintf ( real_resname, "XmN%s", block_res_list[jj].resource_name ); //make real name
                               reslist->insert_string(index, real_resname);
                               index++;
                           }
                       }
                       XtFree((char*)block_array[ii]->resources);
                   }
                   XtFree((char*)block_array[ii]);
                }
                XtFree((char*)block_array);
            }
        }

        // make the xml_str buffer
        int xml_str_size = 0;
        for (ii = 0; ii < index; ii++)
        {
            xml_str_size += reslist->get_string(ii)?strlen(reslist->get_string(ii)):0;
        }
        if (xml_str_size)
        {
            xml_str_size = xml_str_size * LARGEST_REPLACE;
            xml_str_size += (index * strlen("<elem></elem>")) + 2;
            xml_str = new char[xml_str_size];
            memset(xml_str, 0, xml_str_size);

            // fill in the xml_str buffer
            for (ii = 0; ii < index; ii++)
            {
                if ( reslist->get_string(ii))
                {
                    strcat(xml_str, "<elem>");
                    char * tmp_string = XMLEscape(reslist->get_string(ii));
                    if (tmp_string)
                    {
                        strcat(xml_str, tmp_string);
                        delete [] tmp_string;
                        tmp_string = NULL;
                    }
                    strcat(xml_str, "</elem>");
                }
            }
        }
        delete reslist;
    }
    return xml_str;
}

extern "C" {
typedef int(*Compare_Pointer)(const void*, const void*);
}

/****************************************************/
/*                  Windo Base                      */
/****************************************************/

void WindowBase::Insert(Window id)
{
    insert_index(0,alloc_wid(id));
}
void WindowBase::RemoveDuplicate()
{
    int return_status = 0;
    int search = 0, current = 0;
    while ( current < void_ptr_length )  // scan array
    {
       if ( void_ptr[current] != NULL )  // find next non-null, if exists.
       {
          for ( search=current+1; search<void_ptr_length; search++ )
          {
             if ( void_ptr[search] != NULL )  // scan for non-null
             {
                 Window * pCurrent = (Window*)void_ptr[current];
                 Window * pSearch = (Window*)void_ptr[search];
                if ( *pCurrent == *pSearch ) // match
                {
                   dealloc_wid ( search ); // swat dupe index
                   return_status = ~0;
                }
             }
          }
       }
       current++;  // onward
    }
    if ( return_status ) calculate_internals(); // fix other stats, if ness.
}

Window *WindowBase::alloc_wid( Window id ) // create a node
{
    Window *temp = new Window;
    *temp = id;
    return temp;
}
void WindowBase::dealloc_wid ( int at_index )
{
    if ( get_index ( at_index ) != NULL )
    {
       Window* temp = (Window*)get_index ( at_index );
       delete temp;
       clear_index ( at_index );
    }
}
WindowBase::WindowBase() : SwBase() // constructor
{
}

WindowBase::WindowBase( int the_increment ) : SwBase(the_increment)
{}

WindowBase::~WindowBase()  // destructor
{
}

/****************************************************/
/*                  Widget Base                        */
/****************************************************/
WidgetNode::WidgetNode()
: type(NULL), name(NULL), label(NULL)
{
}

WidgetNode::~WidgetNode()
{
    if (type)
    {
        delete [] type;
        type = NULL;
    }
    if (name)
    {
        delete [] name;
        name = NULL;
    }
    if (label)
    {
        delete [] label;
        label = NULL;
    }
}


void WidgetNode::SetType(char * element)
{
    if (type)
    {
        delete [] type;
        type = NULL;
    }
    type = safe_str_dup(element);
}

void WidgetNode::AppendLabel(char * element)
{
    char * tmp_str = safe_str_cat(label, element);

    if (label)
    {
        delete [] label;
    }
    label = tmp_str;
}

void WidgetNode::SetLabel(char * element)
{
    if (label)
    {
        delete [] label;
        label = NULL;
    }
    label = safe_str_dup(element);
}

void WidgetNode::AppendName(char * element)
{
    char * tmp_str = safe_str_cat(name, element);

    if (name)
    {
        delete [] name;
    }
    name = tmp_str;
}

void WidgetNode::SetName(char * element)
{
    if (name)
    {
        delete [] name;
        name = NULL;
    }
    name = safe_str_dup(element);
}
void WidgetNode::DebugDump()
{
    fprintf(stderr, "type(%s), name(%s), label(%s)\n",
            GetType()?GetType():"none",
            GetName()?GetName():"none",
            GetLabel()?GetLabel():"none");
}

WidgetNode *WidgetBase::alloc_widget(  ) // create a node
{
    WidgetNode *temp = new WidgetNode;
    return temp;
}

void WidgetBase::dealloc_widget ( int at_index )
{
    if ( get_index ( at_index ) != NULL )
    {
       WidgetNode* temp = (WidgetNode*)get_index ( at_index );
       delete temp;
       clear_index ( at_index );
    }
}
WidgetBase::WidgetBase() : SwBase() // constructor
{
}

WidgetBase::WidgetBase( int the_increment ) : SwBase(the_increment)
{}

WidgetBase::~WidgetBase()  // destructor
{
    int max_index = get_last();
    for (int ii = 0; ii <= max_index; ii++)
    {
        dealloc_widget(ii);
    }
}

Boolean WidgetNode::Matches (Widget wid)
{
    int need_name = -1; // don't need name to match
    int need_label = -1; // don't need label to match


    if (not_right_verbose & 0x1FF)
    {
        fprintf(stderr, "WidgetNode::Matches for %s\n", XtName(wid)? XtName(wid):"unnamed");
    }
    if (wid)
    {
        char* classname = XtClass(wid)->core_class.class_name;

        if (classname && *classname && GetType())
        {
            if (not_right_verbose & 0x1FF)
            {
                fprintf(stderr, "WidgetNode::Matches for classname %s eq %s\n",
                    classname?classname:"nonclass",GetType()?GetType():"nontyped");
            }
            if (strcmp(classname, GetType()) == 0)
            {
                // we need to compare the name if we've got that.
                if (GetName())
                {   need_name++; // 0 we need it
                    if (not_right_verbose & 0x1FF)
                    {
                        fprintf(stderr, "WidgetNode::Matches GetName %s eq %s\n",
                                    GetName(), XtName(wid)?XtName(wid):"unnamed");
                    }
                    if (XtName(wid))
                    {
                        if (strcmp(GetName(), XtName(wid)) == 0)
                        {
                            //found a matching name
                            need_name++;  // 1 we found it
                        }
                    }
                }

                // allows us to match by name && label or name or label.
                if (GetLabel())
                {
                    need_label++; // 0 we need the label to match
                    XmString xstr = NULL;
                    char * char_label = NULL;
                    XtVaGetValues ( wid, XmNlabelString, &xstr, NULL );
                    if (xstr) XmStringGetLtoR ( xstr, XmSTRING_DEFAULT_CHARSET, &char_label );
                    if (xstr) XmStringFree ( xstr );

                    if (not_right_verbose & 0x1FF)
                    {
                        fprintf(stderr, "WidgetNode::Matches GetLabel %s eq %s\n",
                                    GetLabel(), char_label?char_label:"unlabeled");
                    }
                    if (char_label)
                    {
                        if (strcmp(char_label, GetLabel()) == 0)
                        {
                            // found a matching label
                            need_label++; // 1 we found it
                        }
                        XtFree(char_label);
                        char_label = NULL;
                    }
                }
            }
        }
        if ((need_label == -1 && need_name == 1)
            || (need_label == 1 && need_name == 1)
            || (need_label == 1 && need_name == 1))
        {
            // if we were supposed to match by name only and we matched
            // or, if we were supposed to match by label only and we matched
            // or, if we were supposed to match both label and name and we matched
            return True;
        }
    }
    return False;
}

void WidgetBase::DebugDump()
{
    int max_index = get_last()+1;
    fprintf(stderr, "WidgetBase::DebugDump \n");
    fprintf(stderr, "Widget Count = %d\n", max_index);
    for (int ii = 0; ii < max_index; ii++)
    {
        fprintf(stderr, "\tWidget[%d] = ", ii);

        WidgetNode * wid = (WidgetNode*)get_index(ii);
        if (wid)
        {
            wid->DebugDump();
        }
        else {
            fprintf(stderr, "no widget found\n");
        }
    }
}

WidgetNode * WidgetBase::GetLastWidget()
{
    int last_wid_index = get_last();
    if (last_wid_index >= 0)
    {
        return (WidgetNode*)get_index(last_wid_index);
    }
    return NULL;
}

void WidgetBase::AppendWidget()
{
    append_tail(alloc_widget());
}

/****************************************************/
/*                  Arg Base                        */
/****************************************************/
ArgNode::ArgNode( char * arg_str)
{
    argString = safe_str_dup(arg_str);
}
ArgNode::~ArgNode()
{
    if (argString)
    {
        delete [] argString;
        argString = NULL;
    }
}



void ArgNode::AppendArg(char * element)
{
    char * tmp_str = safe_str_cat(argString, element);

    if (argString)
    {
        delete [] argString;
    }
    argString = tmp_str;
}

ArgNode *ArgBase::alloc_arg( char * arg_str ) // create a node
{
    ArgNode *temp = new ArgNode(arg_str);
    return temp;
}

void ArgBase::dealloc_arg ( int at_index )
{
    if ( get_index ( at_index ) != NULL )
    {
       ArgNode* temp = (ArgNode*)get_index ( at_index );
       delete temp;
       clear_index ( at_index );
    }
}

void ArgBase::AppendArg(char *arg)
{
    append_tail(alloc_arg(arg));

}

void ArgBase::AppendArgData(char *arg)
{
    int index = get_last();
    ArgNode *temp = (ArgNode *)get_index(index);
    if (temp)
    {
        temp->AppendArg(arg);
    }
    else
    {
        AppendArg(arg);
    }
}

ArgBase::ArgBase() : SwBase() // constructor
{
}

ArgBase::ArgBase( int the_increment ) : SwBase(the_increment)
{}

ArgBase::~ArgBase()  // destructor
{
    int max_index = get_last();
    for (int ii = 0; ii <= max_index; ii++)
    {
        dealloc_arg(ii);
    }
}
const char* ArgBase::GetArg(int at_index)
{
    ArgNode* temp = (ArgNode*)get_index ( at_index );
    if (temp)
    {
        return temp->GetArg();
    }
    return NULL;
}

void ArgBase::DebugDump()
{
    int max_index = get_last()+1;
    fprintf(stderr, "ArgBase::DebugDump \n");
    fprintf(stderr, "Arg Count = %d\n", max_index);
    for (int ii = 0; ii < max_index; ii++)
    {
        fprintf(stderr, "\tArg[%d] = %s\n", ii, GetArg(ii));
    }
}

/*****************************************************/
/*                  Sw Base  - this is really pointer*/
/*                             with another name.    */
/*****************************************************/

SwBase::SwBase()  // constructor
{
   void_ptr = NULL;
   void_ptr_length = 0;
   last_used = 0;
   number_valid = 0;
   grow_by = 5;
}

SwBase::SwBase( int the_increment )
   : void_ptr( NULL ),
     void_ptr_length( 0 ),
     last_used( 0 ),
     number_valid( 0 ),
     grow_by( the_increment )
{}

SwBase::~SwBase()  // destructor
{
   if ( void_ptr )
   {
      for ( int i=0; i<void_ptr_length; i++ )
        if ( void_ptr[i] ) void_ptr[i] = NULL;  // dereference
   delete[] void_ptr;
   }
   void_ptr = NULL;
   void_ptr_length = 0;
   last_used = 0;
   number_valid = 0;
}

void SwBase::calculate_internals() // gen last, and # valid
{
   last_used = 0;
   number_valid = 0;  // reset these
   for ( int i=0; i<void_ptr_length; i++ ) // scan array, collect stats
      if ( void_ptr[i] != NULL )
      {
         number_valid++;
         last_used = i;
      }
}

void SwBase::swap_index ( int index1, int index2 )  // swap pointers
{
   void *temp = void_ptr[index1];          // get ptr 1
   void_ptr[index1] = void_ptr[index2];    // move ptr 2
   void_ptr[index2] = temp;                // move ptr 1
}

void SwBase::set_grow_size ( int increment ) // sets the grow_by resizing
{                                                  // increment
   if (increment > 0 )     // value must be greater than 0
     grow_by = increment;  // in order to be replaced.
}

int SwBase::get_array_length() const // returns pointer array size
{
   return void_ptr_length;
}

int SwBase::get_last() const  // get last non-NULL pointer index
{
   return last_used;
}

int SwBase::get_grow_size() const // returns grow_by
{
   return grow_by;
}

int SwBase::get_non_null() const // returns number of non-null indexes
{
   return number_valid;
}

int SwBase::grow_array ( int needed_size )  // request array resize,
{                                                  // factor in grow_by
   int i;
   int return_status = 0;  // no resize occured
   if ( void_ptr == NULL ) // handle trivial case #1, no array created
   {
      void_ptr_length = needed_size + grow_by;  // calc size
      void_ptr = new void* [ void_ptr_length ]; // create pointer array
      memset( void_ptr, 0, sizeof( void* ) * void_ptr_length );
      last_used = 0;
      number_valid = 0;
      return_status = ~0;  // resize did occured
   }
   else if ( needed_size + grow_by > void_ptr_length ) // need to resize ?
   {
      void **temp = new void *[ needed_size + grow_by ]; // create new
      memset( temp, 0, sizeof( void* ) * ( needed_size + grow_by ));
      for ( i = 0; i < void_ptr_length - 1 ; i++ ) // transfer & unzip; LTXun16069 -SH
      {
           temp[i] = void_ptr[i];  // transfer contents
           void_ptr[i] = NULL;     // dreference old pointer
      }
      delete[] void_ptr;  // dump old pointer array
      void_ptr = temp;  // take new array
      void_ptr_length = needed_size + grow_by; // update end count
      return_status = ~0;    // resize did occured
   }
   // else nothing needs to occur, fall thru
   return ( return_status );
}

int SwBase::contract_array () // get rid of empties at the end of
{                                           //  the array if possible.
   int return_status = 0;  // no resize occured
   if ( last_used + grow_by < void_ptr_length ) // can we contract ?
   {
      void **temp = new void *[ last_used + grow_by ]; // create new
      memset( temp, 0, sizeof( void* ) * ( last_used + grow_by ));
      for ( int i = 0; i< void_ptr_length; i++ ) // transfer & unzip
      {
         if( i < ( last_used + grow_by )) temp[i] = void_ptr[i]; // transfer contents
            void_ptr[i] = NULL;    // dreference old pointer
      }
      delete[] void_ptr;  // dump old pointer array
      void_ptr = temp;  // take new array
      void_ptr_length = last_used + grow_by; // update end count
      calculate_internals(); // fix other stats
      return_status = ~0;    // resize did occured
   }
   return ( return_status );
}

void SwBase::compress_array()  // readjusts indexes so there are no NULLs.
{
   int search = 0, current = 0;
   while ( current < void_ptr_length )  // scan array
   {
      if ( void_ptr[current] == NULL )  // find next non-null, if exists.
      {
         for ( search=current+1; search<void_ptr_length; search++ )
           if ( void_ptr[search] != NULL ) break;  // scan for non-null
         if ( search < void_ptr_length )    // if we didnt fall off the world
           swap_index ( current, search );  // swap it with the null position
      }
      current++; // do the next index
   }
   calculate_internals(); // fix other stats
}

void SwBase::invert_array()  // flips valid index smallest to largest.
{
   int last = get_last();            // get last valid pointer
   int half_last = int ( last / 2 ); // rotation point
   for ( int i= 0; i<half_last; i++) // do active ptrs
     swap_index ( i, last-i );       // just swap'm
}

int SwBase::remove_duplicates() // searches array for duplicate pointers
{         // and removes duplicates if any are found, returns ~0 if it found
   int return_status = 0;         // any, then internal stats will be updated.
   int search = 0, current = 0;
   while ( current < void_ptr_length )  // scan array
   {
      if ( void_ptr[current] != NULL )  // find next non-null, if exists.
      {
         for ( search=current+1; search<void_ptr_length; search++ )
         {
            if ( void_ptr[search] != NULL )  // scan for non-null
            {
               if ( void_ptr[current] ==  void_ptr[search] ) // match
               {
                  clear_index ( search ); // swat dupe index
                  return_status = ~0;     // found dupe flag set
               }
            }
         }
      }
      current++;  // onward
   }
   if ( return_status ) calculate_internals(); // fix other stats, if ness.
   return ( return_status );
}

int SwBase::append_array ( SwBase *append_array ) // append
{                                 // entire array at the end of the local array.
   int return_status = 0;  // no append occured
   if ( append_array )  // check pointer, if none, bail
   {
      int alast = append_array->get_last()+1; // get last valid
      for ( int i = 0; i < alast; i++ ) // insert them on
        insert_index ( get_last()+1+i, append_array->get_index(i) );
      return_status = ~0;  // append did occured
   }
   return ( return_status );
}

int SwBase::merge_array ( SwBase *append_array, int start_index,
       int end_index, int place_at )     // more options to merge two arrays
{                           // start_index, end_index refer to append array.
   int return_status = 0;  // no merge occured
   if ( append_array ) // check pointer, if none, bail
   {
      for ( int i = start_index; i < end_index; i++ )
        insert_index ( place_at+i, append_array->get_index(i) );
      return_status = ~0;  // merge did occured
   }
   return ( return_status );
}

SwBase *SwBase::sub_array ( int from_index, int to_index ) // returns
{                        // a subsection of the list, copies pointers values only.
    SwBase *temp = new SwBase( get_grow_size() );
    for ( int i = from_index; i < to_index; i++ )
       temp->insert_index ( i - from_index, get_index(i) );
    return temp;
}

void *SwBase::get_index ( int at_index ) // returns void pointer for at_index
{
    if ( at_index >= 0 && at_index < void_ptr_length )
      return void_ptr[at_index];
    return NULL;
}

const void *SwBase::get_index ( int at_index ) const // returns void pointer for at_index
{
    if ( at_index >= 0 && at_index < void_ptr_length )
      return void_ptr[at_index];
    return NULL;
}
void SwBase::set_index ( int at_index, void* pointer )       // replaces
{   // "at_index" with the passed pointer, old contents is overwritten ( lost )
   if ( at_index >= void_ptr_length - 1 ) grow_array ( at_index );  //LTXun16069 - SH
   void_ptr[at_index] = pointer;
}

void SwBase::insert_index ( int at_index, void* pointer ) // inserts
{ // pointer at index with the passed pointer, moves following entries down 1
   int last = get_last();
   for ( int i = last; i >= at_index; i-- ) // move thre rest down
   {
      void *tmp = get_index(i);
      set_index ( i+1, tmp );
   }
   set_index ( at_index, pointer );
   calculate_internals(); // fix other stats
}

void SwBase::clear_index ( int at_index )  // disappears "at_index" and
{  // doesnt make any index adjustments. Old contents is overwritten ( lost )
   if ( at_index >= 0 && at_index < void_ptr_length )
      void_ptr[at_index] = NULL;
}

void SwBase::remove_index ( int at_index )  // disappears "at_index" and
{  // adjusts all following entries up one index.
   if ( at_index >= 0 && at_index < void_ptr_length )
   {
       for ( int i = at_index; i < void_ptr_length-1; i++ )
         set_index ( i, get_index( i+1 ) );
       clear_index ( void_ptr_length-1 );
    }
    calculate_internals(); // fix other stats
}

void SwBase::move_index ( int at_index, int to_index )  // takes "at_index"
{   // and it inserts it at "to_index", then the array is adjusted to fill holes.
                                             // and pushes all entries down by 1.
   void *temp = get_index (at_index);
   clear_index ( at_index );
   insert_index ( to_index, temp );
   compress_array();
}


//------------------------------------------------------------------------------
void SwBase::append_tail( void* the_ptr, int the_duplicate )
{
   if( !the_duplicate && the_ptr )   // request a no duplicate in the pointer
   {
      int found = find_index( the_ptr );
      if(( 0 <= found ) && ( found <= get_last())) return;
   }
   int index = (( get_non_null() <= 0 ) ? 0 : ( get_last() + 1 ));

   // appending tail, so all the item is just increment if the ptr is not NULL
   set_index( index, the_ptr );
   if( void_ptr[index] )
   {
      last_used = index;
      number_valid++;
   }
   else calculate_internals();
} // SwBase::append_tail */

//------------------------------------------------------------------------------
int SwBase::insert_at_empty( void* the_ptr, int the_duplicate )
{
   if( !the_duplicate && the_ptr )   // request a no duplicate in the pointer
   {
      int found = find_index( the_ptr );
      if(( 0 <= found ) && ( found <= get_last())) return found;
   }

   if( get_non_null() < ( get_last() + 1 ))  // all is filled
      for( int ii = 0; ii <= get_last(); ii++ )
         if( get_index( ii ) == NULL )
         {
            set_index( ii, the_ptr );
            calculate_internals(); // fix other stats
            return ii;
         }

   append_tail( the_ptr, 1 );	// 2nd parameter == 1, since we don't want to repeat the duplicate checks again
   return get_last();
} // SwBase::insert_at_empty */

//------------------------------------------------------------------------------
int SwBase::insert_at( int the_index, void* the_ptr, int the_duplicate )
{
   if(( the_index < 0 ) || ( the_ptr == 0 )) return -1;
   if( !the_duplicate && the_ptr )   // request a no duplicate in the pointer
   {
      int found = find_index( the_ptr );
      if(( 0 <= found ) && ( found <= get_last()))
         return found;
   }

   set_index( the_index, the_ptr );
   calculate_internals(); // fix other stats
   return the_index;
} // SwBase::insert_at */

//------------------------------------------------------------------------------
void* SwBase::get_N_null_out_index( int the_index )
{
   void* ptr = get_index( the_index );
   null_out_index( the_index );
   return ptr;
} // SwBase::get_N_null_out_index */

//------------------------------------------------------------------------------
void SwBase::move_to_head_of_array( int the_index )
{
   if( number_valid <= 0 ) return;
   if( the_index > get_last() ) return;

   void** ary = new void*[void_ptr_length];
   memset( ary, 0, sizeof( void* ) * void_ptr_length );
   int ii = 0;
   for(  ii = 0; ii <= ( get_last() - the_index ); ii++ )
   {
      ary[ii]                = void_ptr[ii + the_index];
      void_ptr[ii+the_index] = NULL;
   }

   int jj = 0;
   for(  jj = 0; jj < the_index; jj++, ii++ )
   {
      ary[ii]      = void_ptr[jj];
      void_ptr[jj] = NULL;
   }

   delete[] void_ptr;
   void_ptr = ary;
   calculate_internals();
} // SwBase::move_to_head_of_array */

//------------------------------------------------------------------------------
void SwBase::null_out_index( int the_index )
{
   clear_index( the_index );
   calculate_internals(); // fix other stats
} // SwBase::null_out_index */

//------------------------------------------------------------------------------
int SwBase::find_index( const void* the_ptr ) const
{
   if (( the_ptr == NULL ) || ( void_ptr == NULL )) return -1;
   int last_index = get_last();
   for( int ii = 0; ii <= last_index; ii++ )
   {
      const void* ptr = void_ptr[ii];
      if( ptr && ( the_ptr == ptr )) return ii;
   }
   return -1;
} // SwBase::find_index */

//------------------------------------------------------------------------------
void** SwBase::get_void_ptr( void ) const
{
   return void_ptr;
} // SwBase::get_void_ptr */

//------------------------------------------------------------------------------
void SwBase::do_sort ( int (*compar)(const void *, const void *) )  // 7-10-02 VG
{
  if (compar)
    {
      calculate_internals(); // just to make sure
      qsort ( (void*)void_ptr, last_used+1, sizeof (void*), (Compare_Pointer)compar );
    }
}


//------------------------------------------------------------------------------
void SwBase::DebugDump()
{
  fprintf ( stderr, "SwBase::DebugDump(), void_ptr = %p\n", void_ptr );
  fprintf ( stderr, "void_ptr_length = %d, last_used = %d\n",
    void_ptr_length, last_used );
  fprintf ( stderr, "number_valid = %d, grow_by = %d\n",
    number_valid, grow_by );
  fprintf ( stderr, "pointer array : \n" );
  for ( int i=0; i<void_ptr_length; i++ )
      fprintf ( stderr, "\tvoid_ptr[%3d] = %p\n", i, void_ptr[i] );
  fprintf ( stderr, "\n" );
}


SheetTestObject::SheetTestObject( SwTestObject *swTest, Widget sheetWidget )
{
    sheet_widget = sheetWidget;
    swto = swTest;
}
SheetTestObject::~SheetTestObject()
{
}


GART_ERR_CODE SwTestObject::GetGadgetPosition( TestData * td,
                                               char **result_buffer  )
{
    const char* gadget_string = NULL;
    GART_ERR_CODE err = GERR_UNKNOWN; // things should have all been checked before now!
    if (td)
    {
        Widget wid = td->FindWidget( parent);
        if (wid == NULL ) {
            if (verbose & 0x1FF) {
                 fprintf(stderr, "SwTestObject::DoUtil()=GERR_SYN_UNNAMED_WIDGET, \n");
                 td->DebugDump();
            }
            return GERR_SYN_UNNAMED_WIDGET;
        }
        else if (wid && !XtIsWidget(wid))
        {
            return GERR_SYN_WIDGET;
        }
        gadget_string = td->GetArg(0);
        err = GERR_SYN_INV_ARG;
        if (gadget_string  && *gadget_string)
        {
            *result_buffer = NULL;
            int child = 0;
            err = GERR_NOT_SUPPORTED;
            Widget gadWidget = NULL;
            if (XtClass(wid) == xmSelectionBoxWidgetClass)
            {
                sscanf(gadget_string, "%d",&child);
                gadWidget = XmSelectionBoxGetChild(wid, child);
            }
            else if (XtClass(wid) == xmMessageBoxWidgetClass)
            {
                sscanf(gadget_string, "%d",&child);
                gadWidget = XmMessageBoxGetChild(wid, child);
            }
            else if (XtClass(wid) == xmRowColumnWidgetClass)
            {
                if (strcmp(gadget_string,"OptionLabel") == 0 )
                {
                    gadWidget = XmOptionLabelGadget(wid);
                }
                else if (strcmp(gadget_string,"OptionButton") == 0)
                {
                    gadWidget = XmOptionButtonGadget(wid);
                }
            }
            if (gadWidget)
            {
                Position x = 0, y = 0;
                XtVaGetValues(gadWidget, XmNx, &x, XmNy, &y, NULL);
                char * buff = new char[sizeof("<item></item><item></item>")+64];
                memset(buff, 0, sizeof("<item></item><item></item>")+64);
                sprintf(buff, "<item>%d</item><item>%d</item>",x,y);
                *result_buffer = buff;
                err = GERR_NO_ERROR;
            }
        }
    }
    return err;
}
// Get the item position from a selection box's list
GART_ERR_CODE SwTestObject::GetListItemPosition( TestData * td,
                                                 char **result_buffer  )
{
    GART_ERR_CODE err = GERR_UNKNOWN; // things should have all been checked before now!
    if (td)
    {
        Widget wid = td->FindWidget( parent);
        if (wid == NULL) {
            if (verbose & 0x1FF) {
                 fprintf(stderr, "SwTestObject::GetListItemPosition()=GERR_SYN_UNNAMED_WIDGET, \n");
                 td->DebugDump();
            }
            return GERR_SYN_UNNAMED_WIDGET;
        }
        else if (!XtIsWidget(wid))
        {
            return GERR_SYN_WIDGET;
        }
        // determine if list is releazied
        else if (!XtIsRealized(wid)) {
            return GERR_NOT_VISIBLE;
        }
        // determine if this is a scrolled window widget
        else if (XtClass(wid) == xmScrolledWindowWidgetClass) {
            return getScrolledItemPosition( wid, td, result_buffer );
        }
        // determine if this is a scrolled window widget
        else if (XtClass(wid) == xmSelectionBoxWidgetClass) {
            return getListItemPosition( wid, td, result_buffer );
        }
    }
    return err;
}
// Get the item position from a selection box's list
GART_ERR_CODE SwTestObject::getListItemPosition( Widget selection_wid, TestData * td,
                                                 char **result_buffer  )
{
    GART_ERR_CODE err = GERR_UNKNOWN; // things should have all been checked before now!
    if (td && selection_wid)
    {
        const char * item_string = td->GetArg(0);
        *result_buffer = NULL;

        if (item_string && *item_string)
        {
             Widget list_wid = XmSelectionBoxGetChild(selection_wid, XmDIALOG_LIST);
             if (!list_wid) {
                 return GERR_NOT_SUPPORTED;
             }

             Widget vsbar = NULL;

             XtVaGetValues(list_wid, XmNverticalScrollBar, &vsbar, NULL);
             if (!vsbar) {
                 return GERR_NOT_SUPPORTED;
             }

             int increment = 0, value = 0;
             Dimension barHeight = 0, barWidth = 0;
             XtVaGetValues( vsbar, XmNincrement, &increment, XmNvalue, &value,
                            XmNheight, &barHeight, XmNwidth, &barWidth, NULL );

             int itemCount = 0;
             int topItemPosition = 0;
             int visibleItemCount = 0;
             int bottomItemPosition = 0;
             Dimension marginHeight = 0, marginWidth= 0;
             int listSpacing = 0;
             Dimension height = 0, width = 0;
             XmString * items = NULL;// items seems to be the widgets copy -- don't destroy
             Position xx=0, yy=0;

             // we need SO much info...
             XtVaGetValues( list_wid, XmNitemCount, &itemCount,
                            XmNtopItemPosition, &topItemPosition,
                            XmNvisibleItemCount, &visibleItemCount,
                            XmNitems, &items, XmNheight, &height,
                            XmNwidth, &width, XmNlistMarginHeight,&marginHeight,
                            XmNlistMarginWidth, &marginWidth,
                            XmNx, &xx, XmNy, &yy,
                            XmNlistSpacing, &listSpacing, NULL);
             if (itemCount <= 0 || !items) {
                 return GERR_EMPTY;
             }

             char * text;
             int itemPosition = -1;
             if (verbose & 0x90) fprintf(stderr, "Looking for: %s\n", item_string);
             for (int ii = 0; ii < itemCount; ii++) {
                 if (XmStringGetLtoR ( items[ii],
                                       XmSTRING_DEFAULT_CHARSET,
                                       &text)) {
                     if (text && *text) {
                         if (verbose & 0x90) fprintf(stderr, "items[%d] = %s\n", ii, text);
                         if (strcmp(text, item_string) == 0){
                             if (verbose & 0x90) fprintf(stderr, "found %s at %d\n", text, ii );
                             itemPosition = ii;
                             break;
                         }
                     }
                 }
                 if ( text ) {
                     XtFree ( text );
                     text = NULL;
                 }
             }

             bottomItemPosition = topItemPosition + visibleItemCount - 1;
             char * buf  = NULL;
             if (itemPosition >= 0) {
                 itemPosition++; //change from C style indexing to Pascal style indexing...
                 int isVisible =  (topItemPosition <= itemPosition
                                   &&  itemPosition <= bottomItemPosition);
                 if (isVisible) {

                     int buff_length = strlen("<item>visible</item>")+1;
                     int viewPosition = itemPosition - topItemPosition;
                     viewPosition++;
                     if (verbose & 0x70) {
                         fprintf(stderr,
                             "topItemPosition(%d),visibleItemCount(%d), bottomItemPosition(%d), viewPosition(%d)\n",
                             topItemPosition,visibleItemCount,bottomItemPosition, viewPosition);
                     }
                     Position list_y = ((height - (marginHeight*2))/visibleItemCount)*viewPosition
                                         + 2*listSpacing*viewPosition;
                     Position list_x = marginWidth+width/2, item_x = 0, item_y = 0;

                     if (verbose & 0x70)fprintf(stderr, "yy(%d), list_y(%d), list_x(%d)\n", yy, list_y, list_x);

                     XtTranslateCoords(list_wid, list_x, list_y, &item_x, &item_y);

                     buf = new char[buff_length+64];
                     memset(buf, 0, buff_length+64);
                     sprintf( buf, "<item>visible</item><item>%d</item><item>%d</item>",
                              (int)item_x, (int)item_y);
                 }
                 else {
                     int buff_length = strlen("<item>notvisible</item>")+1;

                     // what does it take to get the item into view?
                     int num_clicks = 0;
                     int going_down = 0;
                     Position list_y = 0;
                     Position list_x = marginWidth, item_x = 0, item_y = 0;
                     if (itemPosition < topItemPosition) {
                         list_y = marginHeight; // will be at the top of the list
                         going_down = 0;
                         num_clicks = increment * (topItemPosition - itemPosition);
                     }
                     else {
                         going_down = 1;
                         num_clicks = increment * (itemPosition - bottomItemPosition);
                         if (visibleItemCount > 1) {
                             // cast to float b/c the fraction can add up enough to
                             // make us click in the wrong place
                             float pixels_per_item = (float)height/(float)visibleItemCount;
                             float float_y = pixels_per_item * (float)(visibleItemCount-1);
                             list_y = (Position)(ceil(float_y));
                             if (verbose & 0x3)
                             {
                                 fprintf(stderr, "pixels_per_item(%f) float_y (%f)\n",
                                         pixels_per_item, float_y);
                             }
                         } //otherwise, list_y is left at 0
                     }
                     if (verbose & 0x01) {
                         fprintf(stderr,
                             "marginHeight(%d),visibleItemCount(%d), height(%d), list_y(%d)\n",
                             marginHeight,visibleItemCount,height, list_y);
                     }

                     XtTranslateCoords(list_wid, list_x, list_y, &item_x, &item_y);

                     Position bar_x = barWidth/2, bar_y = 10;
                     if (going_down) {
                         bar_y = barHeight - 10;
                     }
                     XtTranslateCoords(vsbar, bar_x, bar_y, &bar_x, &bar_y);

                     buf = new char[buff_length+110];
                     memset(buf, 0, buff_length+110);
                     sprintf( buf,
                              "<item>notvisible</item><item>%d</item><item>%d</item><item>%d</item><item>%d</item><item>%d</item>",
                              bar_x, bar_y, num_clicks, item_x, item_y);
                     if (verbose & 0x01) {
                         fprintf(stderr, "%s\n", buf);
                     }
                 }
                 *result_buffer = buf;
                 err = GERR_NO_ERROR;
             }
             else {
                 //fprintf(stderr, "I could not find %s in the list.\n", item_string);
                 err = GERR_NOT_FOUND;
             }
        }
    }
    return err;
}

// get the position of the scrolled item in a scrolled window list
// scrolled_window widget, item's string to find, and a place to put the result
GART_ERR_CODE SwTestObject::getScrolledItemPosition( Widget scrolled_wid, TestData * td,
                                                     char **result_buffer  )
{
    GART_ERR_CODE err = GERR_UNKNOWN; // things should have all been checked before now!
    if (td && scrolled_wid)
    {
        const char * item_string = td->GetArg(0);
        *result_buffer = NULL;

        if (item_string && *item_string)
        {
            // Motif Programming says that the workwindow is a Window, however the man pages
            // say that it is a Widget. Widget works. Window doesn't.
            Widget list_wid = NULL;
            Widget vsbar = NULL;
            XtVaGetValues( scrolled_wid, XmNworkWindow, &list_wid,
                           XmNverticalScrollBar, &vsbar, NULL);
            if (!list_wid) {
                return GERR_NOT_SUPPORTED;
            }

            int increment = 0, value = 0;
            Dimension barHeight = 0, barWidth = 0;
            XtVaGetValues( vsbar, XmNincrement, &increment, XmNvalue, &value,
                           XmNheight, &barHeight, XmNwidth, &barWidth, NULL );

            int itemCount = 0;
            int topItemPosition = 0;
            int visibleItemCount = 0;
            int bottomItemPosition = 0;
            Dimension marginHeight = 0, marginWidth= 0;
            int listSpacing = 0;
            Dimension height = 0, width = 0;
            XmString * items = NULL;// items seems to be the widgets copy -- don't destroy

            // we need SO much info...
            XtVaGetValues( list_wid, XmNitemCount, &itemCount,
                           XmNtopItemPosition, &topItemPosition,
                           XmNvisibleItemCount, &visibleItemCount,
                           XmNitems, &items, XmNheight, &height,
                           XmNwidth, &width, XmNlistMarginHeight,&marginHeight,
                           XmNlistMarginWidth, &marginWidth,
                           XmNlistSpacing, &listSpacing, NULL);

            if (itemCount <= 0 || !items) {
                return GERR_EMPTY;
            }

            if (verbose & 0x3)
            {

                fprintf(stderr, "XmNitemCount (%d)\n", itemCount);
                fprintf(stderr, "XmNtopItemPosition (%ud)\n", topItemPosition);
                fprintf(stderr, "XmNvisibleItemCount (%d)\n", visibleItemCount);
                fprintf(stderr, "XmNheight (%d)\n", (signed int)height);
                fprintf(stderr, "XmNwidth (%d)\n", (signed int)width);
                fprintf(stderr, "XmNlistMarginHeight (%d)\n",(signed int)marginHeight);
                fprintf(stderr, "XmNlistMarginWidth (%d)\n", (signed int)marginWidth);
                fprintf(stderr, "XmNlistSpacing (%d)\n", listSpacing);

            }

            char * text;
            int itemPosition = -1;
            if (verbose & 0x3) fprintf(stderr, "Looking for: %s\n", item_string);
            for (int ii = 0; ii < itemCount; ii++) {
                if (XmStringGetLtoR ( items[ii],
                                      XmSTRING_DEFAULT_CHARSET,
                                      &text)) {
                    if (text && *text) {
                        if (verbose & 0x3) fprintf(stderr, "items[%d] = %s\n", ii, text);
                        if (strcmp(text, item_string) == 0){
                            itemPosition = ii;
                            break;
                        }
                    }
                }
                if ( text ) {
                    XtFree ( text );
                    text = NULL;
                }
            }
          //  fprintf(stderr, "\n");

            bottomItemPosition = topItemPosition + visibleItemCount - 1;
            char * buf  = NULL;
            if (itemPosition >= 0) {
                itemPosition++; //change from C style indexing to Pascal style indexing...
                int isVisible =  (topItemPosition <= itemPosition
                                  &&  itemPosition <= bottomItemPosition);
                if (isVisible) {

                    int buff_length = strlen("<item>visible</item>")+1;
                    int viewPosition = itemPosition - topItemPosition;
                    Position pos_height = (height - marginHeight)/visibleItemCount;
                    Position list_y = (pos_height*viewPosition) + pos_height/2;
                    Position list_x = marginWidth+width/2, item_x = 0, item_y = 0;

                    if (verbose & 0x3)
                    {
                        fprintf(stderr, "height(%d) marginHeight(%d) visibleItemCount(%d) viewPosition(%d)\n",
                               (signed int)height, marginHeight, visibleItemCount, viewPosition);
                        fprintf(stderr, "list_wid(%d, %d)\n", list_x, list_y);
                    }
                    XtTranslateCoords(list_wid, list_x, list_y, &item_x, &item_y);

                    buf = new char[buff_length+64];
                    memset(buf, 0, buff_length+64);
                    sprintf( buf, "<item>visible</item><item>%d</item><item>%d</item>",
                             (int)item_x, (int)item_y);
                }
                else {
                    int buff_length = strlen("<item>notvisible</item>")+1;

                    // what does it take to get the item into view?
                    int num_clicks = 0;
                    int going_down = 0;
                    Position list_y = 0;
                    Position list_x = marginWidth, item_x = 0, item_y = 0;
                    if (itemPosition < topItemPosition) {
                        list_y = marginHeight; // will be at the top of the list
                        going_down = 0;
                        num_clicks = increment * (topItemPosition - itemPosition);
                    }
                    else {
                        going_down = 1;
                        num_clicks = increment * (itemPosition - bottomItemPosition);
                        if (visibleItemCount > 1) {
                            // cast to float b/c the fraction can add up enough to
                            // make us click in the wrong place
                            float pixels_per_item = (float)height/(float)visibleItemCount;
                            float float_y = pixels_per_item * (float)(visibleItemCount-1);
                            list_y = (Position)(ceil(float_y));
                            if (verbose & 0x3)
                            {
                                fprintf(stderr, "pixels_per_item(%f) float_y (%f)\n",
                                        pixels_per_item, float_y);
                            }
                        } //otherwise, list_y is left at 0
                    }
                    XtTranslateCoords(list_wid, list_x, list_y, &item_x, &item_y);

                    Position bar_x = barWidth/2, bar_y = 10;
                    if (going_down) {
                        bar_y = barHeight - 10;
                    }
                    XtTranslateCoords(vsbar, bar_x, bar_y, &bar_x, &bar_y);

                    buf = new char[buff_length+110];
                    memset(buf, 0, buff_length+110);
                    sprintf( buf,
                             "<item>notvisible</item><item>%d</item><item>%d</item><item>%d</item><item>%d</item><item>%d</item>",
                             bar_x, bar_y, num_clicks, item_x, item_y);
                }
                *result_buffer = buf;
                err = GERR_NO_ERROR;
            }
            else {
                //fprintf(stderr, "I could not find %s in the list.\n", item_string);
                err = GERR_NOT_FOUND;
            }
        }
    }
    return err;
}


const char * SwTestObject::get_utility_func(int id)
{
    // WARNING: This funky way of finding our function is because
    // I wanted to force the automatic inclusion of the function
    // name in the GetUtilityList BUT I didn't want to force that
    // every one had the same signature.

    switch(id)
    {
        case FID_UTIL_PRINT_TREE:
            return "Xt_PrintWidgetTree";
        case FID_UTIL_LIST:
            return "GetUtilityList";
        case FID_UTIL_WIDGET_TREE:
            return "GetWidgetTree";
        case FID_UTIL_RESOURCE_LIST:
            return  "XGetResourceList";
        case FID_UTIL_IS_FOCUSED:
            return  "IsFocused";
        case  FID_UTIL_GADGET_POSITION:
            return  "GetGadgetPosition";
        case  FID_UTIL_LIST_ITEM_POSITION:
            return  "GetListItemPosition";
        case FID_UTIL_TRANSLATE_COORDS:
            return  "XtTranslateCoords";
        case FID_UTIL_SET_DEBUG:
            return  "set_debug";
        case FID_UTIL_WINDOW_LIST:
            return  "GetWidList";
        case FID_UTIL_WINDOW_ID:
            return "GetWindowId";
        case FID_UTIL_CHECK_WIDGET:
            return "CheckWidget";
        default:
            return NULL;
    }
    return NULL;
}

int SwTestObject::get_utility_id(const char * resource_name)
{
    // WARNING: This funky way of finding our function is because
    // I wanted to force the automatic inclusion of the function
    // name in the GetUtilityList BUT I didn't want to force that
    // every one had the same signature.
    if (resource_name)
    {
        for (int ii = 0; ii < FID_UTIL_LAST; ii++)
        {
            const char * function_name = get_utility_func(ii);
            if (function_name && strcmp(resource_name, function_name) == 0)
            {
                return ii;
            }
        }
    }
    return FID_UTIL_NONE;
}

char * SwTestObject::get_utility_list()
{
    char * util_list = NULL;
    int ii = 0;
    int str_size = 0;

    for (ii = 0; ii < FID_UTIL_LAST; ii++)
    {
        const char * function_name = get_utility_func(ii);
        if (function_name)
        {
            str_size += strlen(function_name);
        }
    }
    if (str_size)
    {
        str_size += strlen("<elem></elem>")*FID_UTIL_LAST*LARGEST_REPLACE;
        util_list = new char[str_size+10];
        memset(util_list, 0, str_size+10);
        for (ii = 0; ii < FID_UTIL_LAST; ii++)
        {
            const char * function_name = get_utility_func(ii);
            if (function_name)
            {
                strcat(util_list, "<elem>");
                strcat(util_list, XMLEscape(function_name));
                strcat(util_list, "</elem>");
            }
        }
    }
    return util_list;
}


GART_ERR_CODE SwTestObject::PrintWidgetTree( TestData * td )
{
    GART_ERR_CODE err = GERR_UNKNOWN; // things should have all been checked before now!
    if (td)
    {
        FILE* fout = stderr;
        Widget wid = td->FindWidget( parent);
        if (wid && !XtIsWidget(wid))
        {
            return GERR_SYN_WIDGET;
        }
        const char * file_pointer = td->GetArg(0);
        if (file_pointer && *file_pointer) {
            fprintf(stderr, "opening %s\n", file_pointer);
            fout = fopen(file_pointer, "w");
        }

        print_widget_tree(fout, wid?wid:parent, 0);
        if (fout  && fout != stderr) {
            fprintf(stderr, "closing %s\n", file_pointer);
            fclose(fout);
        }
        err = GERR_NO_ERROR;
    }
    return err;
}

GART_ERR_CODE SwTestObject::GetWidgetTree( TestData * td, char **buff )
{
    GART_ERR_CODE err = GERR_UNKNOWN; // things should have all been checked before now!
    if (td)
    {
        Widget wid = td->FindWidget( parent);
        if (wid && !XtIsWidget(wid))
        {
            return GERR_SYN_WIDGET;
        }

        *buff = get_widget_tree(wid?wid:parent);
        err = GERR_NO_ERROR;
    }
    return err;
}

GART_ERR_CODE SwTestObject::GetWindowId( TestData *td,
                                         char **value)
{
    GART_ERR_CODE err = GERR_NOT_FOUND;
    Widget wid = td->FindWidget(parent);
    if (wid == NULL ) {
        if (verbose & 0x1FF) {
             fprintf(stderr, "SwTestObject::GetWindowId()=GERR_SYN_UNNAMED_WIDGET, \n");
             td->DebugDump();
        }
        return GERR_SYN_UNNAMED_WIDGET;
    }
    Window id = XtWindowOfObject(wid);
    if (id)
    {
        *value = new char[sizeof("<item></item>")+64];
        memset(*value, 0, sizeof("<item></item>")+64);
        sprintf(*value, "<item>%d</item>",(int)id);
        err = GERR_NO_ERROR;
    }
    return err;
}


GART_ERR_CODE SwTestObject::IsFocused( TestData * td, char **value )
{
    GART_ERR_CODE err = GERR_UNKNOWN; // things should have all been checked before now!
    if (td)
    {
        Widget wid = td->FindWidget( parent);
        if (wid == NULL ) {
            if (verbose & 0x1FF) {
                 fprintf(stderr, "SwTestObject:IsFocused()=GERR_SYN_UNNAMED_WIDGET, \n");
                 td->DebugDump();
            }
            return GERR_SYN_UNNAMED_WIDGET;
        }
        Widget focus = XmGetFocusWidget (parent);
        char buff[32];
        // does not require escapage
        sprintf(buff, "<%s>%d</%s>", ITEM_TAG, (int)(focus == wid),ITEM_TAG);
        *value = SwTestObject::MakeSuccessString(buff);
        err = GERR_NO_ERROR;
    }
    return err;
}

GART_ERR_CODE SwTestObject::GetXResourceList( TestData * td, char **buff )
{
    GART_ERR_CODE err = GERR_UNKNOWN; // things should have all been checked before now!
    if (td)
    {
        Widget wid = td->FindWidget( parent);
        if (wid == NULL)
        {
            if (verbose & 0x1FF)
            {
                 fprintf(stderr, "SwTestObject:GetXResourceList()=GERR_SYN_UNNAMED_WIDGET, \n");
                 td->DebugDump();
            }
            return GERR_SYN_UNNAMED_WIDGET;
        }
        else if (wid && !XtIsWidget(wid))
        {
            return GERR_SYN_WIDGET;
        }

        *buff = get_x_resource_list(wid);
    }
    return GERR_NO_ERROR;
}

GART_ERR_CODE SwTestObject::DoUtil( TestData * td, char **value )
{
    GART_ERR_CODE err = GERR_UNKNOWN; // things should have all been checked before now!
    if (td == NULL)
    {
        return err;
    }
    const char * minor = td->GetMinorCommand();
    if (minor == NULL)
    {
        return GERR_SYN_MINOR;
    }
    err = GERR_SYN_REQUEST; // ok, request might be invalid...

    int fid = get_utility_id(minor);

    switch(fid)
    {
        case FID_UTIL_PRINT_TREE:
        {
            err = PrintWidgetTree(td);
            if (err == GERR_NO_ERROR)
            {
                // does not require escapage
                *value = SwTestObject::MakeSuccessString(NULL);
            }
        }
        break;
        case FID_UTIL_WINDOW_ID:
        {
            char * buff = NULL;
            err = GetWindowId(td, &buff);
            if (buff)
            {
                if (err == GERR_NO_ERROR)
                {
                    *value = SwTestObject::MakeSuccessString(buff);
                }
                delete [] buff;
                buff = NULL;
            }
        }
        break;
        case FID_UTIL_LIST:
        {
            char * buff = get_utility_list();
            if (buff)
            {
                *value = SwTestObject::MakeSuccessString(buff);
                delete [] buff;
                buff = NULL;
                err = GERR_NO_ERROR;
            }
        }
        break;
        case FID_UTIL_WIDGET_TREE:
        {
            char * buff = NULL;
            err = GetWidgetTree( td, &buff );
            if (buff)
            {
                if (err == GERR_NO_ERROR)
                {
                    *value = SwTestObject::MakeSuccessString(buff);
                }
                delete [] buff;
                buff = NULL;
            }
        }
        break;
        case FID_UTIL_RESOURCE_LIST:
        {
            char * buff = NULL;
            err = GetXResourceList( td, &buff);
            if (buff)
            {
                if (err == GERR_NO_ERROR)
                {
                    *value = SwTestObject::MakeSuccessString(buff);
                }
                delete [] buff;
                buff = NULL;
            }
        }
        break;
        case FID_UTIL_IS_FOCUSED:
        {
            err = IsFocused( td, value );
        }
        break;
        case FID_UTIL_GADGET_POSITION:
        {

            char *buff = NULL;
            err = GetGadgetPosition( td, &buff );
            if (buff)
            {
                if (err == GERR_NO_ERROR)
                {
                    *value = SwTestObject::MakeSuccessString(buff);
                }
                delete [] buff;
                buff = NULL;
            }
        }
        break;
        case FID_UTIL_LIST_ITEM_POSITION:
        {
            char *buff;
            err = GetListItemPosition(td, &buff);
            if (buff)
            {
                if (err == GERR_NO_ERROR)
                {
                    *value = SwTestObject::MakeSuccessString(buff);
                }
                delete [] buff;
                buff = NULL;
            }
        }
        break;
        case FID_UTIL_CHECK_WIDGET:
            {
                Widget wid = td->FindWidget( parent);
                if (wid == NULL) {
                    if (verbose & 0x1FF) {
                         fprintf(stderr, "SwTestObject::DoUtil()=GERR_SYN_UNNAMED_WIDGET, \n");
                         td->DebugDump();
                    }
                    return GERR_SYN_UNNAMED_WIDGET;
                }
                else if (wid && !XtIsWidget(wid))
                {
                    return GERR_SYN_WIDGET;
                }
                int arg_enum = 0;
                char buf[128];
                const char * in0 = td->GetArg(0);

                if (in0)
                {
                    sscanf(in0, "%d", &arg_enum);
                }

                switch (arg_enum)
                {
                    case 1:
                        {
                            // just checking for exists
                            *value = SwTestObject::MakeSuccessString( "<item>1</item>" );
                            err = GERR_NO_ERROR;
                        }
                        break;
                    case 2:
                        {
                            // checking that it is managed
                            int managed =  (XtIsManaged(wid))?1:0;
                            sprintf( buf, "<item>%d</item>", managed);
                            *value = SwTestObject::MakeSuccessString( buf );
                            err = GERR_NO_ERROR;
                        }
                        break;
                    default:
                        err = GERR_SYN_INV_ARG;
                        break;
                }
            }
            break;
        case FID_UTIL_TRANSLATE_COORDS:
        {
            Widget wid = td->FindWidget( parent);
            if (wid == NULL) {
                if (verbose & 0x1FF) {
                     fprintf(stderr, "SwTestObject::DoUtil()=GERR_SYN_UNNAMED_WIDGET, \n");
                     td->DebugDump();
                }
                return GERR_SYN_UNNAMED_WIDGET;
            }
            else if (wid && !XtIsWidget(wid))
            {
                return GERR_SYN_WIDGET;
            }

            char buf[128];
            int x = -1;
            int y = -1;
            const char * in0 = td->GetArg(0);
            const char * in1 = td->GetArg(1);

            if (in0 && in1) {
                sscanf(in0, "%d", &x);
                sscanf(in1, "%d", &y);
            }
            if (x >= 0 && y >=0) {
                Position xr=0, yr=0;

                XtTranslateCoords ( wid, x, y, &xr, &yr );

                sprintf( buf, "<item>%d</item><item>%d</item>",
                         xr,yr );
                *value = SwTestObject::MakeSuccessString( buf );
                err = GERR_NO_ERROR;
            }
            else
            {
                err = GERR_SYN_INV_ARG;
            }
        }
        break;
        case FID_UTIL_SET_DEBUG:
        {
            const char * in0 = td->GetArg(0);

            if (in0  && *in0) {
                char buf[128];
                sscanf(in0, "%d", &verbose);

                sprintf( buf, "<item>%d</item>",
                         verbose );

                *value = SwTestObject::MakeSuccessString( buf );
                if (test_channel) {
                    test_channel->SetVerbose(verbose);
                }
                err = GERR_NO_ERROR;
            }
            else
            {
                err = GERR_SYN_INV_ARG;
            }
        }
        break;
        case FID_UTIL_WINDOW_LIST:
        {
            Widget wid = td->FindWidget( parent);
            if (wid && !XtIsWidget(wid))
            {
                return GERR_SYN_WIDGET;
            }

            // create a friendly place to store the window id's.
            WindowBase *pb = new WindowBase();
            window_list ( pb, wid?XtParent(wid):parent );
            pb->RemoveDuplicate();
            // go through what you found and build up the string of
            // window ids to send back. It's an error if we didn't
            // get any
            int num_non_null = pb->get_non_null();
            if (num_non_null) {

                // create a buffer of the number of window id's plus the
                // start and end tags. I am assuming that each window id
                // will fit in 10 bytes.
                int bufSize = (num_non_null * (10 + (strlen(ITEM_TAG) * 2) + 10)) + 1;
                char * buf = new char[bufSize];
                memset(buf, 0, bufSize);

                int max_index = pb->get_array_length();
                int place = 0;
                for (int ii = 0; ii < max_index; ii++) {
                    Window *id = (Window *)pb->get_index(ii);
                    if (id) {
                        place += sprintf( &buf[place], "<item>%d</item>", (int)*id);
                    }
                }
                *value = SwTestObject::MakeSuccessString( buf );
                err = GERR_NO_ERROR;
                delete [] buf;
            }
            else {
                err = GERR_EMPTY;
            }
            delete pb;
        }
    }
    return err;
}

void print_indent(FILE* fout, int indent)
{
    for (int ii = 0; ii < indent; ii++) {
        fprintf(fout, "\t");
    }
}

void print_widget( FILE *fout, Widget wid, int indent )
{
  Position xx=0, yy=0, xr=0, yr=0;
  Dimension ww=0, hh=0;
  char* classname = XtClass(wid)->core_class.class_name;

  XtVaGetValues ( wid, XmNx, &xx, XmNy, &yy, XmNwidth, &ww, XmNheight, &hh, NULL );

  if ( !(xx == 0 && yy == 0) ){
      XtTranslateCoords ( wid, 0, 0, &xr, &yr );
  }
  print_indent(fout, indent);

  XmString xstr = NULL;
  char * char_label = NULL;
  if (XtIsShell(wid)) {
      char * title = NULL;
      XtVaGetValues ( wid, XmNtitle, &title, XmNlabelString, &xstr, NULL );
      if (xstr) XmStringGetLtoR ( xstr, XmSTRING_DEFAULT_CHARSET, &char_label );
      fprintf( fout, "%s Realized - %d,%d (%d,%d) %dx%d %s %s - %s - %s\n",
               XtIsRealized(wid)?"Is":"Not",
               xx, yy, xr, yr, ww, hh,
               classname?classname:"<unclassed>",
               XtName(wid)?XtName(wid):"<unnamed>",
               title?title:"<untitled>",
               char_label?char_label:"<no label str>");
  }
  else {
      XtVaGetValues ( wid, XmNlabelString, &xstr, NULL );
      if (xstr) XmStringGetLtoR ( xstr, XmSTRING_DEFAULT_CHARSET, &char_label );
      fprintf( fout, "%s Realized - %d,%d (%d,%d) %dx%d %s %s - %s\n",
               XtIsRealized(wid)?"Is":"Not",
               xx, yy, xr, yr, ww, hh,
               classname?classname:"<unclassed>",
               XtName(wid)?XtName(wid):"<unnamed>" ,
               char_label?char_label:"<no label str>");

      if(XtIsSubclass(wid, xmPushButtonWidgetClass))
      {
          print_indent(fout, indent);

        char * raw = NULL;
        char * accel = NULL;
        char * accel_label = NULL;
        XmString accelText;
        KeySym mnemonic = NoSymbol;
        XtVaGetValues(wid, XmNaccelerator, &accel, XmNacceleratorText, &accelText, XmNmnemonic, &mnemonic, NULL);
        if (accelText) XmStringGetLtoR ( accelText, XmSTRING_DEFAULT_CHARSET, &accel_label );
        if (mnemonic) { raw = XKeysymToString(mnemonic); }
        fprintf(fout, "xmPushButtonWidgetClass - %s, %s %s\n",
                      accel?accel: "<no accelerator>",
                      accel_label?accel_label:"<No acceleratorText>",
                      raw?raw:"<no mnemonic>");

         if (accelText)  XmStringFree(accelText);
         if (accel_label){ XtFree(accel_label);}

      }
      if(XtIsSubclass(wid, xmToggleButtonWidgetClass))
      {
          print_indent(fout, indent);

          Boolean state = XmToggleButtonGetState(wid);
          fprintf(fout, "xmToggleButtonWidgetClass - %s\n",
                         state? "TRUE":"FALSE");
      }
  }
  if (xstr) XmStringFree ( xstr );
  if (char_label)
  {
      XtFree(char_label);
  }
}

void print_widget_tree ( FILE* fout, Widget wid, int indent )
{
  int ii = 0;

  print_widget( fout, wid, indent );

  indent++;

  if ( !XtIsWidget( wid ) ) return; // gadgets dont have children

  if ( wid->core.num_popups > 0 )
    {
      fprintf(fout, "num_popups %d\n", wid->core.num_popups);
      for (ii = 0; ii < wid->core.num_popups ; ii++ ){
          if (wid->core.popup_list[ii]) {
              print_widget_tree(fout, wid->core.popup_list[ii], indent );
          }
      }
    }

  if ( XtIsComposite( wid ) )
    {
      CompositeWidget cw = (CompositeWidget) wid;
      if ( cw->composite.num_children > 0 )
      {
          fprintf(fout, "num_children %d\n", cw->composite.num_children);

    	  for (ii = 0; ii < cw->composite.num_children; ii++ )
              if (cw->composite.children[ii]) {
                  print_widget_tree( fout, cw->composite.children[ii], indent );
              }
          }
    }
}



Widget TestData::FindWidget ( Widget parent )
{
   // fprintf(stderr, "\n\n");
    if (m_widget_base == NULL)
    {
        return NULL;
    }

    return m_widget_base->FindWidget(parent, 0);
}

Widget WidgetBase::FindWidget(Widget w, int at_index)
{
    // cycles through the WidgetBase
    int last_index = get_last();
    if (at_index < 0 || at_index > last_index || w == NULL)
    {
        //fprintf(stderr, "WidgetBase::FindWidget at_index = %d\n", at_index);
        return NULL;
    }

    // get the widget node we're looking for
    WidgetNode * wn = (WidgetNode*)get_index(at_index);
    Widget child = NULL;
    if (wn)
    {
       // fprintf(stderr, "WidgetBase::FindWidget looking for wn\n");
        if (wn->Matches(w))
        {

            //fprintf(stderr, "Matched %s\n", XtName(w)?XtName(w):"-noname-");
            // check if we're done
            if (last_index == at_index)
            {
                return w;
            }
            else
            {
                int ii = 0;
                if ( !XtIsWidget( w ) ) return NULL; // gadgets dont have children
                //
                if ( w->core.num_popups > 0 )
                {
                   for (ii = 0; ii < w->core.num_popups ; ii++ ){
                       if (w->core.popup_list[ii]) {
                           child = FindWidget(w->core.popup_list[ii] , at_index+1 );
                           if (child)
                           {
                               return child;
                           }
                       }
                   }
                }
                if ( XtIsComposite( w ) )
                {
                   CompositeWidget cw = (CompositeWidget) w;
                   if ( cw->composite.num_children > 0 )
                   {
                       for (ii = 0; ii < cw->composite.num_children; ii++ )
                       {
                           if (cw->composite.children[ii])
                           {
                               child = FindWidget( cw->composite.children[ii], at_index+1 );
                               if (child)
                               {
                                   return child;
                               }
                           }
                       }
                   }
                }
            }
        }
    }
    return NULL;
}


void SwTestObject::window_list ( WindowBase * pb, Widget w )
{
  int ii = 0;

  pb->Insert(XtWindowOfObject(w));

  if ( !XtIsWidget( w ) ) return; // gadgets dont have children

  if ( w->core.num_popups > 0 )
    {
      for (ii = 0; ii < w->core.num_popups ; ii++ ){
          if (w->core.popup_list[ii]) {
              window_list(pb, w->core.popup_list[ii] );
          }
      }
    }

  if ( XtIsComposite( w ) )
  {
      CompositeWidget cw = (CompositeWidget) w;
      if ( cw->composite.num_children > 0 )
      {
    	  for (ii = 0; ii < cw->composite.num_children; ii++ )
          {
              if (cw->composite.children[ii])
              {
                  window_list( pb, cw->composite.children[ii] );
              }
          }
      }
   }
}

//
// has_resource() returns True if a the resource name is present
//   and usable in the Widget. 6-23-04 VG
//
int SwTestObject::has_resource ( Widget widget, const char *resource_name )
{
  int matched_sec = False;
  XtResource* res_list = NULL;
  XmSecondaryResourceData *block_array = NULL;
  int num_blocks=0, res_index = 0;

  if ( widget == NULL || resource_name == NULL ) return False;

  find_resource( widget, resource_name,&res_index, &res_list,
                 &num_blocks, &block_array );

  if (res_list)
  {
      matched_sec = True;

      // if we got a block pointer, then res_list is a pointer inside
      // block_array. Therefore, free_block_array will free it up.
      if (block_array)
      {
          free_block_array(block_array, num_blocks);
          XtFree((char*)block_array);
          block_array = NULL;
      }
      else
      {
          // since we didn't get a block pointer, we must free this
          // up ourselves
          XtFree((char*)res_list);
          res_list = NULL;
      }
  }
  return matched_sec;
}

void SwTestObject::free_block_array(XmSecondaryResourceData* block_array, int num_blocks)
{
    for (int ii = 0; ii < num_blocks; ii++)
    {
        if (block_array[ii]->resources)
        {
            XtFree((char*)block_array[ii]->resources);
        }
        XtFree((char*)block_array[ii]);
    }
}

void SwTestObject::find_resource( Widget widget, const char *resource_name,
                                  int* res_index_ptr, XtResource** res_list_ptr,
                                  int *num_blocks_ptr,
                                  XmSecondaryResourceData** block_array_ptr )
{
  XtResource* res_list = NULL;
  XmSecondaryResourceData *block_array = NULL;
  Cardinal num_blocks=0, ii = 0, jj=0;

  // start by nulling out the inputs
  *res_index_ptr = 0;
  *res_list_ptr = NULL;
  *block_array_ptr = NULL;
  *num_blocks_ptr = 0;

  //fprintf(stderr, "SwTestObject::find_resource(%s)\n", resource_name);
  if ( widget == NULL || resource_name == NULL ) return;

  XtGetResourceList( widget->core.widget_class, &res_list, &num_blocks);
  if (res_list)
  {
      for (ii = 0; ii < num_blocks; ii++)
      {
          if ( res_list[ii].resource_name &&
               strcmp ( resource_name, res_list[ii].resource_name ) == 0 )
    	  {
              *res_index_ptr = ii;
              *res_list_ptr = res_list;
              return;
          }
      }
      XtFree((char*)res_list );
      res_list = NULL;
  }

  XtGetConstraintResourceList( widget->core.widget_class, &res_list, &num_blocks );
  if (res_list)
  {
      for (ii = 0; ii < num_blocks; ii++)
      {
          if ( res_list[ii].resource_name &&
               strcmp ( resource_name, res_list[ii].resource_name ) == 0 )
    	  {
              *res_index_ptr = ii;
              *res_list_ptr = res_list;
              return;
          }
      }
      XtFree((char*)res_list );
      res_list = NULL;
  }
  num_blocks = XmGetSecondaryResourceData( XtClass(widget),&block_array);
  if (num_blocks)
  {
      if (block_array)
      {
          for (ii = 0; ii < num_blocks; ii++)
    	  {
              XtResource * block_res_list = block_array[ii]->resources;
              if (block_array[ii]->resources)
              {
                  for (jj = 0; jj < block_array[ii]->num_resources; jj++)
                  {
                      if ( block_res_list[jj].resource_name &&
                           strcmp ( resource_name, block_res_list[jj].resource_name ) == 0 )
                      {
                           *res_index_ptr = jj;
                           *res_list_ptr = block_res_list;
                           *block_array_ptr = block_array;
                           *num_blocks_ptr = (int)num_blocks;
                           return;
                      }
                  }
              }
          }

          free_block_array(block_array, num_blocks);
          XtFree((char*)block_array);
          block_array = NULL;
      }
  }
  return;
}

char * SwTestObject::get_resource_type( Widget widget, const char *resource_name )
{
    char* resource_type = False;
    XtResource* res_list = NULL;
    XmSecondaryResourceData *block_array = NULL;
    int num_blocks=0, res_index = 0;

    if ( widget == NULL || resource_name == NULL ) return NULL;

    find_resource( widget, resource_name,&res_index, &res_list,
                   &num_blocks, &block_array );

    if (res_list)
    {
        // copy our resource string
        if (res_list[res_index].resource_type)
        {
            int str_size = strlen(res_list[res_index].resource_type);
            resource_type = new char[str_size+10];
            memset(resource_type, 0, str_size+10);
            strcpy(resource_type,res_list[res_index].resource_type);
        }

        // if we got a block pointer, then res_list is a pointer inside
        // block_array. Therefore, free_block_array will free it up.
        if (block_array)
        {
            free_block_array(block_array, num_blocks);
            XtFree((char*)block_array);
            block_array = NULL;
        }
        else
        {
            // since we didn't get a block pointer, we must free this
            // up ourselves
            XtFree((char*)res_list);
            res_list = NULL;
        }
    }
    return resource_type;
}

GART_ERROR * SwTestObject::GetError(int error_code)
{
    int last_error = sizeof(error_table)/sizeof(GART_ERROR);
    for (int ii = 0; ii < last_error; ii++) {
        if (error_table[ii].error_code == error_code) {
            return &error_table[ii];
        }
    }
    return &error_table[last_error-1];
}


GART_ERR_CODE SwTestObject::get_resource_value( Widget wid,
                                                const char * full_resource_name,
                                                char ** value )
{
    GART_ERR_CODE err = GERR_SYN_REQUEST;

    if (wid == NULL) {
         if (verbose & 0x1FF) {
             fprintf(stderr, "SwTestObject::get_resource_value()=GERR_SYN_UNNAMED_WIDGET, \n");
         }
        return GERR_SYN_UNNAMED_WIDGET;
    }
    else if (!XtIsWidget(wid))
    {
        if (verbose & 0x1FF) {
            fprintf(stderr, "SwTestObject::get_resource_value()=GERR_SYN_WIDGET, \n");
        }
        return GERR_SYN_WIDGET;
    }

    // do this because the resource names are not in the XtResource with the
    // XmN prefix. But since all documentation show this, this program is
    // documented to use it. Since this is the name we want, then we don't
    // accept XmR, XmC, XmE etc... we insist on XmN
    char * resource_name = (char*)strstr(full_resource_name, "XmN");
    if (resource_name)
    {
        // advance past the XmN
        resource_name += strlen("XmN");
    }

    char * res_type = get_resource_type(wid, resource_name);
    if (res_type)
    {
        if (verbose & 0x1FF) {
            fprintf(stderr, "%s is of type %s\n", resource_name, res_type);
        }
        if ( strcmp(res_type,"Bool")==0
             || strcmp(res_type,"Set")==0
             || strcmp(res_type,"Boolean")==0)
        {
            err = GetBoolValue(wid, resource_name, value);
        }
        else if (strcmp(res_type,"Int")==0
                  || strcmp(res_type,"HorizontalInt")==0
                 || strcmp(res_type,"VerticalInt")==0 )
        {
            err = GetIntValue(wid, resource_name, value);
        }
        else if (strcmp(res_type,"Cardinal")==0)
        {
            err = GetCardinalValue(wid, resource_name, value);
        }
        else if (strcmp(res_type,"Dimension")==0
                  || strcmp(res_type,"HorizontalDimension")==0
                 || strcmp(res_type,"VerticalDimension")==0 )
        {
            err = GetDimensionValue(wid, resource_name, value);
        }
        else if (strcmp(res_type,"Float")==0)
        {
            err = GetFloatValue(wid, resource_name, value);
        }
        else if (strcmp(res_type,"Position")==0
                  || strcmp(res_type,"HorizontalPosition")==0
                 || strcmp(res_type,"VerticalPosition")==0 )
        {
            err = GetPositionValue(wid, resource_name, value);
        }
        else if (strcmp(res_type,"Short")==0)
        {
            err = GetShortValue(wid, resource_name, value);
        }
        else if (strcmp(res_type,"String")==0)
        {
            err = GetCharValue(wid, resource_name, value);
        }
        else if (strcmp(res_type,"UnsignedChar")==0)
        {
            err = GetUnCharValue(wid, resource_name, value);
        }
        else if (strcmp(res_type,"XmString")==0)
        {
            err = GetXmStringValue(wid, resource_name, value);
        }
	else if (strcmp(res_type, "KeySym") == 0)
	{
		err = GetKeySymValue(wid, resource_name, value);
	}
        else
        {
            err = GERR_SYN_REQUEST;
        }
        delete [] res_type;
        res_type = NULL;
    }

    return err;
}
GART_ERR_CODE SwTestObject::GetFloatValue( Widget wid, const char * resid_name,
                                           char **value )
{
    double val = 0;
    char buf[32];
    if (resid_name && *resid_name) {
        XtVaGetValues( wid, resid_name, &val, NULL);
        sprintf(buf, "<item>%f</item>", val);
        *value = SwTestObject::MakeSuccessString( buf );
        return GERR_NO_ERROR;
    }
    return GERR_SYN_REQUEST;
}
GART_ERR_CODE SwTestObject::GetBoolValue( Widget wid, const char * resid_name,
                                           char **value )
{
    Boolean val = 0;
    char buf[32];
    if (resid_name && *resid_name) {
        XtVaGetValues( wid, resid_name, &val, NULL);
        sprintf(buf, "<item>%d</item>", val);
        *value = SwTestObject::MakeSuccessString( buf );
        return GERR_NO_ERROR;
    }
    return GERR_SYN_REQUEST;
}
GART_ERR_CODE SwTestObject::GetShortValue( Widget wid, const char * resid_name,
                                           char **value )
{
    short val = 0;
    char buf[32];
    if (resid_name && *resid_name) {
        XtVaGetValues( wid, resid_name, &val, NULL);
        sprintf(buf, "<item>%hd</item>", val);
        *value = SwTestObject::MakeSuccessString( buf );
        return GERR_NO_ERROR;
    }
    return GERR_SYN_REQUEST;
}
GART_ERR_CODE SwTestObject::GetUnCharValue( Widget wid, const char * resid_name,
                                            char **value )
{
    int val = 0;
    char buf[32];
    if (resid_name && *resid_name) {
        XtVaGetValues( wid, resid_name, &val, NULL);
        sprintf(buf, "<item>%c</item>", val);
        *value = SwTestObject::MakeSuccessString( buf );
        return GERR_NO_ERROR;
    }
    return GERR_SYN_REQUEST;
}
GART_ERR_CODE SwTestObject::GetCardinalValue( Widget wid, const char * resid_name,
                                              char **value )
{
    Cardinal val = 0;
    char buf[32];
    if (resid_name && *resid_name) {
        XtVaGetValues( wid, resid_name, &val, NULL);
        sprintf(buf, "<item>%u</item>", val);
        *value = SwTestObject::MakeSuccessString( buf );
        return GERR_NO_ERROR;
    }
    return GERR_SYN_REQUEST;
}

GART_ERR_CODE SwTestObject::GetDimensionValue( Widget wid, const char * resid_name,
                                               char **value )
{
    Dimension val = 0;
    char buf[32];
    if (resid_name && *resid_name) {
        XtVaGetValues( wid, resid_name, &val, NULL);
        sprintf(buf, "<item>%d</item>", val);
        *value = SwTestObject::MakeSuccessString( buf );
        return GERR_NO_ERROR;
    }
    return GERR_SYN_REQUEST;
}

GART_ERR_CODE SwTestObject::GetPositionValue( Widget wid, const char * resid_name,
                                              char **value )
{
    Position val = 0;
    char buf[32];
    if (resid_name && *resid_name) {
        XtVaGetValues( wid, resid_name, &val, NULL);
        sprintf(buf, "<%s>%d</%s>", ITEM_TAG, val,ITEM_TAG);
        *value = SwTestObject::MakeSuccessString( buf );
        return GERR_NO_ERROR;
    }
    return GERR_SYN_REQUEST;
}

GART_ERR_CODE SwTestObject::GetIntValue( Widget wid, const char * resid_name,
                                         char **value )
{
    int val = 0;
    char buf[32];
    if (resid_name && *resid_name) {
        XtVaGetValues( wid, resid_name, &val, NULL);
        sprintf(buf, "<%s>%d</%s>", ITEM_TAG, val,ITEM_TAG);
        *value = SwTestObject::MakeSuccessString( buf );
        return GERR_NO_ERROR;
    }
    return GERR_SYN_REQUEST;
}

GART_ERR_CODE SwTestObject::GetCharValue( Widget wid, const char * resid_name,
                                          char **value )
{
    if (resid_name && *resid_name) {
        char * raw = NULL;
        char * buffer = NULL;
        XtVaGetValues( wid, resid_name, &raw, NULL);
        char *escaped = XMLEscape(raw);
        int length = ((strlen(ITEM_TAG) + 3) * 2) + (escaped?strlen(escaped)+2:2);
        buffer = new char[length];
        sprintf(buffer, "<%s>%s</%s>", ITEM_TAG, escaped?escaped:"", ITEM_TAG);
        *value = SwTestObject::MakeSuccessString( buffer );
        if (escaped)
        {
            delete [] escaped;
            escaped = NULL;
        }
        delete [] buffer;
        return GERR_NO_ERROR;
    }
    return GERR_SYN_REQUEST;
}

GART_ERR_CODE SwTestObject::GetKeySymValue(Widget wid, const char * resid_name,
                                              char **value )
{
    GART_ERR_CODE err = GERR_SYN_REQUEST;
    if (resid_name && *resid_name)
    {
        KeySym val = NoSymbol;
        char * raw = NULL;
        char * buffer = NULL;

        // get the XmString out of the widget
        XtVaGetValues( wid, resid_name, &val, NULL);

        if (val)
        {
            // convert it to a char*


	/*  The returned string is in a static area and must not be modified.  The
      	 *  returned string is in the Host Portable Character Encoding.  If the
       	 *  specified KeySym is not defined, XKeysymToString returns a NULL.
	 */

           raw = XKeysymToString(val);
        }
        char * escaped = XMLEscape(raw);

        // create the return string buffer
        int length = ((strlen(ITEM_TAG) + 3) * 2) + (escaped?strlen(escaped)+2:2);
        buffer = new char[length];
        sprintf(buffer, "<%s>%s</%s>", ITEM_TAG, escaped?escaped:"", ITEM_TAG);
        if (escaped)
        {
            delete [] escaped;
            escaped = NULL;
        }

        *value = SwTestObject::MakeSuccessString( buffer );
        delete [] buffer;
        err = GERR_NO_ERROR;
    }
    return err;
}

GART_ERR_CODE SwTestObject::GetXmStringValue( Widget wid, const char * resid_name,
                                              char **value )
{
    GART_ERR_CODE err = GERR_SYN_REQUEST;
    if (resid_name && *resid_name)
    {
        XmString val = NULL;
        char * raw = NULL;
        char * buffer = NULL;

        // get the XmString out of the widget
        XtVaGetValues( wid, resid_name, &val, NULL);

        if (val)
        {
            // convert it to a char*
            XmStringGetLtoR(val, XmFONTLIST_DEFAULT_TAG, &raw);
        }
        char * escaped = XMLEscape(raw);

        // create the return string buffer
        int length = ((strlen(ITEM_TAG) + 3) * 2) + (escaped?strlen(escaped)+2:2);
        buffer = new char[length];
        sprintf(buffer, "<%s>%s</%s>", ITEM_TAG, escaped?escaped:"", ITEM_TAG);
        if (escaped)
        {
            delete [] escaped;
            escaped = NULL;
        }
        if(raw)
        {
            XtFree(raw);
            raw = NULL;
        }
        *value = SwTestObject::MakeSuccessString( buffer );
        delete [] buffer;
        err = GERR_NO_ERROR;
    }
    return err;
}

const char * SwTestObject::get_resource_func(int id)
{
    // WARNING: This funky way of finding our function is because
    // I wanted to force the automatic inclusion of the function
    // name in the GetValueList BUT I didn't want to force that
    // every one had the same signature.

    switch(id)
    {
        case FID_RES_GET_VALUE:
            return "getvalue";
        case FID_RES_LIST:
            return "GetResourceList";
        default:
            return NULL;
    }
    return NULL;
}

int SwTestObject::get_resource_id(const char * resource_name)
{
    // WARNING: This funky way of finding our function is because
    // I wanted to force the automatic inclusion of the function
    // name in the GetResourceList BUT I didn't want to force that
    // every one had the same signature.
    if (resource_name)
    {
        for (int ii = 0; ii < FID_RES_LAST; ii++)
        {
            const char * function_name = get_resource_func(ii);
            if (function_name && strcmp(resource_name, function_name) == 0)
            {
                return ii;
            }
        }
    }
    return FID_RES_NONE;
}

char * SwTestObject::get_resource_list()
{
    char * res_list = NULL;
    int ii = 0;
    int str_size = 0;

    for (ii = 0; ii < FID_RES_LAST; ii++)
    {
        const char * function_name = get_resource_func(ii);
        if (function_name)
        {
            str_size += strlen(function_name);
        }
    }
    if (str_size)
    {
        str_size += strlen("<elem></elem>")*FID_RES_LAST;
        res_list = new char[str_size+10];
        memset(res_list, 0, str_size+10);
        for (ii = 0; ii < FID_RES_LAST; ii++)
        {
            const char * function_name = get_resource_func(ii);
            if (function_name)
            {
                strcat(res_list, "<elem>");
                strcat(res_list, function_name);
                strcat(res_list, "</elem>");
            }
        }
    }
    return res_list;
}


// This is called with the major command = "resource" and minor of
// "getvalue"
GART_ERR_CODE SwTestObject::GetValue( TestData * td, char **value )
{
    GART_ERR_CODE error_code = GERR_SYN_REQUEST;
    if (td == NULL)
    {
        return error_code;
    }
    const char * minor = td->GetMinorCommand();
    if (minor == NULL)
    {
        return error_code;
    }

    int fid = get_resource_id(minor);

    switch(fid)
    {
        case FID_RES_GET_VALUE:
        {
            Widget wid = td->FindWidget( parent );
            const char * resource_name = td->GetArg(0);
            error_code = get_resource_value( wid, resource_name, value );
            if (error_code && verbose & 0x1FF)
            {
                td->DebugDump();
            }
        }
        break;
        case FID_RES_LIST:
        {
            char * buff = get_resource_list();
            if (buff)
            {
                *value = SwTestObject::MakeSuccessString(buff);
                delete [] buff;
                buff = NULL;
                error_code = GERR_NO_ERROR;
            }
        }
        break;
     }
    return error_code;
}

TestData::TestData( )
:
    m_widget_base(NULL),
    m_query_context(QUERY_NONE),
    m_arg_base(NULL),
    m_command(NULL),
    m_minor(NULL)
{
}

TestData::~TestData()
{
    if (m_arg_base)
    {
        delete  m_arg_base;
        m_arg_base = NULL;
    }
    if (m_widget_base)
    {
        delete  m_widget_base;
        m_widget_base = NULL;
    }
    if (m_command) {
        delete [] m_command;
        m_command =NULL;
    }
    if (m_minor) {
        delete [] m_minor;
        m_minor = NULL;
    }

}

void TestData::DebugDump()
{
    const time_t the_time = time(NULL);
    fprintf(stderr, "Starting TestData::DebugDump %s", ctime(&the_time));
    fprintf(stderr, "m_query_context = %d\n", m_query_context);
    fprintf(stderr, "m_command = %s\n", m_command?m_command:"no command found");
    fprintf(stderr, "m_minor = %s\n", m_minor?m_minor:"no minor command found");
    if (m_widget_base == NULL)
    {
        fprintf(stderr, "m_widget_base = NULL\n");
    }
    else {
        m_widget_base->DebugDump();
    }

    if (m_arg_base == NULL)
    {
        fprintf(stderr, "m_arg_base = NULL\n");
    }
    else {
        m_arg_base->DebugDump();
    }
}

void TestData::append_widget()
{
    if (m_widget_base == NULL)
    {
        m_widget_base = new WidgetBase();
    }
    m_widget_base->AppendWidget();
}


void TestData::set_widget_type(char * element)
{
    if (m_widget_base)
    {
        WidgetNode * wid = m_widget_base->GetLastWidget();
        if (wid)
        {
            wid->SetType(element);
        }
    }
}
void TestData::set_widget_name(char *element)
{
    if (m_widget_base)
    {
        WidgetNode * wid = m_widget_base->GetLastWidget();
        if (wid)
        {
            if (m_query_context == QUERY_NAME_CONTINUE)
            {
                wid->AppendName(element);
            }
            else
            {
                wid->SetName(element);
            }
        }
    }
}
void TestData::set_widget_label(char *element)
{
    if (m_widget_base)
    {
        WidgetNode * wid = m_widget_base->GetLastWidget();
        if (wid)
        {
            if (m_query_context == QUERY_LABEL_CONTINUE)
            {
                wid->AppendLabel(element);
            }
            else
            {
                wid->SetLabel(element);
            }
        }
    }
}

void TestData::append_arg(char * arg)
{
    if (m_query_context == QUERY_ARG_CONTINUE)
    {
        // append to the current argument
        if (m_arg_base == NULL)
        {
            m_arg_base = new ArgBase();
            m_arg_base->AppendArg(arg);
        }
        else
        {
            m_arg_base->AppendArgData(arg);
        }
    }
    else
    {
        if (m_arg_base == NULL)
        {
            m_arg_base = new ArgBase();
        }
        m_arg_base->AppendArg(arg);
    }
}

const char * TestData::GetArg(int which)
{
   if (m_arg_base) {

       return m_arg_base->GetArg(which);
   }
   return NULL;
}

void TestData::start_tag(const char *tag, const char **)
{
  if ( tag )
    {
      //fprintf(stderr, "tag = %s\n", tag);
      if ( strcmp (tag, "command" ) == 0 ) {
          m_query_context = QUERY_COMMAND;
      }
      else if ( strcmp (tag, "minor" ) == 0 ) {
          m_query_context = QUERY_MINOR;
      }
      else if ( strcmp (tag, "subject" ) == 0 ) {
          m_query_context = QUERY_SUBJECT;
      }
      else if ( strcmp (tag, "widget" ) == 0 ) {
         // fprintf(stderr, "TestData::start_tag appending a widget\n");
          append_widget();
          m_query_context = QUERY_WIDGET;
      }
      else if ( strcmp (tag, "type" ) == 0 ) {
          m_query_context = QUERY_TYPE;
      }
      else if ( strcmp (tag, "name" ) == 0 ) {
          if (m_query_context == QUERY_NAME)
          {
              m_query_context = QUERY_NAME_CONTINUE; // don't increment to next
                                                    // this is required b/c of
                                                    // the way escaped chars are
                                                    // handled
          }
          else
          {
              m_query_context = QUERY_NAME;
          }
      }
      else if ( strcmp (tag, "label" ) == 0 ) {
          if (m_query_context == QUERY_LABEL)
          {
              m_query_context = QUERY_LABEL_CONTINUE; // don't increment to next
                                                    // this is required b/c of
                                                    // the way escaped chars are
                                                    // handled
          }
          else
          {
              m_query_context = QUERY_LABEL;
          }
      }
      else if ( strcmp (tag, "attribute" ) == 0 ) {
          m_query_context = QUERY_ATTRIBUTE;
      }
      else if ( strcmp (tag, "arg" ) == 0 )
      {
          if (m_query_context == QUERY_ARG)
          {
              m_query_context = QUERY_ARG_CONTINUE; // don't increment to next
                                                    // this is required b/c of
                                                    // the way escaped chars are
                                                    // handled
          }
          else
          {
              m_query_context = QUERY_ARG;
          }
      }
      else m_query_context = QUERY_NONE;
    }
}

void TestData::end_tag(const char *tag)
{

  if ( tag )
    {
      if ( strcmp (tag, "command" ) == 0 ) m_query_context = QUERY_NONE;
      else if ( strcmp (tag, "minor" ) == 0 ) {
          m_query_context = QUERY_NONE;
      }

      else if ( strcmp (tag, "subject" ) == 0 ) {
          m_query_context = QUERY_NONE;
      }
      else if ( strcmp (tag, "widget" ) == 0 ) {
          m_query_context = QUERY_SUBJECT;
      }
      else if ( strcmp (tag, "type" ) == 0 ) {
          m_query_context = QUERY_WIDGET;
      }
      else if ( strcmp (tag, "name" ) == 0 ) {
          m_query_context = QUERY_WIDGET;
      }
      else if ( strcmp (tag, "label" ) == 0 ) {
          m_query_context = QUERY_WIDGET;
      }
      else if ( strcmp (tag, "attribute" ) == 0 ) {
          m_query_context = QUERY_NONE;
      }
      else if ( strcmp (tag, "arg" ) == 0 ) m_query_context = QUERY_NONE;
      else m_query_context = QUERY_NONE;
    }

}
void TestData::set_command(char * element)
{
    if (m_command) {
        delete [] m_command;
        m_command = NULL;
    }
    if (element) {
        m_command = safe_str_dup (element);
    }
}

void TestData::set_minor(char * element)
{
    if (m_minor) {
        delete [] m_minor;
        m_minor = NULL;
    }
    if (element) {
        m_minor = safe_str_dup (element);
    }
}
void TestData::set_attribute(char * element)
{
    if (m_attribute) {
        delete [] m_attribute;
        m_attribute = NULL;
    }
    if (element) {
        m_attribute = safe_str_dup (element);
    }
}

void TestData::xml_value(const char *txt, int txtlen )
{
    if (txt && txtlen > 0)
    {
        //make a temporary copy of the value
        char *buff = new char[txtlen+1];
        memset(buff, 0, txtlen+1);
        strncpy (buff, txt, txtlen);

        //fprintf(stderr, "txt = %s m_query_context= %d\n", buff, m_query_context);

        switch (m_query_context)
        {
            case QUERY_COMMAND:
                set_command(buff);
                break;
            case QUERY_MINOR:
                set_minor(buff);
                break;
            case QUERY_SUBJECT:
                // no work to do here
                 break;
            case QUERY_ATTRIBUTE:
                set_attribute(buff);
                break;
            case  QUERY_WIDGET:
                // add a widget in which to put our information
                append_widget();
                break;
            case QUERY_TYPE:
                set_widget_type(buff);
                break;
            case QUERY_NAME:
            case QUERY_NAME_CONTINUE:
                set_widget_name(buff);
                m_query_context = QUERY_NAME_CONTINUE;
                break;
            case QUERY_LABEL:
            case QUERY_LABEL_CONTINUE:
                set_widget_label(buff);
                m_query_context = QUERY_LABEL_CONTINUE;
                break;
            case QUERY_ARG:
            case QUERY_ARG_CONTINUE:
                append_arg(buff);
                m_query_context = QUERY_ARG_CONTINUE;
                break;
            default:
                break;
        }
        delete [] buff;
        buff = NULL;
    }
    else {
        //fprintf(stderr, "empty txt. m_query_context= %d\n", m_query_context);
    }
}
extern "C" {

void test_start_tag(void *data, const char *tag, const char **attr)
{
  TestData *ad = (TestData *)data;
  if (ad) {
      ad->start_tag(tag, attr);
  }
}
void test_end_tag(void *data, const char *tag)
{
  TestData *ad = (TestData *)data;
  if (ad) {
      ad->end_tag(tag);
  }
}
void test_xml_value(void *data, const char *txt, int txtlen )
{

    if (txt && isprint(*txt))
    {
        TestData *ad = (TestData *)data;
        if (ad) {
            ad->xml_value(txt, txtlen);
        }
    }
}
}

void SheetBase::Insert(SheetTestObject * sto)
{
    insert_index(0,alloc_sto(sto));
}

SheetTestObject * SheetBase::GetSto(Widget widget)
{
    if (widget)
    {
        int max_index = get_last()+1;
        for (int ii = 0; ii < max_index; ii++)
        {
            SheetTestObject * found = (SheetTestObject*)get_index(ii);
            if (found && found->ItsMe(widget))
            {
                return found;
            }
        }
    }
    return NULL;
}
void SheetBase::dealloc_sto ( int at_index )
{
    SheetTestObject *sto = (SheetTestObject *)get_index(at_index);
    if ( sto )
    {
        delete sto;
        clear_index(at_index);
    }
}

SheetBase::~SheetBase()
{
    int max_index = get_array_length();
    for (int ii = 0; ii < max_index; ii++)
    {
        dealloc_sto(ii);
    }
}

void TabBase::dealloc_tto ( int at_index )
{
    TabTestObject *tto = (TabTestObject *)get_index(at_index);
     if ( tto )
     {
         delete tto;
         clear_index(at_index);
     }
}

TabBase::~TabBase()
{
    int max_index = get_array_length();
    for (int ii = 0; ii < max_index; ii++)
    {
        dealloc_tto(ii);
    }
}

int SwTestObject::verbose = 0;
SwTestObject::SwTestObject(XtAppContext app, const char * name, Widget top_widget)
: parent(top_widget), program_name(NULL), test_channel(NULL), sheet_base(NULL), tab_base(NULL)
{
    if (name) {
        program_name = safe_str_dup(name);
    }
    test_channel = new Channel(app, this);
    test_channel->SetVerbose(verbose /*0xFFFF*/);
    not_right_verbose = verbose;
    if (parent && test_channel->GetChannelState() == CH_OPEN_STATE)
    {
        install_guispy();
    }

}

SwTestObject::~SwTestObject()
{
    if (verbose & 0x1FF)fprintf(stderr, "SwTestObject::~SwTestObject() was called, but you haven't given it anything to do!\n");
    if (program_name) {
        delete [] program_name;
        program_name = NULL;
    }
    if (sheet_base)
    {
      delete sheet_base;
      sheet_base = NULL;
    }
    if(tab_base)
    {
        delete tab_base;
        tab_base = NULL;
    }
    if (test_channel)
    {
        delete test_channel;
        test_channel = NULL;
    }
}


void SwTestObject::zapTestData(TestData  *td)
{
  if (td) {
      delete td;
      td = NULL;
  }
}

TestData * SwTestObject::newTestData()
{
  TestData *ret = ( TestData  *) new TestData();
  return ret;
}

// caller must release memory w/ a call to zapTestData(TestData*)
// returns NULL if error
TestData * SwTestObject::Parse ( char *xml_data )
{
  char buf[CHUNK_SIZE];
  TestData *ad = NULL;

  if ( xml_data == NULL )
    {
      fprintf(stderr, "No data provided\n" );
      return NULL;
    }

  XML_Parser p = XML_ParserCreateNS( NULL, '|' );
  if (!p)
    {
      fprintf(stderr, "Couldn't allocate memory for test parser\n");
      return NULL;
    }

  ad = newTestData();
  if (!ad)
    {
      fprintf(stderr, "Couldn't allocate memory for TestData\n");
      return NULL;
    }

  XML_SetUserData(p, (void *) ad);
  XML_SetElementHandler(p, test_start_tag, test_end_tag );
  XML_SetCharacterDataHandler(p, test_xml_value);

  int done = 0;
  int block = 0;
  size_t data_size = strlen(xml_data);
  do
    {
      // copy a chunk into our local buffer.
      strncpy(buf, &xml_data[block], CHUNK_SIZE-1);

      // how much have we copied?
      size_t len = strlen(buf); // this time?
      block += len;             // total for read_message?

      // we'll be done with the loop when we've read the
      // last bytes in our xml_data buffer. The last call
      // to XML_Parse must have the done flag set.
      done = block >= data_size;
      if ( !XML_Parse(p, buf, len, done) )
      {
    	  fprintf(stderr,
        		  "%s AT line %lu\n",
        		  XML_ErrorString(XML_GetErrorCode(p)),
        		  XML_GetCurrentLineNumber(p));
          zapTestData(ad);
    	  return NULL; // errored out
      }
    }
  while (!done);

  XML_ParserFree(p);
  return ad;
}


char * SwTestObject::Command(TestData *td)
{
    GART_ERR_CODE error_code = GERR_SYN_TEST_OBJ;
    if (td ) {

        // set command attributes here....
        if (verbose & 0x77)
        {
            fprintf(stderr, "SwTestObject::Command\n");
            td->DebugDump();
        }

        // what are we getting it on?
        const char * command_id = td->GetCommand();
        error_code = GERR_SYN_ID;
        if (command_id && *command_id)
        {
            if (strcmp(command_id, "resource") == 0)
            {
                char *value = NULL;

                error_code = GetValue( td, &value );
                if (!error_code && value)
                {
                    return value;
                }
            }
            else if (strcmp(command_id, "utility") == 0)
            {
                char * value = NULL;
                error_code = DoUtil( td, &value );
                if (!error_code && value)
                {
                    return value;
                }
            }
            else if (strcmp(command_id, "sheet") == 0)
            {
                char * value = NULL;
                error_code = DoSheet( td, &value );
                if (!error_code && value)
                {
                    return value;
                }

            }
            else if (strcmp(command_id, "tab") == 0)
            {
                char * value = NULL;
                error_code = DoTab( td, &value );
                if (!error_code && value)
                {
                    return value;
                }

            }
            else if (strcmp(command_id, "tool") == 0)
            {
                char * value = NULL;
                error_code = DoToolSpecific( td, &value );
                if (!error_code && value)
                {
                    return value;
                }
            }
            else {
                error_code = GERR_SYN_REQUEST;
            }
        }
    }
    return SwTestObject::MakeErrorString( READ_CONTEXT_TAG, error_code );
}

char *SwTestObject::MakeSuccessString( const char* response_str )
{
    return SwTestObject::MakeResponseString( READ_CONTEXT_TAG, CODE_TAG,
                                             "0", response_str);
}

char *SwTestObject::MakeErrorString( const char* context, int error_code, const char *over_ride )
{
    GART_ERROR *gerr = GetError(error_code);

    if (gerr)
    {
        return MakeResponseString( context, CODE_TAG, gerr->error_code_str,
                                   NULL, INFO_TAG, over_ride?over_ride:gerr->error_message );
    }
    char buff[32];
    sprintf(buff, "%d", error_code);
    return MakeResponseString( context, CODE_TAG, buff, NULL, INFO_TAG,
                               over_ride?over_ride:"Error: Undefined error" );

}

// create an xml response string from the data
// passed in. Caller is responsible for releasing string.
// returns <context><code>result_id</code><info>response_str</info>item_str</context>
// response_str and item_str must be converted to XML escaped versions prior to
// calling MakeResponseString
char *SwTestObject::MakeResponseString( const char* context,
                                        const char* result,
                                        const char* result_id,
                                        const char* item_str,
                                        const char* response,
                                        const char* response_str )
{
    char * return_string = NULL;
    int    length = 0;

    if (context)
    {
        length += strlen(context) * 2;
        length += 5;
        if (result)
        {
            length += strlen(result) * 2;
            length += 5;

            if (result_id)
            {
                length += strlen(result_id);
            }
        }

        if (response)
        {
            length += strlen(response) * 2;
            length += 5;

            if (response_str)
            {
                length += strlen(response_str);
            }
        }
        if (item_str) {
            length += strlen(item_str); // item_str comes with its own tags embedded
        }
    }

    if (length) {
        return_string = new char[length+10];
        memset(return_string, 0, length+10);

        int position = 0;
        if (context)  // <context>
        {
            position += sprintf(&return_string[position],
                               "<%s>", context);
            if (result) // <result>
            {
                position += sprintf(&return_string[position],
                                   "<%s>", result);

                if (result_id)    // result_id
                {
                    position += sprintf(&return_string[position],
                                       "%s", result_id);
                }
                // </result>
                position += sprintf(&return_string[position],
                                   "</%s>", result);
            }
            if (response) // <response>
            {
                position += sprintf(&return_string[position],
                                   "<%s>", response);
                if (response_str) // response_str
                {
                    position += sprintf(&return_string[position],
                                       "%s", response_str);
                }
                position += sprintf(&return_string[position],
                                   "</%s>", response);
            }
            if (item_str) {
                // item_str has its own tags embedded
                position += sprintf(&return_string[position],
                                    "%s", item_str);
            }
            position += sprintf(&return_string[position],
                               "</%s>", context);
        }
    }

    if (verbose & 0xFF) fprintf(stderr, "MakeResponseString %s\n", return_string);
    return return_string;
}




/*
 * Convenience functions from utilities file.
 */


void Channel::TimerLoopHandler( XtPointer client_data, XtIntervalId *thisIntervalId)
{
    Channel *chnl = (Channel*)client_data;

    if (chnl)
    {
        chnl->do_test_event();
    }
    else
    {
        fprintf(stderr, "Channel::TimerLoopHandler(%d) for %d got NULL channel pointer\n",
                (int)*thisIntervalId, (int)swto_InputId);
        if (*thisIntervalId == swto_InputId)
        {
            swto_InputId = (XtIntervalId)0;
        }
    }
}

void Channel::writeTestResponse(char *response_string)
{
    if (response_string  && GetChannelState() == CH_OPEN_STATE) {

        int wrote = send_msg(response_string);
    }
}

void Channel::do_test_event()
{
    int got = 0;

    if ( GetChannelState() != CH_OPEN_STATE)
    {
     //   fprintf(stderr, "GetChannelState is not right. %d\n",GetChannelState());
       // XtRemoveInput(*id);  /* delete the input callback */
       //  progress("Channel::socket has not be setup. Exiting.");
    }
    else if (XPending(display) == 0)
        // return with out reading anything because we are not
        // ready to do anything.
        // otherwise, look for data
    {
        struct timeval timeout;
        memset(&timeout, 0, sizeof(struct timeval));

        read_fds = master; // copy it
        if (select(fdmax+1, &read_fds, NULL, NULL, &timeout) == -1) {
            perror("select");
        }
        else {
            for(int i = 0; i <= fdmax; i++) {
               if (FD_ISSET(i, &read_fds)) { // we got one!!
                   if (i == sockfd) {

                        char * msg = NULL;
                        got = read_msg ( &msg );
                        if ( got > 0 && msg )
                        {
                            if (verbose & 0xFE) fprintf(stderr, "%s\n", msg);
                            char *response_string = NULL;
                            if (m_runtest)
                            {
                                TestData* test_data = m_runtest->Parse(msg);
                                response_string = m_runtest->Command(test_data);

                                writeTestResponse(response_string);
                                delete [] response_string;
                                delete test_data;
                            }
                        }
                        if (msg) {
                            delete [] msg;
                            msg = NULL;
                        }
                   }
                }
            }
        }
    }
    else {
       //fprintf(stderr, "xpending \n");

    }
    swto_InputId = XtAppAddTimeOut(m_app, 300, Channel::TimerLoopHandler, (XtPointer)this );
}

int Channel::read_msg(char ** resp_msg)
{
    if ( sockfd == -1) {
        return -1;
    }

    int numbytes = 0, msg_len = 0, total_bytes = 0;
    *resp_msg = NULL;

    // first find how much is being sent
    if ((numbytes=recv(sockfd, &msg_len, sizeof(int), 0)) != sizeof(int)) {
        if (errno) {
            perror("read_msg");
        }
        else {
            Disconnect(); // server went away
        }
        return numbytes;
    }
    msg_len = ntohl(msg_len);
    *resp_msg = new char[msg_len + 1];
    memset(*resp_msg, 0, msg_len + 1);
    while (total_bytes != msg_len) {
        if ((numbytes=recv(sockfd, &(*resp_msg)[total_bytes], msg_len-total_bytes, 0)) == -1) {
            if (errno != EWOULDBLOCK) {
                perror("read_msg");
                break;
            }
        }
        else {
            total_bytes += numbytes;
        }
    }
    return total_bytes;
}

int Channel::send_msg(char*msg)
{
    if ( sockfd == -1 ) {
        return -1;
    }
    int len = 0;
    int bytes_sent = 0;

     if (msg && *msg) {
         len = strlen(msg);
         int nlen = htonl(len);

         send(sockfd, &nlen, sizeof(int), 0);
         do {
             int current = 0;
             if (verbose & 0xFD) fprintf(stderr, "Sending %d bytes of %s\n",len-bytes_sent, &msg[bytes_sent]);
             current = send(sockfd, &msg[bytes_sent], len-bytes_sent, 0);
             if (current < 0) {
                 break;
             }
             bytes_sent += current;
         } while (bytes_sent < len);
     }
     return bytes_sent;
}

int Channel::Connect()
{
    if (sockfd == -1) {
        // we apparently have not connected before.
        FD_ZERO(&master);    // clear the master and temp sets
        FD_ZERO(&read_fds);

        struct sockaddr_in dest_addr;

        if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1){ // do some error checking!
            if (verbose & 0xFD) perror("socket");
            return False;
        }
        // fcntl(sockfd, F_SETFL, O_NONBLOCK);
        dest_addr.sin_family = AF_INET;         // host byte order
        dest_addr.sin_port = htons(SERVER_PORT);     // short, network byte order
        dest_addr.sin_addr.s_addr = htons(INADDR_ANY); // use my machine's address
        memset(&(dest_addr.sin_zero), '\0', sizeof(dest_addr.sin_zero)); // zero the rest of the struct

        // don't forget to error check the connect()!
        if ((connect(sockfd, (struct sockaddr *)&dest_addr, sizeof(struct sockaddr))) == -1) {;
            close(sockfd);
            sockfd = -1;
           if (verbose & 0xFD)  perror("connect");
            return False;
        }
        FD_SET(sockfd, &master);
        fdmax = sockfd; // so far, it's this one

        char * resp_msg = NULL;
        int numbytes = read_msg(&resp_msg);
        if (numbytes == -1){
            Disconnect(); // bye
            if (verbose & 0xFD)  perror("recv");
            return False;
        }
        else {
            if (numbytes == 0 || resp_msg == NULL) {
                // connection closed
                if (verbose & 0xFF) fprintf(stderr, "selectclient: socket %d hung up\n",
                                             sockfd);
                Disconnect();// bye!
                return False;
            }
            if (verbose & 0xFF) fprintf(stderr, "Client(%d bytes): %s\n",
                                         numbytes,resp_msg);
            if (strcmp(resp_msg, "WhoAreYou") == 0) {
                char * buf = NULL;
                if (m_runtest && m_runtest->GetName() && m_runtest->GetParent()) {
                    buf = new char[strlen(m_runtest->GetName())+35];
                    // return the pid, wid (of topwidget) and the program name
                    sprintf(buf, "%d:%d:%s:", getpid(),
                            (int)XtWindowOfObject(m_runtest->GetParent()),
                            m_runtest->GetName());
                }
                else {
                    buf = new char[35];
                    sprintf(buf, "%d:unnamed:", getpid());
                }
                send_msg(buf);
                if (buf) delete [] buf;
                buf = NULL;
            }
            delete [] resp_msg;
            resp_msg = NULL;
            setState(CH_OPEN_STATE);
        }
        return True;
    }
    return False;
}

void Channel::Disconnect()
{
    if (verbose & 0xFF) fprintf(stderr, "Disconnecting client(%d)\n", getpid());
    setState(CH_INIT_STATE);
    if (sockfd >= 0) {
        close(sockfd);
        sockfd = -1;
    }
    FD_ZERO(&master);    // clear the master and temp sets
    FD_ZERO(&read_fds);

}

int Channel::verbose = 0;
Channel::Channel( XtAppContext app, SwTestObject *testobj )
:   m_app(app),
    m_state(CH_INIT_STATE),
    m_runtest(testobj),
    sockfd(-1),
    fdmax(-1)
{
    display = XtDisplay(testobj->GetParent());

    if (!Connect()) {
        return;
    }
    swto_InputId = XtAppAddTimeOut(app, 300, Channel::TimerLoopHandler, (XtPointer)this );
}

Channel::~Channel()
{
    if (verbose & 0xFF) fprintf(stderr, "Channel::~Channel() was called, but you haven't given it anything to do!\n");
    Disconnect();
}

CHANNEL_STATE Channel::setState(CHANNEL_STATE state)
{
    CHANNEL_STATE tmp = m_state;
    m_state = state;
    return tmp;
}




WidgetTreeNode::WidgetTreeNode(char * n, char *ty, char * tl, char * lb)
: children(NULL), xml_size(0), perl_size(0)
{
    if (n)
    {
        perl_size += strlen("NAME=>\"\"") + strlen(n);
        xml_size += strlen("<name>") + strlen("</name>") + strlen(n);
    }
    if (ty)
    {
        xml_size += strlen("<type>") + strlen("</type>") + strlen(ty);
        perl_size += strlen("TYPE=>\"\"") + strlen(ty);
    }
    if (tl)
    {
        xml_size += strlen("<title>") + strlen("</title>") + strlen(tl);
        perl_size += strlen("TITLE=>\"\"") + strlen(tl);
    }
    if (lb)
    {
        xml_size += strlen("<label>") + strlen("</label>") + strlen(lb);
        perl_size += strlen("LABEL=>\"\"") + strlen(lb);
    }
    xml_size =  xml_size *LARGEST_REPLACE; // for the exscaped characters

    xml_str = new char[xml_size + 10];
    *xml_str = '\0';
    if (n) perl_size++; // for the comma
    if (ty) perl_size++; // for the comma
    if (tl) perl_size++; // for the comma
    if (lb) perl_size++; // for the comma

    perl_str = new char[perl_size +10];
    *perl_str = '\0';

    strcpy(perl_str, "{"); // start the perl string
//    fprintf(stderr, "perl_str=%s\n", perl_str);
    if (n)
    {
        strcat(xml_str, "<name>");
        char * tmp_n = XMLEscape(n);
        strcat(xml_str, tmp_n?tmp_n:n);
        if(tmp_n)delete [] tmp_n;
        strcat(xml_str, "</name>");

        // do the perlized string
        strcat(perl_str, "NAME=>\"");
        strcat(perl_str, n);
        strcat(perl_str, "\"");
      //  fprintf(stderr, "perl_str=%s\n", perl_str);
    }
    if (ty)
    {
        strcat(xml_str, "<type>");
        char * tmp_ty = XMLEscape(ty);
        strcat(xml_str, tmp_ty?tmp_ty:ty);
        if(tmp_ty)delete [] tmp_ty;
        strcat(xml_str, "</type>");

        // do the perlized string
        if (n)
        {
            strcat(perl_str, ",");
        }
        strcat(perl_str, "TYPE=>\"");
        strcat(perl_str, ty);
        strcat(perl_str, "\"");
    //    fprintf(stderr, "perl_str=%s\n", perl_str);
    }
    if (tl)
    {
        strcat(xml_str, "<title>");
        char * tmp_tl = XMLEscape(tl);
        strcat(xml_str, tmp_tl?tmp_tl:tl);
        if(tmp_tl)delete [] tmp_tl;
        strcat(xml_str, "</title>");
        // do the perlized string
        if (n || ty)
        {
            strcat(perl_str, ",");
        }
        strcat(perl_str, "TITLE=>\"'");
        strcat(perl_str, tl);
        strcat(perl_str, "\"");
      //  fprintf(stderr, "perl_str=%s\n", perl_str);
    }
    if (lb)
    {
        strcat(xml_str, "<label>");
        char * tmp_lb = XMLEscape(lb);
        strcat(xml_str, tmp_lb?tmp_lb:lb);
        if(tmp_lb)delete [] tmp_lb;
        strcat(xml_str, "</label>");
        // do the perlized string
        if (n || ty || tl)
        {
            strcat(perl_str, ",");
        }
        strcat(perl_str, "LABEL=>\"");
        strcat(perl_str, lb);
        strcat(perl_str, "\"");
       // fprintf(stderr, "perl_str=%s\n", perl_str);
    }
    strcat(perl_str, "}"); // stop the perl string
   //fprintf(stderr, "perl_str=%s\n", perl_str);
    xml_size = strlen(xml_str);

    perl_size = strlen(perl_str);
}

WidgetTreeNode::~WidgetTreeNode()
{
    if (xml_str)
    {
        delete [] xml_str;
    }
    xml_str = NULL;
    xml_size = 0;

    if (children)
    {
        delete children;
        children = NULL;
    }
}

WidgetTree * WidgetTreeNode::GetChildren()
{
    if (children == NULL)
    {
        children = new WidgetTree;
    }
    return children;
}

int WidgetTreeNode::GetXMLSize()
{
    int size = xml_size;
    if (size)
    {
        size += strlen("<widget></widget>");
    }
    if (children)
    {
        size += strlen("<children></children>");
        size += children->GetXMLSize();
    }
    return size;
}

void WidgetTreeNode::GetXMLStr(char *buffer)
{
    if (buffer)
    {
        strcat(buffer, "<widget>");
        strcat(buffer, xml_str);
        if (children)
        {
            strcat(buffer, "<children>");
            int used = strlen(buffer);
            char * current = &buffer[used];
            children->GetXMLStr(&current);
            strcat(current, "</children></widget>");
        }
        else {
            strcat(buffer, "</widget>");
        }
    }
}

void WidgetTreeNode::GetPerlStr(char *buffer)
{
    if (buffer)
    {
        //"{TYPE=>\"\",NAME=>\"\",LABEL=>\"\"}"
        strcat(buffer, perl_str);
    }
}
int WidgetTreeNode::GetPerlSize()
{
    int size = perl_size; // includes everything from { to }
    return size;
}


WidgetTreeNode * WidgetTree::alloc_node( char * n, char *ty, char * tl, char * lb )
{
    return new WidgetTreeNode(n, ty, tl, lb);
}

void WidgetTree::dealloc_node( int at_index )
{
    WidgetTreeNode * node = (WidgetTreeNode*)get_index(at_index);
    if (node)
    {
        delete node;
        clear_index(at_index);
    }
}

int WidgetTree::GetXMLSize() // returns the number of bytes needed to represent as xml
{
    int size = 0;
    int last_index = get_last();

    for (int ii = 0; ii <= last_index; ii++)
    {
        WidgetTreeNode * node = (WidgetTreeNode*)get_index(ii);
        if (node)
        {
           size += node->GetXMLSize();
        }
    }
    return size;
}

int WidgetTree::GetPerlSize() // returns the number of bytes needed to represent as xml
{
    int size = 0;
    int last_index = get_last();
    const char * trailer = ");";
    const char * heading = "\n@subject=(";

    for (int ii = 0; ii <= last_index; ii++)
    {
        WidgetTreeNode * node = (WidgetTreeNode*)get_index(ii);
        if (node)
        {
            if (ii>0 && ii <= last_index)
            {
                size += strlen(",\n");
            }
            size += node->GetPerlSize();
        }
    }
    return size + strlen(heading) + strlen(trailer) ;
}


WidgetTree::~WidgetTree()
{
    int last_index = get_last();

    for (int ii = 0; ii <= last_index; ii++)
    {
        dealloc_node(ii);
    }
}
void WidgetTree::Insert( WidgetTreeNode * node )
{
    if (node)
    {
        insert_index(0,(void*)node);
    }
}
void WidgetTree::Append( WidgetTreeNode * node )
{
    if (node)
    {
        append_tail((void*)node);
    }
}
void WidgetTree::GetXMLStr(char ** buffer)
{
    if (*buffer == NULL)
    {
        int buffer_size = GetXMLSize();
        *buffer = new char[buffer_size + 10];
        memset(*buffer, 0, buffer_size + 10);
    }

    int last_index = get_last();

    for (int ii = 0; ii <= last_index; ii++)
    {
        WidgetTreeNode * node = (WidgetTreeNode*)get_index(ii);
        if (node)
        {
           node->GetXMLStr(*buffer);
        }
    }
}
void WidgetTree::GetPerlStr(char ** buffer)
{
    int begin = 0;
    const char * trailer = ");";
    if (*buffer == NULL)
    {
        const char * heading = "\n@subject=(";
        int buffer_size = GetPerlSize() + strlen(heading) + strlen(trailer);
        *buffer = new char[buffer_size + 10];
        memset(*buffer, 0, buffer_size + 10);
        strcpy(*buffer, heading);
        begin = strlen(heading);

    }

    int last_index = get_last();
    for (int ii = 0; ii <= last_index; ii++)
    {
        WidgetTreeNode * node = (WidgetTreeNode*)get_index(ii);
        if (node)
        {
            if (ii >0 && ii <= last_index)
            {
                strcat(*buffer, ",\n"); // we're going down
            }
            node->GetPerlStr(*buffer);
        }
    }
    if (begin)
    {
        strcat(*buffer, trailer);
    }
}

void WidgetTree::GetAncestors ( Widget top, Widget wid )
{
  int ii = 0;

  if (wid)
  {
      char* the_type = XtClass(wid)->core_class.class_name;
      char* the_name = XtName(wid);

      XmString xstr = NULL;
      char * the_label = NULL;
      XtVaGetValues ( wid, XmNlabelString, &xstr, NULL );
      if (xstr) XmStringGetLtoR ( xstr, XmSTRING_DEFAULT_CHARSET, &the_label );
      if (xstr) XmStringFree ( xstr );

      char* the_title = NULL;

      WidgetTreeNode * node = alloc_node(the_name, the_type, the_title, the_label);
   //   fprintf(stderr, "%s %s %s %s\n",
  //            the_name?the_name:"not named",
  //            the_type?the_type:"not typed",
  //            the_title?the_title:"not titled",
  //            the_label?the_label:"not labeled");
      Insert(node);
      XtFree(the_label);

      // go no further than the top
      if (wid != top)
      {
      	GetAncestors( top, XtParent(wid) );
      }
   }
}

void WidgetTree::GetDecendents ( Widget wid )
{
  int ii = 0;

  if (wid)
  {
      char* the_type = XtClass(wid)->core_class.class_name;
      char* the_name = XtName(wid);

      XmString xstr = NULL;
      char * the_label = NULL;
      XtVaGetValues ( wid, XmNlabelString, &xstr, NULL );
      if (xstr) XmStringGetLtoR ( xstr, XmSTRING_DEFAULT_CHARSET, &the_label );
      if (xstr) XmStringFree ( xstr );

      char* the_title = NULL;

      WidgetTreeNode * node = alloc_node(the_name, the_type, the_title, the_label);
      Append(node);
      XtFree(the_label);

      if ( !XtIsWidget( wid ) ) return; // gadgets dont have children

      if ( wid->core.num_popups > 0 )
      {
          WidgetTree * subTree = node->GetChildren();

          for (ii = 0; ii < wid->core.num_popups ; ii++ )
          {
              if (wid->core.popup_list[ii])
              {
                  subTree->GetDecendents( wid->core.popup_list[ii] );
              }
          }
      }

      if ( XtIsComposite( wid ) )
      {
          CompositeWidget cw = (CompositeWidget) wid;
          if ( cw->composite.num_children > 0 )
          {
              WidgetTree * subTree = node->GetChildren();
              for (ii = 0; ii < cw->composite.num_children; ii++ )
              {
                  if (cw->composite.children[ii])
                  {
                      subTree->GetDecendents( cw->composite.children[ii] );
                  }
              }
          }
      }
   }
}


//===========================================================================
// guispy
//===========================================================================


// Does the locating of the wanted widget, can move into the
// swto source file...
void SwTestObject::do_guispy( )
{
  if (parent)
  {
    Cursor helpc = XCreateFontCursor ( XtDisplay(parent), XC_question_arrow );
    Widget helpw = XmTrackingLocate ( parent, helpc, False );
    if ( helpw )
    {
      char * widtree_perl = perlize_widget_tree ( parent, helpw );
      if (widtree_perl)
      {
          fprintf ( stdout, "\n%s\n", widtree_perl );
          delete [] widtree_perl;
      }
    }
    XFreeCursor ( XtDisplay(parent), helpc );
  }
}

// required for guispy-lite, when deployed can move to main.cxx
void SwTestObject::LtxGuiSpy ( Widget, XtPointer client_data, XtPointer )
{
  SwTestObject* swtest = (SwTestObject*)client_data;
  // fprintf ( stderr, "LtxGuiSpy activated\n" );
  if (swtest)
  {
      swtest->do_guispy(); // needed because all tools did not name mainWindow the same
  }
}

Widget SwTestObject::find_help(Widget w)
{
    Widget helpPulldown = NULL;
    if (w && XtIsWidget(w))
    {
        // Menu bars are implemented as RowColumns using the XmMENU_BAR type.
        // We simply check all the rowcolumn widgets and look for their menuHelpWidget.
        if (XmIsRowColumn(w))
        {
            Widget helpCasButton = NULL;
            XtVaGetValues(w, XmNmenuHelpWidget, &helpCasButton, NULL);

            // the menuHelpWidget is implemented as a cascade button.
            // so now we iterate through it's children (I expect only one in
            // reality) and locate the XmPulldownMenus.
            if (helpCasButton && XmIsCascadeButton(helpCasButton))
            {
                // return the submenu. Either it is found or it isn't. But
                // there isn't going to be children of the menubar w/ a menuHelpWidget
                // below here.
                XtVaGetValues(helpCasButton, XmNsubMenuId, &helpPulldown, NULL);
                return helpPulldown; // nothing more to look at under here
            }
        }

        // didn't find it in w, so look deep into w....
        if ( w->core.num_popups > 0 )
        {
           for (int ii = 0; ii < w->core.num_popups ; ii++ ){
               if (w->core.popup_list[ii]) {
                   helpPulldown = find_help( w->core.popup_list[ii] );
                   if (helpPulldown)
                   {
                       return helpPulldown;
                   }
               }
           }
        }
        if ( XtIsComposite( w ) )
        {
           CompositeWidget cw = (CompositeWidget) w;
           if ( cw->composite.num_children > 0 )
           {
               for (int ii = 0; ii < cw->composite.num_children; ii++ )
               {
                   if (cw->composite.children[ii])
                   {
                       helpPulldown = find_help( cw->composite.children[ii] );
                       if (helpPulldown)
                       {
                           return helpPulldown;
                       }
                   }
               }
           }
        }
    }
    return helpPulldown;
}

void SwTestObject::install_guispy()
{
    // locate the help menu
    Widget helpPulldown = find_help(parent);

    // create a new menu item in the help menu
    if (helpPulldown)
    {
        Cardinal ac = 0;
        Arg      args[10];

        XmString tmp0 = XmStringCreateSimple ( (char *)"GuiSpy Lite" );
        XmString tmp1 = XmStringCreateSimple ( (char *)"F9" );

        XtSetArg(args[ac], XmNlabelString, tmp0); ac++;
        XtSetArg(args[ac], XmNaccelerator, "<Key>F9"); ac++;
        XtSetArg(args[ac], XmNacceleratorText, tmp1); ac++;

        XtSetArg(args[ac], XmNrecomputeSize, False); ac++;
        Widget spyButton = XmCreatePushButton(helpPulldown,
                (String)"GuiSpyLite", args, ac);
        XtManageChild(spyButton);
        /*
         * Free any memory allocated for resources.
         */
        XmStringFree((XmString)tmp0);
        XmStringFree((XmString)tmp1);

        if (spyButton)
        {
            // attach the guispy accelerator
            XtAddCallback(spyButton, XmNactivateCallback,
                          SwTestObject::LtxGuiSpy, (XtPointer)this);
        }
    }
}

