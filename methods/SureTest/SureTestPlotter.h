#pragma once

#include <Unison.h>
#include <tuple>
#include <vector>
#include <map>
#include <ostream>
#include <cmath>
#include <complex>

namespace UTL {
    namespace SureTest {

        std::string tostr(const char *format, ...);
        UTL::StringS toStringS(const char *format, ...);

        ///////////////////////////////////////////////////////////////////////////////
        //
        class Figure
        {
            public:
                UTL::PlotAxisConfig xaxisCfg;
                UTL::PlotAxisConfig yaxisCfg;
                UTL::PlotDataConfig dataCfg;
                UTL::PlotConfig plotCfg;

            public:
                Figure(const char *workspaceName = "Figure", const char *viewName = "");
                ~Figure();

                Figure& clear();
                Figure& reset();

                Figure& title(const std::string &title);
                Figure& title(const StringS& title);

                Figure& xAxis(const char *label, const char *units, const double scale = 1.0);
                Figure& yAxis(const char *label, const char *units, const double scale = 1.0);
                Figure& axes(const char *xLabel, const char *xUnits, const char *yLabel, const char *yUnits);

                Figure& color(int color);
                Figure& width(int width);
                Figure& plot(UTL::PLOT_DISPLAY_TYPE displayType, const std::string &dataName, const UTL::BasicVar &plotData);
                Figure& plot(UTL::PLOT_DISPLAY_TYPE displayType, const std::string &dataName, const std::vector<double> &x, const std::vector<double> &y);

                Figure& html(const std::ostringstream &s);
                Figure& html(const std::string &s);
                Figure& html(const char *s);
                Figure& html(const UTL::StringS s);

            private:
                Figure& display(const std::string &dataName, const UTL::BasicVar &dataValue);
                UTL::StringS workspaceName;
                UTL::StringS viewName;
                UTL::StringS plotID;

            private:
                int getPlotHandle();
        };
    }
}
