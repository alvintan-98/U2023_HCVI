#ifndef GNU_PLOT_MOD_H
#define GNU_PLOT_MOD_H


#include <Unison.h>
#include <fstream>      // for file io
#include <sstream>      // stream class for strings
#include <string>




//#define RAMPATH  "/mnt/rd/GP_TMP"
//#define TMPPATH  "/tmp"            //dir where to store the gnuplot files  "/tmp"



class GNUPlotMOD
{
public:

    //------------------------------------------------------------
    GNUPlotMOD    ();   //IntS windowN , StringS dataFilePath=""
    ~GNUPlotMOD   ();
    
    void    StartGNUPlot            (UnsignedS plotN);

    IntS    PlotLabel               (UnsignedS plotN, StringS    plotTitle = ""   ,StringS xLabel = ""       , StringS yLabel = ""  , StringS keyPosition = "top    right");
    void    PlotMS                  (UnsignedS plotN, StringS dataFile  , IntS xColumn , IntS firstSiteColumn, StringS lineTitle="" , StringS lineType="w lp", bool  endCommand=1);


    IntS    PlotLine                (StringS    range            ,StringS dataFile          , StringS index        , StringS usingCol , StringS lineTitle="" , StringS lineType=""  );
    IntS    PlotCommand             (                             StringS dataFile                                 , StringS usingCol , StringS lineTitle="" , StringS lineType="" , bool  endCommand=1 );
   
    IntS    SetDebugLevel           (IntS       Level = 0);  // 0=>> no debug, 1=some debug
    IntS    SetTerminal             (BoolS      ForceX11 = false);



//------------------------------------
    IntS    SaveGraph               (BoolS      doSave =true     ,StringS graphFileName=""  , StringS termType="jpeg" );
    IntS    SetXLabel               (StringS    Title);             //Sets/resets the Label for the x-axis
    IntS    SetYLabel               (StringS    Title);             //Sets/resets the Label for the y-axis
    IntS    SetTitle                (StringS    Title);             //Sets the title for the gnuplot window 
    IntS    SetGrid                 (BoolS      Grid_On = true);    //Turns on gnuplot grid
    IntS    DoPlot                  (StringS    ImageFileName= ""); //Forces the plot to be rendered.
    IntS    CloseGNUPlot            ();
    IntS    WriteToPipe             (StringS    PipeString);

    IntS    SetDataFileName         (StringS    dataFileName);
    StringS GetDataFileName         ();
    IntS    SetDataFilePath         (StringS    dataFilePath);
    StringS GetDataFilePath         ();

//////////////////////////////////////////////////////////////////////////////////////////

private:



    IntS            DebugLevel;
    
    BoolS           RFTools;
    
    StringS         m_dataFilePath;
    StringS         m_dataFileName;
    StringS         m_title;
    StringS         m_xLabel;
    StringS         m_yLabel;
    bool            m_beginPlotCommandLine;


    StringS         LinesPointsString;
    StringS         TerminalString;
    BoolS           BinaryMode;
    BoolS           PersistMode;
    StringS         PersistModeString;

    StringS         GridString;
    StringS         TitleString;

    StringS1D       DataFileNames;
    StringS1D       DataFormatStrings;

    StringS1D       Headers;     // These are the Y-data series labels
    IntS            NumLines;    // This is the qty of y curves

    //------------------------------------------------------------
    IntS            WhichGnuplot    ();    

    UnsignedS       m_nAppends;
    UnsignedS       m_nLineSeparators;
    static const unsigned        PW          = 15;               // field width for cout

    UnsignedS            m_windowN;
    
    UnsignedS1D     startGplot_a ;

};

extern GNUPlotMOD GPM;  // global GNUPlotMOD object
#endif

