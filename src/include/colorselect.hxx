////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2002 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// Copyright (C) LTX 2001


#ifndef COLOR_SELECT_HXX
#define COLOR_SELECT_HXX

#include <spreadsheet.hxx>
#include <XrdbInterface.hxx>


extern Pixel CalcForeground ( Widget window, Pixel pix );

// Provides a basic color palette that is also configurable.
class ColorPalette  : public SpreadsheetInterface
{
   XrdbInterface*   m_Xrdb;             // pointer to an external xrdb interface
   XtCallbackProc   m_NotifyCallback;   // notify when cell entry changes
   int              m_MaxRow;           // number of rows
   int              m_MaxCol;           // number of columns

    int     get_flat_index (int row, int col);
    void    break_flat_index (int flat_index, int& row, int& col);
    void    clearFlags ();

protected:
    unsigned int     **m_Flag;           // palette specific flags
public:
     char            *m_Filter;         // prefix to use for resource names

     ColorPalette ( Widget sheet, XrdbInterface *xrdbInterface, const char *filter,
                    int rows, int cols, XtCallbackProc notifyCallback );
     ~ColorPalette ();

     virtual void   EntryCellChange (int row, int col );
     virtual void   FetchCellStyle ( int row, int col, SHStyleData *style);
     virtual char   *FetchCellText (int row, int col, Boolean useValue=True, Boolean isCellOp=True );
     virtual const char  *GetColor ( int row, int col );
     virtual int    GetColorInt ( int row, int col );
     virtual int    GetIndex (int row, int col);
     virtual Pixel  GetPixel ( int row, int col );
     virtual Pixel  GetPixel ( int index );
     virtual void   SetColor ( int row, int col, Pixel pixel, const char *color );
     virtual void   SetDefaultFlag ( const char *value );
     virtual void   SetEntryCell ( const char *value );
     virtual void   SelectionChange ();
};
#endif
