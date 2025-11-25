/////////////////////////////////////////////////////////////////// 
// Name:          UTL_PlotWrapper.h
// Purpose:       Unison Plotter Wrapper
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
/////////////////////////////////////////////////////////////////// 
// Rev          Date            Comment
// ---          ----            -------
// 0.4          May 8, 2014     Modified BasicXY to behave like LockedXY
// 0.3          Mar 5, 2014     Added vector plotting opts
// 0.2          Feb 6, 2012     Updated
// 0.1          Oct 7, 2011     Created
/////////////////////////////////////////////////////////////////// 
#pragma once

#ifndef _MOD_PLOT_WRAPPER_H_
#define _MOD_PLOT_WRAPPER_H_

#include "Unison.h"
#include <stdio.h>
#include <vector>
#include <complex>

namespace UTL {
    namespace APPS {
        namespace VSAPlotter {

            /// @brief A struct encapsulating configuration data for a plot
            typedef struct
            {
                 PlotAxisConfig xaxisconfig;     ///< x axis configuration parameters, see UTL::PlotAxisConfig
                 PlotAxisConfig yaxisconfig;    ///< y axis configuration parameters
                 PlotAxisConfig zaxisconfig;    ///< z axis configuration parameters
                 PlotDataConfig dataconfig;        ///< data configuration parameters, see UTL::PlotDataConfig
                 PlotConfig     plotconfig;        ///< overall plot configuration parameters, see UTL::PlotConfig
                 PLOT_VIEW_TYPE viewtype;        ///< specifies the type of view, see UTL::PLOT_VIEW_TYPE
            }  PlotConfiguration;
            
            /// Heading levels for the HTML display
            enum TextHeadingLevel   {H1, H2, H3, H4, H5, H6};     
            
            /// Fonts available for the HTML display
            enum TextFonts          {HELVETICA, TIMES, COURIER}; 
            
            static PlotConfiguration defaultPlotConfiguration;
            
            
            /// @brief Data Analysis Tool API wrapper
            /// 
            /// This object provides a simplified wrapper for the DataAnalysis tool API. 
            /// 
            /// For example:
            /// \code
            /// FloatS1D myArray(Nsamples, 0.0);
            /// FloatS1D myArray2(Nsamples, 1.0);
            /// VSAPlotter::PLOT.BasicLine("MyTabName", "MyPlotName", "trace1", myArray);  //Plots a simple line plot
            /// VSAPlotter::PLOT.BasicLine("MyTabName", "MyPlotName", "trace2" myArray2); //Adds another trace to the plot above
            /// VSAPlotter::PLOT.BasicLine("MyTabName", "NewPlotName", "trace1" ,myArray2); //Creates another plot within the workspace and adds myArray2 as a trace
            /// 
            /// PlotConfiguration myConfig = VSAPlotter::GetConfigLine(); //Retrieve the default configuration of a line plot
            /// myconfig.xaxisconfig.Units = "Hz"; //set the x-axis units
            /// myconfig.xaxisconfig.Multiplier = 10.0; //set the x-axis multiplier
            /// VSAPlotter::PLOT.BasicLine("MyTabName", "ModifiedPlotName", "trace", myArray2, myconfig); //Create a plot with myArray2 using a modified plot configuration
            /// \endcode
            class PlotWrapper
            {
              public:
                PlotWrapper();
               ~PlotWrapper();
            
                // Pre-built setups for common plot types
                /// @brief Get the default plot configuration for a constellation plot
                PlotConfiguration GetConfigConstellation();
                
                /// @brief Get the default plot configuration for a line plot
                PlotConfiguration GetConfigLine();
                
                /// @brief Get the default plot configuration for a log line plot
                PlotConfiguration GetConfigLog();
                
                /// @brief Get the default text plot configuration
                PlotConfiguration GetConfigText();
                
                /// @brief Get the default configuration for a XY plot
                PlotConfiguration GetConfigXY();
                
                /// @brief Get the default configuration for a 3D plot
                PlotConfiguration GetConfig3D();
            
                /// @brief Sets the background color of all plots
                /// 
                /// @param [in] bgColor Background Color value. Default is -1 (auto)
                void SetGlobalBackgroundColor(const int &bgColor);
                
                /// @brief Get the current background color
                int  GetGlobalBackgroundColor() const {return m_backgroundColor;};
            
                // Generic plotting functions
                /// @brief Add data to the DataAnalysis tool.
                /// 
                /// Add data to the DataAnalysis tool. This is the lowest level plot API in this wrapper. The type of plot
                /// which will appear in the tool depends on the PlotConfiguration passed as the last argument. See GetConfigLine()  , GetConfigConstellation() , GetConfigText() , etc. for 
                /// retrieving default configurations for the various plot types. PlotConfigurations may also be defined by the user for customization.
                /// 
                /// @param [in] workspaceName Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
                /// @param [in] plotName Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
                /// @param [in] traceName Name which will be assigned to the dataset within the specified plot window and workspace. 
                /// @param [in] data Data to be displayed in the plot
                /// @param [in] pconfig PlotConfiguration which defines the characteristics of the workspace, plot and trace. 
                void Basic       (const StringS &workspaceName, const StringS &plotName, const StringS &traceName, const BasicVar &data,                         PlotConfiguration &pconfig);
               
                /// @brief Add HTML data to the DataAnalysis tool.
                /// 
                /// Add HTML data to the DataAnalysis tool. NOTE: HTML text will not be added to plot windows already containing  non-HTML plot types. 
                /// 
                /// @param [in] workspaceName Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
                /// @param [in] plotName Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
                /// @param [in] data Data to be displayed in the plot. This parameter should be a StringS variable containing HTML text. 
                /// @param [in] pconfig Optional PlotConfiguration which defines the characteristics of the workspace, plot and trace. 
                void BasicHTML   (const StringS &workspaceName, const StringS &plotName,                            const BasicVar &data,                         PlotConfiguration &pconfig=defaultPlotConfiguration);
                
                
                 /// @brief Add data to the DataAnalysis tool as a line plot
                /// 
                /// Add data to the DataAnalysis tool as a line plot 
                /// 
                /// @param [in] workspaceName Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
                /// @param [in] plotName Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
                /// @param [in] traceName Name which will be assigned to the dataset within the specified plot window and workspace. 
                /// @param [in] data Data to be displayed in the plot. The data provided here must be a Unison structured variable
                /// @param [in] pconfig Optional PlotConfiguration which defines the characteristics of the workspace, plot and trace.
                void BasicLine   (const StringS &workspaceName, const StringS &plotName, const StringS &traceName, const BasicVar &data,                         PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigLog());
                
                 /// @brief Add data to the DataAnalysis tool as a line plot
                /// 
                /// Add a vector of double precision floats to the DataAnalysis tool as a line plot 
                /// 
                /// @param [in] workspaceName Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
                /// @param [in] plotName Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
                /// @param [in] traceName Name which will be assigned to the dataset within the specified plot window and workspace. 
                /// @param [in] data Data to be displayed in the plot. The data provided here must be a STL vector of doubles.
                /// @param [in] pconfig Optional PlotConfiguration which defines the characteristics of the workspace, plot and trace.
                void BasicLine   (const StringS &workspaceName, const StringS &plotName, const StringS &traceName, const std::vector<double> &data,                         PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigLog());
                
                 /// @brief Add data to the DataAnalysis tool as a line plot
                /// 
                /// Add a vector of int to the DataAnalysis tool as a line plot 
                /// 
                /// @param [in] workspaceName Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
                /// @param [in] plotName Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
                /// @param [in] traceName Name which will be assigned to the dataset within the specified plot window and workspace. 
                /// @param [in] data Data to be displayed in the plot. The data provided here must be a STL vector of doubles.
                /// @param [in] pconfig Optional PlotConfiguration which defines the characteristics of the workspace, plot and trace.
                void BasicLine   (const StringS &workspaceName, const StringS &plotName, const StringS &traceName, const std::vector<int> &data,                         PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigLog());
                
                /// @brief Add complex data to the DataAnalysis tool as a line plot
                /// 
                /// Add a vector of complex double precision floats to the DataAnalysis tool as a line plot 
                /// 
                /// @param [in] workspaceName Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
                /// @param [in] plotName Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
                /// @param [in] traceName Name which will be assigned to the dataset within the specified plot window and workspace. 
                /// @param [in] data Data to be displayed in the plot. The data provided here must be a STL vector of complex doubles.
                /// @param [in] pconfig Optional PlotConfiguration which defines the characteristics of the workspace, plot and trace.
                void BasicLine   (const StringS &workspaceName, const StringS &plotName, const StringS &traceName, const std::vector< std::complex<double> > &data,                         PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigLog());
             
                /// @brief Add data to the DataAnalysis tool as a line plot with logrithmic x-axis scaling
                /// 
                /// Add a Unison structured variable to the DataAnalysis tool as a line plot with logrithmic x-axis scaling
                /// 
                /// @param [in] workspaceName Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
                /// @param [in] plotName Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
                /// @param [in] traceName Name which will be assigned to the dataset within the specified plot window and workspace. 
                /// @param [in] data Data to be displayed in the plot. The data provided here must be a Unison structured variable
                /// @param [in] pconfig Optional PlotConfiguration which defines the characteristics of the workspace, plot and trace.
                void BasicLog    (const StringS &workspaceName, const StringS &plotName, const StringS &traceName, const BasicVar &data,                         PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigLog());
                
                void BasicXY     (const StringS &workspaceName, const StringS &plotName, const StringS &traceName, const BasicVar &datax, const BasicVar &datay, PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigXY());
                void BasicXY     (const StringS &workspaceName, const StringS &plotName,                            const BasicVar &datax, const BasicVar &datay, PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigXY());
                void BasicXY     (const StringS &workspaceName, const StringS &plotName, const StringS &traceName, const BasicVar &dataxy,                       PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigXY());
                void BasicXY     (const StringS &workspaceName, const StringS &plotName,                            const BasicVar &dataxy,                       PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigXY());
                void Basic3D     (const StringS &workspaceName, const StringS &plotName, const StringS &traceName, const BasicVar &dataxyz,                      PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfig3D());
                void Basic3D     (const StringS &workspaceName, const StringS &plotName,                            const BasicVar &dataxyz,                      PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfig3D());
            
                // Locked workspace plotting functions (require pre-defined coordinates)
                 /// @brief Add data to the DataAnalysis tool in a locked workspace
                /// 
                /// Add a Unison structured variable to the DataAnalysis tool within a locked workspace. A locked workspace
                /// is one in which the user is able to freely define the placement and size of each plot within the workspace. 
                /// A non-locked workspace evenly divides the available space between all of the plots. A locked workspace
                /// provides a more flexible way to divide the available space between the plots. 
                /// 
                /// @param [in] workspaceName Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
                /// @param [in] plotName Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
                /// @param [in] traceName Name which will be assigned to the dataset within the specified plot window and workspace. 
                /// @param [in] data Data to be displayed in the plot. The data provided here must be a Unison structured variable
                /// @param [in] XP Placement of the plot along the x-axis of the workspace.
                /// @param [in] YP Placement of the plot along the y-axis of the workspace.
                /// @param [in] width Width of the plot along the x-axis of the workspace. 
                /// @param [in] height Height of the plot along the y-axis of the workspace. 
                /// @param [in] pconfig PlotConfiguration which defines the characteristics of the workspace, plot and trace.
                void Locked       (const StringS &workspaceName, const StringS &plotName, const StringS &traceName, const BasicVar &data, const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig);
               
                 /// @brief Add HTML data to the DataAnalysis tool in a locked workspace
                /// 
                /// Add a String of HTML data to the DataAnalysis tool within a locked workspace. A locked workspace
                /// is one in which the user is able to freely define the placement and size of each plot within the workspace. 
                /// A non-locked workspace evenly divides the available space between all of the plots. A locked workspace
                /// provides a more flexible way to divide the available space between the plots. 
                /// 
                /// @param [in] workspaceName Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
                /// @param [in] plotName Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
                /// @param [in] data Data to be displayed in the plot. The data provided here must be a Unison string variable containing HTML text data
                /// @param [in] XP Placement of the plot along the x-axis of the workspace.
                /// @param [in] YP Placement of the plot along the y-axis of the workspace.
                /// @param [in] width Width of the plot along the x-axis of the workspace. 
                /// @param [in] height Height of the plot along the y-axis of the workspace. 
                /// @param [in] pconfig Optional PlotConfiguration which defines the characteristics of the workspace, plot and trace.
                void LockedHTML   (const StringS &workspaceName, const StringS &plotName, const BasicVar &data, const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
               
                 /// @brief Add data to the DataAnalysis tool in a locked workspace as a line plot
                /// 
                /// Add a Unison structured variable to the DataAnalysis tool within a locked workspace as a simple line plot. A locked workspace
                /// is one in which the user is able to freely define the placement and size of each plot within the workspace. 
                /// A non-locked workspace evenly divides the available space between all of the plots. A locked workspace
                /// provides a more flexible way to divide the available space between the plots. 
                /// 
                /// @param [in] workspaceName Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
                /// @param [in] plotName Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
                /// @param [in] traceName Name which will be assigned to the dataset within the specified plot window and workspace. 
                /// @param [in] data Data to be displayed in the plot. The data provided here must be a Unison structured variable
                /// @param [in] XP Placement of the plot along the x-axis of the workspace.
                /// @param [in] YP Placement of the plot along the y-axis of the workspace.
                /// @param [in] width Width of the plot along the x-axis of the workspace. 
                /// @param [in] height Height of the plot along the y-axis of the workspace. 
                /// @param [in] pconfig Optional PlotConfiguration which defines the characteristics of the workspace, plot and trace.
                void LockedLine   (const StringS &workspaceName, const StringS &plotName, const StringS &traceName, const BasicVar &data,                         const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
                
                /// @brief Add data to the DataAnalysis tool in a locked workspace as a line plot with logrithmic x-axis scaling
                /// 
                /// Add a Unison structured variable to the DataAnalysis tool within a locked workspace as a simple line plot with logrithmic x-axis scaling. A locked workspace
                /// is one in which the user is able to freely define the placement and size of each plot within the workspace. 
                /// A non-locked workspace evenly divides the available space between all of the plots. A locked workspace
                /// provides a more flexible way to divide the available space between the plots. 
                /// 
                /// @param [in] workspaceName Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
                /// @param [in] plotName Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
                /// @param [in] traceName Name which will be assigned to the dataset within the specified plot window and workspace. 
                /// @param [in] data Data to be displayed in the plot. The data provided here must be a Unison structured variable
                /// @param [in] XP Placement of the plot along the x-axis of the workspace.
                /// @param [in] YP Placement of the plot along the y-axis of the workspace.
                /// @param [in] width Width of the plot along the x-axis of the workspace. 
                /// @param [in] height Height of the plot along the y-axis of the workspace. 
                /// @param [in] pconfig Optional PlotConfiguration which defines the characteristics of the workspace, plot and trace.
                void LockedLog    (const StringS &workspaceName, const StringS &plotName, const StringS &traceName, const BasicVar &data,                         const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
               
                void LockedLog    (const StringS &workspaceName, const StringS &plotName,                            const BasicVar &data,                         const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
                //void LockedScatter(const StringS &workspaceName, const StringS &plotName, const StringS &traceName, const BasicVar &datax, const BasicVar &datay, const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
                void LockedXY     (const StringS &workspaceName, const StringS &plotName, const StringS &traceName, const BasicVar &datax, const BasicVar &datay, const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
                void LockedXY     (const StringS &workspaceName, const StringS &plotName,                            const BasicVar &datax, const BasicVar &datay, const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
                void LockedXY     (const StringS &workspaceName, const StringS &plotName, const StringS &traceName, const BasicVar &dataxy,                       const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
                void LockedXY     (const StringS &workspaceName, const StringS &plotName,                            const BasicVar &dataxy,                       const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
                void Locked3D     (const StringS &workspaceName, const StringS &plotName, const StringS &traceName, const BasicVar &dataxyz,                      const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
                void Locked3D     (const StringS &workspaceName, const StringS &plotName,                            const BasicVar &dataxyz,                      const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
            
                // Specific plotting functions with preformatted axis and labels
                /// @brief Add data to the DataAnalysis tool as a constellation plot
                /// 
                /// Add data to the DataAnalysis tool as a constellation plot
                /// 
                /// @param [in] workspaceName Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
                /// @param [in] plotName Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
                /// @param [in] traceName Name which will be assigned to the dataset within the specified plot window and workspace. 
                /// @param [in] data Data to be displayed in the plot. The data provided here must be a Unison structured variable
                /// @param [in] trajectory Optional parameter to enable plotting of the constellation trajectory
                void Constellation  (const StringS &workspaceName, const StringS &plotName, const StringS &traceName, const BasicVar &data, const BoolS trajectory = false);
                
                /// @brief Add data to the DataAnalysis tool as a constellation plot
                /// 
                /// Add data to the DataAnalysis tool as a constellation plot
                /// 
                /// @param [in] workspaceName Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
                /// @param [in] plotName Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
                /// @param [in] traceName Name which will be assigned to the dataset within the specified plot window and workspace. 
                /// @param [in] data Data to be displayed in the plot. The data provided here must be a STL vector of complex doubles. 
                /// @param [in] trajectory Optional parameter to enable plotting of the constellation trajectory
                void Constellation  (const StringS &workspaceName, const StringS &plotName, const StringS &traceName, std::vector< std::complex<double> > &data, const BoolS trajectory = false);
               
                /// @brief Add data to the DataAnalysis tool as a spectrum plot
                /// 
                /// Add data to the DataAnalysis tool as a spectrum plot
                /// 
                /// @param [in] workspaceName Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
                /// @param [in] plotName Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
                /// @param [in] traceName Name which will be assigned to the dataset within the specified plot window and workspace. 
                /// @param [in] data Data to be displayed in the plot. The data provided here must be a Unison structured variable
                /// @param [in] fourier_freq Optional parameter to set the x-axis scaling to the fourier frequency of the spectrum (bin spacing)
                /// @param [in] freq_offset Optional parameter to set the x-axis offset to the start frequency of the spectrum
                void Spectrum       (const StringS &workspaceName, const StringS &plotName, const StringS &traceName, const BasicVar &data, const FloatS &fourier_freq = 1.0, const FloatS &freq_offset = 0.0);
                
                void TimeArray      (const StringS &workspaceName, const StringS &plotName, const StringS &traceName, const BasicVar &data, const FloatS &sample_rate = 1.0);
            
                void Text           (const StringS &workspaceName, const StringS &plotName, const StringS &text_data);
                void AddText        (const StringS &workspaceName, const StringS &plotName, const StringS &text_data);
                void AddTextHeader  (const StringS &workspaceName, const StringS &plotName, const StringS &header_text, TextHeadingLevel lvl = H4); 
                void ClearText      (const StringS &workspaceName, const StringS &plotName);
                StringS GetText     (const StringS &workspaceName, const StringS &plotName);
                
                // CLEANUP methods
                void ClearPlot(const StringS &workspaceName,const StringS &plotName);
            
                // Remove workspaces
                /// @brief Delete a single workspace
                /// 
                /// This method deletes a single workspace tab in the DataAnalysis tool
                /// 
                /// @param [in] workspaceName Name of the DataAnalysis workspace (tab) to be deleted.
                void DeleteWorkspace (const StringS &workspaceName);

                /// @brief Delete all workspaces
                /// 
                /// This method deletes all workspaces (tabs) in the DataAnalysis tool
                void DeleteAllWorkspaces();

                /// @brief Return the DataPlot object for the plot called plotName from the workspace given by workspaceName.
                /// 
                /// This method returns the DataPlot identifier for the plot named plotName that exists in the workspace given by workspaceName. 
                /// @param [in] workspaceName Name of the workspace where the plot exists.
                /// @param [in] plotName Name of the plot for which the DataPlot ID is being retrived for. This is the name from the Data Analysis Display Finder if it was added to it.  
                DataPlot GetDataPlot     (const StringS &workspaceName, const StringS &plotName);
                    
            private:
                int                 m_backgroundColor;
                StringS             calculatePrefix(const FloatS &value);       // Get the unit prefix from a floating point value
                FloatS              calculateScale (const StringS &prefix);     // Get the scale from the unit prefix
                FloatS              calculateSize  (const BasicVar &data);      // Get the scale from the unit prefix
                StringS             getSvUnits     (const BasicVar &data);      // Get the unit field from a BasicVar
                bool                comparePlotConfigs(const PlotConfiguration &pConfig1, const PlotConfiguration &pConfig2);
                void                PrintSvType    (SV_TYPE the_type);
                PlotConfiguration   DefaultConstellationConfig;
                PlotConfiguration   DefaultLineConfig;
                PlotConfiguration   DefaultXYConfig;
                PlotConfiguration   Default3DConfig;
                PlotConfiguration   DefaultLogConfig;
                PlotConfiguration   DefaultTextConfig;
                
                // Generate unique plot names
                StringS getUniquePlotName(const StringS &workspaceName, const StringS &plotName) const;
                
                // Fetch the objects
                PlotWS   getWorkspace(const StringS &workspaceName);
                DataPlot getPlot     (const StringS &workspaceName, const StringS &plotName);
                
                bool     plotExists  (const StringS &workspaceName, const StringS &plotName) const;

                // Internal method to handle all plotting
                void    createPlot (const StringS &workspaceName,
                                    const StringS &plotName,
                                    const StringS &traceName,
                                    const BasicVar &data,
                                    bool lockedWorkspace,
                                    PlotConfiguration &pconfig=defaultPlotConfiguration,
                                    int xP=-1,
                                    int yP=-1,
                                    int width=-1,
                                    int height=-1);
            };
            
            extern PlotWrapper PLOT;
            
        }; // namespace VSAPlotter
    }; // namespace APPS
};     // namespace UTL

#endif
