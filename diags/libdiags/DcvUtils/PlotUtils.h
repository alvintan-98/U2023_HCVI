#pragma once
///////////////////////////////////////////////////////////////////////////
//
// Module: PlotUtils.h
//
// Purpose: Utility function to plot data using Python matplotlib
//
//////////////////////////////////////////////////////////////////////////
#include <vector>
#include <string>
#include <filesystem>
#include "UnisonDiag.h"

namespace DCV {
    namespace DcvPlotUtils {
        // Base method, called by other overloads
        /**
         * @brief Plots data using matplotlib in Python.
         * 
         * @param title Title of the plot.
         * @param xlabel Label for the x-axis.
         * @param ylabel Label for the y-axis.
         * @param series_names Names of the data series to be plotted.
         * @param series_data Data for each series, where each series is a vector of (x, y) pairs.
         * @param csv_filename Path to the CSV file where data will be saved.
         */
        void plotData(
                const std::string& title,
                const std::string& xlabel,
                const std::string& ylabel,
                const std::vector<std::string>& series_names,
                const std::vector<std::vector<std::pair<double, double>>>& series_data,
                const std::filesystem::path& csv_filename = "/tmp/data.csv");

        /**
        * @brief Plots data with a single x-axis against multiple y-series.
        * 
        * @param title Title of the plot.
        * @param xlabel Label for the x-axis.
        * @param ylabel Label for the y-axis.
        * @param series_names Names of the data series to be plotted.
        * @param xData Data for the x-axis.
        * @param ydata Data for each series, where each series is a vector of y-values.
        * @param csv_filename Path to the CSV file where data will be saved.
        */
        void plotData(
            const std::string &title,
            const std::string &xlabel,
            const std::string &ylabel,
            const std::vector<std::string> &series_names,
            const UTL::FloatS1D &xData,
            const UTL::FloatS2D &yData,
            const std::filesystem::path &csv_filename = "/tmp/data.csv");

        /**
         * @brief Plots basic FloatS2D data.
         * @param title Title of the plot.
         * @param xlabel Label for the x-axis.
         * @param ylabel Label for the y-axis.
         * @param series_names Names of the data series to be plotted.
         * @param ydata Data for each series, where each series is a vector of y-values.
         * @param csv_filename Path to the CSV file where data will be saved.
         */
        void plotData(
            const std::string &title,
            const std::string &xlabel,
            const std::string &ylabel,
            const std::vector<std::string> &series_names,
            const UTL::FloatS2D &yData,
            const std::filesystem::path &csv_filename = "/tmp/data.csv");
        
        /** 
         * @brief Plots basic FloatS1D data.
         * @param title Title of the plot.
         * @param xlabel Label for the x-axis.
         * @param ylabel Label for the y-axis.
         * @param series_names Names of the data series to be plotted.
         * @param yData data to plot.
         * @param csv_filename Path to the CSV file where data will be saved.
         */
        void plotData(
            const std::string &title,
            const std::string &xlabel,
            const std::string &ylabel,
            const std::string &series_names,
            const UTL::FloatS1D &yData,
            const std::filesystem::path &csv_filename = "/tmp/data.csv");

        /**
         * @brief Plots a bow-tie style plot with upper and lower limits.
         * 
         * @param title Title of the plot.
         * @param xlabel Label for the x-axis.
         * @param ylabel Label for the y-axis.
         * @param series_names Names of the data series to be plotted.
         * @param xData Data for the x-axis.
         * @param loLim Lower limits for each series.
         * @param hiLim Upper limits for each series.
         * @param yData Data for each series, where each series is a vector of y-values.
         * @param csv_filename Path to the CSV file where data will be saved.
         */
        void plotBowTie(
                const std::string& title,
                const std::string& xlabel,
                const std::string& ylabel,
                std::vector<std::string>& series_names,
                const UTL::FloatS1D& xData,
                const UTL::FloatS1D& loLim,
                const UTL::FloatS1D& hiLim,
                const UTL::FloatS2D& yData,
                const std::filesystem::path& csv_filename = "/tmp/data.csv"
        );
    } // namespace DcvPlotUtils
} // namespace DCV
