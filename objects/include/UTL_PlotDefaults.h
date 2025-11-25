#pragma once

#include <sm_chrptr.hxx>
#include <BaseSharedObject.hxx>

class UTL_PlotDefaults : public BaseSharedObject {
public:
    UTL_PlotDefaults();
    ~UTL_PlotDefaults();

    void SetBackgroundColor(int);
    void SetVerticalGrid(bool);
    void SetHorizontalGrid(bool);
    void SetLegendSetting(const char *val);
    void SetAxisDefaults_Mode(const char *val);
    void SetAxisDefaults_TotalTicks(int);
    void SetAxisDefaults_MajorTicks(int);
    void SetAxisDefaults_Width(int);
    void SetAxisDefaults_Precision(int);
    void SetDataDefaults_Width(int);
    void SetDataDefaults_Precision(int);
    void Save (FILE * file = stderr, int indent = 0);
private:
    int BackgroundColor;
    bool VerticalGrid;
    bool HorizontalGrid;
    sm_chrptr LegendSetting;

    sm_chrptr AxisDefaults_Mode;
    int AxisDefaults_TotalTicks;
    int AxisDefaults_MajorTicks;
    int AxisDefaults_Width;
    int AxisDefaults_Precision;

    int DataDefaults_Width;
    int DataDefaults_Precision;
};

