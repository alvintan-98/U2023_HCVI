////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  dcvPlotFile.hxx
//
// Purpose: External plotting functions for general dcv use
//
// History:
//          080207 -nbg- Rev. 1.0  Created.
//
////////////////////////////////////////////////////////////////////////////////////
#if !defined(DCVPLOTFILE_HXX)
#define DCVPLOTFILE_HXX

#include <tm_globals.hxx>
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"


// ********************************************************************
class DCV_PlotFile
{
   private:
      char     path_name[256];
      char     file_name[256];
      char     plot_title[256];   // main title
      char     title[256];        // minor title below the plot_title.
      char     x_title[256];
      char     y_title[256];
      char     x_unit[256];       // label for the x axis
      char     y_unit[256];       // label for the y axis
      char     comment[1024];     // comment string at bottom of the plot
      boolean  grids;             // add grid lines to the plot display.
      int      mode;              // specific plot types
      int      num_pts;           // number of points per channel
      int      plotDataFormat;    // data file format
      int      maxCalLoops;       //max number of cal loops;

   public:
      boolean  pin_passed[2048];
      boolean  pin_used[2048];
      EVk_levels_cal_t* caldat[50][MAX_TESTER_PINS_ARRAYSIZE];

      VDouble2dArray    addData;
      VDouble2dArray    expected;
      VDouble2dArray    data;

      DCV_PlotFile();
      DCV_PlotFile( int ); //pass in the file format
      DCV_PlotFile( const char *fn );//pass in filename
      ~DCV_PlotFile();

      void SetFileName(const char *file_nm)     {if(file_nm ) {strcpy(file_name,file_nm); file_name[255]  = 0;}}
      void SetPathName(const char *path)        {if(path    ) {strcpy(path_name,path);    path_name[255]  = 0;}}
      void SetPlotTitle(const char *ttl)        {if(ttl     ) {strcpy(plot_title,ttl);    plot_title[255] = 0;}}
      void SetSubTitle(const char *sttl)        {if(sttl    ) {strcpy(title, sttl);       title[255]      = 0;}}
      void SetAxisTitleX(const char *x_ttl)     {if(x_ttl   ) {strcpy(x_title, x_ttl);    x_title[255]    = 0;}}
      void SetAxisTitleY(const char *y_ttl)     {if(y_ttl   ) {strcpy(y_title, y_ttl);    y_title[255]    = 0;}}
      void SetUnitsX(const char *x_units)       {if(x_units ) {strcpy(x_unit, x_units);   x_unit[255]     = 0;}}
      void SetUnitsY(const char *y_units )      {if(y_units ) {strcpy(y_unit, y_units);   y_unit[255]     = 0;}}
      void SetPlotComment(const char *plt_cmmt) {if(plt_cmmt) {strcpy(comment, plt_cmmt); comment[1023]   = 0;}}
      void ShowGrids(boolean grid)        {grids          = grid;};
      void SetPlotDataFormat(int fmt)     {plotDataFormat = fmt;};
      void SetPlotMode(int md)            {mode           = md;};
      void SetNumPts(int pts)             {if(pts <= 500)  num_pts = pts;};
	  void CreateDCV_PlotFile();
      void GeneratePlotFiles(); //generates plot/data files
      void GeneratePlotHeaderFile();
      void GeneratePlotDataFile();
      void GenerateCornersDataFile();

//       void CalcCalRepeatStats(int refselect);
//       void GenerateGainOffFile(int reselect, int maxCalloops);

      void TenDeepBackUp(char * file, char * pathname = NULL);
};
// ********************************************************************
#endif
