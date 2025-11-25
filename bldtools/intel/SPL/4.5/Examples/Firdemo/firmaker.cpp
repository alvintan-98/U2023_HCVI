/*==========================================================================*/
/* MODULE: NSP functions simple user. FIR filter designer.                  */
/*    COPYRIGHT: (cs) 1994,1995                                             */
/*    VERSION: 1.02                                                         */
/*    DATE: 7-Dec-94                                                        */
/*    AUTHOR: B.Sabanin                                                     */
/*    ENVIRONMENT: Win(NT)+BC402                                            */
/*    FILE: firmaker.cpp                                                    */
/*    NOTE: This module uses NSP-functions                                  */
/*==========================================================================*/

#include <math.h>
#include <stdio.h>
#include <owl\dc.h>
#include <owl\static.h>
#include <owl\scrollba.h>
#include <owl\groupbox.h>

#include "firmaker.h"

extern "C" {
#define nsp_UsesSampleGen                 // Tone signal generator
#define nsp_UsesWin                       // Windowing functions
#define nsp_UsesTransform                 // Fast Fourier Transform
#define nsp_UsesFir                       // FIR filter functions
#include <nsp.h>
}

static const int FirLen    = 128;         // Max number of filter taps
static const int BufLen    = 256;         // Number of samples of input signal
static const int Order     = 8;           // Order of fast Fourier transform

static float InpBuf[BufLen+1] = {0.0f};
static float OutBuf[BufLen+1] = {0.0f};
static float FirBuf[FirLen]   = {0.0f};


DEFINE_RESPONSE_TABLE1(xFirMaker, TWindow)
   EV_WM_SIZE,
END_RESPONSE_TABLE;

#define XMARG  (120)

xFirMaker::xFirMaker(TWindow* Parent) :TWindow(Parent),oldwinflag(1)
{

	SetBkgndColor(GetSysColor(COLOR_BTNFACE));

   sbFirLen = new xBar(this,101, TRect(TPoint(15,20),TSize(15,80)), 0, 1.0f);
   sbFreq1  = new xBar(this,103, TRect(TPoint(55,20),TSize(15,80)), 0, 1.0f/100);
   sbFreq2  = new xBar(this,105, TRect(TPoint(90,20),TSize(15,80)), 0, 1.0f/100);
   new TStatic(this,-1,"Taps",15,100,40,19,4);
   new TStatic(this,-1,"Fp",  55,100,40,19,4);
   new TStatic(this,-1,"Fs",  90,100,40,19,4);

   int ystep = 125;
   TGroupBox* firgr = new TGroupBox(this,106,"Filter", 5, ystep,110,83);
   rbLowPass  = new TRadioButton(this,107, "Lowpass ",10, ystep+=20,100,20,firgr);
   rbHighPass = new TRadioButton(this,108, "Highpass",10, ystep+=20,100,20,firgr);
   rbBandPass = new TRadioButton(this,109, "Bandpass",10, ystep+=20,100,20,firgr);
   ystep += 30;
   TGroupBox* wingr = new TGroupBox(this,106,"Window",5 ,ystep,110,63);
   rbHamming  = new TRadioButton(this,110, "Hamming " ,10,ystep+=20,100,20,wingr);
   rbBartlett = new TRadioButton(this,111, "Bartlett" ,10,ystep+=20,100,20,wingr);

   // Don't care of coordinates of the Display window.
   signal_Win = new xDisplay(this,TRect(),TRUE);
   filter_Win = new xDisplay(this,TRect());
}

#define NOFTONE   (6)
#define STEPFREQ  (0.05f)

void xFirMaker::Generate()
{
   int p1 = sbFreq1->GetPosition();
   int p2 = sbFreq2->GetPosition();
   if(rbBandPass->GetCheck() && !(p2 >p1)) {
      int pmin,pmax;
      sbFreq1->GetRange(pmin,pmax);
      if(p1 <pmax)
         sbFreq2->SetPosition(p1+1);
      else
         sbFreq1->SetPosition(p2-1);
      return;
   }

   int i,j;
   /// Get current values of active variables

   int  length = sbFirLen->GetRealPosition();
   float freq1 = sbFreq1->GetRealPosition();
   float freq2 = sbFreq2->GetRealPosition();

   /// Prepare signals mixture

   ////////////////////////////////////////// NSP. Tone
   ////////////////////////////////////////// NSP. Tone

   // Tone generator state structure array
   NSPSToneState toneSt[NOFTONE];
   for(j=0; j<BufLen; j++) InpBuf[j] = 0.0f;
   for(i=0; i<NOFTONE; i++) {
      // Initialize tone generator with freq, phase, magnitude
      nspsToneInit(0.03f+STEPFREQ*i, 0.0f, 1.0f, &toneSt[i]);
      // Generate tone signal in buffer of given length
      nspsbTone(&toneSt[i], OutBuf, BufLen);
      for(j=0; j<BufLen; j++) InpBuf[j] += OutBuf[j];
   }

   // Warning. Even number of coefficients
   if(!(length&1)) length++;
   int center = length/2;

   /// Calculate "raw" values of the filter coefficients

   // Handbook for Digital Signal Processing. ed. S.K.Mitra, J,F.Kaiser
   // John Wiley & Sons. 1993. p.176.

   if(rbLowPass->GetCheck()) {
      // Lowpass filter
      FirBuf[center] = freq1;
      for(i=1; i<=center; i++)
         FirBuf[center-i] = FirBuf[center+i] = sin(NSP_PI*freq1*i)/(NSP_PI*i);
   }
   else if(rbHighPass->GetCheck()) {
      // Highpass filter
      FirBuf[center] = 1.0f-freq1;
      for(i=1; i<=center; i++)
         FirBuf[center-i] = FirBuf[center+i] = -sin(NSP_PI*freq1*i)/(NSP_PI*i);
   }
   else if(rbBandPass->GetCheck()) {
      // Bandpass filter
      FirBuf[center] = (freq2-freq1);
      for(i=1; i<=center; i++)
         FirBuf[center-i] = FirBuf[center+i] = (sin(NSP_PI*freq2*i)-sin(NSP_PI*freq1*i))/(NSP_PI*i);
   }

   ////////////////////////////////////////// NSP. Windowing
   ////////////////////////////////////////// NSP. Windowing

   if(rbHamming->GetCheck())
      // Use Hamming windowing function
      nspsWinHamming(FirBuf,length);
   else if(rbBartlett->GetCheck())
      // Use Bartlett windowing function
      nspsWinBartlett(FirBuf,length);
//    nspsWinKaiser(FirBuf,length, 0.1102*(60-8.7)*NSP_2PI/(length-1));


   ////////////////////////////////////////// NSP. FIR filtering
   ////////////////////////////////////////// NSP. FIR filtering

   /// Filter the input signals mixture to select
   /// the interesting frequency region

   NSPFirState state;
   // Filter initialization with array of taps and array of delay line.
   // Note that pointer to delay line array is NULL and FIR high level
   // filter calculates length of delay line and allocates memory itself.
   nspsFirInit(FirBuf,length, NULL, &state);
   // Block filtering input signal and obtaining output signal
   nspsbFir(&state,InpBuf,OutBuf,BufLen);
   // Free allocated memory
   nspFirFree(&state);

   ////////////////////////////////////////// NSP. FFT
   ////////////////////////////////////////// NSP. FFT

   // Forward FFT signal of length 2^order in place
   nspsRealFftl(OutBuf,Order,NSP_Forw|NSP_InRCPack|NSP_OutRCPerm);
   OutBuf[0] *= OutBuf[0];
   for(i=0; i<BufLen/2-1; i++) {
      float a = OutBuf[2*i+1];
      float b = OutBuf[2*i+2];
      OutBuf[i+1] = a*a+b*b;
   }

   /// Prepare data to draw

   // Signal spectrum
   signal_Win->SetNewY(BufLen/2,OutBuf);
   signal_Win->FindMinMax();
   signal_Win->Invalidate(0);
   // Filter coefficients
   filter_Win->SetNewY(length,FirBuf);
   filter_Win->FindMinMax();
   filter_Win->Invalidate(0);
}

// Set init values of variables
//
void xFirMaker::SetupWindow()
{
   TWindow::SetupWindow();
   sbFirLen->SetRange(3,127);
   sbFirLen->SetPosition(13);             // Start number of taps
   sbFreq1->SetRange(1,100);
   sbFreq1->SetPosition(15);              // Start cutoff freq = 0.15
   sbFreq2->SetRange(1,100);
   sbFreq2->SetPosition(35);              // Stop bound freq = 0.35
   rbLowPass->SetCheck(1);                // Select lowpass filter
   rbHamming->SetCheck(1);                // Select Hamming window
   Generate();
}

// If state of the control items was changed the new picture is drawed
//
LRESULT xFirMaker::EvCommand(UINT id,HWND,UINT code)
{
   if((101==id && sbFirLen->IsChanged())
   || (103==id && sbFreq1->IsChanged())
   || (105==id && sbFreq2->IsChanged() && rbBandPass->GetCheck())
   || ((107<=id && 111>=id && BN_CLICKED==code)))
      Generate();
   return DefaultProcessing();
}

// What new size of the signal shower ?
//
TRect xFirMaker::SgnRect()
{
   TRect r = GetClientRect();
   r.bottom /= 2;
   r = r.InflatedBy(-10,-10);
   r.left += XMARG;
   return r;
}

// What new size of the filter coefficients shower ?
//
TRect xFirMaker::WinRect()
{
   TRect r = GetClientRect();
   r.top = r.bottom /2;
   r = r.InflatedBy(-10,-10);
   r.left += XMARG;
   return r;
}

// New size is new picture
//
void xFirMaker::EvSize(UINT id,TSize& size)
{
   TWindow::EvSize(id,size);
   signal_Win->MoveWindow(SgnRect(),FALSE);
   filter_Win->MoveWindow(WinRect(),FALSE);
   Invalidate();
   Generate();
}

//////////////////// Scroll Bar (Not resoursed)
//////////////////// Scroll Bar (Not resoursed)

xBar::xBar(TWindow* parent,int id,TRect r,BOOL isH,float Muler)
:TScrollBar(parent,id,r.left,r.top,r.Width(),r.Height(),isH),
   oldpos(0),muler(Muler)
{
   static const int xshift = 20;
   text = new TStatic(parent,id+1,"",r.left-xshift,r.top-20,r.Width()+xshift,20,4);
   text->Attr.Style|=SS_RIGHT;
}

// Remembers old position, sets new positions, writes Real value
//
#if __BORLANDC__ > 0x500
void xBar::SetPosition(int pos, bool redraw)
#else
void xBar::SetPosition(int pos)
#endif
{
   static char buf[24];
   oldpos = GetPosition();
#if __BORLANDC__ > 0x500
   TScrollBar::SetPosition(pos,redraw);
#else
   TScrollBar::SetPosition(pos);
#endif
   sprintf(buf,muler >0.1?"%.0f":"%.2f",GetRealPosition());
   text->SetText(buf);
}


