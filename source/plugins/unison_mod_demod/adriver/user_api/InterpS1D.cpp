///////////////////////////////////////////////////////////////////
// Name:          InterpS1D.cpp
// Purpose:       Generic 1 dimensional Interpolation Class
// Author:        James Kondel
// Copyright:     (c) LTXC 2012
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Nov 18, 2012   Created
///////////////////////////////////////////////////////////////////

#include "UTL_InterpS1D.h"
#include <math.h>
#include <stdio.h>


namespace UTL {
    namespace APPS {

InterpolateS1D::InterpolateS1D()
{
    m_InterpMethod = INTERPOLATE_LINEAR;
    m_datamap.clear();
    m_iterp_datamap.clear();
    // datamap.GetMapRef()->clear();
}
InterpolateS1D::InterpolateS1D(const INTERPOLATION_METHOD &method)
{
    m_datamap.clear();
    m_iterp_datamap.clear();
    // datamap.GetMapRef()->clear();
    m_InterpMethod = method;
}
InterpolateS1D::InterpolateS1D(const std::vector<double> &xVals, const std::vector<double> &yVals,
                               const INTERPOLATION_METHOD &method)
{

    m_InterpMethod = method;
    m_datamap.clear();
    m_iterp_datamap.clear();
    // datamap.GetMapRef()->clear();
    unsigned long xSize = xVals.size();
    unsigned long ySize = yVals.size();

    if (xSize != ySize)
    {
        fprintf(stderr, "InterpolateS1D() ERROR, xVals and yVals must have the "
                        "same dimension\n");
        return;
    }

    for (unsigned long i = 0; i < xSize; i++)
    {
        m_datamap[xVals[i]] = yVals[i];
        //(*datamap.GetMapRef())[xVals[i]] = yVals[i];
    }
}
InterpolateS1D::InterpolateS1D(const std::vector<double> &xVals, const std::vector<double> &yVals)
{

    m_InterpMethod = INTERPOLATE_LINEAR;
    m_datamap.clear();
    m_iterp_datamap.clear();
    // datamap.GetMapRef()->clear();
    unsigned long xSize = xVals.size();
    unsigned long ySize = yVals.size();

    if (xSize != ySize)
    {
        fprintf(stderr, "InterpolateS1D() ERROR, xVals and yVals must have the "
                        "same dimension\n");
        return;
    }

    for (unsigned long i = 0; i < xSize; i++)
    {
        m_datamap[xVals[i]] = yVals[i];
        //(*datamap.GetMapRef())[xVals[i]] = yVals[i];
    }
}

InterpolateS1D::InterpolateS1D(FloatS1D &xVals, FloatS1D &yVals, const INTERPOLATION_METHOD &method)
{

    m_InterpMethod = method;
    m_datamap.clear();
    m_iterp_datamap.clear();

    unsigned long xSize = xVals.GetSize();
    unsigned long ySize = yVals.GetSize();

    if (xSize != ySize)
    {
        fprintf(stderr, "InterpolateS1D() ERROR, xVals and yVals must have the "
                        "same dimension\n");
        return;
    }
    double *xptr, *yptr, *noptr;

    xVals.GetPointers(xptr, noptr);
    yVals.GetPointers(yptr, noptr);

    for (unsigned long i = 0; i < xSize; i++)
    {
        m_datamap[xptr[i]] = yptr[i];
    }
}

InterpolateS1D::~InterpolateS1D()
{
    m_datamap.clear();
    m_iterp_datamap.clear();
}
// const double & InterpolateS1D::operator[](const double & key) const
//{

// printf("const ver\n");
// return m_datamap.find(key)->second;

//}
double &InterpolateS1D::operator[](const double &key)
{
    double xb, xa, yb, ya;
    GetIndexValue(key, xb, xa, yb, ya);

    // printf("Key %f  xb %f  xa  %f   yb  %f   ya %f", key, xb, xa, yb, ya);

    double newValue;
    switch (m_InterpMethod)
    {
    case (INTERPOLATE_LINEAR):
        newValue = LinearInterpolate(key, xb, xa, yb, ya);
        break;
    case (INTERPOLATE_ZERO_ORDER_HOLD):
        newValue = yb;
        break;
    case (INTERPOLATE_NEAREST):
        if (fabs(key - xb) < fabs(key - xa))
            newValue = yb;
        else
            newValue = ya;
        break;
    case (INTERPOLATE_COSINE):
        newValue = CosineInterpolate(key, xb, xa, yb, ya);
        break;
    default:
        newValue = LinearInterpolate(key, xb, xa, yb, ya);
        break;
    }

    // printf("   New value %f\n", newValue);
    // For a linear interpolation we can simply insert this value
    // and make it part of the set
    // This will not be true for non-linear interpolation methods
    // In the case of pure assignment ie: MyInterpolateS1D[10] = 100;, this will
    // get overwritten
    // m_datamap[key] = newValue;
    m_iterp_datamap[key] = newValue;

    //   return m_datamap[key];
    return m_iterp_datamap[key];
}
double InterpolateS1D::LinearInterpolate(const double &x, const double &x_before, const double &x_after,
                                         const double &y_before, const double &y_after)
{

    if (x_before == x_after) // Same X values, dont want to div by 0, no need to
                             // interpolate anyway
        return (y_before);

    double s = (y_after - y_before) / (x_after - x_before);
    return (((x - x_before) * s) + y_before);
}
double InterpolateS1D::CosineInterpolate(const double &x, const double &x_before, const double &x_after,
                                         const double &y_before, const double &y_after)
{

    if (x_before == x_after) // Same X values, dont want to div by 0, no need to
                             // interpolate anyway
        return (y_before);

    double range  = x_after - x_before;
    double pct    = (x - x_before) / (range);
    double ppi    = M_PI * pct;
    double cosval = ((-cos(ppi) + 1) / 2.0) * (y_after - y_before);

    return ((cosval) + y_before);
}
int InterpolateS1D::GetIndexValue(const double &xVal, double &xBefore, double &xAfter, double &yBefore, double &yAfter)
{

    // See if the map is empty. It shouldnt be...
    if (m_datamap.empty())
    // if((*datamap.GetMapRef()).empty())
    {
        xBefore = 0;
        xAfter  = 0;
        yBefore = 0;
        yAfter  = 0;
        return (-1);
    }

    // Map is stored sorted from lowest to highest
    std::map<double, double>::iterator afterIt = m_datamap.lower_bound(xVal);
    // std::map<double, double>::iterator afterIt
    // =(*datamap.GetMapRef()).lower_bound(xVal);

    if (afterIt == m_datamap.end()) // xval requested is higher than max xval in
                                    // the list, return the max value...
    // if(afterIt ==(*datamap.GetMapRef()).end()) //xval requested is higher than
    // max xval in the list, return the max value...
    {

        std::map<double, double>::reverse_iterator lastOne = m_datamap.rbegin();
        // std::map<double, double>::reverse_iterator lastOne =
        // (*datamap.GetMapRef()).rbegin();
        yBefore = yAfter = (*lastOne).second;
        xBefore = xAfter = (*lastOne).first;
    }
    else
    {
        // We are the very last freq
        // We are the very first freq
        // or we have found the xval exactly, return index_before and index_after as
        // the same value
        // We will NOT attempt to extrapolate above and below the last xval, just
        // going to hold the last value}
        if ((afterIt == m_datamap.begin()) || ((*afterIt).first == xVal))
        // if((afterIt == (*datamap.GetMapRef()).begin())||((*afterIt).first ==
        // xVal))
        {

            yBefore = yAfter = (*afterIt).second;
            xBefore = xAfter = (*afterIt).first;
        }
        else
        { // We are in the middle somewhere

            yAfter = (*afterIt).second;
            xAfter = (*afterIt).first;
            afterIt--;
            yBefore = (*afterIt).second;
            xBefore = (*afterIt).first;
        }
    }
    return (0);
}

    }; // namespace APPS
};     // namespace UTL         
