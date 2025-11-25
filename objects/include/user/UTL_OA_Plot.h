#pragma once

#include "UnisonVars.h"

namespace UTL
{
    /** @file
    @brief Defines Plot object APIs */
    /** @defgroup Plot Plot
    @{
    @ingroup ObjectAccess 
    
    @par Description
     
    The <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_TestTool">Test Tool</a>            
    DataAnalysis tab can display multiple plot workspaces.
    Each workspace tab can display up to 9 different plots. Each plot can
    contain multiple data sets.
            
    The plot APIs allow the creation of workspaces and adding plots to them.
    
    */
     /** @defgroup PlotEnums Plot Enums and Structs
    @{
    @ingroup Plot
    */
   // Plot Enums

    /** Defines the plot initial view **/
    enum PLOT_VIEW_TYPE
    {
        PLOT_DEFAULT_VIEW,    ///< Default view for the type
        PLOT_TEXT_VIEW,       ///< HTML view, default for text type
        PLOT_SHEET_VIEW,      ///< Spreadsheet view
        PLOT_WAVE_VIEW,       ///< Waveform view, default for wave type
        MAX_PLOT_VIEW_TYPE    ///< Enum to mark the end of the list
    };

    /** Enables and places the legend **/
    enum PLOT_LEGEND
    {
        PLOT_NO_LEGEND,          ///< Disable legend
        PLOT_LEGEND_TOP,         ///< Show legend at top
        PLOT_LEGEND_BOT,         ///< Show legend at bottom
        PLOT_LEGEND_LEFT,        ///< Show legend at left side
        PLOT_LEGEND_RIGHT,       ///< Show legend at right side
	PLOT_LEGEND_TOP_LEFT,    ///< Show legend at inside top left
	PLOT_LEGEND_TOP_RIGHT,   ///< Show legend at inside top right  
	PLOT_LEGEND_BOT_LEFT,    ///< Show legend at inside bottom left 
	PLOT_LEGEND_BOT_RIGHT,   ///< Show legend at inside bottom right
        MAX_PLOT_LEGEND          ///< Enum to mark the end of the list 
    };

    /** Axis mode setting  **/
    enum PLOT_AXIS_MODE
    {
        PLOT_SCALE_ON_FIRST,   ///< Scale on first data then keep scale
        PLOT_AUTO_SCALE,       ///< Always auto scale
        PLOT_NO_AUTO_SCALE,    ///< Scale info passed in
        MAX_PLOT_AXIS_MODE     ///< Enum to mark the end of the list 
    };

    /** Overall Plot type **/
    enum PLOT_BASIC_TYPE
    {
        DEFAULT_BASIC_TYPE,   ///< Used to infer from data display type
        WAVEFORM_PLOT,        ///< Scatter, Line, Step, XY, and Pairs
        WAVEFORM_HISTOGRAM,   ///< Histogram - not compatible with others
        WAVEFORM_3D,          ///< Scatter, Surface, Contour, etc.
        TEXT_PLOT,            ///< Integer, unsigned, float, and string
        HTML_PLOT,            ///< HTML formatted strings
        MAX_PLOT_BASIC_TYPE   ///< Enum to mark the end of the list 
    };

    /** Definition of plot axis types **/
    enum PLOT_AXIS
    {
        X_PLOT_AXIS,          ///< X or horizontal axis
        Y_PLOT_AXIS,          ///< Y or vertical axis
        Z_PLOT_AXIS,          ///< Z or third dimension axis
        MAX_PLOT_AXIS         ///< Enum to mark the end of the list 
    };

    /** Data display selection **/
    enum PLOT_DISPLAY_TYPE
    {
        DEFAULT_PLOT_TYPE,         ///< Use the default for the basic type
        SCATTER_PLOT,              ///< Waveform: Scatter 
        LINE_PLOT,                 ///< Waveform: Line
        LINE_SCATTER_PLOT,         ///< Waveform: Line + points 
        STEP_PLOT,                 ///< Waveform: Step
        PAIRS_PLUSES_PLOT,         ///< Waveform: Pairs with pluses
        PAIRS_CIRCLES_PLOT,        ///< Waveform: Pairs with circles
        PAIRS_LINE_PLOT,           ///< Waveform: Pairs with lines
        PAIRS_LINE_PLUSES_PLOT,    ///< Waveform: Pairs with lines + pluses
        PAIRS_LINE_CIRCLES_PLOT,   ///< Waveform: Pairs with lines + circles
        SPECTRUM_PLOT,             ///< Waveform: Spectrum
        HISTOGRAM_PLOT,            ///< Waveform: Histogram
        SCATTER_3D_PLOT,           ///< Waveform: 3D Scatter
        SURFACE_3D_PLOT,           ///< Waveform: 3D Surface
        BINARY_RADIX,              ///< Text: Binary integer / unsigned
        OCTAL_RADIX,               ///< Text: Octal integer / unsigned
        DECIMAL_RADIX,             ///< Text: Decimal integer / unsigned
        HEX_RADIX,                 ///< Text: Hexadecimal integer / unsigned
        SCIENTIFIC_FORMAT,         ///< Text: Scientific float
        ENGINEERING_FORMAT,        ///< Text: Engineering format with units
        VARIABLE_WIDTH,            ///< Text: Variable width string
        FIXED_WIDTH,               ///< Text: Fixed width string
        HTML_STRING,               ///< Text: HTML formatted string
        MAX_PLOT_DISPLAY_TYPE      ///< Enum to mark the end of the list 
    };

    /** Used to configure Plot object **/
    /** @brief Struct used for @ref DataPlotAPIs "DataPlot" DataAnalysis workspace plots */
    struct PlotConfig
    {
        StringS Title;          ///< Plot title (Default: "")
        StringS SubTitle;       ///< Plot sub-title (Default: "")
        PLOT_BASIC_TYPE Type;   ///< Overall display type (Default: DEFAULT_BASIC_TYPE)
        int BGColor;            ///< Alternative background (Default:-1)
        int Persistence;        ///< Limited persistence number (Default: 1)
        PLOT_LEGEND Legend;     ///< Legend setting (Default: PLOT_LEGEND_TOP)
        bool EnableVertGrid;    ///< Vertical grid at Axis majors (Default: true)
        bool EnableHorizGrid;   ///< Horizontal grid at Axis majors (Default: true)
        bool SwapXandY;         ///< Display X data on Y axis and vice versa

        /**
	@par Synopsis
	
	- PlotConfig myPlotConfig(title, subtitle, type);
	
	@par Description
	
	Constructor initializing the object with specified values.

	@starttable 
          @startrow
             @header{ Argument }
	     @header{ In/Out }
             @header{ Description }
          @endrow
          @startrow
             @cell{ title }
	     @cell{ I }
             @cell{ Title for plot. }
          @endrow	  
          @startrow
             @cell{ subtitle }
	     @cell{ I }
             @cell{ Subtitle for plot. }
          @endrow	  
          @startrow
             @cell{ type }
	     @cell{ I }
             @cell{ Type of plot. }
          @endrow	  
    	@endtable
	@par <!-- line feed for readability -->
	**/
        PlotConfig(         const StringS &title = "",       // Title for plot
                            const StringS &subtitle = "",    // Subtitle for plot
                            PLOT_BASIC_TYPE type = DEFAULT_BASIC_TYPE); // Type of Plot

        /** 
	@par Synopsis
	
	- Plot Config myPlotConfig.SetupWF(legend, ena_vert_grid, ena_horiz_grid);
	
	@par Description
	
	Enables programming additional settings for a waveform plot.
        
	@starttable 
          @startrow
             @header{ Argument }
	     @header{ In/Out }
             @header{ Description }
          @endrow
          @startrow
             @cell{ legend }
	     @cell{ I }
             @cell{ Legend setting. }
          @endrow	  
          @startrow
             @cell{ ena_vert_grid }
	     @cell{ I }
             @cell{ Enables vertical grid setting; true or false (Default: true). }
          @endrow	  
          @startrow
             @cell{ ena_horiz_grid }
	     @cell{ I }
             @cell{ Enables horizontal grid setting; true or false (Default: true). }
          @endrow	  
    	@endtable
	@par <!-- line feed for readability -->
        */
        void SetupWF(       PLOT_LEGEND legend,          // Legend setting
                            bool ena_vert_grid = true,   // vertical grid setting 
                            bool ena_horiz_grid = true); // Horizontal grid setting
			    
    };

    /** Used to configure data within DataPlot object **/
    struct PlotDataConfig
    {
        PLOT_DISPLAY_TYPE Type;    ///< Data stream type (Default: DEFAULT_PLOT_TYPE)
        int Color;                 ///< Color number or -1 for auto select (Default: -1)
        int Width;                 ///< Fixed width value or 0 for auto (Default: 0)
        int Precision;             ///< Precision if applicable (Default: 3)
        int XAxisIndex;            ///< Index into X axis array (Default: 0)
        int YAxisIndex;            ///< Index into Y axis array (Default: 0)
        int ZAxisIndex;            ///< Index into Z axis array (Default: 0)
        int HistogramBinCount;     ///< Number of bins to use for Histogram plot

        /** 
	@par Synopsis
	
	- PlotDataConfig myPlotDataConfig(type, color, precision, x_axis, y_axis, _z_axis);
	
	@par Description
	
	Constructor initializing the object with specified values.

	@starttable 
          @startrow
             @header{ Argument }
	     @header{ In/Out }
             @header{ Description }
          @endrow
          @startrow
             @cell{ type }
	     @cell{ I }
             @cell{ Type of Plot }
          @endrow	  
          @startrow
             @cell{ color }
	     @cell{ I }
             @cell{ Color number or -1 for auto select (Default: -1). }
          @endrow	  
          @startrow
             @cell{ precision }
	     @cell{ I }
             @cell{ Precision if applicable (Default: 3). }
          @endrow	  
          @startrow
             @cell{ x_axis }
	     @cell{ I }
             @cell{ Index into X axis array (Default: 0). }
          @endrow	  
          @startrow
             @cell{ y_axis }
	     @cell{ I }
             @cell{ Index into Y axis array (Default: 0) }
          @endrow	  
          @startrow
             @cell{ z_axis }
	     @cell{ I }
             @cell{ Index into Z axis array (Default: 0). }
          @endrow	  
    	@endtable
	@par <!-- line feed for readability -->
        */
        PlotDataConfig( PLOT_DISPLAY_TYPE type = DEFAULT_PLOT_TYPE, // Type of Plot
                        int color = -1,     // Color number or -1 for auto select (Default: -1)
                        int precision = 3,  // Precision if applicable (Default: 3)
                        int x_axis = 0,     // Index into X axis array (Default: 0)
                        int y_axis = 0,     // Index into Y axis array (Default: 0)
                        int z_axis = 0);    // Index into Z axis array (Default: 0)
    };

    /** Used to define axis display **/
    struct PlotAxisConfig
    {
        PLOT_AXIS_MODE Mode;       ///< Axis mode, Auto scaling (Default: PLOT_SCALE_ON_FIRST)
        StringS Label;             ///< Label for axis (Default: "")
        StringS Units;             ///< Unit string for axis (Default: "")
        FloatS Multiplier;         ///< Used to scale (Default: 1.0)
        FloatS Offset;             ///< Offset added to axis
        int TotalTicks;            ///< Overall number of ticks (Default: 16)
        int NumMajorTicks;         ///< Number of major steps along scale (Default: 8)
        int Width;                 ///< Value label width (Default: 0)
        int Precision;             ///< Value label precision (Default: 2)
        FloatS Min;                ///< Min value for non autoscale (Default: UTL_VOID)
        FloatS Max;                ///< Max value for non autoscale (Default: UTL_VOID)
        bool DisplayAsLog;         ///< Display axis logarithmically

	/** 
	@par Synopsis
	
	- PlotAxisConfig myPlotAxisConfig(mode, label, units, multiplier);
	
	@par Description
	
	Constructor initializing the object with specified values.
        
	@starttable 
          @startrow
             @header{ Argument }
	     @header{ In/Out }
             @header{ Description }
          @endrow
          @startrow
             @cell{ mode }
	     @cell{ I }
             @cell{ Type of Axis mode. }
          @endrow	  
          @startrow
             @cell{ label }
	     @cell{ I }
             @cell{ Label for axis (Default: "".) }
          @endrow	  
          @startrow
             @cell{ units }
	     @cell{ I }
             @cell{ Unit string for axis (Default: ""). }
          @endrow	  
          @startrow
             @cell{ multiplier }
	     @cell{ I }
             @cell{ Multiplier Used to scale (Default: 1.0). }
          @endrow	  
    	@endtable
	@par <!-- line feed for readability -->
        */
        PlotAxisConfig(     PLOT_AXIS_MODE mode = PLOT_SCALE_ON_FIRST, // Type of Axis mode
                            const StringS &label = "",        // Label for axis (Default: "")
                            const StringS &units = "",        // Unit string for axis (Default: "")
                            const FloatS &multiplier = 1.0); // Used to scale (Default: 1.0)

	/** 
	@par Synopsis
	
	- myPlotAxisConfig.SetTicks(number_ticks, num_major_ticks);
	
	@par Description
	
	Function to set axis ticks
	
	@starttable 
          @startrow
             @header{ Argument }
	     @header{ In/Out }
             @header{ Description }
          @endrow
          @startrow
             @cell{ number_ticks }
	     @cell{ I }
             @cell{ Overall number of ticks along scale. }
          @endrow	  
          @startrow
             @cell{ num_major_ticks }
	     @cell{ I }
             @cell{ Number of major steps along scale. }
          @endrow	  
    	@endtable
	@par <!-- line feed for readability -->
        */
        void SetTicks(      int number_ticks,     // Overall number of ticks 
                            int num_major_ticks); // Number of major steps along scale 

	/** 
	@par Synopsis
	
	- myPlotAxisConfig.SetScale(min, max);
	
	@par Description
	
	Function to set axis scale
	
	@starttable 
          @startrow
             @header{ Argument }
	     @header{ In/Out }
             @header{ Description }
          @endrow
          @startrow
             @cell{ min }
	     @cell{ I }
             @cell{ Minimum value for range. }
          @endrow	  
          @startrow
             @cell{ max }
	     @cell{ I }
             @cell{ Maximum value for range. }
          @endrow	  
    	@endtable
	@par <!-- line feed for readability -->
    */
        void SetScale(      const FloatS &min,  // Min value for range
                            const FloatS &max); // Max value for range
    };
    /** @} */

    /** @defgroup DataPlotAPIs Data Plot
    @{
    @ingroup Plot
    @brief DataPlot object used with the TestTool Plot capabilities.
    @par Plots
            
    The user can create Plot objects using API syntax. 
	With the syntax the user can configure the Plot just as an 
	end user would do in debug mode. Plots can be created 
	for debug, characterization, and utilities. Each Plot can be 
	private (typical for use with utilities) or public (typical for
	use with debug and characterization). A public Plot object is
	automatically displayed in the filmstrip finder of the Data 
	Analysis tool.
    
	Each Plot is created within the context of a Group name. This is
	so the end user can tell the difference between Plots that 
	were created in the debugger and Plots that were created by 
	execution of the code.
    
	To keep the overhead of the object to a minimum the class can be 
	created without an allocation and thus can be created and 
	configured on the stack. The syntax user will be able to store 
	the Plot object in an ArrayOf variable but a unique integer (handle) 
	will also be associated with each instance. The user can store 
	the integer instead of the class and get the Plot back using the 
	integer. The Plot name is not sufficient because it is not 
	guaranteed to be unique.
    
    The persistence of plots is until the user deletes them
    interactively using the GUI. The data in plots is cleared at the
    start of test. To avoid getting additional plots each run, the code
    needs to save the handle to the plots it creates. With each program
    run, the code can check to see if there is a plot associated with
    the stored handle. If not, it can set up the plot. This is the
    intended use model.  

    The code should only configure the plot once, because otherwise it
    will overwrite any interactive configuration changes the user may
    have made from the GUI.
    
    For example, here we use RunTime.GetStorageData() to save the plot
    handle once the plot has been created.
    @code
StringS grid_id_string = workspace_name + plot_name;    
DataPlot data_plot (plot_name);
if (RunTime.GetStorageData(grid_id_string).GetSize() == 0)
{
    RunTime.GetStorageData(grid_id_string).Resize(1);
    RunTime.GetStorageData(grid_id_string)[0]=IntS(-1);
}

int plot_handle = RunTime.GetStorageData(grid_id_string)[0].GetIntS();
if (plot_handle > -1 ) 
{
    data_plot = DataPlot::Find(plot_handle);
}

// Add to the filmstrip using the workspace name as the group
if(!data_plot.IsInFinder())
{
    data_plot.AddToFinder(workspace_name);
    workspace.AddPlot(data_plot); // add plot to workspace
}

// capture plot handle for subsequent runs
plot_handle = data_plot.GetPlotHandle();
RunTime.GetStorageData(grid_id_string)[0] = IntS(plot_handle);
    @endcode
    **/
    /** @brief Class for @ref DataPlotAPIs "DataPlot" DataAnalysis workspace plots */
    class DataPlot : public Object
    {
    public:
    	/** 
    	@par Synopsis
     
        	- DataPlot myDataPlot()
      
    	@par Description
      
    	This is the default constructor which returns an empty DataPlot object. 
 	**/
        DataPlot();

    	/** 
    	@par Synopsis
	
        	- DataPlot myDataPlot(PlotHandle)

	@par Description
    
    	This is a parameterized constructor where PlotHandle is a 
    	unique number representing this instance of the DataPlot object. 
    	
	@starttable 
          @startrow
             @header{ Argument }
	     @header{ In/Out }
             @header{ Description }
          @endrow
          @startrow
             @cell{ PlotHandle }
	     @cell{ I }
             @cell{ Unique number representing this instance of the Plot object. }
          @endrow	  
          @startrow
             @cell{ Return }
	     @cell{ O }
             @cell{ DataPlot object. if the Plot is not persistent 
    	            the method returns an empty DataPlot object. }
          @endrow	  
    	@endtable
	@par <!-- line feed for readability -->
    	**/
        DataPlot(int PlotHandle);
	
    	/** 
    	@par Synopsis
     
        	- DataPlot myDataPlot(MagicVar)
      
    	@par Description
    
    	This constructor creates an anonymous DataPlot. MagicVar 
    	is a type of Unison Variable (such as #UTL_VOID).   	

	@starttable 
          @startrow
             @header{ Argument }
	     @header{ In/Out }
             @header{ Description }
          @endrow
          @startrow
             @cell{ MagicVar }
	     @cell{ I }
             @cell{ A type of Unison Variable (such as #UTL_VOID). }
          @endrow	  
          @startrow
             @cell{ Return }
	     @cell{ O }
             @cell{ DataPlot object }
          @endrow	  
    	@endtable
	@par
    	**/
        explicit DataPlot(const MagicVar &magicvar );
	
	/** 
    	@par Synopsis
    
        - DataPlot myDataPlot(Name);
	
    	@par Description
    
    	A parameterized constructor. 

    	@starttable 
          @startrow
             @header{ Argument }
	     @header{ In/Out }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Name }
	     @cell{ I }
             @cell{ A string that names the plot.  It can be 
	     any string and can be redundant with other Plot 
             or Workspace names. This name will appear at the top 
	     of the Plot in the Workspace, and in the filmstrip if 
	     applicable. }
          @endrow	  
          @startrow
             @cell{ Return }
	     @cell{ O }
             @cell{ DataPlot object with the specified Name }
          @endrow	  
    	@endtable
	@par
    	**/
        DataPlot(const StringS &Name);

	/** 
    	@par Synopsis
    
        - DataPlot myDataPlot(Other Plot);
    
    	@par Description    
    
    	A copy constructor. Any copy operation will do a deep copy in that a copy of all 
    	information will be transferred from the Other class to this 
    	class except for the Plot title.

	@starttable 
          @startrow
             @header{ Argument }
	     @header{ In/Out }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Dataplot }
	     @cell{ I }
             @cell{ Target for the copy. }
          @endrow	  
          @startrow
             @cell{ Other }
	     @cell{ I }
             @cell{ A DataPlot to be copied or referenced. }
          @endrow	  
          @startrow
             @cell{ Return }
	     @cell{ O }
             @cell{ DataPlot object }
          @endrow	  
    	@endtable
	@par
	**/
        DataPlot(const DataPlot &Other);

	/** 
    	@par Synopsis
    
        - ~DataPlot();

	@par Description
	
	Destructor method to delete a DataPlot.
    	**/
        ~DataPlot();

	/**  
    	@par Synopsis
    
        - DataPlot myDataPlot = otherDataPlot;

    	@par Description
	
        Operator Other is another DataPlot to be copied or referenced. 
	Any copy operation will do a deep copy in that a copy of all 
	information will be transferred from the Other class to this 
	class except for the Plot title.
	Returns a DataPlot.  	    
   	**/
        DataPlot &operator = (const DataPlot &Other);
	
    	/** 
	@par Synopsis
	
        - DataPlot myCopiedDataPlot = myDataPlot.Copy();
		
	@par Description
	
	Creates a deep copy of this DataPlot. Returns a DataPlot.    
	**/
        DataPlot Copy() const;

	/** 
	@par Synopsis
	
	- DataPlot myDataPlot = DataPlot::Find(PlotHandle);
	
	@par Description 
	
	This method is used to find a Plot based on an integer 
	called a plot handle. The name of a Plot is not guaranteed to 
	be unique, so each Plot object is allocated a unique number when 
	created - this is the plot handle. 
	
	This method uses the plot handle to find a Plot 
	object if that Plot object is persistent. The object becomes 
	persistent when it is added to the Data Analysis display Finder 
	(see AddToFinder method below) and remains persistent until deleted by 
	the end user.
	    
         @starttable
           @startrow
              @header{ Argument }
              @header{ In/Out }
              @header{ Acceptable Values }
           @endrow
           @startrow
              @cell{ int PlotHandle }
              @cell{ I } 
	      @cell{ A unique number representing this instance of 
	    the Plot object. }
           @endrow
          @startrow
             @cell{ Return }
	     @cell{ O }
             @cell{ DataPlot object. If the Plot is not persistent the method 
	    returns an empty DataPlot object. }
          @endrow	  
    	@endtable
       
        @sa
        
	- GetPlotHandle() - get the handle for a given plot
	- DataPlot(int PlotHandle); - constructor with specified plot handle
	**/
        static DataPlot Find(int PlotHandle);

	/**
	@par Synopsis
	
        - int myPlotHandle = myDataPlot.GetPlotHandle();
	
	@par Description
	
	This method returns the integer handle number assigned to this Plot 
	object. This integer can be cached and used later to get back the same 
	Plot object for update. If the object is not valid this method will 
	return negative 1 (-1).
	          
        @sa
	
        - Find() - find a plot by its handle
        - DataPlot(int PlotHandle); - constructor with specified plot handle
	 **/
        int GetPlotHandle() const;

	/** 
	@par Synopsis
	
	- myDataPlot.SetView(View);
	
	@par Description
	
	Updates the Plot object selection of the view, which will be realized the 
	next time the object is displayed in the Data Analysis display.
	   	    
        @starttable
           @startrow
              @header{ Argument }
              @header{ In/Out }
              @header{ Acceptable Values }
           @endrow
           @startrow
              @cell{ View }
              @cell{ I } 
	      @cell{ This can be a Waveform, Spreadsheet, or Text view. If 
	    the object is not valid or if the selected view is not compatible 
	    with the Plot basic type, the method will fault. }
           @endrow
        @endtable     	    
        @par
	 **/
        void SetView(PLOT_VIEW_TYPE View);

	/** 
	@par Synopsis
	
	- Enums<PLOT_VIEW_TYPE> myView = myDataPlot.GetView();
	
	@par Description
	
	There are two basic types of Plot objects, Waveform and Text. Each 
	type has multiple views. By default the Waveform Plot shows the 
	graphical waveform view and the Text Plot shows the text view. 

	This method returns the view setting of the current Plot.
	**/
        PLOT_VIEW_TYPE GetView() const;

	/** 
	@par Synopsis
	
	- myDataPlot.SetName(Name);
	
	@par Description
	
	Updates the name string of the Plot object. This is equivalent 
	to changing the name of the Plot in the Data Analysis filmstrip display.
	    	   	    
        @starttable
           @startrow
              @header{ Argument }
              @header{ In/Out }
              @header{ Acceptable Values }
           @endrow
           @startrow
              @cell{ Name }
              @cell{ I } 
	      @cell{ String to program the Plot Name to. Can be any string and 
	      can be redundant with other Plot or Workspace names. This name  
	      appears at the top of the Plot in both the Workspace and the filmstrip 
	      if applicable. }
           @endrow
        @endtable     	 
	@par   
	 **/
        void SetName(const StringS &Name);

	/** 
	
	@par Synopsis
	
	- StringS myName = myDataPlot.GetName();
	
	@par Description
	
	Returns the current plot name string. The name is an optional string 
	that will be shown as the Plot name. If the name has not been set the 
	name will be set to the name of the first data that is inserted into the Plot.
	If the object is not valid, an empty string is returned.
	 **/
        const StringS GetName() const;

	/** 
	
	@par Synopsis
	
	- myDataPlot.ConfigurePlot(Config);
	
	@par Description
	
	Updates the configuration of the current Plot. If the Plot already contains 
	data and the new basic type does not match the data specific type, the 
	method faults. If called on an invalid Plot object the method faults.

        @starttable
	   @startrow
              @header{ Argument }
              @header{ In/Out }
              @header{ Acceptable Values }
	   @endrow
	   @startrow
	      @cell{ Config }  
	      @cell{ In }
	      @cell{ A PlotConfig structure with settings defined. }
            @endrow
	 @endtable   	      
        
        @sa
        - GetPlotConfig() - get the configuration of a plot
	 **/
        void ConfigurePlot(const PlotConfig &Config);

	/** 
	
	@par Synopsis
	
	- PlotConfig myConfig = myDataPlot.GetPlotConfig()
	
	@par Description
	
	The Plot object can be configured from the syntax. To simplify the 
	interface the configuration is programmed into the object using a 
	PlotConfig struct. This method returns the present configuration of 
	the specified axis and instance. If the setup has not been programmed 
	the method returns *invalid* in the Type parameter of the structure.
        
        @sa
        - ConfigurePlot() - set up the configuration of a plot
	**/
        const PlotConfig GetPlotConfig();
	
	/** 
	
	@par Synopsis
	
	- myDataPlot.ConfigureAxis(Axis, 0, Config);
	
	@par Description
	
	Updates the Axis setup on the specified axis with the information from 
	the specified PlotAxisConfig struct. If called on an invalid Plot object 
	the method will fault. The update will be realized the next time the Data
	Analysis display is updated.
	
	@starttable
	   @startrow
              @header{ Argument }
              @header{ In/Out }
              @header{ Acceptable Values }
           @endrow
	   @startrow
	      @cell{ Axis }
	      @cell{ In }
	      @cell{ X, Y, or Z axis }    
	   @endrow    	
	   @startrow
	      @cell{ Which }
	      @cell{ In }
	      @cell{ This feature NOT implemented. Set to zero. } 
	   @endrow    	
	   @startrow
	      @cell{ Conf }
	      @cell{ In }
	      @cell{ A PlotAxisConfig structure with settings defined. }
	   @endrow    	
        @endtable	

        @sa
        - GetAxisConfig() - get the axis setup
	 **/
        void ConfigureAxis(PLOT_AXIS Axis, int Which, const PlotAxisConfig &Conf);

	/** 
	
	@par Synopsis
	
	- PlotAxisConfig myConfig = myDataPlot.GetAxisConfig(Axis, Which);
	
	@par Description
	
	The Plot object supports up to three dimensions and can display rulers with 
	scale on each axis. To simplify the interface the setup is programmed into 
	the object using a PlotAxisConfig struct. 

        @starttable
	   @startrow
              @header{ Argument }
              @header{ In/Out }
              @header{ Acceptable Values }
           @endrow
	   @startrow
	      @cell{ Axis }
	      @cell{ I }
	      @cell{ Select the X, Y, or Z axis. }    
	   @endrow    		   
	   @startrow
	      @cell{ Which }
	      @cell{ I }
	      @cell{ Feature not implemented, set this argument to zero. }    
	   @endrow    		   
          @startrow
             @cell{ Return }
	     @cell{ O }
             @cell{ Returns the present configuration of the specified axis 
	     and instance. If the setup has not been programmed the method 
	     returns invalid in the Type parameter of the struct }
          @endrow	  
    	@endtable
	       
        @sa
        - ConfigureAxis() - set up the axis
	 **/
        const PlotAxisConfig GetAxisConfig(PLOT_AXIS Axis, int Which) const;
	
	/** 
	@par Synopsis
	
	  - myDataPlot.ResetPlot();
	  
	@par Description
	
	This method will clear the Plot of all data and data configurations 
	and will remove the Plot from the Data Analysis 
	finder and all Workspace objects if applicable.
	**/
        void ResetPlot();
	
	/** 
	@par Synopsis
	
	  - myDataPlot.ClearPlot();
	  
	@par Description
	
	This method will clear the Plot of all data and data configurations 
	but will maintain the Plot configurations and the Plot will remain
	in the Data Analysis finder if applicable.
	**/
        void ClearPlot();
	
	/** 
	@par Synopsis
	
	  - int dataCount = myDatePlot.GetNumData();
	  
	@par Description
	
	Returns the number of unique Data in the object. Each Data is identified 
	by its DataName value. This method returns zero on an invalid Plot.
	**/
        int GetNumData() const;
	
	/** 
	@par Synopsis
	
	- StringS dataName = DataPlot.GetDataName(Index);

	@par Description
	Each Data in the Plot is identified by its DataName value. This method 
	returns a DataName based on a specified data index. This method will 
	fault on an invalid object.
		
        @starttable
	   @startrow
              @header{ Argument }
              @header{ In/Out }
              @header{ Acceptable Values }
           @endrow
	   @startrow
	      @cell{ Index }
	      @cell{ I }
	      @cell{ Index into the array of data within the Plot. Must 
	      be greater than or equal to zero and less than the value returned 
	      from GetNumData or the method will fault. }    
	   @endrow    		   
          @startrow
             @cell{ Return }
	     @cell{ O }
             @cell{ DataName based on a specified data index. }
          @endrow	   
    	@endtable
	@par  	   
	**/
	const StringS GetDataName(int Index) const;
	
	/** 
		    
	@par Synopsis
	
	- int dataIndex = DataPlot.GetDataIndex(DataName);

	@par Description
	Returns the data index based on a specified DataName. 
	This method will fault on an invalid object. If the
	name is not found, this method will return a -1.
		
        @starttable
	   @startrow
              @header{ Argument }
              @header{ In/Out }
              @header{ Acceptable Values }
           @endrow
	   @startrow
	      @cell{ DataName }
	      @cell{ I }
	      @cell{ The name of the DataPlot to find. }    
	   @endrow    		   
          @startrow
             @cell{ Return }
	     @cell{ O }
             @cell{ The data index based on a specified DataName,
	     or  -1 if the name is not found. }
          @endrow	   
    	@endtable
	@par 	   
	 **/
        int GetDataIndex(const StringS &DataName) const;
	
	/** 
	@par Synopsis
	
        - bool status = myDataPlot.ConfigureData(DataName, Config);
	
	@par Description
	
	    Set the data configuration for the specified data name into the 
	    Plot object. This method will fault if the Plot object is invalid. 
	    If the data name has not been previously specified, the name will 
	    be added to the Plot.
	    
	    Returns a status of completion, true is successful.
	    
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
	         @header{ Description }
              @endrow
              @startrow
                 @cell{ DataName }
                 @cell{ I } 
		 @cell{ The name to associate the data to. The name must 
	    be unique within the Plot. This will be the name of the Data 
	    stream in the display and the legend. Typically the user will put 
	    the variable name in this field. }
              @endrow
              @startrow
                 @cell{ Config }
                 @cell{ I } 
		 @cell{ The configuration settings for the data. If the 
	    configuration is not setup the object will attempt to default the 
	    settings. Once the configuration is set into the object once it 
	    is not required again unless the Plot is cleared or the data is 
	    removed. If the configuration is set again the new values will 
	    take the place of the original values. }
              @endrow
          @startrow
             @cell{ Return }
	     @cell{ O }
             @cell{ Status of completion, true is successful. }
          @endrow	   
    	@endtable
	    
	@par See Also
	    - GetDataConfig()
	**/
        bool ConfigureData(const StringS &DataName, const PlotDataConfig &Config);
	
	/**
	    
	@par Synopsis
	
	- PlotDataConfig myConfig = myDataConfig.GetDataConfig(DataName);
	
	@par Description
	
        Reads the data configuration for the specified data name. If the 
	name is invalid this method will fault. 	    

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
	         @header{ Description }
              @endrow
              @startrow
                 @cell{ DataName }
                 @cell{ I } 
		 @cell{ The name to associate the data to. The name must 
	    be unique within the Plot. This will be the name of the Data 
	    stream in the display and the legend. Typically the user will put 
	    the variable name in this field. }
              @endrow
              @startrow
                 @cell{ Return }
	         @cell{ O }
                 @cell{ Returns the PlotDataConfig for the plot data identified 
		 by the DataName. }
              @endrow	  
            @endtable
	    @par   
	 **/
        PlotDataConfig GetDataConfig(const StringS &DataName);

	/** 
	@par Synopsis
	
	- bool status = myDataPlot.SetData(DataName, Value);
	
	@par Description
	
	The SetData methods are used to both add and update a data 
	within the Plot object based on a specified data name. In
	order to record new data values into the Plot a call to 
	the SetData is required. The method requires a Data name 
	which will be used to identify the data within the Plot 
	and is used to identify the data in the Data Analysis display.
	Normally the data will be configured with the ConfigureData
	method below before the first time this method is called.	    

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
	         @header{ Description }
              @endrow
              @startrow
                 @cell{ DataName}
                 @cell{ I } 
		 @cell{ The name to associate the data to. The name must 
	    be unique within the Plot. This will be the name of the Data 
	    stream in the display and the legend. Typically the user will put 
	    the variable name in this field. }
              @endrow
              @startrow
                 @cell{ Value }
                 @cell{ I } 
		 @cell{ The Unison Variable which contains the latest version 
		 of the data. }
              @endrow
              @startrow
                 @cell{ Return }
	         @cell{ O }
                 @cell{ Status of completion, true for success }
              @endrow	  
            @endtable
	    @par 	    
	 **/
        bool SetData(const StringS &DataName, const BasicVar &Value);
	
	/** 
	
	@par Synopsis
	
	- bool status = myDataPlot.SetData(Index, Value);
	
	@par Description
	
	The SetData methods are used to both add and update data 
	within the Plot object based off a specified data index. 
	In order to record new data values into the Plot a call to 
	the SetData is required. The method requires an index which 
	will be used to identify the data within the Plot and used 
	to identify the data in the Data Analysis display. Normally 
	the data will be configured with the ConfigureData() method 
	before the first time this method is called.
	
            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
	         @header{ Description }
              @endrow
              @startrow
                 @cell{ Index }
                 @cell{ I } 
		 @cell{ Index into the array of data within the Plot. 
	                Must be greater than or equal to zero and less than the 
	                value returned from GetNumData or the method will fault. }
              @endrow
              @startrow
                 @cell{ Value }
                 @cell{ I } 
		 @cell{ The Unison Variable which contains the 
	                latest version of the data. }
              @endrow
              @startrow
                 @cell{ Return }
	         @cell{ O }
                 @cell{ Status of completion, true for success }
              @endrow	     
	    @endtable 	  
	    @par  
	**/
        bool SetData(int Index, const BasicVar &Value);

	/** 
	
	@par Synopsis
	
	- BasicVar lastDatum = myDataPlot.GetData(DataName);
	
	@par Description
	
	The GetData methods are used to get the last data reported
	back out of the Plot based on a specified data name.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
	         @header{ Description }
              @endrow
              @startrow
                 @cell{ DataName }
                 @cell{ I } 
		 @cell{ The name to associate the data to. The 
	                name must be unique within the Plot. This will be the 
	                name of the Data stream in the display and the legend. 
			Typically the user will put the variable name in this field. }
              @endrow
              @startrow
                 @cell{ Return }
	         @cell{ O }
                 @cell{ A copy of the plotted Unison variable. }
              @endrow	  
            @endtable
	    @par 
	 **/
        const BasicVar GetData(const StringS &DataName) const;
	
	/** 
	
	@par Synopsis
	
	- BasicVar lastDatum = myDataPlot.GetData(Index);
	
	@par Description
	
	The GetData methods are used to get the last data reported
	back out of the Plot based on a data index.

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
	         @header{ Description }
              @endrow
              @startrow
                 @cell{ Index }
                 @cell{ I } 
		 @cell{ Index into the array of data within the Plot.
	                Must be greater than or equal to zero and less than the 
	                value returned from GetNumData or the method will fault. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ O } 
		 @cell{ A copy of the plotted Unison variable. }
              @endrow
            @endtable 	    
	    @par
	**/
        const BasicVar GetData(int Index) const;

	/** 
	
	@par Synopsis
	
	- bool status = myDataPlot.RemoveData(DataName, RemoveConfig);
	
	@par Description
	
	Removes the data from the Plot. 

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
	         @header{ Description }
              @endrow
              @startrow
                 @cell{ DataName }
                 @cell{ I } 
		 @cell{ The name to associate the data to. The name 
	                must be unique within the Plot. This will be the name of 
	                the Data stream in the display and the legend. Typically 
	                the user will put the variable name in this field (which 
	                cannot be inferred from the syntax). }
              @endrow
              @startrow
                 @cell{ RemoveConfig }
                 @cell{ I } 
		 @cell{ Set to true to remove both the data 
            	        and the data configuration. Set to false to remove only 
	                the data. This removes the data from the display but 
	                leaves the plot configuration intact so it can be used again. }
              @endrow
              @startrow
                @cell{ Return }
	        @cell{ O }
                @cell{ Status of completion, true for success. }
              @endrow	  
            @endtable
	    @par 
	 **/
        bool RemoveData(const StringS &DataName, bool RemoveConfig);

	/** 
	
	@par Synopsis
	
	- bool status = myDataPlot.RemoveData(DataName, RemoveConfig);
	
	@par Description
	
	Removes the data from the Plot. 

            @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
	         @header{ Description }
              @endrow
              @startrow
                 @cell{ Index }
                 @cell{ I } 
		 @cell{ Index into the array of data within the Plot. 
	                Must be greater than or equal to zero and less than the 
	                value returned from GetNumData or the method will fault. }
              @endrow
              @startrow
                 @cell{ RemoveConfig }
                 @cell{ I } 
		 @cell{ Set to true to remove both the data 
            	        and the data configuration. Set to false to remove only 
	                the data. This removes the data from the display but 
	                leaves the plot configuration intact so it can be used again. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ O } 
		 @cell{ Returns status of completion, true for success. }
              @endrow
            @endtable 	   
	    @par 
	 **/
        bool RemoveData(int Index, bool RemoveConfig);

	/** 
	@par Synopsis
    
            - myDataPlot.AddToFinder(GroupName);
	
	@par Description
	
	This method will add the Plot object to the Data Analysis 
	display filmstrip finder under the specified Group name. The name
        used is usually the same as the name of the workspace but does
        not need to be. 
	
	This method is passive and will not fault if the Plot is 
	already installed in the finder. This API is provided because 
	the user can choose to remove the Plot from the finder.
		
	@starttable 
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ GroupName }
             @cell{ Sets the name of the group where the plot is added }
          @endrow	  
	@endtable	
	@par
	**/
        void AddToFinder(const StringS &GroupName);

	/** 
	
	@par Synopsis
	
	- bool status = myDataPlot.IsInFinder();
	
	@par Description
	
	This method will return false if the Plot has not been 
	initialized as of yet. The method will return true once the 
	ConfigurePlot, ConfigureAxis, ConfigureData, or SetData methods 
	are called on the Plot. The ResetPlot method will cause this 
	method to return false again.
	
	Returns false if the Plot has not been initialized
	 **/
        bool IsInFinder() const;
    };
    /** @} */

     /** @defgroup PlotWSAPIs Plot Workspace
    @{
    @ingroup Plot 
	The PlotWS class represents a Plot Workspace object in the system software.
    The Plot Workspace is displayed in the DataAnalysis tab in the Test Tool.
    Each workspace can contain multiple @ref DataPlotAPIs "DataPlot" graphs.
    
    The Plot Workspace only needs to be created once. A handle is available
    to be able to reference the same workspace later.
            
    For example,
    @code
if (RunTime.GetStorageData(workspace_name).GetSize() == 0)
{
    RunTime.GetStorageData(workspace_name).Resize(1);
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
    @endcode
     **/
    /** @brief Class for @ref PlotWSAPIs "PlotWS" DataAnalysis workspaces */
    class PlotWS : public Object
    {
    public:
      /** 
      
      @par Synposis
      
          - PlotWS myPlotWS = PlotWS::Find(WSHandle)
      
      @par Description
      
          This method is used to find the workspace based on an 
	  integer called a workspace handle. The name of the Workspace 
	  is not guaranteed to be unique, so each PlotWS object is allocated 
	  a unique number when created. This method uses that unique number
	  to find the same PlotWS object again if that PlotWS object is 
	  persistent. The object becomes persistent when it is added as a 
	  Data Analysis tab (see SetAsTab() method below) and will remain so 
	  until deleted by the end user. 
	  
           @starttable
              @startrow
                 @header{ Argument }
                 @header{ In/Out }
	         @header{ Description }
              @endrow
              @startrow
                 @cell{ WSHandle }
                 @cell{ I } 
		 @cell{ A unique number representing this instance of 
	                the PlotWS object. }
              @endrow
              @startrow
                 @cell{ Return }
                 @cell{ O } 
		 @cell{ Returns the requested PlotWS object or an empty PlotWS 
                        if the WSHandle is not found. If the PlotWS is not persistent the method 
	                will return an empty PlotWS object (empty method returns true). }
              @endrow
            @endtable 	   
	    @par <!-- line feed for readability --> 	  
        **/
        static PlotWS Find(int WSHandle);

      /** 
      
      @par Synposis
      
          - PlotWS::ResetAllWorkspaces()
      
      @par Description
      
          This method is used to reset all active workspace objects. This will call the ResetWorkspace
          method on all workspace objects which will remove the DataPlot objects within all the
          workspace objects and will remove the workspace tab from view.

          This method is supplied to give the syntax a way of clearing the Data Analysis view and
          starting over as it is the equivalent of the Close All mouse 3 menu selection on a tab
          in the DataAnalysis panel in TestTool.
    @code
PlotWS::ResetAllWorkspaces();
    @endcode
        **/
        static void ResetAllWorkspaces();

	/** 
	
	@par Synopsis
	
      	- PlotWS myPlotWS() 
	
	@par Description 
	
	The default constructor. Returns an empty PlotWS object.
	**/
        PlotWS();

	/** 
	@par Synopsis
	
	- PlotWS myPlotWS(MagicVar);
	
	@par Description 
	
	A parameterized constructor. 
	
	@starttable 
          @startrow
             @header{ Argument }
	     @header{ In/Out }
             @header{ Description }
          @endrow
          @startrow
             @cell{ MagicVar }
	     @cell{ I }
             @cell{ A type of Unison Variable (such as #UTL_VOID) }
          @endrow	  
          @startrow
             @cell{ Return }
	     @cell{ O }
             @cell{ PlotWS object }
          @endrow	  
    	@endtable
	@par <!-- linefeed -->
	**/	
        explicit PlotWS(const MagicVar &magicvar );

	/** 
	@par Synopsis
	
	- PlotWS myPlotWS(WSHandle);
	
	@par Description 
	
	A parameterized constructor

	@starttable 
          @startrow
             @header{ Argument }
	     @header{ In/Out }
             @header{ Description }
          @endrow
          @startrow
             @cell{ WSHandle }
	     @cell{ I }
             @cell{ WSHandle assigns this number to the PlotWS
	    which can used for access after creation. }
          @endrow	  
          @startrow
             @cell{ Return }
	     @cell{ O }
             @cell{ PlotWS object }
          @endrow	  
    	@endtable
	@par <!-- linefeed -->
	**/	
        PlotWS(int WSHandle);

	/** 
    	@par Synopsis
    
        - PlotWS myPlotWS(Other Plot);
    
    	@par Description    
    
    	A copy constructor. 
	
	@starttable 
          @startrow
             @header{ Argument }
	     @header{ In/Out }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Other }
	     @cell{ I }
             @cell{ Other uses another PlotWS to create a copy 
	     of that object. }
          @endrow	  
          @startrow
             @cell{ Return }
	     @cell{ O }
             @cell{ PlotWS object }
          @endrow	  
    	@endtable
        @par <!-- line feed for readability --> 	  
	**/	
        PlotWS(const PlotWS &Other);

	/** 
	@par Synopsis 
	
	- ~PlotWS()
	
	@par Description 
	
	Destructor method to delete a PlotWS.
	**/	
        ~PlotWS();

	/** 
	@par Synopsis
	
	- PlotWS myPlotWS = otherPlotWS;
	
	@par Description
	
	Another PlotWS to be copied or referenced. If the object that 
	this method or constructor is called on is allocated then a deep 
	copy of the other object will be made, giving the caller two 
	independent versions of the object. If the object that this method 
	or constructor is called on is not allocated a reference to the 
	original object will be made. This is in support of passing a 
	reference around to other functions. Returns a PlotWS.
	 **/
        PlotWS &operator = (const PlotWS &Other);
	
	/** 
	@par Synopsis
	
	- PlotWS copyPlotWS = myPlotWS.Copy();
	
	@par Description
	Creates a deep copy of this PlotWS. Returns a PlotWS.
	 **/
        PlotWS Copy() const;

	/** 
	@par Synopsis
	
	- int myPlotWSHandle = myPlotWS.GetWorkspaceHandle();
	
	@par Description
	This method returns the integer handle number assigned to 
	this PlotWS object. This integer can be cached and used 
	later to get back the same workspace object for update.
	Integers for valid objects should be positive.
	
	This method returns the handle integer for the object, If the 
	object is not valid this method will return -1.
	**/
        int GetWorkspaceHandle() const;

	/**
	@par Synopsis
	
	- bool isItLocked = myPlotWS.IsLocked() 
	
	@par Description
	
	Tells if the current PlotWS object is locked. Returns true if the
	workspace is locked. Returns false if the workspace is not locked
	or if the object is not valid.
	**/
        bool IsLocked() const;

	/**
	@par Synopsis
	
	- myPlotWS.ResetWorkspace(Lock);
	
	@par Description
	 This method is used to reset a workspace and completely 
	 start again. The Empty method should return true after this
	 call. The method will clear all attributes of the workspace to 
	 the same conditions of the workspace. If the workspace is 
	 installed as a tab in the Data Analysis tool, this method will
	 remove the tab.
	 
	@starttable 
            @startrow
             @header{ Argument }
	     @header{ In/Out }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Lock }
	     @cell{ I }
             @cell{ If true the Workspace will be locked and will support 
	    the coordinate system interface for placing Plots within the 
	    Workspace. If false the Workspace will work in the same manner as 
	    it does in the Data Analysis display and the user will be able
	    to reconfigure, update, and modify the display in the same manner 
	    as a Workspace created in the tool of that object. }
          @endrow	  
    	@endtable
        @par <!-- line feed for readability --> 	  
	**/
        void ResetWorkspace(bool Lock);

	/**
	@par Synopsis
	
	- myPlotWS.ClearWorkspace();
	
	@par Description
	 This method is used to clear the Plot objects out of the workspace
	 and if the workspace is unlocked, reset the progressive grid level
	 back to 1. Normal operation for an API-created workspace would be
	 to simply update the variables so up to date information is available.
	 But in the case the syntax needs to blast the Plot objects in
	 the workspace and start again, this method is provided to make 
	 it easier. The Empty method should return false after this call. 
	**/
        void ClearWorkspace();


	/** 
	@par Synopsis
	
	- int status = myPlotWS.AddPlot(Plot);
	
	@par Description
	This method is supported on an unlocked Workspace object only. 
        The unlocked object provides a simple interface to allow the end 
	user to customize the display in the Data Analysis display.
	
	@starttable 
          @startrow
             @header{ Argument }
	     @header{ In/Out }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Plot }
	     @cell{ I }
             @cell{ Valid Plot object to be added. The method will fault
	    if the Plot added in is not valid. A copy of the Plot will be taken
	    and stored into the workspace of that object. }
          @endrow	  
          @startrow
             @cell{ Return }
	     @cell{ O }
             @cell{ Returns a status for completion, true for success. }
          @endrow	  
    	@endtable
        @par <!-- line feed for readability --> 	  
	**/
        int AddPlot(const DataPlot &Plot);
	
	/** 
	@par Synopsis
	
	- int status = myPlotWS.AddPlot(Plot, GridIndex);

	@par Description
	This method is supported on an unlocked Workspace object only. 
	The unlocked object provides a simple interface to allow the end 
	user to customize the display in the Data Analysis display. If the 
	Index parameter is not specified the new Plot will be added to the 
	end just as in the Data Analysis display in debugger mode.
	
	@starttable 
          @startrow
             @header{ Argument }
	     @header{ In/Out }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Plot }
	     @cell{ I }
             @cell{ Valid Plot object to be added. The method will fault
	    if the Plot added in is not valid. A copy of the Plot will be taken
	    and stored into the workspace of that object.  
	    The DataPlot to be added must already be in the Finder. }
          @endrow	  
          @startrow
             @cell{ GridIndex }
	     @cell{ I }
             @cell{ Optionally the successive numbered grid index to 
	    place the plot into. If there is already a Plot in this position 
	    that Plot will be removed and this one will take its place. }
          @endrow	  
          @startrow
             @cell{ Return }
	     @cell{ O }
             @cell{ Returns a status for completion, true for success. }
          @endrow	  
    	@endtable
        @par <!-- line feed for readability --> 	  
	**/
        int AddPlot(const DataPlot &Plot, int GridIndex);

	/** 
	
	@par Synopsis
	
	- int myPlotIndexNum = myPlotWS.SetPlot(Plot, XP, YP, Width, Height);
	
	@par Description

            This method is supported on a locked Workspace object only. The 
	    locked object provides a fixed coordinate system to the syntax 
	    so the display can be finely controlled. The user specifies the 
	    top/left corner and the size of the plot to be displayed. The method
	    will return the Plot index number that is assigned to it for use 
	    with other methods. 
	    The fixed grid is 100 by 100 representing 100% by 100% of the Workspace 
	    in the Data Analysis tool. The grid resolution is one implemented as an 
	    integer.
	    The Plots can intersect at the same location. For example a Plot set 
	    to display at 40,0 with a size of 40,30 will display correctly with 
	    another Plot that starts at  80,0 but will fault if the plot starts at 79,0.

	@starttable 
          @startrow
             @header{ Argument }
	     @header{ In/Out }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Plot }
	     @cell{ I }
             @cell{ Valid Plot object to be added. The method will fault if 
	    the Plot added in is not valid. A copy of the Plot will be taken and 
	    stored into the workspace. }
          @endrow	  
          @startrow
             @cell{ XP }
	     @cell{ I }
             @cell{ X (horizontal) point value of the upper left corner. If 
	    the value is not greater than or equal to zero and less than 100 
	    the method will fault. }
          @endrow	  
          @startrow
             @cell{ YP }
	     @cell{ I }
             @cell{ Y (vertical) point value of the upper left corner. If the 
	    value is not greater than or equal to zero and less than 100 the 
	    method will fault. }
          @endrow	  
          @startrow
             @cell{ Width }
	     @cell{ I }
             @cell{ Valid width value. The value must be greater than or 
	    equal to zero and less than or equal to 100 or the method will fault. 
	    If the space of the plot overlays on top of any other previously 
	    defined Plot the method will fault. }
          @endrow	  
          @startrow
             @cell{ Height }
	     @cell{ I }
             @cell{ Valid height value. The value must be greater than or 
	    equal to zero and less than or equal to 100 or the method will fault. 
	    If the space of the plot overlays on top of any other previously 
	    defined Plot the method will fault. }
          @endrow	  
          @startrow
             @cell{ Return }
	     @cell{ O }
             @cell{ The method returns the Plot index number that is assigned to it for use 
	    with other methods. }
          @endrow	  
    	@endtable
        @par <!-- line feed for readability --> 	  
	**/
	int SetPlot(const DataPlot &Plot, int XP, int YP, int Width, int Height);
	    
	/** 
	@par Synopsis
	
	- int myPlotIndex = myPlotWS.GetPlotIndex(XP, YP) const;
	
	@par Description
	
	This method is supported on a locked Workspace object only. The 
	    locked object provides a coordinate system to the syntax so the 
	    display can be finely controlled. This method returns the Plot 
	    index for the specified coordinates. If the coordinates are not 
	    within a valid Plot (see AddPlot) the method will return -1.

	@starttable 
          @startrow
             @header{ Argument }
	     @header{ In/Out }
             @header{ Description }
          @endrow
          @startrow
             @cell{ XP }
	     @cell{ I }
             @cell{ X (horizontal) point value of the upper left corner. If 
	    the value is not greater than or equal to zero and less than 100 
	    the method will fault. }
          @endrow	  
          @startrow
             @cell{ YP }
	     @cell{ I }
             @cell{ Y (vertical) point value of the upper left corner. If the 
	    value is not greater than or equal to zero and less than 100 the 
	    method will fault. }
          @endrow	  
          @startrow
             @cell{ Return }
	     @cell{ O }
             @cell{ Returns the Plot index for the specified 
	    coordinates. If the coordinates are not within a valid Plot 
	    (see AddPlot) the method will return -1. }
          @endrow	  
    	@endtable
        @par <!-- line feed for readability --> 	  
	**/
	int GetPlotIndex(int XP, int YP) const;

	/** 
	@par Synopsis
	
	- myPlotWS.GetPlotAtLocation(Index, XP, YP, Width, Height);
	
	@par Description
	
	This method is supported on a locked Workspace object only. 
	    The locked object provides a coordinate system to the syntax 
	    so the display can be finely controlled. This method will 
	    return specified parameters with the location and size 
	    of the Plot. If the coordinates are not within a valid Plot (see AddPlot)
	    the method will return negative 1 (-1).

	@starttable 
          @startrow
             @header{ Argument }
	     @header{ In/Out }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Plot }
	     @cell{ I }
             @cell{ Index. Must be a value greater than or equal to zero 
	    and less than the value returned from the GetNumPlots method
	    above or the method will fault. }
          @endrow	  
          @startrow
             @cell{ XP }
	     @cell{ O }
             @cell{ X (horizontal) point value. }
          @endrow	  
          @startrow
             @cell{ YP }
	     @cell{ O }
             @cell{ Y (vertical) point value. }
          @endrow	  
          @startrow
             @cell{ Width }
	     @cell{ O }
             @cell{ Width of plot. }
          @endrow	  
          @startrow
             @cell{ Height }
	     @cell{ O }
             @cell{ Height of plot. }
          @endrow	  
    	@endtable
        @par <!-- line feed for readability --> 	  
	**/
        void GetPlotAtLocation(int Index, int & XP, int & YP, int & Width, int & Height) const;

	/** 
	@par Synopsis
	
	- int numPlots = myPlotWS.GetNumPlots();
	
	@par Description
	
	For a locked Workspace this method will return the total 
	    number of Plots installed in the Workspace. For an unlocked 
	    Workspace this method will return the successive grid number 
	    of the Workspace.
	 **/
        int GetNumPlots() const;

	/** 
	@par Synopsis
	
	- DataPlot myIndexedPlot = myPlotWS.GetPlot(Index);     
	
	@par Description
	
	This method returns the Plot object at the specified index.

	@starttable 
          @startrow
             @header{ Argument }
	     @header{ In/Out }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Index }
	     @cell{ I }
             @cell{ Must be a value greater than or equal to zero 
	    and less than the value returned from the GetNumPlots method
	    above or the method will fault. }
          @endrow	  
          @startrow
             @cell{ Return }
	     @cell{ O }
             @cell{ The Plot object at the specified 
	    index or an invalid Plot object if there is no Plot at 
	    the specified index. }
          @endrow	  
    	@endtable
        @par <!-- line feed for readability --> 	  
	**/
        const DataPlot GetPlot(int Index) const;

 	/** 
	@par Synopsis
	
	- myPlotWS.SetAsTab(TabName);
	
	@par Description
	
	This method will set the PlotWS object as a Data Analysis tab 
	    with the specified tab name. This method is passive and will
	    not fault if the Workspace is already set as a tab. If the specified 
	    tab name is different than the last tab name, the tab will be 
	    renamed to this name (provided to allow the tab to be renamed
	    based off usage).
	 **/
       void SetAsTab(const UTL::StringS & TabName);

	/** 
	@par Synopsis
	
	- bool isTab = myPlotWS.IsShownAsTab();
	
	@par Description
	Indicates whether or not the object has been added as a tab. 
	Returns true if the object has been SetAsTab().	
	**/
        bool IsShownAsTab() const;

	/** 
	@par Synopsis
	
	- myPlotWS.SelectWorkspaceTab();
	
	@par Description
	
	This method will tell the Data Analysis display to highlight 
	    or select this Workspace tab so it is shown to the user upon 
	    the next breakpoint. If another Workspace is selected before a 
	    valid breakpoint condition is met, the tool will display that 
	    Workspace and not this one. The tool waits for a breakpoint 
	    condition before showing any changes generated by the Plot APIs.
	**/
        void SelectWorkspaceTab();
    };
    /** @} */
    /** @} */

}
