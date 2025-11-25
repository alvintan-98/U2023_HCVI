#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>
#include <dirent.h>  //opendir


#include "GNUPlotMod.h"


using namespace std;

// global in this cpp file, common to all GNUPlotMOD classes

GNUPlotMOD GPM;  // global GNUPlotMOD object

#define MAX_GNU_PLOTS 10
FILE       *GNUPlotPipe[MAX_GNU_PLOTS];

/////////////////////////////////////////////////////////////////

GNUPlotMOD::GNUPlotMOD     () {
//-------------------------------------------------------------------------------

    startGplot_a.Resize (MAX_GNU_PLOTS, SV_CONTENT_LOSE); 
    startGplot_a  =   1; // init to true

}    
GNUPlotMOD::~GNUPlotMOD                () {
 //-------------------------------------------------------------------------------
    if (DebugLevel){
        cout << "running destructor  ~GNUPlotMOD  "  << endl;  
        cout << "GNUPlotPipe =  " << GNUPlotPipe  << endl;  
    }

    CloseGNUPlot (); 
}
///////////////////////////////////////////////////////////////////////////////
IntS    GNUPlotMOD::WriteToPipe              (StringS PipeString){
//-------------------------------------------------------------------------------
    if (DebugLevel){  // set with SetDebugLevel(1);
        cout << "gnuplot"<<m_windowN<<"> " << PipeString ;
    }

    fprintf (GNUPlotPipe[int(m_windowN)], "%s", (const char *) PipeString );
    fflush  (GNUPlotPipe[int(m_windowN)]);
    return 0;
}
IntS    GNUPlotMOD::CloseGNUPlot    (){
//-------------------------------------------------------------------------------

    for (int i=0; i<MAX_GNU_PLOTS; ++i){
        if (DebugLevel){  // set with SetDebugLevel(1);
            cout << "CloseGNUPlot "<<i<< " "<<GNUPlotPipe[i]<<endl;
        }
        if (GNUPlotPipe[i]){
            fflush  (GNUPlotPipe[i]);
            fclose  (GNUPlotPipe[i]);  // close gnuplot
        }
    }
    return 0;
}

//------------------------------------------------
void    GNUPlotMOD::StartGNUPlot    (UnsignedS plotN){
//-------------------------------------------------------------------------------

   m_windowN   = plotN;
   
   if (startGplot_a[plotN] == 1){
 
        StringS dataFilePath    = "";
        if(dataFilePath.Length() > 0){m_dataFilePath  = dataFilePath;}
        else                         {m_dataFilePath  = SYS.GetProgramPath() + "tmp_gnuplot/";}

    //    SetDebugLevel(1);  // 1 = debug on  TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT
        //-------------------------------------
        //start gnuplot
        //-------------------------------------
        StringS     plotStr;
        StringS     windowTitle = plotN + " Window Title";

        StringS gnuPlotPath ;    
    //    if (opendir ("/opt/RFTOOLS") != NULL){gnuPlotPath = "/opt/RFTOOLS/bin/gnuplot";}
        if (opendir ("/u/rftools"  ) != NULL){gnuPlotPath = "/u/rftools/bin/gnuplot";}
        else                                 {gnuPlotPath = "/usr/bin/gnuplot    \n";}
// use this in cetos 6.2  
gnuPlotPath = "/usr/bin/gnuplot    \n";  //TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT     
        
//    DebugLevel = 1; //TTTTTTTTTTTTTTTTTTTTTTTT
        if (DebugLevel){
            cout<< "\nSTARTING GNUPLOT "+ plotN + " " << gnuPlotPath << endl;  
        }

    //    GNUPlotPipe = popen(gnuPlotPath + " -background white \n" , "w" );
        GNUPlotPipe [int(m_windowN)] = popen(gnuPlotPath + " -background white  > /dev/null 2>&1 \n" , "w" );// no messages    
                  
    //  plotStr  = "set terminal wxt  \n";
        plotStr  = "set terminal X11 " + plotN + " ";
        plotStr += "title \""          + plotN + "\" ";
        
        IntS yPos = (plotN)*25;
        
        plotStr += "size 600,400 position 990,"+yPos+" noraise \n";
        WriteToPipe         (plotStr);       

        plotStr = "cd \"" + m_dataFilePath + "\" \n";  // set working directory
        WriteToPipe         (plotStr);

        plotStr = "clear   \n";
        WriteToPipe         (plotStr);
        
        plotStr = "set grid   \n";
        WriteToPipe         (plotStr);
      
        m_beginPlotCommandLine  = 1;               
        startGplot_a[plotN]     = 0;
    }
}


IntS    GNUPlotMOD::PlotLabel       (UnsignedS plotN, StringS plotTitle , StringS xLabel  , StringS yLabel , StringS keyPosition){
//-------------------------------------------------------------------------------

    StartGNUPlot    (plotN);
    
    m_title         = plotTitle; 
    m_xLabel        = xLabel;
    m_yLabel        = yLabel;

    if (DebugLevel){
        cout<<left <<setw(PW)<< "PlotLabel ";  
    }

    StringS  plotStr;        

    plotStr  = "set title  \"" + m_title  + "\" ;";   
    plotStr += "set xlabel \"" + m_xLabel + "\" ;";   
    plotStr += "set ylabel \"" + m_yLabel + "\" ;";   
    plotStr += "set key     " + keyPosition + " ;\n";   

//cout<<"***************plotStr = "<<plotStr<<"***************plotStr"<<endl;
    
    WriteToPipe         (plotStr);

    return 0;
}

void    GNUPlotMOD::PlotMS          (UnsignedS plotN, StringS dataFile  , IntS xColumn , IntS firstSiteColumn, StringS lineTitle , StringS lineType, bool  endCommand ){ 
//-------------------------------------------------------------------------------

    StartGNUPlot    (plotN);

// if xColumn = 0 then it staggers data

        
    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si){
        IntS    sI      = si.GetValue()  ; 
        IntS    nS      = LoadedSites.GetNumSites()  ; 
        StringS siStr   = lineTitle + "S" + sI.GetText();
        if (endCommand){
            // end plot command after last site
//            if ( sI != nS ) {PlotCommand ( plotN, dataFile  , "u  "+ xColumn +":"+ (firstSiteColumn -1 + sI) , siStr , lineType ,0);}
//            else            {PlotCommand ( plotN, dataFile  , "u  "+ xColumn +":"+ (firstSiteColumn -1 + sI) , siStr , lineType ,1);}
            if ( sI != nS ) {PlotCommand ( dataFile  , "u  "+ xColumn +":"+ (firstSiteColumn -1 + sI) , siStr , lineType ,0);}
            else            {PlotCommand ( dataFile  , "u  "+ xColumn +":"+ (firstSiteColumn -1 + sI) , siStr , lineType ,1);}
        }else{
             // do not end plot command after last site
//            PlotCommand ( plotN, dataFile  , "u  "+ xColumn +":"+ (firstSiteColumn -1 + sI) , siStr , lineType ,0);        
            PlotCommand (  dataFile  , "u  "+ xColumn +":"+ (firstSiteColumn -1 + sI) , siStr , lineType ,0);        
        }
    }


}




IntS    GNUPlotMOD::PlotCommand     (StringS dataFile  , StringS usingCol , StringS lineTitle , StringS lineType , bool  endCommand ){
//-------------------------------------------------------------------------------

    if (DebugLevel){
        cout<<left <<setw(PW)<< "PlotCommand ";  
    }

    StringS  plotStr;  // store plot command string
    
    // print "plot [] [] " at beging of command or " , "
//    if (m_beginPlotCommandLine){plotStr   = "plot [] [] ";                  m_beginPlotCommandLine = 0;  } // first plot command line
//    else                       {plotStr  += "         , "; if (endCommand) {m_beginPlotCommandLine = 1;} } // next  plot command line
    if (m_beginPlotCommandLine){plotStr   = "plot [] [] "; } // first plot command line
    else                       {plotStr  += "         , "; } // next  plot command line
       
    if (dataFile.Length() > 0 ){plotStr  += " \""  + dataFile + "\" ";  m_dataFileName = dataFile;}  //set file name   OR      
    else                       {plotStr  += "    \"\"   ";}//use the same file for another line 


    // if usingCol is "" fcommand is done

if ( (usingCol=="") && (endCommand) ){

    plotStr  = "  \n";              // end the line
    m_beginPlotCommandLine = 1;

}else{
    // usingCol can be any of the following:   
    // " index start:end:step" 
    // " every step::start::end " or " index 0:15:2 " 
    // " u 2 "   or  " u 2:6 "

    plotStr  += usingCol ; 

    if (lineTitle.Length() > 0 ){plotStr  += " title \"" + lineTitle + "\" "; }  // line title

    plotStr  += lineType ;      // " w lp lt 1 lw 1 "  or to continue with next line " w lp lt 1 lw 1 \\"

    if (endCommand) {plotStr  += "  \n"; m_beginPlotCommandLine = 1;}
    else            {plotStr  += "\\\n"; m_beginPlotCommandLine = 0;}  // continue with next command line

}

    WriteToPipe   (plotStr); 

    return 0;
}

IntS    GNUPlotMOD::PlotLine        (StringS range     , StringS dataFile, StringS index , StringS usingCol , StringS lineTitle , StringS lineType  ){

    if (DebugLevel){
        cout<<left <<setw(PW)<< "PlotLine ";  
    }


    StringS  plotStr;        
    if (range.Length()    > 0 ){plotStr   = range ;}   // set data range
    else                       {plotStr   = "plot [] [] ";}
    
    if (dataFile.Length() > 0 ){plotStr  += "\""  + dataFile + "\"";m_dataFileName = dataFile;}  //set file name   OR    use the same file for another line  
    else                       {plotStr  += "\"\"";}
    
    

    plotStr  += index ;         // " index start:end;step" " every step::start::end ' or " index 0:15:2 " 
    plotStr  += usingCol ;      // " u 2 " " u 2:6 "

    if (lineTitle.Length() > 0 ){plotStr  += " title \"" + lineTitle + "\""; }  // line title
    else                    {plotStr  += "";}

    plotStr  += lineType ;      // " w lp lt 1 lw 1 "  or to continue with next line " w lp lt 1 lw 1 \\"
    plotStr  += "\n";

    WriteToPipe   (plotStr); 

    return 0;
}

//------------------------------------------------
IntS    GNUPlotMOD::SetDebugLevel           (IntS    Level){
    DebugLevel = Level;
    return 0;
}

IntS    GNUPlotMOD::SetDataFileName         (StringS dataFileName){
    if (dataFileName.Length() > 0 ){
        m_dataFileName = dataFileName;
    }else{
        cout << "!!! Bad dataFileName "; // /"" << dataFileName<< "/" from GNUPlotMOD::SetDataFileName " << endl;
    }
    return 0;
}
StringS GNUPlotMOD::GetDataFileName         (){
    return m_dataFileName;
}
//------------------------------------------------
IntS    GNUPlotMOD::SetDataFilePath         (StringS dataFilePath){
    if (dataFilePath.Length() > 0 ){
        m_dataFilePath = dataFilePath;
    }else{
        cout << "!!! Bad dataFilePath ";  // /"" << dataFilePath<< "/" from GNUPlotMOD::SetDataFilePath " << endl;
    }
    return 0;
}
StringS GNUPlotMOD::GetDataFilePath         (){
    return m_dataFilePath;
}






//////////////////////////////////////////////////////////////////////////
IntS    GNUPlotMOD::SaveGraph       (BoolS   doSave    , StringS graphFileName , StringS termType ){

    if(doSave){

        StringS  plotFile;        
        if (graphFileName.Length() > 0 ){plotFile = graphFileName;} 
        else                            {plotFile = m_dataFileName + ".jpg"; }  

        if (DebugLevel){
            cout<<left <<setw(PW)<<"SaveGraph";  
        }

        StringS  plotStr;        

        plotStr  = "set term push ;";   
        plotStr += "set term " + termType + ";";   // set terminal
        plotStr += "set output \"" + plotFile  + "\" ;"; 
        plotStr += "replot ;";   
        plotStr += "set term pop \n";   

        WriteToPipe         (plotStr);
       
    }
    
    return 0;
}

IntS    GNUPlotMOD::SetXLabel                (StringS label){
    if (label.Length() > 0 ){
        m_xLabel = "set xlabel \"" + label + "\" \n";
    }else{
        m_xLabel = "";
    }
    
    WriteToPipe(m_xLabel);
    return 0;
}

IntS    GNUPlotMOD::SetYLabel                (StringS label){

    if (label.Length() > 0 ){
        m_yLabel = "set ylabel \"" + label + "\" \n";
    }else{
        m_yLabel = "";
    }
    
    WriteToPipe(m_yLabel);
    return 0;
}

IntS    GNUPlotMOD::SetTitle                 (StringS Title){
    TitleString = "";
    if (Title.Length() > 0 ){
        TitleString = "set title \"" + Title + "\" \n";
    }
    WriteToPipe(TitleString);
    return 0;
}

IntS    GNUPlotMOD::SetGrid                  (BoolS   Grid_On){
    if (Grid_On){
        GridString = "set grid   \n";
    }else{
        GridString = "unset grid \n";
    }
    WriteToPipe(GridString);
    return 0;
}


IntS    GNUPlotMOD::SetTerminal              (BoolS   ForceX11){
    // wxt is a better terminal with more control functions
    // wxt requires RFTOOLS folder with custom compiled gnuplot 4.4
    // 
    // x11 is always available
    // x11 is 25% faster - useful for very large arrays > 500K
    if (RFTools && !ForceX11)           		  
        TerminalString = "set terminal wxt " + PersistModeString + " \n";
    else
        TerminalString = "set terminal X11 " + PersistModeString + " \n";

    WriteToPipe (TerminalString);
    return 0;
}


IntS    GNUPlotMOD::WhichGnuplot             (){
//    RFTools = false;
//    if (opendir ("/opt/RFTOOLS") != NULL){
//        RFTools = true;
//    }
//    if (DebugLevel){
//        if (RFTools) cout<< "using /opt/RFTOOLS gnuplot"<<endl; 
//        else         cout<< "NOT using /opt/RFTOOLS gnuplot"<<endl;
//    }

    return 0;
}


///////////////////////////////////////////////////////////////////////////////
IntS    GNUPlotMOD::DoPlot                   (StringS ImageFileName){
    UTL_TIME 			myTimer;

    StringS 			PlotCommand = "";

    if (ImageFileName.Length() != 0)
    {
        PlotCommand  = "set terminal png ; ";
        PlotCommand += "set output '" + ImageFileName + "' ;";
        
        cout << "Wrinting ImageFile:  " << ImageFileName << endl;
    }

        PlotCommand += "plot \"" + DataFileNames[ 0 ] + "\"" + DataFormatStrings[ 0 ] + " title \"" + Headers[    1] + "\"" + LinesPointsString;

    for (IntS Col = 1; Col < NumLines; ++Col )  // first y col is #2 (gnuplot cols are one based) 
    {
        PlotCommand += "   , \"" + DataFileNames[Col] + "\"" + DataFormatStrings[Col] + " title \"" + Headers[Col+1] + "\"" + LinesPointsString;
    }

        PlotCommand += "\n";

    WriteToPipe(PlotCommand);

    return 0;
}








