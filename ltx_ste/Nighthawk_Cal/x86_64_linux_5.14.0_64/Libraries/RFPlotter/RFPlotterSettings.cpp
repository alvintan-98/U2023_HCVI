#include "RFPlotterSettings.h"



#if 0
typedef struct
{
     PlotAxisConfig axisconfig; 
     PlotDataConfig dataconfig;
     PlotConfig     plotconfig;
     
     PLOT_VIEW_TYPE viewtype;
     
}  PlotConfiguration;
#endif

 

void SetupPlotConfigConstellation(PlotConfiguration &BasicLinePlot)
{
    BasicLinePlot.xaxisconfig.Mode = PLOT_AUTO_SCALE;
    BasicLinePlot.xaxisconfig.Label = "In-Phase";
    BasicLinePlot.xaxisconfig.Units = "";
    BasicLinePlot.xaxisconfig.Multiplier = 1.0;
    BasicLinePlot.xaxisconfig.Offset = 0.0;
    BasicLinePlot.xaxisconfig.TotalTicks = 0;//16;
    BasicLinePlot.xaxisconfig.NumMajorTicks = 0;//8;
    BasicLinePlot.xaxisconfig.Width = 0;
    BasicLinePlot.xaxisconfig.Precision = 2;
    BasicLinePlot.xaxisconfig.Min = UTL_VOID;
    BasicLinePlot.xaxisconfig.Max = UTL_VOID;
    BasicLinePlot.xaxisconfig.DisplayAsLog = false;
   
    BasicLinePlot.yaxisconfig.Mode = PLOT_AUTO_SCALE;
    BasicLinePlot.yaxisconfig.Label = "Quadrature";
    BasicLinePlot.yaxisconfig.Units = "";
    BasicLinePlot.yaxisconfig.Multiplier = 1.0;
    BasicLinePlot.yaxisconfig.Offset = 0.0;
    BasicLinePlot.yaxisconfig.TotalTicks = 0 ;  //16;
    BasicLinePlot.yaxisconfig.NumMajorTicks = 0;// 8;
    BasicLinePlot.yaxisconfig.Width = 0;
    BasicLinePlot.yaxisconfig.Precision = 2;
    BasicLinePlot.yaxisconfig.Min = UTL_VOID;
    BasicLinePlot.yaxisconfig.Max = UTL_VOID;
    BasicLinePlot.yaxisconfig.DisplayAsLog = false;
    
    BasicLinePlot.dataconfig.Type = PAIRS_PLUSES_PLOT;
    BasicLinePlot.dataconfig.Color = -1;
    BasicLinePlot.dataconfig.Width = 1;
    BasicLinePlot.dataconfig.Precision = 3;
    BasicLinePlot.dataconfig.XAxisIndex = 0;
    BasicLinePlot.dataconfig.YAxisIndex = 0;
    BasicLinePlot.dataconfig.ZAxisIndex = 0;
    BasicLinePlot.dataconfig.HistogramBinCount = 18;
    
    
    BasicLinePlot.plotconfig.Title = "Default";
    BasicLinePlot.plotconfig.SubTitle = "";
    BasicLinePlot.plotconfig.Type = WAVEFORM_PLOT;
    BasicLinePlot.plotconfig.BGColor = -1;
    BasicLinePlot.plotconfig.Persistence = 1;
    BasicLinePlot.plotconfig.Legend = PLOT_NO_LEGEND;
    BasicLinePlot.plotconfig.EnableVertGrid = false; //true;
    BasicLinePlot.plotconfig.EnableHorizGrid = false; //true;
    BasicLinePlot.plotconfig.SwapXandY = false;
    
    BasicLinePlot.viewtype = PLOT_DEFAULT_VIEW;
    

}
void SetupPlotConfigBasicLine(PlotConfiguration &BasicLinePlot)
{
    BasicLinePlot.xaxisconfig.Mode = PLOT_AUTO_SCALE;
    BasicLinePlot.xaxisconfig.Label = "Time LOG";
    BasicLinePlot.xaxisconfig.Units = "";
    BasicLinePlot.xaxisconfig.Multiplier = 1.0;
    BasicLinePlot.xaxisconfig.Offset = 1.0;
    BasicLinePlot.xaxisconfig.TotalTicks = 16;
    BasicLinePlot.xaxisconfig.NumMajorTicks = 8;
    BasicLinePlot.xaxisconfig.Width = 0;
    BasicLinePlot.xaxisconfig.Precision = 2;
    BasicLinePlot.xaxisconfig.Min = UTL_VOID;
    BasicLinePlot.xaxisconfig.Max = UTL_VOID;
    BasicLinePlot.xaxisconfig.DisplayAsLog = true;
   
    BasicLinePlot.yaxisconfig.Mode = PLOT_AUTO_SCALE;
    BasicLinePlot.yaxisconfig.Label = "Voltage";
    BasicLinePlot.yaxisconfig.Units = "";
    BasicLinePlot.yaxisconfig.Multiplier = 1.0;
    BasicLinePlot.yaxisconfig.Offset = 0.0;
    BasicLinePlot.yaxisconfig.TotalTicks = 16;
    BasicLinePlot.yaxisconfig.NumMajorTicks = 8;
    BasicLinePlot.yaxisconfig.Width = 0;
    BasicLinePlot.yaxisconfig.Precision = 2;
    BasicLinePlot.yaxisconfig.Min = UTL_VOID;
    BasicLinePlot.yaxisconfig.Max = UTL_VOID;
    BasicLinePlot.yaxisconfig.DisplayAsLog = false;
    
    BasicLinePlot.dataconfig.Type = LINE_PLOT;
    BasicLinePlot.dataconfig.Color = -1;
    BasicLinePlot.dataconfig.Width = 0;
    BasicLinePlot.dataconfig.Precision = 3;
    BasicLinePlot.dataconfig.XAxisIndex = 0;
    BasicLinePlot.dataconfig.YAxisIndex = 0;
    BasicLinePlot.dataconfig.ZAxisIndex = 0;
    BasicLinePlot.dataconfig.HistogramBinCount = 18;
    
    
    BasicLinePlot.plotconfig.Title = "Default";
    BasicLinePlot.plotconfig.SubTitle = "";
    BasicLinePlot.plotconfig.Type = WAVEFORM_PLOT;
    BasicLinePlot.plotconfig.BGColor = -1;
    BasicLinePlot.plotconfig.Persistence = 1;
    BasicLinePlot.plotconfig.Legend = PLOT_NO_LEGEND;
    BasicLinePlot.plotconfig.EnableVertGrid = true;
    BasicLinePlot.plotconfig.EnableHorizGrid = true;
    BasicLinePlot.plotconfig.SwapXandY = false;
    
    BasicLinePlot.viewtype = PLOT_DEFAULT_VIEW;
    

}


void AddPlot( const BasicVar &myvar, const StringS &varname, PlotConfiguration pconfig )
{
  // workspace, plot persistance aids
  //init_simp_plot();
  
   if (RunTime.GetStorageData(PLOTLIB_NAME).GetSize() <  PLOTLIB_MAX )
    {
      RunTime.GetStorageData(PLOTLIB_NAME).Resize(PLOTLIB_MAX);
      for ( int ii = 0; ii<PLOTLIB_MAX; ii++ )
        RunTime.GetStorageData(PLOTLIB_NAME)[ii] = IntS(-1);
    }
    
  PlotWS myws;  // create seed workspace
    
  // create and or reuse workspace 
  int ws_handle = RunTime.GetStorageData(PLOTLIB_NAME)[PLOTLIB_WS1].GetIntS();	
  if ( ws_handle > -1 )
    {
      myws = PlotWS::Find(ws_handle);  // find the existing ws and make it our own
    }
   
  if (!myws.IsShownAsTab()) // we created the ws, capture its handle for 
    {                         // subsequent runs
      ws_handle = myws.GetWorkspaceHandle();
      RunTime.GetStorageData(PLOTLIB_NAME)[PLOTLIB_WS1] = IntS(ws_handle);
    }
   
  DataPlot myplot ("SimpPlot"); // create seed plot
   
  int plot_handle = RunTime.GetStorageData(PLOTLIB_NAME)[PLOTLIB_PLOT1].GetIntS();
  if (plot_handle > -1 ) // create and or reuse plot
    {
      myplot = DataPlot::Find(plot_handle);
    }
  
  if (1)  //!myplot.IsInFinder())  // its empty, install configuration
    {   
      // Configure the plot
      //PlotAxisConfig xa= pconfig.xaxisconfig;  //( PLOT_NO_AUTO_SCALE );// PLOT_SCALE_ON_FIRST
      //xa.SetTicks(8,4);
      myplot.ConfigureAxis(X_PLOT_AXIS, 0,pconfig.xaxisconfig);// xa);
      //PlotAxisConfig ya=pconfig.yaxisconfig;   //( PLOT_SCALE_ON_FIRST );
     // ya.SetTicks(8,4);
      myplot.ConfigureAxis(Y_PLOT_AXIS, 0, pconfig.yaxisconfig);   //ya);

if(!myplot.IsInFinder())
{
      myplot.AddToFinder("simp_plot"); // make it show up in the filmstrip
  
      myws.AddPlot(myplot); // add plot to workspace
      
      DataPlot junks("junkplot");
     junks.AddToFinder("junk");
       myws.AddPlot(junks); // add plot to workspace777
      }

      // capture plot handle for subsequent runs
      plot_handle = myplot.GetPlotHandle();
      RunTime.GetStorageData(PLOTLIB_NAME)[PLOTLIB_PLOT1] = IntS(plot_handle);
    }

  if ( plot_handle > -1 )  // always add data
    {
      // Configure the data
      myplot.SetData( varname, myvar );
      myplot.ConfigurePlot(pconfig.plotconfig);

      myplot.ConfigureData(	varname, pconfig.dataconfig);  //PlotDataConfig(LINE_PLOT) );
    }

  if (ws_handle > -1 && !myws.IsShownAsTab() ) 
    {
      myws.SetAsTab("simp_ws"); // make a plotter tab in the TestTool
    }
     
  myws.SelectWorkspaceTab();  // make this tab visible 
}

