#ifndef H_DISPLAY
#define H_DISPLAY

/*==========================================================================*/
/* MODULE: NSP functions simple user. Graph data display                    */
/*    COPYRIGHT: (cs) 1994,1995                                             */
/*    VERSION: 1.02                                                         */
/*    DATE: 8-Dec-94                                                        */
/*    AUTHOR: B.Sabanin                                                     */
/*    ENVIRONMENT: Win(NT)+BC402                                            */
/*    FILE: display.h                                                       */
/*    NOTE:                                                                 */
/*==========================================================================*/

#include <owl\window.h>
#include <owl\scrollba.h>
#include <owl\static.h>
#include <owl\color.h>
#pragma hdrstop

#define FMTSTRLEN (10)

class xDisplay :public TWindow {
   char xfrmt[FMTSTRLEN];                 // print format by X axis
   char yfrmt[FMTSTRLEN];                 // print format by y axis
   BOOL isLogY;                           // Y Logarithm scale flag
   BOOL isGrid;                           // Grid draw flag
   void AsLineDraw(float*,TDC&,float ax,float bx,float ay,float by,TColor);
   float xmin,xmax,ymin,ymax;             // Bounds of signal
   int npoints;                           // Number of samples
   float *y;                              // Array of samples of signal
protected:
   void EvSize(UINT,TSize&);
   virtual void Paint(TDC&,bool,TRect&);
public:
   xDisplay(TWindow*,TRect,BOOL IsLogY=FALSE);
   ~xDisplay();

   int IsValid();                         // Yours data are Ok ?
   int FindMinMax();                      // What range of signal
   int SetNewY(int Length,float* newy);   // Set data of new signal

   DECLARE_RESPONSE_TABLE(xDisplay);
};

#endif
