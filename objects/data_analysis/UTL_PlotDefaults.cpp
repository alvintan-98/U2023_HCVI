#include <UTL_PlotDefaults.h>
#include <rtm.hxx>

UTL_PlotDefaults::
UTL_PlotDefaults() :
    BaseSharedObject(),
    BackgroundColor(0),
    VerticalGrid(false),
    HorizontalGrid(false),
    LegendSetting(),
    AxisDefaults_Mode(),
    AxisDefaults_TotalTicks(0),
    AxisDefaults_MajorTicks(0),
    AxisDefaults_Width(0),
    AxisDefaults_Precision(0),
    DataDefaults_Width(0),
    DataDefaults_Precision(0)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
}

UTL_PlotDefaults::
~UTL_PlotDefaults()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    LegendSetting.free();
    AxisDefaults_Mode.free();
}

void UTL_PlotDefaults::SetBackgroundColor(int val)
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    BackgroundColor = val;
}

void UTL_PlotDefaults::SetVerticalGrid(bool val)
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    VerticalGrid = val;
}

void UTL_PlotDefaults::SetHorizontalGrid(bool val)
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    HorizontalGrid = val;
}

void UTL_PlotDefaults::SetLegendSetting(const char *val)
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    LegendSetting.strcpy(val, BASE_SHARED_SHMINFO);
}

void UTL_PlotDefaults::SetAxisDefaults_Mode(const char *val)
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    AxisDefaults_Mode.strcpy(val, BASE_SHARED_SHMINFO);
}

void UTL_PlotDefaults::SetAxisDefaults_TotalTicks(int val)
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    AxisDefaults_TotalTicks = val;
}

void UTL_PlotDefaults::SetAxisDefaults_MajorTicks(int val)
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    AxisDefaults_MajorTicks = val;
}

void UTL_PlotDefaults::SetAxisDefaults_Width(int val)
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    AxisDefaults_Width = val;
}

void UTL_PlotDefaults::SetAxisDefaults_Precision(int val)
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    AxisDefaults_Precision = val;
}

void UTL_PlotDefaults::SetDataDefaults_Width(int val)
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    DataDefaults_Width = val;
}

void UTL_PlotDefaults::SetDataDefaults_Precision(int val)
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    DataDefaults_Precision = val;
}


