////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1995 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//      ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******            //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// started 2-2-95 VG
// rev 1.02 = LTXtr09730 Import Specs... always adds the new Param to the Min column

#define EXT_REV  "1.02"

#define MIN_COL_WIDTH 11  
#define MAX_COLUMNS  10
#define PAD_WIDTH 3
#define PER_CENT %
#define UNKNOWN_REASON    -1
#define PARAMETER_REASON   1
#define COMMENT_REASON     2
#define SELECT_REASON      3
#define MEASURED_REASON    4
#define MINC_REASON        5 
#define MAXC_REASON        6
#define MIN_SUB_REASON     7
#define TYP_SUB_REASON     8
#define MAX_SUB_REASON     9
#define CAT_REASON        10
#define SUBCAT_REASON     11

#define NO_CAT_NUMBER -1

#include <Xm/Xm.h>

#include <strings.h>
#include <Xm/Form.h>
#include <Xm/Label.h>
#include <Xm/Text.h>
#include <Xm/FileSB.h>
#include <Xm/MessageB.h>
#include <Xm/SelectioB.h>
#include <Xm/ToggleB.h>
#include <globalWid.hxx>
#include <motif_common.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <evm_noname.hxx>
#include <tool_frames.hxx>
extern Gcm *gcm;
class column_stat
{
   public :
     int start_char;
     int end_char;
     int width;
     int reason;
};

column_stat decom[MAX_COLUMNS];
int column_widths [MAX_COLUMNS];  // for on the fly column sizing

int comment_flag = True;       // state setup for spec report dialog
int select_flag = True;
int measured_flag = True;
int minimum_flag = False;
int maximum_flag = False;
int one_per_page = True;
int display_expr  = False;
int tab_separator = False;
int rows_are_params = True;
char report_file[1024];
char *no_input_string;
char PerCent = '%';
FILE *fp = stderr; // 3-1-95 VG
EVO_Spec *xspec = NULL;  // 3-7-95 VG
EVO_Parameter *xparam = NULL; 
EVO_Parameter *xcat = NULL; 
int xcat_index = 0;
int xparam_index = 0;
Expr *cell_ptr = NULL;

extern evm_noname_privacy *mask_holder;
extern evm_noname_privacy *spec_holder;
extern spec_frame *spec_obj;  // defined in bgo.cxx

//    if ( ExprMode == ev_ShowValue)       EVM_set_option(displayMenu, 0 );
//    if ( ExprMode == ev_ShowExpr)        EVM_set_option(displayMenu, 1 );
//    if ( ExprMode == ev_ShowMultiValue)  EVM_set_option(displayMenu, 2 );
//    if ( ExprMode == ev_ShowMultiRange)  EVM_set_option(displayMenu, 3 );
    //spec_obj->set_display_mode( ( int)ExprMode );

void generate_import ( char* filename ); // 3-4-95 VG
void set_watch_cursor();
void reset_tool_cursor ();

int get_ui_button ( Widget which_button )  //  2-21-95, 9-18-95  VG
{
    return ( (int) XmToggleButtonGetState (which_button) );
}

int get_ui_radio ( Widget  which_arbiter ) // 9-18-95  VG
{
    return ( (int)EVM_get_radio(which_arbiter) );
}

void output_expr ( const char *control_string, Expr *expr_ptr, int expr_display )
{
    char out_str[20];
    SharedMemory::lock shmLock;
    if (tab_separator) 
      sprintf ( out_str, "%s", control_string); 
    else 
       sprintf ( out_str, "%c%s", PerCent, "s,");
    if ( expr_ptr )
    {
        if ( expr_ptr->DisplayCell( (ev_ExprDisplayMode)expr_display) )
            fprintf ( fp, out_str,  expr_ptr->DisplayCell( (ev_ExprDisplayMode)expr_display)  );
        else fprintf ( fp, out_str, no_input_string ); // output no expr present signal
    }
    else 
        fprintf ( fp, out_str, no_input_string ); // output no expr present signal
}

int expr_length (  Expr *expr_ptr, int expr_display )  // for on the fly column processing
{
    SharedMemory::lock shmLock;
    if ( expr_ptr )
    {
        if ( expr_ptr->DisplayCell( (ev_ExprDisplayMode)expr_display) )
            return ( strlen (  expr_ptr->DisplayCell( (ev_ExprDisplayMode)expr_display) )  );
        else return (MIN_COL_WIDTH);
    }
    else return (MIN_COL_WIDTH);
}

char *get_control_string ( int column )
{
    static char buffer_cx[20];
    if (tab_separator)
       sprintf ( buffer_cx, "%c-%ds", PerCent, column_widths[column] + PAD_WIDTH );
    else 
       sprintf ( buffer_cx, "%c%s", PerCent, "s,");
    return ( (char*)buffer_cx );
}

void generate_report()     
{ 
    SharedMemory::lock shmLock;
    Expr *expr = NULL;
    EVO_Spec *current_spec_ptr = (EVO_Spec*)spec_holder->get_object();
    EVO_Mask *current_mask_ptr = (EVO_Mask*)mask_holder->get_object();

    TR_DEBUG2 ( SPEC_TOOL, BIT_11, 0, "generate_report() 0x%X, 0x%X", 
         current_spec_ptr, current_mask_ptr );
    
    comment_flag = get_ui_button (commentNButton);   // state setup for spec report dialog
    select_flag = get_ui_button (selectNButton);
    measured_flag = get_ui_button (measuredNButton );
    minimum_flag = get_ui_button(mincNButton);
    maximum_flag = get_ui_button(maxcNButton);
    
    if ( get_ui_radio ( columnSepBox ) == 1 ) 
    {
       tab_separator = True; 
       no_input_string = new char[4];
       strcpy ( no_input_string, "---");
    }
    else
    {
       tab_separator = False; 
       no_input_string = new char[2];
       strcpy (no_input_string, " ");
    }
    
    if ( get_ui_radio ( rowsBox ) == 0 ) rows_are_params = True; 
    else rows_are_params = False; 
    
    //display_expr = spec_obj->getExprDisplay();
    
    char *filename = XmTextGetString ( fileNText );
    if ( filename )  // in a file or not ?
    {
        if ( filename[0] == '\0' )  fp = stderr;
        else
        {
            fp = fopen ( filename, "w" );
            if ( fp == NULL )
            {
                fp = stderr;
                fprintf ( stderr, "Cant open file `%s` for output, writing to xterm\n", EV_NS(filename ));
            }
            //           else fprintf ( stderr, "writing to  `%s` \n", filename );
        }
        free ( (char*) filename );
    }
    else fp = stderr;
    
    if ( current_spec_ptr )
    {
        set_watch_cursor();  // change_cursor_all ( XC_watch );
        // header info 
        fprintf ( fp, "\nTest Program : %s\n", EV_NS(EV_CURTP->GetProgName() ));
        fprintf ( fp, "Location     : %s\n", EV_NS(EV_CURTP->GetDir() ));
        time_t the_time = time(NULL);
        tm t;
        struct tm *clock= localtime_r (&the_time, &t);
        char acb[32];
        char *atm = asctime_r( clock, acb );
        fprintf ( fp, "Date : %s", EV_NS(atm ));   
        fprintf ( fp, "Specification : %s       ", EV_NS(current_spec_ptr->GetName()));   
        if (current_mask_ptr) fprintf ( fp, "Mask : %s\n", EV_NS(current_mask_ptr->GetName())); 
        else  fprintf ( fp, "\n" );  
        // decode setup state, determine output format   
        int pa = 0, nparam = current_spec_ptr->NumberOfParameters();
        int ca = 0, ncat = current_spec_ptr->NumberOfCategories();	
        int col_count = 0, cat_count = 0, ilen = 0; 
        
        for ( col_count = 0; col_count<MAX_COLUMNS;  col_count++ )  // init col widths
            column_widths[col_count] = MIN_COL_WIDTH; 
        
        if ( rows_are_params )
        {
            // compute column widths for param, comment, select, measured ( if enabled )
            // because these are constant for all pages..
            col_count = 0;  
            for ( pa = 0; pa<nparam; pa++ ) // find largest parameter name width
                if ( xparam = current_spec_ptr->GetParameter(pa) ) 
                    if ( xparam->GetName() )
                    {
                        ilen = strlen ( xparam->GetName()  );
                        if ( ilen > column_widths[col_count] )
                            column_widths[col_count] = ilen;
                    }   
            
            if ( comment_flag )
            {
                col_count++;  
                for ( pa = 0; pa<nparam; pa++ ) // find largest parameter comment width
                    if ( xparam = current_spec_ptr->GetParameter(pa) ) 
                        if ( xparam->GetComment() ) 
                        {
                            ilen = strlen ( xparam->GetComment() );
                            if ( ilen > column_widths[col_count] )
                                column_widths[col_count] = ilen;
                        }   
            }
            if ( select_flag )
            {
                col_count++;  
                for ( pa = 0; pa<nparam; pa++ ) // find largest parameter expr string width
                {
                    if ( xparam = current_spec_ptr->GetParameter(pa) ) 
                        if ( expr = xparam->GetExpr(EVO_Parameter::SELECTED) )
                        {
                            ilen = expr_length ( expr, (int)ev_ShowValue );
                            if ( ilen > column_widths[col_count] )
                                column_widths[col_count] = ilen;
                        }
                }   
            }
            if ( measured_flag )
            {
                col_count++;  
                for ( pa = 0; pa<nparam; pa++ ) // find largest parameter name width
                {
                    if ( xparam = current_spec_ptr->GetParameter(pa) ) 
                        if ( expr = xparam->GetExpr(EVO_Parameter::MEASURED) )
                        {
                            ilen = expr_length (  expr, (int)ev_ShowValue );
                            if ( ilen > column_widths[col_count] )
                                column_widths[col_count] = ilen;
                        }
                }   
            }
            if ( minimum_flag )
            {
                col_count++;  
                for ( pa = 0; pa<nparam; pa++ ) // find largest parameter name width
                {
                    if ( xparam = current_spec_ptr->GetParameter(pa) ) 
                        if ( expr = xparam->GetExpr(EVO_Parameter::MIN_CONSTRAINT) )
                        {
                            ilen = expr_length (  expr, (int)ev_ShowValue );
                            if ( ilen > column_widths[col_count] )
                                column_widths[col_count] = ilen;
                        }
                }   
            }
            if ( maximum_flag )
            {
                col_count++;  
                for ( pa = 0; pa<nparam; pa++ ) // find largest parameter name width
                {
                    if ( xparam = current_spec_ptr->GetParameter(pa) ) 
                        if (expr = xparam->GetExpr(EVO_Parameter::MAX_CONSTRAINT) )
                        {
                            ilen = expr_length (  expr, (int)ev_ShowValue );
                            if ( ilen > column_widths[col_count] )
                                column_widths[col_count] = ilen;
                        }
                }   
            }
            
            col_count++;
            cat_count = col_count;
            
            if ( one_per_page ) // one category per "page"
            {
                for ( ca=0; ca<ncat; ca++ )  // spill the cats
                { 
                    //         if ( current_spec_ptr->CatExists(ca) ) // is it there ?
                    {
                        // compute column widths for cat min, typ, max values
                        // needed for finally building the header and outputs
                        for ( pa = 0; pa<nparam; pa++ ) // find largest parameter name width
                        {
                            if ( xparam = current_spec_ptr->GetParameter(pa) )
                            {
                                ilen = expr_length ( xparam->GetExpr( current_spec_ptr->GetMinIndex(ca)+0 ), display_expr  );
                                if ( ilen > column_widths[cat_count] )
                                    column_widths[cat_count] = ilen;
                                ilen = expr_length ( xparam->GetExpr( current_spec_ptr->GetMinIndex(ca)+1 ) , display_expr );
                                if ( ilen > column_widths[cat_count+1] )
                                    column_widths[cat_count+1] = ilen;
                                ilen = expr_length ( xparam->GetExpr( current_spec_ptr->GetMinIndex(ca)+2 ) , display_expr );
                                if ( ilen > column_widths[cat_count+2] )
                                    column_widths[cat_count+2] = ilen;
                            }
                        }
                        
                        
                        {  // BUILD HEADER
                            if ( current_spec_ptr->GetCategoryName(ca) )
                                fprintf ( fp, "Category : %s\n", EV_NS(current_spec_ptr->GetCategoryName(ca) ));
                            else fprintf ( fp, "Category : <category%03d>\n", ca );
                            
                            col_count = 0;
                            fprintf ( fp, get_control_string ( col_count ), "Parameter" ); col_count++;
                            if ( comment_flag ) { fprintf ( fp, get_control_string ( col_count ), "Comment" ); col_count++; }
                            if ( select_flag ) { fprintf ( fp, get_control_string ( col_count ), "Select" ); col_count++; }
                            if ( measured_flag ) { fprintf ( fp, get_control_string ( col_count ), "Measured" ); col_count++; }
                            if ( minimum_flag  ) { fprintf ( fp, get_control_string ( col_count ), "-Limit" ); col_count++; }
                            if ( maximum_flag  ) { fprintf ( fp, get_control_string ( col_count ), "+Limit" ); col_count++; }
                            fprintf ( fp, get_control_string ( col_count ), "Min" ); col_count++;
                            fprintf ( fp, get_control_string ( col_count ), "Typ" ); col_count++;
                            fprintf ( fp, get_control_string ( col_count ), "Max" ); col_count++;
                            fprintf ( fp, "\n" );
                            
                            col_count = 0;
                            fprintf ( fp, get_control_string ( col_count ), "-------------" ); col_count++;
                            if ( comment_flag ) { fprintf ( fp, get_control_string ( col_count ), "-------------" ); col_count++; }
                            if ( select_flag ) { fprintf ( fp, get_control_string ( col_count ),  "----------"); col_count++; }
                            if ( measured_flag ) { fprintf ( fp, get_control_string ( col_count ),  "----------" ); col_count++; }
                            if ( minimum_flag  ) { fprintf ( fp, get_control_string ( col_count ), "-------" ); col_count++; }
                            if ( maximum_flag  ) { fprintf ( fp, get_control_string ( col_count ), "-------" ); col_count++; }
                            fprintf ( fp, get_control_string ( col_count ),  "----------" ); col_count++;
                            fprintf ( fp, get_control_string ( col_count ),  "----------" ); col_count++;
                            fprintf ( fp, get_control_string ( col_count ),  "----------" ); col_count++;
                            fprintf ( fp, "\n" );
                        }
                        
                        for ( pa = 0; pa<nparam; pa++ ) // do d params !
                        {
                            if ( xparam = current_spec_ptr->GetParameter(pa) )   // its there
                            {
                                col_count = 0;
                                
                                if ( xparam->GetName() )
                                    fprintf ( fp, get_control_string ( col_count ), xparam->GetName() );
                                else  fprintf ( fp, get_control_string ( col_count ), "" );
                                col_count++;
                                if ( comment_flag )
                                {
                                    if ( xparam->GetComment() ) 
                                        fprintf ( fp, get_control_string ( col_count ),  xparam->GetComment() );
                                    else fprintf ( fp, get_control_string ( col_count ), no_input_string );
                                    col_count++;  
                                }
                                if ( select_flag )
                                {
                                    expr = xparam->GetExpr(EVO_Parameter::SELECTED );  
                                    output_expr ( get_control_string ( col_count ), expr, (int)ev_ShowValue  );
                                    col_count++;  
                                }
                                if ( measured_flag  )
                                {
                                    expr = xparam->GetExpr(EVO_Parameter::MEASURED);  
                                    output_expr ( get_control_string ( col_count ), expr, (int) ev_ShowValue  );
                                    col_count++;  
                                }
                                if ( minimum_flag  )
                                {
                                    expr = xparam->GetExpr(EVO_Parameter::MIN_CONSTRAINT);  
                                    output_expr ( get_control_string ( col_count ), expr, display_expr  );
                                    col_count++;  
                                }
                                if ( maximum_flag )
                                {
                                    expr = xparam->GetExpr(EVO_Parameter::MAX_CONSTRAINT);  
                                    output_expr ( get_control_string ( col_count ), expr, display_expr  );
                                    col_count++;  
                                }
                                // do all 3 subcats 
                                expr = xparam->GetExpr( current_spec_ptr->GetMinIndex(ca)+0 );  
                                output_expr ( get_control_string ( col_count ), expr, display_expr ); col_count++;  
                                expr = xparam->GetExpr( current_spec_ptr->GetMinIndex(ca)+1 );  
                                output_expr ( get_control_string ( col_count ), expr, display_expr ); col_count++;  
                                expr = xparam->GetExpr( current_spec_ptr->GetMinIndex(ca)+2 );  
                                output_expr ( get_control_string ( col_count ), expr, display_expr ); col_count++;  
                                fprintf ( fp, "\n" );  // end of line...
                            } // end exist pa
                        } // end for pa
                        fprintf ( fp, "\n" );  // end of line...
                    } // end if ca
                } // end for ca
            }  // end one per page 
            else  //----------------- every thing at one time
            {
                // write the header too , dude !!!
                for ( pa = 0; pa<nparam; pa++ ) // do d params !
                {
                    if ( xparam = current_spec_ptr->GetParameter(pa) )   // its there
                    {
                        if ( xparam->GetName() )  fprintf ( fp, "%-20s ", EV_NS(xparam->GetName() ));
                        else   fprintf ( fp, "%-20s ", EV_NS("" ));
                        if ( comment_flag ) fprintf ( fp, "%-30s ", EV_NS(xparam->GetComment() ));
                        if ( select_flag )
                        {
                            expr =  xparam->GetExpr(EVO_Parameter::SELECTED ); // EVS_SEL );  
                            if ( expr ) fprintf ( fp, "%-15s ", EV_NS(expr->GetValue(NATURAL_FORMAT) ));
                            else fprintf ( fp, "%-15s ", EV_NS("" ));
                        }
                        if ( measured_flag )
                        {
                            expr = xparam->GetExpr(EVO_Parameter::MEASURED); // EVS_MEAS );  
                            if ( expr ) fprintf ( fp, "%-15s ", EV_NS(expr->GetValue(NATURAL_FORMAT) ));
                            else fprintf ( fp, "%-15s ", EV_NS("" ));
                        }
                        if ( minimum_flag )
                        {
                            expr = xparam->GetExpr(EVO_Parameter::MIN_CONSTRAINT ); 
                            if ( expr ) fprintf ( fp, "%-15s ", EV_NS(expr->GetValue(NATURAL_FORMAT) ));
                            else fprintf ( fp, "%-15s ", EV_NS("" ));
                        }
                        if ( maximum_flag )
                        {
                            expr = xparam->GetExpr(EVO_Parameter::MAX_CONSTRAINT );  
                            if ( expr ) fprintf ( fp, "%-15s ", EV_NS(expr->GetValue(NATURAL_FORMAT) ));
                            else fprintf ( fp, "%-15s ", EV_NS("" ));
                        }
                        for ( ca=0; ca<ncat; ca++ )  // spill the cats
                        { 
                            //      if ( current_spec_ptr->CatExists(ca) ) // is it there ? // do all 3 subcats 
                            {
                                expr = xparam->GetExpr( current_spec_ptr->GetMinIndex(ca)+0 );  
                                output_expr ( "%-10s ", expr, display_expr ); 
                                expr = xparam->GetExpr( current_spec_ptr->GetMinIndex(ca)+1 );  
                                output_expr ( "%-10s ", expr, display_expr );   
                                expr = xparam->GetExpr( current_spec_ptr->GetMinIndex(ca)+2 );  
                                output_expr ( "%-10s ", expr, display_expr );  
                            }
                        }
                        fprintf ( fp, "\n" );  // end of line...
                    }
                }
            }
        }
        else // cats are rows * 3
        {
            if ( one_per_page ) // one param per "page"
            {
                fprintf ( fp, "\n" );  
                for ( pa = 0; pa<nparam; pa++ ) // do d params !
                {
                    if ( xparam = current_spec_ptr->GetParameter(pa) )   // its there
                    {
                        if (xparam->GetName() ) fprintf ( fp, "Parameter : %s", EV_NS(xparam->GetName() ));
                        else fprintf ( fp, "Parameter :  " );
                        fprintf(fp, ",");
                        if ( select_flag )
                        {   
                            fprintf ( fp, "  Select : " );
                            expr =  xparam->GetExpr(EVO_Parameter::SELECTED ); 
                            output_expr ( "%s", expr, ev_ShowValue );
                        }
                        if ( measured_flag )
                        {
                            fprintf ( fp, "  Measured : " );
                            expr =  xparam->GetExpr(EVO_Parameter::MEASURED);  
                            output_expr ( "%s", expr, ev_ShowValue );
                        }
                        if ( minimum_flag )
                        {
                            fprintf ( fp, " -Limit : " );
                            expr = xparam->GetExpr(EVO_Parameter::MIN_CONSTRAINT );  
                            output_expr ( "%s", expr, display_expr );
                        }
                        if ( maximum_flag )
                        {
                            fprintf ( fp, " -Limit : " );
                            expr = xparam->GetExpr(EVO_Parameter::MAX_CONSTRAINT );  
                            output_expr ( "%s", expr, display_expr );
                        }
                        if ( comment_flag )
                        {
                            if ( xparam->GetComment() ) 
                                fprintf ( fp, "  Comment : %s", EV_NS(xparam->GetComment()  ));
                        }
                        fprintf ( fp, ",\n" );
                    }
                    // write header
                    if(tab_separator) 
                      fprintf ( fp, "%-20s%-20s%s\n", EV_NS("Category"), EV_NS("SubCategory"), EV_NS("Parameter" ));
                    else
                      fprintf ( fp, "%s\n", "Category,SubCategory,Parameter,");

                    if(tab_separator) 
                       fprintf ( fp, "%-20s%-20s%s\n", EV_NS("----------"), EV_NS("-----------"), EV_NS("-----------------------" ));
                    else 
                      fprintf ( fp, "%s\n"," ----------,-----------,------------------,-----" );
                    for ( ca=0; ca<ncat; ca++ )  // spill the cats
                    { 
                        //               if ( current_spec_ptr->CatExists(ca) ) // is it there ?
                        {
                            if ( current_spec_ptr->GetCategoryName(ca) )
                               if(tab_separator)
                               {
                                  fprintf ( fp, "%-20s", EV_NS(current_spec_ptr->GetCategoryName(ca) ));
                                  fprintf ( fp, "%-20s", EV_NS("Min" ));  // do all 3 subcats
                               }
                               else 
                               {
                                  fprintf ( fp, "%s%s", EV_NS(current_spec_ptr->GetCategoryName(ca)),"," );
                                  fprintf ( fp, "%s", "Min," );  // do all 3 subcats
                               }
                            else fprintf ( fp, "<category%03d>      ", ca );
                            expr =  xparam->GetExpr( current_spec_ptr->GetMinIndex(ca)+0 );
                            output_expr ( "%s", expr, display_expr ); 
                            fprintf(fp,"%s","\n");
                            if (tab_separator)
                               fprintf ( fp, "%-20s%-20s", EV_NS(" "), EV_NS("Typ" ));
                            else 
                               fprintf ( fp, "%s", ",Typ," );

                            expr = xparam->GetExpr( current_spec_ptr->GetMinIndex(ca)+1 );
                            output_expr ( "%s", expr, display_expr ); 
                            fprintf(fp,"\n");
                            if(tab_separator)
                               fprintf ( fp, "%-20s%-20s", EV_NS(" "), EV_NS("Max" ));
                            else 
                               fprintf ( fp, "%s", ",Max," );

                            expr = xparam->GetExpr( current_spec_ptr->GetMinIndex(ca)+2 );
                            output_expr ( "%s", expr, display_expr ); 
                            fprintf(fp,"\n");

                        }
                    }
                    fprintf ( fp, "\n" );
                }
            }
            else  // every thing at one time
            {
                fprintf ( fp, "All parameters for Categories not implemented.\n" );   
            }
        }
    }
    else
    {
        fprintf ( fp, "No Specification Loaded.\n" );   
    }
    if ( fp != stderr ) fclose ( fp );
    reset_tool_cursor ();
    if ( no_input_string )
    {
	delete no_input_string;
	no_input_string = NULL;
    }
}

int determine_orientation ( FILE *filep ) // 3-4-95 VG
{
    TR_DEBUG0 ( SPEC_TOOL, BIT_11, 0, "determine_orientation()");
    char line_buffer[1024], capture [132], junk[1024];
    while ( fgets ( line_buffer, 1024, filep ) )
    {
        sscanf ( line_buffer, "%s %s", capture, junk );
        if ( strcasecmp ( capture, "Test" ) == 0 ) ;                // ignore
        else if ( strcasecmp ( capture, "Location" ) == 0 ) ;       // ignore
        else if ( strcasecmp ( capture, "Date" ) == 0 ) ;           // ignore
        else if ( strcasecmp ( capture, "Specification" ) == 0 ) ;  // ignore
        else if ( strcasecmp ( capture, "Parameter" ) == 0 ) {  rewind( filep ); return (False); }
        else if ( strcasecmp ( capture, "Category" ) == 0 ) {  rewind( filep ); return (True); } 
    }
    return ( True ); // bomb out later...
}

char *get_column_text ( char *string, int start_pos, int end_pos )
{
    //TR_DEBUG3 ( SPEC_TOOL, BIT_11, 0, "get_column_text( %s, %d, %d)", string, start_pos, end_pos );
    int i = 0, count=0;
    static char xbuf[1024];
    for ( i=0; i< 1024; i++) xbuf[i] = '\0';  // clear it
    
    if ( string == NULL ) return (xbuf); // weve been bad...
    
    if ( strlen(string) < end_pos )  ////  return (xbuf); // theyve been bad...   // NO THEY HAVENT!
        end_pos = strlen(string)+1;    //// this will be a COMMON situation, genius. 

    for ( i=start_pos; i<end_pos; i++) // fill it
    {
        xbuf[count] = string[i];
        if ( string[i] == '\0' ) break; // end early
        if ( string[i] == '\n' ) break; // end early
        count++;
    }
    
    for ( i=count; i>=0; i-- ) // prune end spaces, tabs...
    {
        if ( xbuf[i] == ' ' || xbuf[i] == '\t' || xbuf[i] == '\0' || xbuf[i] == '\n' ) xbuf[i] = '\0'; 
        else break;  
    }
    
    TR_DEBUG4( SPEC_TOOL, BIT_11, 0, "get_column_text (%d, %d) got `%s` length = %d", start_pos, end_pos, xbuf, strlen (xbuf ) );
    return ((char*)xbuf);
}

void extract_header_stats ( char *header ) // 3-4-95 VG
{
    TR_DEBUG1 ( SPEC_TOOL, BIT_11, 0, "extract_header_stats( %s )", header );
    char token[1024];
    int col = 0, lastchar = False;
    int ti=0, i = 0, len = strlen ( header );
    for ( i=0; i<MAX_COLUMNS; i++ ) // clear these out
    {
        decom[i].start_char = -1;
        decom[i].end_char = -1;
        decom[i].width = -1;
        decom[i].reason = UNKNOWN_REASON;
    }
    for ( i=0; i<len; i++ )
    {
        if ( header[i] == '\t' || header[i] == '\n' || header[i] == ' ' || header[i] == '\0' ) // hit a white space, terminate a col def ?
        {
            if ( lastchar ) // gets past multiple spearators
            {
                if ( strcasecmp ( token, "Parameter" ) == 0 ) decom[col].reason = PARAMETER_REASON;
                else if ( strcasecmp ( token, "Comment" ) == 0 ) decom[col].reason = COMMENT_REASON;
                else if ( strcasecmp ( token, "Select" ) == 0 ) decom[col].reason = SELECT_REASON;
                else if ( strcasecmp ( token, "Measured" ) == 0 ) decom[col].reason = MEASURED_REASON;
                else if ( strcasecmp ( token, "-Limit" ) == 0 ) decom[col].reason = MINC_REASON;
                else if ( strcasecmp ( token, "+Limit" ) == 0 ) decom[col].reason = MAXC_REASON;
                else if ( strcasecmp ( token, "Min" ) == 0 ) decom[col].reason = MIN_SUB_REASON;
                else if ( strcasecmp ( token, "Typ" ) == 0 ) decom[col].reason = TYP_SUB_REASON;
                else if ( strcasecmp ( token, "Max" ) == 0 ) decom[col].reason = MAX_SUB_REASON;
                decom[col].width = i - decom[col].start_char;
             //   TR_DEBUG3 ( SPEC_TOOL, BIT_11, 0, "Header token %d = %s starting at %d", col, token, decom[col].start_char );
                col++;
                for ( ti=0; ti<132; ti++ ) token[ti] = '\0'; 
                ti = 0;
                lastchar = False;
            }
        }
        else  // collect the char
        {
            if ( ti == 0 ) decom[col].start_char = i;
            token[ti] = header[i];
            ti++;
            lastchar = True;
        }
    }
    for ( i=0; i<col-1; i++ )  // fill in the blanks 3-6-95 VG
        decom[i].end_char = decom[i+1].start_char;
    decom[i].end_char = 1023; // len; 3-7-95 VG
     
#ifdef YO_MAMMA
    for ( i=0; i<MAX_COLUMNS; i++ ) 
    {
      TR_DEBUG5( SPEC_TOOL, BIT_11, 0, "Part %d reason %d, start %d -> %d = %d chars", 
         i,  decom[i].reason,  decom[i].start_char, decom[i].end_char, decom[i].width   );
      
    }

    
    fprintf ( stderr, "%s", EV_NS(header )); 
    char tmplate[1024];
    for ( i=0; i<MAX_COLUMNS; i++ ) 
    {
        for ( ti=0; ti<len+1; ti++ ) tmplate[ti] = '.';  
        for ( ti=len+1; ti<1024; ti++ ) tmplate[ti] = '\0';  
        switch ( decom[i].reason )
        {
          case  PARAMETER_REASON  : for ( ti=decom[i].start_char; ti<decom[i].end_char; ti++ ) tmplate[ti] = 'P'; break; 
          case  COMMENT_REASON    : for ( ti=decom[i].start_char; ti<decom[i].end_char; ti++ ) tmplate[ti] = 'Q';  break; 
          case  SELECT_REASON     : for ( ti=decom[i].start_char; ti<decom[i].end_char; ti++ ) tmplate[ti] = '?';  break; 
          case  MEASURED_REASON   : for ( ti=decom[i].start_char; ti<decom[i].end_char; ti++ ) tmplate[ti] = 'M';  break; 
          case  MIN_SUB_REASON    : for ( ti=decom[i].start_char; ti<decom[i].end_char; ti++ ) tmplate[ti] = '<';  break; 
          case  TYP_SUB_REASON    : for ( ti=decom[i].start_char; ti<decom[i].end_char; ti++ ) tmplate[ti] = 'T';  break; 
          case  MAX_SUB_REASON    : for ( ti=decom[i].start_char; ti<decom[i].end_char; ti++ ) tmplate[ti] = '>';   break; 
          case  CAT_REASON        : for ( ti=decom[i].start_char; ti<decom[i].end_char; ti++ ) tmplate[ti] = 'C';  break; 
          case  SUBCAT_REASON     : for ( ti=decom[i].start_char; ti<decom[i].end_char; ti++ ) tmplate[ti] = 'S';  break; 
          case  MINC_REASON       : for ( ti=decom[i].start_char; ti<decom[i].end_char; ti++ ) tmplate[ti] = '(';  break; 
          case  MAXC_REASON       : for ( ti=decom[i].start_char; ti<decom[i].end_char; ti++ ) tmplate[ti] = ')';  break; 
          case  UNKNOWN_REASON :  
          default : break;
        }
        fprintf ( stderr, "%s\n", EV_NS(tmplate )); 
    }

#endif
    
}

//// this sequence defines the "start" of a parameter block
//Category : High_4Mhz
//Parameter      Comment                  Select        Measured      Min           Typ           Max
//-------------  -------------            ----------    ----------    ----------    ----------    ----------
//Per            Period                   1uS           ...           ...           250nS         ...
// 

void decompose_params( FILE *filep ) // 3-4-95 VG
{
    TR_DEBUG1 ( SPEC_TOOL, BIT_11, 0, "decompose_params ( 0x%X )  (dcp)", filep  );
    SharedMemory::lock shmLock;
    int cols = 0, lc = 0;
    char *pline = NULL, line_buffer[1024], capture [1024], obj_name[132];
    rewind (filep);
    while ( fgets ( line_buffer, 1024, filep ) )
    {
        sscanf ( line_buffer, "%s", capture );
        /////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        //                                            Extract Spec object context                                      //
        /////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        if ( strcasecmp ( capture, "Specification" ) == 0 ) // get spec name 
        {
            sscanf ( line_buffer, "%s : %s", capture, obj_name ); // extract the spec, or create it
            BaseSymbol *obj_ukn = NULL;
            xspec = (EVO_Spec *) TR_FindSymbol ( obj_name, EV_SPEC );
            if ( xspec == NULL ) // didnt get it, for 2 reasons, check both
            {
              EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
              EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
              XFlush(gcm->get_display());            // now flush that message out quickly

                //             if ( !TR_SymbolExists ( obj_name )  ) // name doesnt exist create it
                    xspec = new(BASE_SHMINFO) EVO_Spec ( obj_name ); 
                    //             else // already exists, its not a spec !
                    //             {
                    //                 obj_ukn = TR_FindSymbol ( obj_name );
                    //                 fprintf( stderr, "***ERROR*** line %d, the name `%s` is already in use,\nand it is not a spec object, it is a %s.\n",
                    //                          lc, obj_name, ev_GetTypeStr(obj_ukn->GetType() )  );
                    //                return;  // cant continue
                    //         }
                    EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
                    EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                                // Note that we're sort of hacking this but, we want the flow tool
                                                                // to reread the subflow when this message is recieved
                    XFlush(gcm->get_display());            // now flush that message out quickly

            }
            TR_DEBUG2 ( SPEC_TOOL, BIT_11, 0, "(dcp) line %d found category %s", lc, obj_name );  // do something with it ...
            lc ++;
        }
        /////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        //                                            Extract category context                                         //
        /////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        else if ( strcasecmp ( capture, "Category" ) == 0 )  // start of a block
        {
            if ( xspec == NULL )
            {  
                fprintf( stderr, "***ERROR*** line %d, spec object not established, while trying to process a category\n",
                         lc );
                return;  // cant continue
            }
            //////////////////////////////////////////////////////////////////////////////////////////////////////////
            //                                            Extract category name                                     //
            //////////////////////////////////////////////////////////////////////////////////////////////////////////
            sscanf ( line_buffer, "%s : %s", capture, obj_name ); // extract the category name  
            xcat_index = xspec->LookupCategory( obj_name );
            TR_DEBUG3( SPEC_TOOL, BIT_11, 0, "(dcp) line %d found category %s, it is cat %d", 
               lc, obj_name, xcat_index );  // do something with it ...
            if ( xcat_index == NO_CAT_NUMBER ) // doesnt exist, create it
            {
                xcat_index = xspec->NumberOfCategories();
                xspec->InsertCategory( xcat_index );
                xspec->RenameCategory(xcat_index, obj_name ); 	
                TR_DEBUG2( SPEC_TOOL, BIT_11, 0, "(dcp) installing %s, as category %d", 
                    obj_name, xcat_index );  // do something with it ...
            }  // else cat index is alive ...
            lc ++;
            //////////////////////////////////////////////////////////////////////////////////////////////////////////
            //                                            Decompose Header info                                     //
            //////////////////////////////////////////////////////////////////////////////////////////////////////////
            if ( fgets ( line_buffer, 1024, filep ) != NULL )  // next line will be Param/C?/S?/M?/Min/Typ/Max - do col extract
            {
                TR_DEBUG1 ( SPEC_TOOL, BIT_11, 0,"(dcp) run extract_header_stats() on %s", line_buffer ); 
                extract_header_stats ( line_buffer ); // 3-4-95 VG
                lc ++; 
            }
            //////////////////////////////////////////////////////////////////////////////////////////////////////////
            //                                             Dump separator line                                      //
            //////////////////////////////////////////////////////////////////////////////////////////////////////////
            if ( fgets ( line_buffer, 1024, filep )!= NULL ) // next line will be separator - ignore,
            {
                TR_DEBUG2 ( SPEC_TOOL, BIT_11, 0, "(dcp) dump line %d of separators... %s", lc, line_buffer ); 
                lc ++; 
            }
            //////////////////////////////////////////////////////////////////////////////////////////////////////////
            //                                          Extract Parameter list                                      //
            //////////////////////////////////////////////////////////////////////////////////////////////////////////
            if ( xcat_index == NO_CAT_NUMBER ) // doesnt exist, create it
            {  
                fprintf( stderr, "***ERROR*** line %d, category not established, while trying to process parameters, aborting.\n",
                         lc );
                return;
            }
            while ( fgets ( line_buffer, 1024, filep ) )  // next lines will be Param defs
            {
                if ( line_buffer[0] == '\n' ) break;   // until a blank line ..., then drop back into seek mode.
                for ( cols = 0; cols<MAX_COLUMNS; cols++ )
                {
                    if ( decom[cols].reason == UNKNOWN_REASON ) break;
                    pline = get_column_text ( line_buffer, decom[cols].start_char, decom[cols].end_char );
                    switch ( decom[cols].reason )
                    {
                      case PARAMETER_REASON :
                        {
                            xparam = (EVO_Parameter *) TR_FindSymbol ( pline, EV_PARAM );
                            if ( xparam ) // param exists, just get its index...
                            {
                                xparam_index = xspec->FindParameterIndex(xparam);
                                if ( xparam_index < 0 ) // doesnt exist, create it
                                {
                                    fprintf ( stderr, "found UNEXPECTED negative index for `%s` on line %d, aborting.\n", EV_NS(pline), lc );
                                    fprintf ( stderr, "   A possible cause is the parameter exists in another spec.\n" );
                                    return;
                                }
                            }
                            else // param doesnt exist, create it
                            {
                                xparam_index = xspec->NumberOfParameters();
                                xspec->InsertParameter(xparam_index);
                                xparam = xspec->AllocParameter(xparam_index);
                                if ( xparam )
                                    xparam->Rename ( pline );
                            }
                            TR_DEBUG4( SPEC_TOOL, BIT_11, 0, "(dcp) found param `%s` on line %d, index %d pointer = 0x%X",
                                      pline, lc, xparam_index, xparam );
                        }
                        break; 
                      case COMMENT_REASON :
                        {
                            if ( xparam = xspec->GetParameter(xparam_index) )   // its there
                            {
                                if ( pline[0] != '\0' )
                                {
                                    if ( strcmp ( pline, no_input_string ) != 0 ) // check for nothing placeholder
                                        xparam->PutComment( pline ); 
                                    TR_DEBUG3 ( SPEC_TOOL, BIT_11, 0, "(dcp) found comment `%s` on line %d, param = 0x%X", pline, lc, xparam );
                                }
                            }
                        }
                        break; 
                      case  SELECT_REASON : 
                        TR_DEBUG2 ( SPEC_TOOL, BIT_11, 0,  "(dcp) found select `%s` on line %d", pline, lc );
                        break; 
                      case  MEASURED_REASON : 
                        TR_DEBUG2 ( SPEC_TOOL, BIT_11, 0,  "(dcp) found measured `%s` on line %d", pline, lc );
                        break; 
                      case  MIN_SUB_REASON :
                        { 
                            if ( xparam = xspec->GetParameter(xparam_index) )   // its there
                            {
                                if ( pline[0] != '\0' )
                                {
                                    if ( strcmp ( pline, no_input_string ) != 0 ) // check for nothing placeholder
                                    {
                                        cell_ptr = xparam->GetExpr( xspec->GetMinIndex(xcat_index)+0  );
                                        if ( cell_ptr == NULL ) 
                                            cell_ptr = xparam->AllocExpr( xspec->GetMinIndex(xcat_index)+0  ); 
                                        cell_ptr->Change ( pline );   
                                    }
                                    TR_DEBUG4 ( SPEC_TOOL, BIT_11, 0,"->(dcp) found Min `%s` on line %d, param = 0x%X, index = %d", pline, lc, xparam, xspec->GetMinIndex(xcat_index)+0 );
                                }
                            }
                        }
                        break; 
                      case TYP_SUB_REASON : 
                        { 
                            if ( xparam = xspec->GetParameter(xparam_index) )   // its there
                            {
                                if ( pline[0] != '\0' )
                                {
                                    if ( strcmp ( pline, no_input_string ) != 0 ) // check for nothing placeholder
                                    {
                                        cell_ptr = xparam->GetExpr( xspec->GetMinIndex(xcat_index)+1 );  /* +1 = r5.7.LTXtr09730 */
                                        if ( cell_ptr == NULL ) 
                                            cell_ptr = xparam->AllocExpr( xspec->GetMinIndex(xcat_index)+1 ); 
                                        cell_ptr->Change ( pline );   
                                    }
                                    TR_DEBUG4 ( SPEC_TOOL, BIT_11, 0,"(dcp) found Typ `%s` on line %d, param = 0x%X, index = %d", pline, lc, xparam, xspec->GetMinIndex(xcat_index)+1 );
                                }
                            }
                        }
                        break; 
                      case MAX_SUB_REASON : 
                        { 
                            if ( xparam = xspec->GetParameter(xparam_index) )   // its there
                            {
                                if ( pline[0] != '\0' )
                                {
                                    if ( strcmp ( pline, no_input_string ) != 0 ) // check for nothing placeholder
                                    {
                                        cell_ptr = xparam->GetExpr( xspec->GetMinIndex(xcat_index)+2 ); /* +2 = r5.7.LTXtr09730 */
                                        if ( cell_ptr == NULL ) 
                                            cell_ptr = xparam->AllocExpr( xspec->GetMinIndex(xcat_index)+2 ); 
                                        cell_ptr->Change ( pline );   
                                    }
                                }
                                TR_DEBUG4 ( SPEC_TOOL, BIT_11, 0, "(dcp) found Max `%s` on line %d, param = 0x%X, index = %d", pline, lc, xparam, xspec->GetMinIndex(xcat_index)+2 ); 
                            }
                        }
                        break; 
                      case  CAT_REASON : 
                        fprintf ( stderr, "found UNEXPECTED cat `%s` on line %d\n", EV_NS(pline), lc );
                        break; 
                      case  SUBCAT_REASON : 
                        fprintf ( stderr, "found UNEXPECTED subcat `%s` on line %d\n", EV_NS(pline), lc );
                        break; 
                      case  MINC_REASON : 
                        // fprintf ( stderr, "found UNEXPECTED min constraint `%s` on line %d\n", pline, lc ); 
                        break; 
                      case  MAXC_REASON : 
                        // fprintf ( stderr, "found UNEXPECTED max constraint `%s` on line %d\n", pline, lc ); 
                        break; 
                      case  UNKNOWN_REASON :  
                      default :  
                        fprintf ( stderr, "found Unknown `%s` on line %d\n", EV_NS(pline), lc );
                        break; 
                    }
                }
                TR_DEBUG2( SPEC_TOOL, BIT_11, 0, "(dcp) line %d %s ", lc, line_buffer ); 
                lc ++; 
            }
        }
        else 
        {
            TR_DEBUG2( SPEC_TOOL, BIT_11, 0, "(dcp) ignoring line %d, %s ", lc, line_buffer ); 
            lc ++;
        } 
    }
}

//// this sequence defines the "start" of a category block
//Parameter : Per,  Select : 1uS,  Measured : ...,  Comment : Period
//Category            SubCategory         Parameter
//----------          -----------         -----------------------
//LowSpeed            Min                 ...
//                    Typ                 1uS
//                    Max                 ...

void decompose_cats( FILE *FOR_DEBUG( filep ) ) // 3-4-95 VG
{
    TR_DEBUG1 ( SPEC_TOOL, BIT_11, 0, " decompose_cats ( 0x%X )", filep  );
    fprintf ( stderr, "By Category import not implemented at this time.\n" );
    return;
    // ignore header stuff, if present...
    //   char line_buffer[1024], capture [132], junk[1024], obj_name[132];
    //   while ( fgets ( line_buffer, 1024, filep ) )
    //   {
    //      sscanf ( line_buffer, "%s %s", capture, junk );
    //      if ( strcasecmp ( capture, "Test" ) == 0 ) ;           // ignore
    //      if ( strcasecmp ( capture, "Location" ) == 0 ) ;       // ignore
    //      if ( strcasecmp ( capture, "Date" ) == 0 ) ;           // ignore
    //      if ( strcasecmp ( capture, "Specification" ) == 0 ) ;  // ignore
    //      if ( strcasecmp ( capture, "Parameter" ) == 0 )  // start of a block
    //      {
    //          // extract the category name  
    //          sscanf ( line_buffer, "%s : %s", capture, obj_name );
    //          fprintf ( stderr, "found Parameter %s\n", obj_name );
    //          // next line will be  P/C?/S?/M?/Min/Typ/Max - create col extraction array
    //          // next line will be separator - ignore,
    //          // next lines will be Param defs
    //          // until a blank line ..., then drop back into seek mode.
    //      }
    //   }
}

void generate_import ( char* filename ) // 3-4-95 VG
{
    // determine mode, rows are ?
    set_watch_cursor();  // change_cursor_all ( XC_watch );
    TR_DEBUG1 ( SPEC_TOOL, BIT_11, 0, " generate_import ( %s )", filename );
    fp = fopen ( filename, "r" );
    if ( fp )
    {
        fprintf ( stderr, "Importing Spec file %s with rev %s extractor\n", EV_NS(filename), EV_NS(EXT_REV ));
        rows_are_params = determine_orientation ( fp );
        if ( rows_are_params ) decompose_params( fp );
        else decompose_cats( fp );
        fclose ( fp );
    }
    
    {
       SharedMemory::lock shmLock;
       EVO_Spec *xspec_local = spec_obj->get_spec_ptr(); 
       if ( xspec_local )
       {
         //spec_obj->setAppCols( xspec_local->NumberOfCategories()*3 +  14 ); // spr.2442,2538, 2-7-96 VG
         //spec_obj->setLocalCols( xspec_local->NumberOfCategories()*3 + 14 );
       }
    }
    spec_obj->update();
    reset_tool_cursor ();    //   change_cursor_all (XC_arrow);
}

