#include "PlotUtils.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <filesystem>
#include "cosmlib/file/FileUtil.h"
#include "UnisonDiag.h"

namespace DCV {
    namespace DcvPlotUtils {
        void plotData(
                const std::string& title,
                const std::string& xlabel,
                const std::string& ylabel,
                const std::vector<std::string>& series_names,
                const std::vector<std::vector<std::pair<double, double>>>& series_data,
                const std::filesystem::path& csv_filename) 
        {
            std::ofstream file(csv_filename);
            if (!file) {
                std::cout << "Failed to open file: " << csv_filename << '\n';
                return;
            }

            file << "# title: " << title << '\n';
            file << "# xlabel: " << xlabel << '\n';
            file << "# ylabel: " << ylabel << '\n';

            for (size_t i = 0; i < series_names.size(); ++i) {
                file << "# series: " << series_names[i] << '\n';
                for (const auto& [x, y] : series_data[i]) {
                    file << x << ',' << y << '\n';
                }
            }

            file.close();

            std::string python_script = LTXC::Cosmos::FileUtil::getTargetPath() + "/common/scripts/plotter.py ";
            std::ostringstream command;
            command << "python3 " << python_script << csv_filename.string() <<" &";
            std::system(command.str().c_str());
        }

        void plotData(
            const std::string &title,
            const std::string &xlabel,
            const std::string &ylabel,
            const std::vector<std::string> &series_names,
            const UTL::FloatS1D &xData,
            const UTL::FloatS2D &yData,
            const std::filesystem::path &csv_filename)
        {
            if (yData.GetSize(2) != series_names.size()) {
                std::cout << "Invalid data: mismatch between series count and data rows. SeriesCount: " << series_names.size() << " DataRows: " << yData.GetSize(2) << std::endl;
                return;
            }

            std::vector<std::vector<std::pair<double, double>>> series_data;
            for (size_t i = 0; i < yData.GetSize(2); ++i) {
                const auto& y_values = yData[i];
                if (y_values.GetSize(1) != xData.GetSize()) {
                    std::cout << "Mismatch in x and y data lengths for series " << i - 1 << "\n";
                    return;
                }

                std::vector<std::pair<double, double>> series;
                for (size_t j = 0; j < xData.GetSize(); ++j) {
                    series.emplace_back(xData[j], y_values[j]);
                }
                series_data.push_back(std::move(series));
            }

            // Call the original plotData function
            plotData(title, xlabel, ylabel, series_names, series_data, csv_filename);
        }

        void plotData(
            const std::string &title,
            const std::string &xlabel,
            const std::string &ylabel,
            const std::vector<std::string> &series_names,
            const UTL::FloatS2D &yData,
            const std::filesystem::path &csv_filename)
        {
            if (yData.GetSize(2) != series_names.size()) {
                std::cout << "Invalid data: mismatch between series count and data rows. SeriesCount: " << series_names.size() << " DataRows: " << yData.GetSize(2) << std::endl;
                return;
            }

            std::vector<std::vector<std::pair<double, double>>> series_data;
            for (size_t i = 0; i < yData.GetSize(2); ++i) {
                const auto& y_values = yData[i];
                std::vector<std::pair<double, double>> series;
                for (size_t j = 0; j < y_values.GetSize(); ++j) {
                    series.emplace_back(j, y_values[j]);
                }
                series_data.push_back(std::move(series));
            }

            // Call the original plotData function
            plotData(title, xlabel, ylabel, series_names, series_data, csv_filename);
        }

         void plotData(
            const std::string &title,
            const std::string &xlabel,
            const std::string &ylabel,
            const std::string &series_names,
            const UTL::FloatS1D &yData,
            const std::filesystem::path &csv_filename)
        {
            std::vector<std::string> series_names_vec = {series_names};
            std::vector<std::vector<std::pair<double, double>>> series_data;
            std::vector<std::pair<double, double>> series;
            for (size_t j = 0; j < yData.GetSize(); ++j) {
                series.emplace_back(j, yData[j]);
            }
            series_data.push_back(std::move(series));
            // Call the original plotData function
            plotData(title, xlabel, ylabel, series_names_vec, series_data, csv_filename);
        }

        void plotBowTie(
                const std::string& title,
                const std::string& xlabel,
                const std::string& ylabel,
                std::vector<std::string>& series_names,
                const UTL::FloatS1D& xData,
                const UTL::FloatS1D& loLim,
                const UTL::FloatS1D& hiLim,
                const UTL::FloatS2D& yData,
                const std::filesystem::path& csv_filename)
        {
            std::vector<std::string> seriesName = series_names;
            if (yData.GetSize(2) != seriesName.size()) {
                std::cout << "Invalid data: mismatch between series count and data rows.\n";
                return;
            }

            if (loLim.GetSize() != xData.GetSize()) {
                std::cout << "Mismatch in x and y data lengths for LoLimits\n";
                return;
            }
            if (hiLim.GetSize() != xData.GetSize()) {
                std::cout << "Mismatch in x and y data lengths for HiLimits\n";
                return;
            }

            std::vector<std::vector<std::pair<double, double>>> series_data;
            // Add Data
            for (size_t i = 0; i < yData.GetSize(2); ++i) {
                const auto& y_values = yData[i];
                if (y_values.GetSize(1) != xData.GetSize()) {
                    std::cout << "Mismatch in x and y data lengths for series " << i - 1 << "\n";
                    return;
                }

                std::vector<std::pair<double, double>> series;
                for (size_t j = 0; j < xData.GetSize(); ++j) {
                    series.emplace_back(xData[j], y_values[j]);
                }
                series_data.push_back(std::move(series));
            }
            
            // Add Low Limits and High Limits
            std::vector<std::pair<double, double>> seriesL;
            std::vector<std::pair<double, double>> seriesH;
            for (size_t i = 0; i < xData.GetSize(); ++i) {
                seriesL.emplace_back(xData[i], loLim[i]);
                seriesH.emplace_back(xData[i], hiLim[i]);
                //std::cout << "loLim[" << i << "] : " << loLim[i] << std::endl;
                //std::cout << "hiLim[" << i << "] : " << hiLim[i] << std::endl;
            }
            series_data.push_back(std::move(seriesL));
            series_data.push_back(std::move(seriesH));
            seriesName.push_back("LoLim");
            seriesName.push_back("HiLim");

            // Call the original plotData function
            plotData(title, xlabel, ylabel, seriesName, series_data, csv_filename);
        }
    } // namespace DcvPlotUtils
} // namespace DCV
