///////////////////////////////////////////////////////////////////
//Name:          PlotWrapper.cpp
//Purpose:       Unison Plotter Wrapper
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Oct 7, 2011   Created
///////////////////////////////////////////////////////////////////


#include "Unison.h"
#include "PlotWrapper.h"
#include <stdio.h>

using namespace std;

PlotWrapper PLOT;

PlotWrapper::PlotWrapper(){
    DefaultLineConfig           = GetConfigLine();
    DefaultConstellationConfig  = GetConfigConstellation();
}

PlotWrapper::~PlotWrapper(){
}

///////////////////////////////////////////////////////////////////////////////////////////////////
PlotConfiguration   PlotWrapper::GetConfigLine            (){
    PlotConfiguration pconfig;

    pconfig.xaxisconfig.Mode            = PLOT_SCALE_ON_FIRST; //PLOT_AUTO_SCALE;
    pconfig.xaxisconfig.Label           = "";
    pconfig.xaxisconfig.Units           = "";
    pconfig.xaxisconfig.Multiplier      = 1.0;
    pconfig.xaxisconfig.Offset          = 0.0;
    pconfig.xaxisconfig.TotalTicks      = 10;
    pconfig.xaxisconfig.NumMajorTicks   = 6;
    pconfig.xaxisconfig.Width           = 0;
    pconfig.xaxisconfig.Precision       = -1;
    pconfig.xaxisconfig.Min             = UTL_VOID;
    pconfig.xaxisconfig.Max             = UTL_VOID;
    pconfig.xaxisconfig.DisplayAsLog    = false;
   
    pconfig.yaxisconfig.Mode            = PLOT_AUTO_SCALE; //PLOT_AUTO_SCALE;PLOT_SCALE_ON_FIRST;
    pconfig.yaxisconfig.Label           = "";
    pconfig.yaxisconfig.Units           = "";
    pconfig.yaxisconfig.Multiplier      = 1.0;
    pconfig.yaxisconfig.Offset          = 0.0;
    pconfig.yaxisconfig.TotalTicks      = 10;
    pconfig.yaxisconfig.NumMajorTicks   = 6;
    pconfig.yaxisconfig.Width           = 4;
    pconfig.yaxisconfig.Precision       = 3;
    pconfig.yaxisconfig.Min             = UTL_VOID;
    pconfig.yaxisconfig.Max             = UTL_VOID;
    pconfig.yaxisconfig.DisplayAsLog    = false;
    
    pconfig.dataconfig.Type             = LINE_PLOT;
    pconfig.dataconfig.Color            = -1;
    pconfig.dataconfig.Width            = 0;
    pconfig.dataconfig.Precision        = 3;
    pconfig.dataconfig.XAxisIndex       = 0;
    pconfig.dataconfig.YAxisIndex       = 0;
    pconfig.dataconfig.ZAxisIndex       = 0;
    pconfig.dataconfig.HistogramBinCount = 18;
    
    pconfig.plotconfig.Title            = "";
    pconfig.plotconfig.SubTitle         = "";
    pconfig.plotconfig.Type             = WAVEFORM_PLOT;
    pconfig.plotconfig.BGColor          = -1;
    pconfig.plotconfig.Persistence      = 1;
    pconfig.plotconfig.Legend           = PLOT_NO_LEGEND;
    pconfig.plotconfig.EnableVertGrid   = true;
    pconfig.plotconfig.EnableHorizGrid  = true;
    pconfig.plotconfig.SwapXandY        = false;
    
    pconfig.viewtype                    = PLOT_DEFAULT_VIEW;
    
    return(pconfig);
}


PlotConfiguration   PlotWrapper::GetConfigConstellation   (){
    PlotConfiguration pconfig;

    pconfig.xaxisconfig.Mode            = PLOT_AUTO_SCALE;
    pconfig.xaxisconfig.Label           = "In-Phase";
    pconfig.xaxisconfig.Units           = "";
    pconfig.xaxisconfig.Multiplier      = 1.0;
    pconfig.xaxisconfig.Offset          = 0.0;
    pconfig.xaxisconfig.TotalTicks      = 0;//16;
    pconfig.xaxisconfig.NumMajorTicks   = 0;//8;
    pconfig.xaxisconfig.Width           = 0;
    pconfig.xaxisconfig.Precision       = 2;
    pconfig.xaxisconfig.Min             = UTL_VOID;
    pconfig.xaxisconfig.Max             = UTL_VOID;
    pconfig.xaxisconfig.DisplayAsLog    = false;
   
    pconfig.yaxisconfig.Mode            = PLOT_AUTO_SCALE;
    pconfig.yaxisconfig.Label           = "Quadrature";
    pconfig.yaxisconfig.Units           = "";
    pconfig.yaxisconfig.Multiplier      = 1.0;
    pconfig.yaxisconfig.Offset          = 0.0;
    pconfig.yaxisconfig.TotalTicks      = 0 ;  //16;
    pconfig.yaxisconfig.NumMajorTicks   = 0;// 8;
    pconfig.yaxisconfig.Width           = 0;
    pconfig.yaxisconfig.Precision       = 2;
    pconfig.yaxisconfig.Min             = UTL_VOID;
    pconfig.yaxisconfig.Max             = UTL_VOID;
    pconfig.yaxisconfig.DisplayAsLog    = false;
    
    pconfig.dataconfig.Type             = PAIRS_CIRCLES_PLOT;
    pconfig.dataconfig.Color            = -1;
    pconfig.dataconfig.Width            = 1;
    pconfig.dataconfig.Precision        = 3;
    pconfig.dataconfig.XAxisIndex       = 0;
    pconfig.dataconfig.YAxisIndex       = 0;
    pconfig.dataconfig.ZAxisIndex       = 0;
    pconfig.dataconfig.HistogramBinCount = 18;

    pconfig.plotconfig.Title            = "Default";
    pconfig.plotconfig.SubTitle         = "";
    pconfig.plotconfig.Type             = WAVEFORM_PLOT;
    pconfig.plotconfig.BGColor          = -1;
    pconfig.plotconfig.Persistence      = 1;
    pconfig.plotconfig.Legend           = PLOT_NO_LEGEND;
    pconfig.plotconfig.EnableVertGrid   = false; //true;
    pconfig.plotconfig.EnableHorizGrid  = false; //true;
    pconfig.plotconfig.SwapXandY        = false;

    pconfig.viewtype = PLOT_DEFAULT_VIEW;

    return (pconfig);
}


PlotConfiguration   PlotWrapper::GetConfigText            (){
    PlotConfiguration pconfig;

    pconfig.dataconfig.Type = HTML_STRING;
   // pconfig.dataconfig.Color = -1;
   // pconfig.dataconfig.Width = 1;
    
  //  pconfig.plotconfig.Title = "Default";
  //  pconfig.plotconfig.SubTitle = "";
    pconfig.plotconfig.Type = HTML_PLOT;
   // pconfig.plotconfig.BGColor = -1;
    //pconfig.plotconfig.Legend = PLOT_NO_LEGEND;
    //pconfig.viewtype = PLOT_TEXT_VIEW;
   
    return (pconfig);
}


PlotConfiguration   PlotWrapper::GetConfigXY              (){
    PlotConfiguration pconfig;

    pconfig.dataconfig.Type = PAIRS_PLUSES_PLOT;
   // pconfig.dataconfig.Color = -1;
   // pconfig.dataconfig.Width = 1;
    
  //  pconfig.plotconfig.Title = "Default";
  //  pconfig.plotconfig.SubTitle = "";
    pconfig.plotconfig.Type = WAVEFORM_PLOT;
   // pconfig.plotconfig.BGColor = -1;
    //pconfig.plotconfig.Legend = PLOT_NO_LEGEND;
    //pconfig.viewtype = PLOT_TEXT_VIEW;
   
    return (pconfig);
}


PlotConfiguration   PlotWrapper::GetConfigLog             (){
    PlotConfiguration pconfig;

    pconfig.dataconfig.Type             = LINE_PLOT;
    pconfig.xaxisconfig.DisplayAsLog    = true;
    pconfig.xaxisconfig.TotalTicks      = 12;
    pconfig.xaxisconfig.NumMajorTicks   = 6;
    pconfig.yaxisconfig.TotalTicks      = 12;
    pconfig.yaxisconfig.NumMajorTicks   = 6;
    pconfig.yaxisconfig.Precision       = 4;

   // pconfig.dataconfig.Color = -1;
   // pconfig.dataconfig.Width = 1;
    
  //  pconfig.plotconfig.Title = "Default";
  //  pconfig.plotconfig.SubTitle = "";
    pconfig.plotconfig.Type = WAVEFORM_PLOT;
    //pconfig.plotconfig.Legend = PLOT_NO_LEGEND;
    //pconfig.viewtype = PLOT_TEXT_VIEW;
   
    return (pconfig);
}


PlotConfiguration   PlotWrapper::GetConfig3D              (){
    PlotConfiguration pconfig;
    pconfig.xaxisconfig.Label           = "x axis";
    pconfig.yaxisconfig.Label           = "y axis";
    pconfig.zaxisconfig.Label           = "z axis";
    pconfig.xaxisconfig.TotalTicks      = 12;
    pconfig.xaxisconfig.NumMajorTicks   = 6;
    pconfig.yaxisconfig.TotalTicks      = 12;
    pconfig.yaxisconfig.NumMajorTicks   = 6;
    pconfig.zaxisconfig.TotalTicks      = 12;
    pconfig.zaxisconfig.NumMajorTicks   = 6;
    pconfig.plotconfig.Type             = WAVEFORM_3D;
    pconfig.plotconfig.BGColor          = 16;   // Black
    pconfig.plotconfig.Legend           = PLOT_NO_LEGEND;
    pconfig.dataconfig.Type             = SURFACE_3D_PLOT;
//    pconfig.dataconfig.Color            = 2;    // Yellow
    pconfig.dataconfig.Color            = -1;   // Auto-color
    return (pconfig);
}


//////////////////////////////////////////////////////////////////////////////////////////////////
void    PlotWrapper::PrintSvType    (SV_TYPE the_type){
  switch(the_type)
   {
   case SV_TYPE_NONE:
        printf("SV TYPE NONE\n");
        break;
   case SV_INT:
        printf("SV INT\n");
        break;     
   case SV_UINT:
        printf("SV UINT\n");
        break; 
   case SV_FLOAT:
        printf("SV FLOAT\n");
        break; 
   case SV_BOOL:
        printf("SV BOOL\n");
        break; 
   case SV_STRING:
        printf("SV STRING\n");
        break;
   case SV_PIN:
        printf("SV PIN\n");
        break; 
   case SV_OBJECT:
        printf("SV OBJECT\n");
        break;
   case SV_ENUM:
        printf("SV ENUM\n");
        break; 
   case SV_ARRAY_OF:
        printf("SV ARRAY OF\n");
        break; 
   default:
        break;
   }
}
 


void    PlotWrapper::Basic          (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data,                          const PlotConfiguration &pconfig){
//Basic Line Plot
    if (RunTime.GetStorageData(workspace_name).GetSize() == 0)     //Constuctor for basic var is size=0....lets see if this works
    {
    //        printf("Storage data is empty for workspace: ");
    //        workspace_name.Print();
    //        printf("Adding it!\n");
        RunTime.GetStorageData(workspace_name).Resize(1);//SV_CONTENT_KEEP);
        RunTime.GetStorageData(workspace_name)[0]=IntS(-1);
    }
    
    PlotWS workspace; 

    int workspace_handle = RunTime.GetStorageData(workspace_name)[0].GetIntS();	
    if ( workspace_handle > -1 )
    {
        workspace = PlotWS::Find(workspace_handle);  
    }
   
    if (!workspace.IsShownAsTab()) // we created the ws, capture its handle for 
    {                         // subsequent runs
        workspace_handle = workspace.GetWorkspaceHandle();
        RunTime.GetStorageData(workspace_name)[0] = IntS(workspace_handle);
    }
    //Now we have the workspace
    //For the global storage "grid" identifier i'm going to tag the workspace and grid names together
    StringS grid_id_string = workspace_name + plot_name;
    
    DataPlot data_plot (plot_name);
    if (RunTime.GetStorageData(grid_id_string).GetSize() == 0)     //Constructor for basic var is size=0....lets see if this works
    {
//        printf("Storage data is empty for plot");
//        grid_id_string.Print();
//        printf("Adding it!\n");
        RunTime.GetStorageData(grid_id_string).Resize(1);//SV_CONTENT_KEEP);
        RunTime.GetStorageData(grid_id_string)[0]=IntS(-1);
    }
   
    int plot_handle = RunTime.GetStorageData(grid_id_string)[0].GetIntS();
    if (plot_handle > -1 ) 
    {
        data_plot = DataPlot::Find(plot_handle);
    }
  
//    // Configure the plot  (THIS RESULTS IN ERRORS HERE)
//    data_plot.ConfigureAxis(X_PLOT_AXIS, 0, pconfig.xaxisconfig);
//    data_plot.ConfigureAxis(Y_PLOT_AXIS, 0, pconfig.yaxisconfig);    
//    data_plot.ConfigureAxis(Z_PLOT_AXIS, 0, pconfig.zaxisconfig);    

    // Add to the filmstrip using the workspace name as the group
    if(!data_plot.IsInFinder())
    {
        data_plot.AddToFinder(workspace_name);
        workspace.AddPlot(data_plot); // add plot to workspace
    }

    // capture plot handle for subsequent runs
    plot_handle = data_plot.GetPlotHandle();
    RunTime.GetStorageData(grid_id_string)[0] = IntS(plot_handle);
    
    if ( plot_handle > -1 )  // always add data
    {
        // Configure the data
        data_plot.SetData( trace_name, data);

        data_plot.ConfigurePlot(pconfig.plotconfig);

        data_plot.ConfigureData(trace_name, pconfig.dataconfig);  //PlotDataConfig(LINE_PLOT) );

        // Configure the plot
        data_plot.ConfigureAxis(X_PLOT_AXIS, 0, pconfig.xaxisconfig);
        data_plot.ConfigureAxis(Y_PLOT_AXIS, 0, pconfig.yaxisconfig);    
        data_plot.ConfigureAxis(Z_PLOT_AXIS, 0, pconfig.zaxisconfig);    
    }

    if (workspace_handle > -1 && !workspace.IsShownAsTab() ) 
    {
        workspace.SetAsTab(workspace_name); // make a plotter tab in the TestTool
    }
     
//	workspace.SelectWorkspaceTab();  // make this tab visible
}



void    PlotWrapper::BasicHTML      (const StringS &workspace_name, const StringS &plot_name,                            const BasicVar &data,                          const PlotConfiguration &pconfig){
    if (RunTime.GetStorageData(workspace_name).GetSize() == 0)     //Constuctor for basic var is size=0....lets see if this works
    {
//        printf("Storage data is empty for workspace: ");
//        workspace_name.Print();
//        printf("Adding it!\n");
        RunTime.GetStorageData(workspace_name).Resize(1);//SV_CONTENT_KEEP);
        RunTime.GetStorageData(workspace_name)[0]=IntS(-1);
    }

    PlotWS workspace; 

    int workspace_handle = RunTime.GetStorageData(workspace_name)[0].GetIntS();	
    if ( workspace_handle > -1 )
    {
        workspace = PlotWS::Find(workspace_handle);  
    }

    if (!workspace.IsShownAsTab()) // we created the ws, capture its handle for 
    {                         // subsequent runs
        workspace_handle = workspace.GetWorkspaceHandle();
        RunTime.GetStorageData(workspace_name)[0] = IntS(workspace_handle);
    }
    
    //Now we have the workspace
    //For the global storage "grid" identifier i'm going to tag the workspace and grid names together
    StringS grid_id_string = workspace_name + plot_name;
    
    DataPlot data_plot (plot_name);
    if (RunTime.GetStorageData(grid_id_string).GetSize() == 0)     //Constuctor for basic var is size=0....lets see if this works
    {
//        printf("Storage data is empty for plot");
//        grid_id_string.Print();
//        printf("Adding it!\n");
        RunTime.GetStorageData(grid_id_string).Resize(1);//SV_CONTENT_KEEP);
        RunTime.GetStorageData(grid_id_string)[0]=IntS(-1);
    }
   
    int plot_handle = RunTime.GetStorageData(grid_id_string)[0].GetIntS();
    if (plot_handle > -1 ) 
    {
        data_plot = DataPlot::Find(plot_handle);
    }
  
    // Configure the plot
   // data_plot.ConfigureAxis(X_PLOT_AXIS, 0,pconfig.xaxisconfig); 
  //  data_plot.ConfigureAxis(Y_PLOT_AXIS, 0, pconfig.yaxisconfig);    

    if(!data_plot.IsInFinder())
    {
        data_plot.AddToFinder(workspace_name);
        workspace.AddPlot(data_plot); // add plot to workspace
    }

    // capture plot handle for subsequent runs
    plot_handle = data_plot.GetPlotHandle();
    RunTime.GetStorageData(grid_id_string)[0] = IntS(plot_handle);
    
    //What did we pass in here????
    SV_TYPE data_type = data.GetType();
//    PrintSvType(data_type);

    if ( plot_handle > -1 )  // always add data
    {
        data_plot.ConfigurePlot(pconfig.plotconfig);

        // Configure the data
        data_plot.SetData( plot_name, data);
        data_plot.ConfigureData(plot_name, pconfig.dataconfig);  //PlotDataConfig(LINE_PLOT) );
    }

    if (workspace_handle > -1 && !workspace.IsShownAsTab() ) 
    {
        workspace.SetAsTab(workspace_name); // make a plotter tab in the TestTool
    }
     
//    workspace.SelectWorkspaceTab();  // make this tab visible
}
 
 
void    PlotWrapper::BasicXY        (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &datax,  const BasicVar &datay, const PlotConfiguration &pconfig){
/*
 * Basic XY plot (2x M1D)
 */



    Basic (workspace_name, plot_name, trace_name, datax, pconfig);
}


void    PlotWrapper::BasicXY        (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &dataxy,                        const PlotConfiguration &pconfig){
/*
 * Basic XY plot (M2D)
 */
    Basic (workspace_name, plot_name, trace_name, dataxy, pconfig);
}




void    PlotWrapper::BasicLog       (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &dataxy,                        const PlotConfiguration &pconfig){
/*
 * Basic Log plot
 */


    Basic (workspace_name, plot_name, trace_name, dataxy, pconfig);
}


void    PlotWrapper::Basic3D        (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &dataxyz,                       const PlotConfiguration &pconfig){
/*
 * Basic 3D plot
 */

    Basic (workspace_name, plot_name, trace_name, dataxyz, pconfig);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void    PlotWrapper::TimeArray      (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data, const FloatS &FS){
/*
 * Time Domain plot
 */

/*
 * Driver math for calculating the axis scaling
 * (Value * Multiplier)/Units + Offset
 */ 

    PlotConfiguration pconfig = GetConfigLine();
    
    // Calculate the unit prefix from the incoming sampling rate
    StringS unitPrefix = calculateScale(1./FS);

    // Override the defaults
    if (unitPrefix != ""){
        pconfig.xaxisconfig.Units       = unitPrefix + "s";
        pconfig.xaxisconfig.Label       = "Time";
        pconfig.xaxisconfig.Multiplier  = 1./FS;
        pconfig.xaxisconfig.Offset      = 0.0;
    }
    pconfig.xaxisconfig.Precision = 4;

    // Get SV unit field (if the user programmed it) and use it to label the y-axis
    StringS yUnits = getSvUnits(data);
    if (yUnits == "")
        pconfig.yaxisconfig.Label = "Volts";
    else
        pconfig.yaxisconfig.Label = yUnits;

    pconfig.plotconfig.Title = plot_name;
    pconfig.plotconfig.SubTitle = "";

    Basic(workspace_name, plot_name, trace_name, data, pconfig);
}


void    PlotWrapper::Constellation  (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data, const BoolS trajectory ){
    PlotConfiguration pconfig 	= GetConfigConstellation();
    pconfig.plotconfig.Title 	= plot_name;
    pconfig.plotconfig.SubTitle = "";
    
    if(trajectory)
    {
       pconfig.dataconfig.Type = PAIRS_LINE_PLOT;
       StringS new_trace_name = trace_name + " w/trajectory";
       Basic(workspace_name,plot_name,new_trace_name,data,pconfig);
    }
   
    pconfig.dataconfig.Type = PAIRS_PLUSES_PLOT;
    Basic(workspace_name, plot_name, trace_name, data, pconfig);
}


void    PlotWrapper::Spectrum       (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data, const FloatS &fourier_freq, const FloatS &freq_offset){
/*
 * Driver math for calculating the axis scaling
 * (Value * Multiplier)/Units + Offset
 */

	PlotConfiguration pconfig = GetConfigLine();

    //Override the defaults 
    pconfig.xaxisconfig.Label 		= "Frequency";
    pconfig.xaxisconfig.Units 		= "MHz";
    pconfig.xaxisconfig.Multiplier 	= fourier_freq;
    pconfig.xaxisconfig.Offset 		= freq_offset/1e6;
    pconfig.xaxisconfig.Precision 	= 4;
    pconfig.yaxisconfig.Precision 	= 4;
    
    // Get SV unit field (if the user programmed it) and use it to label the y-axis
    StringS yUnits = getSvUnits(data);
    if (yUnits == "")
        pconfig.yaxisconfig.Label = "Amplitude";
    else
        pconfig.yaxisconfig.Label = yUnits;
    
    pconfig.plotconfig.Title 	= plot_name;
    pconfig.plotconfig.SubTitle = "";

    Basic(workspace_name, plot_name, trace_name, data, pconfig);
}
 

void    PlotWrapper::Text           (const StringS &workspace_name, const StringS &plot_name, const StringS &text_data){
   PlotConfiguration pconfig = GetConfigText();
   BasicHTML(workspace_name, plot_name, text_data, pconfig);
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
StringS PlotWrapper::getSvUnits     (const BasicVar &data){
// Pull the SV units out of a BasicVar


    SV_TYPE sv_type = data.GetType();

    if (sv_type == UTL::SV_FLOAT){
    if (data.GetConfig() == SV_ARRAY_S1D)
        return(data.GetFloatS1D().GetUnits());
    if (data.GetConfig() == SV_ARRAY_S2D)
        return(data.GetFloatS2D().GetUnits());
    if (data.GetConfig() == SV_ARRAY_M1D)
        return(data.GetFloatM1D().GetUnits());
    if (data.GetConfig() == SV_ARRAY_M2D)
        return(data.GetFloatM2D().GetUnits());
	}

	return("");
}


StringS PlotWrapper::calculateScale (FloatS value){
// Determine best axis scale factor from a given frequency

    if(value >= 1e12)
        return ("T");
    else if(value >= 1000000000.0)
        return ("G");
    else if(value >= 1000000.0)
        return ("M");
    else if(value >= 1000.0)
        return ("k");
    else if(value >= 1.0)
        return ("");
    else if(value >= 1e-5)
        return ("m");
    else if(value >= 1e-8)
        return ("u");
    else if(value >= 1e-11)
        return ("n");
    else if(value >= 1e-14)
        return ("p");
    else if(value > 1e-17)
        return ("f");
    else
        return ("");
}
void    PlotWrapper::ClearText      (const StringS &workspace_name, const StringS &plot_name){
//Clear all the text, keep the formatting. If it doesnt exist, DONT create it


  if (RunTime.GetStorageData(workspace_name).GetSize() == 0)     //Constuctor for basic var is size=0....lets see if this works
    {
        fprintf(stderr, "PlotWrapper::ClearText -> Plot Doesnt Exist!\n");
        return;
    }

    PlotWS workspace; 

    int workspace_handle = RunTime.GetStorageData(workspace_name)[0].GetIntS();	
    if ( workspace_handle > -1 )
    {
      workspace = PlotWS::Find(workspace_handle);  
    }else
    {
        fprintf(stderr, "PlotWrapper::ClearText -> Workspace not found\n");
        return;
    
    }


    
    //Now we have the workspace
    //For the global storage "grid" identifier i'm going to tag the workspace and grid names together
    StringS grid_id_string = workspace_name + plot_name;
    
    DataPlot data_plot (plot_name);
    if (RunTime.GetStorageData(grid_id_string).GetSize() == 0)     //Constuctor for basic var is size=0....lets see if this works
    {
        fprintf(stderr, "PlotWrapper::ClearText -> Data is already empty\n");
        return;
    }
   
    int plot_handle = RunTime.GetStorageData(grid_id_string)[0].GetIntS();
    if (plot_handle > -1 ) 
    {
      data_plot = DataPlot::Find(plot_handle);
    }
    else
    {
        fprintf(stderr, "PlotWrapper::ClearText -> Data not found\n");
        return;
    
    }
  
    // capture plot handle for subsequent runs
    plot_handle = data_plot.GetPlotHandle();
    if ( plot_handle > -1 )  // always add data
    {
        // Configure the data
        data_plot.RemoveData(plot_name, false); //keep config
 
    }

  

}
StringS PlotWrapper::GetText        (const StringS &workspace_name, const StringS &plot_name){
    if (RunTime.GetStorageData(workspace_name).GetSize() == 0)    
    {
        fprintf(stderr, "PlotWrapper::GetText -> Plot Doesnt Exist!\n");
        return("");
    }

    PlotWS workspace; 
    int workspace_handle = RunTime.GetStorageData(workspace_name)[0].GetIntS();	
    if ( workspace_handle > -1 )
    {
      workspace = PlotWS::Find(workspace_handle);  
    }else
    {
        fprintf(stderr, "PlotWrapper::GetText -> Workspace not found\n");
        return("");
    }

    //Now we have the workspace
    //For the global storage "grid" identifier i'm going to tag the workspace and grid names together
    StringS grid_id_string = workspace_name + plot_name;
    
    DataPlot data_plot (plot_name);
    if (RunTime.GetStorageData(grid_id_string).GetSize() == 0)     //Constuctor for basic var is size=0....lets see if this works
    {
        fprintf(stderr, "PlotWrapper::GetText -> Data empty\n");
        return("");
    }
   
    int plot_handle = RunTime.GetStorageData(grid_id_string)[0].GetIntS();
    if (plot_handle > -1 ) 
    {
      data_plot = DataPlot::Find(plot_handle);
    }
    else
    {
        fprintf(stderr, "PlotWrapper::GetText -> Data not found\n");
        return("");
    }
  
    // capture plot handle 
    plot_handle = data_plot.GetPlotHandle();
    if ( plot_handle > -1 )  
    {
        BasicVar datavar;
    //TODO: Add more error checking
        if(data_plot.GetNumData())  //Check to make sure we have some data. 
        {
            datavar = data_plot.GetData(plot_name);
            if(datavar == UTL_VOID)
                return("");
            StringS thestring = datavar.GetStringS();
            
            return(thestring); //Get the data!
        }
        else
            return("");
 
    }

    return("");


}
void    PlotWrapper::AddTextHeader  (const StringS &workspace_name, const StringS &plot_name, const StringS &header_text, TextHeadingLevel lvl ){
    StringS ExistingText = GetText(workspace_name, plot_name);
    StringS HeadingTagBegin, HeadingTagEnd;
    switch(lvl)
    {
        case H1:
            HeadingTagBegin = "<H1>";
            HeadingTagEnd   = "</H1>";
            break;
        case H2:
            HeadingTagBegin = "<H2>";
            HeadingTagEnd   = "</H2>";
            break;
        case H3:
            HeadingTagBegin = "<H3>";
            HeadingTagEnd   = "</H3>";
            break;
        case H4:
            HeadingTagBegin = "<H4>";
            HeadingTagEnd   = "</H4>";
            break;
        case H5:
            HeadingTagBegin = "<H5>";
            HeadingTagEnd   = "</H5>";
            break;
        case H6:
            HeadingTagBegin = "<H6>";
            HeadingTagEnd   = "</H6>";
            break;
        default:
            HeadingTagBegin = "<H6>";
            HeadingTagEnd   = "</H6>";
    
            break;
    
    }
    
    
    ExistingText+=HeadingTagBegin+header_text+HeadingTagEnd;
    Text(workspace_name, plot_name, ExistingText);


}
       
        
