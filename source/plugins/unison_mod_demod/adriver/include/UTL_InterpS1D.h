///////////////////////////////////////////////////////////////////
//Name:          InterpS1D.h
//Purpose:       Generic 1 dimensional Interpolation Class
//Author:        James Kondel
//Copyright:     (c) LTXC 2012
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Nov 18, 2012   Created
///////////////////////////////////////////////////////////////////
#pragma once

#ifndef _INTERP_1D_H_
#define _INTERP_1D_H_

#include "Unison.h"
#include <stdio.h>
#include <vector>
#include <map>
#include <stdexcept>

namespace UTL {
    namespace APPS {

        enum INTERPOLATION_METHOD 
        {
            INTERPOLATE_LINEAR,             ///< Straight line interpolation
            INTERPOLATE_ZERO_ORDER_HOLD,    ///< Interpolate by holding the previous value
            INTERPOLATE_NEAREST,            ///< Nearest neighbor interpolation, select the closest value
            INTERPOLATE_COSINE              ///< Interpolation with a cosine function
        };
                          
        class InterpolateS1D
        {
        public:
            /// @brief Constructor defaults to INTERPOLATE_LINEAR
            InterpolateS1D();
        
            /// @brief Constructor allowing selection of the interpolation method
            InterpolateS1D(const INTERPOLATION_METHOD &method);
            
        
            /// @brief Constructor allowing selection of interpolation method and initializing dataset
            InterpolateS1D(const std::vector<double> &xVals, const std::vector<double> &yVals, const INTERPOLATION_METHOD &method);
        
            /// @brief Constructor allowing initialization of dataset and default linear interpolation
            InterpolateS1D(const std::vector<double> &xVals, const std::vector<double> &yVals);
        
            InterpolateS1D(FloatS1D &xVals,  FloatS1D &yVals, const INTERPOLATION_METHOD &method);
        
            ~InterpolateS1D();
        
            /// @brief Subscription operator to retrieve interpolated values of data
            double & operator[](const double & key);

        private:
            std::map<double, double> m_iterp_datamap;
            std::map<double, double> m_datamap;
            INTERPOLATION_METHOD m_InterpMethod;
        
            double LinearInterpolate(const double &x, const double &x_before, const double &x_after, const double &y_before, const double &y_after);
            double CosineInterpolate(const double &x, const double &x_before, const double &x_after, const double &y_before, const double &y_after);
            int GetIndexValue(const double &xVal, double &xBefore, double &xAfter, double &yBefore, double &yAfter);
    
    
        };
    }; // namespace APPS
};     // namespace UTL

#endif
