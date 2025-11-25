#include <Unison.h>

#include <stdio.h>
#include <tuple>
#include <vector>
#include <map>
#include <ostream>
#include <cmath>
#include <complex>

#include "SureTestPlotter.h"

using namespace UTL;
using namespace std;

namespace UTL {

    namespace SureTest {

        string tostr(const char *format, ...)
        {
            char text[256];
            va_list arglist;
            va_start(arglist, format);
            vsnprintf(text, sizeof(text), format, arglist);
            va_end(arglist);
            return string(text);
        }

        StringS toStringS(const char *format, ...)
        {
            char text[256];
            va_list arglist;
            va_start(arglist, format);
            vsnprintf(text, sizeof(text), format, arglist);
            va_end(arglist);
            return StringS(text);
        }

        ///////////////////////////////////////////////////////////////////////////////
        //
        Figure::Figure(const char *workspaceName, const char *viewName) :
                workspaceName(workspaceName), viewName(viewName)
        {
            plotID = this->workspaceName + this->viewName;

            xaxisCfg.Mode = PLOT_AUTO_SCALE;
            xaxisCfg.Label = "";
            xaxisCfg.Units = "";
            xaxisCfg.Multiplier = 1.0;
            xaxisCfg.Offset = 0.0;
            xaxisCfg.TotalTicks = 10;
            xaxisCfg.NumMajorTicks = 4;
            xaxisCfg.Width = 0;
            xaxisCfg.Precision = 2;
            xaxisCfg.Min = UTL_VOID;
            xaxisCfg.Max = UTL_VOID;
            xaxisCfg.DisplayAsLog = false;

            yaxisCfg.Mode = PLOT_AUTO_SCALE;
            yaxisCfg.Label = "";
            yaxisCfg.Units = "";
            yaxisCfg.Multiplier = 1.0;
            yaxisCfg.Offset = 0.0;
            yaxisCfg.TotalTicks = 5;
            yaxisCfg.NumMajorTicks = 10;
            yaxisCfg.Width = 0;
            yaxisCfg.Precision = 3;
            yaxisCfg.Min = UTL_VOID;
            yaxisCfg.Max = UTL_VOID;
            yaxisCfg.DisplayAsLog = false;

            dataCfg.Type = PAIRS_LINE_PLOT;    //STEP_PLOT;
            dataCfg.Color = -1;    //3;
            dataCfg.Width = 0;
            dataCfg.Precision = 3;
            dataCfg.XAxisIndex = 0;
            dataCfg.YAxisIndex = 0;
            dataCfg.ZAxisIndex = 0;
            dataCfg.HistogramBinCount = 18;

            plotCfg.Title = "";
            plotCfg.SubTitle = "";
            plotCfg.Type = WAVEFORM_PLOT;
            plotCfg.BGColor = 15;
            plotCfg.Persistence = 1;
            plotCfg.Legend = PLOT_LEGEND_BOT;    //PLOT_NO_LEGEND;
            plotCfg.EnableVertGrid = true;
            plotCfg.EnableHorizGrid = true;
            plotCfg.SwapXandY = false;
        }

        Figure::~Figure()
        {
        }

        Figure& Figure::title(const std::string &title)
        {
            plotCfg.Title = title.c_str();
            return *this;
        }

        Figure& Figure::title(const StringS &title)
        {
            plotCfg.Title = title;
            return *this;
        }

        Figure& Figure::xAxis(const char *label, const char *units, const double scale)
        {
            xaxisCfg.Label = label;
            xaxisCfg.Units = units;
            xaxisCfg.Multiplier = scale;
            return *this;
        }

        Figure& Figure::yAxis(const char *label, const char *units, const double scale)
        {
            yaxisCfg.Label = label;
            yaxisCfg.Units = units;
            yaxisCfg.Multiplier = scale;
            return *this;
        }

        Figure& Figure::axes(const char *xLabel, const char *xUnits, const char *yLabel, const char *yUnits)
        {
            xaxisCfg.Label = xLabel;
            xaxisCfg.Units = xUnits;
            yaxisCfg.Label = yLabel;
            yaxisCfg.Units = yUnits;
            return *this;
        }

        Figure& Figure::color(int color)
        {
            dataCfg.Color = color;
            return *this;
        }

        Figure& Figure::width(int width)
        {
            dataCfg.Width = width;
            return *this;
        }

        int Figure::getPlotHandle()
        {
            int plotHandle = -1;

            if (RunTime.GetStorageData(workspaceName).GetSize() == 0) {
                return plotHandle;
            }

            PlotWS workspace;

            int tabHandle = RunTime.GetStorageData(workspaceName)[0].GetIntS();
            if (tabHandle > -1) {
                workspace = PlotWS::Find(tabHandle);
            }

            if (!workspace.IsShownAsTab()) {
                return plotHandle;
            }

            if (RunTime.GetStorageData(plotID).GetSize() == 0) {
                return plotHandle;
            }

            plotHandle = RunTime.GetStorageData(plotID)[0].GetIntS();
            return plotHandle;
        }

        Figure& Figure::clear()
        {
            int plotHandle = getPlotHandle();

            if (plotHandle > -1) {
                DataPlot data;
                data.SetName(viewName);
                data = DataPlot::Find(plotHandle);
                data.ClearPlot();
            }
            return *this;
        }

        Figure& Figure::reset()
        {
            int plotHandle = getPlotHandle();

            if (plotHandle != -1) {
                DataPlot data;
                data.SetName(viewName);
                data = DataPlot::Find(plotHandle);
                data.ResetPlot();

                // We can't delete the key in global storage, but we can re-initialize it
                RunTime.GetStorageData(plotID)[0] = IntS(-1);
            }
            return *this;
        }

        Figure& Figure::display(const string &dataName, const BasicVar &data)
        {
            if (RunTime.GetStorageData(workspaceName).GetSize() == 0) {
                RunTime.GetStorageData(workspaceName).Resize(1);
                RunTime.GetStorageData(workspaceName)[0] = IntS(-1);
            }

            PlotWS workspace;

            int workspaceHandle = RunTime.GetStorageData(workspaceName)[0].GetIntS();
            if (workspaceHandle != -1) {
                workspace = PlotWS::Find(workspaceHandle);
            }

            if (!workspace.IsShownAsTab()) {
                workspaceHandle = workspace.GetWorkspaceHandle();
                RunTime.GetStorageData(workspaceName)[0] = IntS(workspaceHandle);
            }

            if (RunTime.GetStorageData(plotID).GetSize() == 0) {
                RunTime.GetStorageData(plotID).Resize(1);
                RunTime.GetStorageData(plotID)[0] = IntS(-1);
            }

            DataPlot plot(plotID);

            int plotHandle = RunTime.GetStorageData(plotID)[0].GetIntS();
            if (plotHandle != -1) {
                plot = DataPlot::Find(plotHandle);
            }

            if (!plot.IsInFinder()) {
                plot.AddToFinder(workspaceName);
                workspace.AddPlot(plot);
            }

            plotHandle = plot.GetPlotHandle();
            RunTime.GetStorageData(plotID)[0] = IntS(plotHandle);

            if (plotHandle != -1) {
                plot.SetName(StringS(viewName));
                plot.SetData(StringS(dataName.c_str()), data);

                plot.ConfigurePlot(plotCfg);
                plot.ConfigureData(StringS(dataName.c_str()), dataCfg);
                plot.ConfigureAxis(X_PLOT_AXIS, 0, xaxisCfg);
                plot.ConfigureAxis(Y_PLOT_AXIS, 0, yaxisCfg);
            }

            if (workspaceHandle > -1 && !workspace.IsShownAsTab()) {
                workspace.SetAsTab(workspaceName);
            }
            return *this;
        }

        Figure& Figure::plot(PLOT_DISPLAY_TYPE displayType, const std::string &dataName, const UTL::BasicVar &data)
        {
            dataCfg.Type = displayType;
            return display(dataName, data);
        }

        Figure& Figure::plot(PLOT_DISPLAY_TYPE displayType, const string &dataName, const vector<double> &x, const vector<double> &y)
        {
            dataCfg.Type = displayType;
            FloatS1D data(x.size() * 2);
            for (int i = 0; i < x.size(); i++) {
                data[i * 2] = x[i];
                data[i * 2 + 1] = y[i];
            }
            return display(dataName, data);
        }

        Figure& Figure::html(const std::ostringstream &s)
        {
            return html(s.str());
        }

        Figure& Figure::html(const std::string &s)
        {
            return html(s.c_str());
        }

        Figure& Figure::html(const char *s)
        {
            return html(StringS(s));
        }

        Figure& Figure::html(const UTL::StringS s)
        {
            dataCfg.Type = HTML_STRING;
            plotCfg.Type = HTML_PLOT;
            return display((const char *)viewName, s);
        }
    }
}
