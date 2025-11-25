///////////////////////////////////////////////////////////////////
// Name:          PlotWrapper.h
// Purpose:       Unison Plotter Wrapper
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev          Date            Comment
// ---          ----            -------
// 1.1          Feb 6, 2012     Updated
// 1.0          Oct 7, 2011     Created
///////////////////////////////////////////////////////////////////


#ifndef _PLOT_WRAPPER_H_
#define _PLOT_WRAPPER_H_

#include "Unison.h"


typedef struct
{
     PlotAxisConfig xaxisconfig; 
     PlotAxisConfig yaxisconfig;
     PlotAxisConfig zaxisconfig;
     PlotDataConfig dataconfig;
     PlotConfig     plotconfig;

     PLOT_VIEW_TYPE viewtype;
     
}  PlotConfiguration;

enum TextHeadingLevel   {H1, H2, H3, H4, H5, H6};
enum TextFonts          {HELVETICA, TIMES, COURIER};

class PlotWrapper
{
  public:
    PlotWrapper();
   ~PlotWrapper();
        
    // Pre-built setups for common plot types
    static  PlotConfiguration   GetConfigConstellation();
    static  PlotConfiguration   GetConfigLine();
//    static  PlotConfiguration   GetConfigLine();
    static  PlotConfiguration   GetConfigLog();
    static  PlotConfiguration   GetConfigText();
    static  PlotConfiguration   GetConfigXY();
    static  PlotConfiguration   GetConfig3D();

    void    SetGlobalBackgroundColor(); // TODO
    void    GetGlobalBackgroundColor(); // TODO

    // Generic plotting functions
    void Basic      (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data,                         const PlotConfiguration &pconfig=GetConfigLine());
    void BasicHTML  (const StringS &workspace_name, const StringS &plot_name,                            const BasicVar &data,                         const PlotConfiguration &pconfig);
    void BasicLog   (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data,                         const PlotConfiguration &pconfig=GetConfigLog());
    void BasicXY    (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &datax, const BasicVar &datay, const PlotConfiguration &pconfig=GetConfigXY());
    void BasicXY    (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &dataxy,                       const PlotConfiguration &pconfig=GetConfigXY());
    void Basic3D    (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &dataxyz,                      const PlotConfiguration &pconfig=GetConfig3D());

    // Specific plotting functions with preformatted axis and labels
    void Constellation  (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data, const BoolS trajectory = false);
    void Spectrum       (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data, const FloatS &fourier_freq=1.0, const FloatS &freq_offset=0.0);
    void TimeArray      (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data, const FloatS &sample_rate = 1.0);

    void Text           (const StringS &workspace_name, const StringS &plot_name, const StringS &text_data);
    void AddTextHeader  (const StringS &workspace_name, const StringS &plot_name, const StringS &header_text, TextHeadingLevel lvl = H4); 
    void ClearText      (const StringS &workspace_name, const StringS &plot_name);
    
        void PhaseNoise(const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &pn_data, const BasicVar &offset_freqs);
        void PhaseNoise(const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &pn_data);

        // Plot eye diagram of data array. Valid inputs should be Arrays only, float, int, unsigned shouldnt matter...
        void EyeDiagram(const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data, const IntS &eye_width = 16 );

    StringS GetText     (const StringS &workspace_name, const StringS &plot_name);
        
  private:
    StringS     calculateScale  (FloatS value);      	    // Determine best axis scale factor from a given frequency
    StringS     getSvUnits      (const  BasicVar &data);	  // Get the unit field from a BasicVar
    void        PrintSvType     (SV_TYPE the_type);
    
    PlotConfiguration   DefaultLineConfig;
    PlotConfiguration   DefaultConstellationConfig;
};
extern PlotWrapper PLOT;

#endif
