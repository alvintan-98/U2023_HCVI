#ifndef H_FIRMAKER
#define H_FIRMAKER

/*==========================================================================*/
/* MODULE: NSP functions simple user. FIR filter designer.                  */
/*    COPYRIGHT: (cs) 1994,1995                                             */
/*    VERSION: 1.02                                                         */
/*    DATE: 7-Dec-94                                                        */
/*    AUTHOR: B.Sabanin                                                     */
/*    ENVIRONMENT: Win(NT)+BC402                                            */
/*    FILE: firmaker.h                                                      */
/*    NOTE:                                                                 */
/*==========================================================================*/

#include <owl\radiobut.h>

#include "display.h"

// Not "resourced" scroll bar for real values
//
class xBar :public TScrollBar
{
   TStatic* text;                         // Real value string
   int oldpos;                            // Old position of scroll bar
   float muler;                           // Value to multiply and get real
public:
   xBar(TWindow* parent,int id,TRect r,BOOL isH,float Muler=1.0);
#if __BORLANDC__ > 0x500
   virtual void SetPosition(int pos, bool redraw=true );
#else
   virtual void SetPosition( int pos );
#endif
   BOOL IsChanged() {return oldpos!=GetPosition();}
   float GetRealPosition() {return muler*GetPosition();}
};

// FIR filter designer window.
// This window is client of the main window in this program
//
class xFirMaker :public TWindow
{
   /// Control items
   xBar* sbFirLen;                        // Taps number
   xBar* sbFreq1;                         // Cutoff | Pass bound freq
   xBar* sbFreq2;                         // Stop bound freq
   TRadioButton* rbLowPass;               // Lowpass filter selector
   TRadioButton* rbHighPass;              // Highpass filter selector
   TRadioButton* rbBandPass;              // Bandpass filter selector
   TRadioButton* rbHamming;               // Hamming window selector
   TRadioButton* rbBartlett;              // Bartlett filter selector
   xDisplay
      *signal_Win,                        // FIR output signal shower
      *filter_Win;                        // Filter taps values shower

   TRect SgnRect();                       // What size of signal shower ?
   TRect WinRect();                       // What size of taps shower ?
   void Generate();                       // FIR filter designer
   unsigned int oldwinflag;
public:
   xFirMaker(TWindow*);
   ~xFirMaker() {delete signal_Win; delete filter_Win;}
   LRESULT EvCommand(UINT id,HWND ctrl,UINT code);
protected:
   void SetupWindow();
   void EvSize(UINT,TSize&);

DECLARE_RESPONSE_TABLE(xFirMaker);
};

#endif
