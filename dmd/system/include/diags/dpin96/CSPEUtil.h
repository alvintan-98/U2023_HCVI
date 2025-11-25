//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSPEUtil.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author:  Emil Goranov 
//                                   
// Description: 
//             
//
// 02/28/05 EG: Created
//

#ifndef __CSPEUTIL_H__
#define __CSPEUTIL_H__

#include "system/include/services/CPateRegDef.h"
#include "CSPETest.h"

class SPEController;    // forward declaration

/*-----------------------------------------------------------------------*/
class SPEUtil : public SPETest
{
public:
    SPEUtil(SPEController * ctrl, TDpinCard * dpin); 
    void _setPassed(bool f);
    bool _passed();
    int _check_cor_value(const pate::Level_Type volt_type, const unsigned ch, const int val);            
    double _chart(const char *title, const double *y_data, const double *x_data, 
                 const int size, const double step, bool f_disp);
    void _chart2(const char *title, 
                  const double *y_data, const double *x_data, const int size, 
                  const double ymin, const double ymax,  const int xpoints);
    void _hist(const char *title, const double y_data[], const unsigned size); 
    double _stdev(const double v[], const unsigned n) const;
    double _average(const double v[], const unsigned n) const;
private:
    bool f_passed;
};

extern int test_chart2();
extern int test_hist();

#endif // __CSPEUTIL_H__

