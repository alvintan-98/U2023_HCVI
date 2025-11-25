#include    "Unison.h"
#include    "CalFactors.h"
#include    "ModDemod.h"

GlobalFloatM    SourceCF        ("SourceCF",  0.0); //should this be a negative number in dB?
GlobalFloatM    MeasureCF       ("MeasureCF", 0.0);
GlobalFloatM    LjcCF           ("LjcCF",     0.0);

void CalFactorNH::Load_Calibrationfactors  (  )
{

    FloatM                      SrcOffset;
    FloatM                      MsrOffset;
    FloatM                      LjcOffset;
    FloatS1D                    SourceCfArray;
    FloatS1D                    MeasureCfArray;
    FloatS1D                    LjcCfArray;
    IntS                        SourceNumCf;
    IntS                        MeasureNumCf;
    IntS                        LjcNumCf;

    MD_MATH.GetFloatArray       (SYS.GetProgramPath()+"CalibrationFactors/SourceCF.txt",  SourceCfArray,  Ascii);
    MD_MATH.GetFloatArray       (SYS.GetProgramPath()+"CalibrationFactors/MeasureCF.txt", MeasureCfArray, Ascii);
    MD_MATH.GetFloatArray       (SYS.GetProgramPath()+"CalibrationFactors/LjcCF.txt",     LjcCfArray,     Ascii);
    SourceNumCf                 = SourceCfArray.GetSize();
    MeasureNumCf                = MeasureCfArray.GetSize();
    LjcNumCf                    = LjcCfArray.GetSize();

    printf("SourceCalFactors  Sites Available: %f\n", double(SourceNumCf));
    printf("MeasureCalFactors Sites Available: %f\n", double(MeasureNumCf));
    printf("LjcCalFactors     Sites Available: %f\n", double(LjcNumCf));
    
    Sites           SavedSites  = ActiveSites;
    SiteIter        site_iter   = SavedSites.Begin();
    for (; !site_iter.End(); ++site_iter) // Please Change to use one line
    {
        SrcOffset[*site_iter] = SourceCfArray[int(*site_iter)-1];
        MsrOffset[*site_iter] = MeasureCfArray[int(*site_iter)-1];
        LjcOffset[*site_iter] = LjcCfArray[int(*site_iter)-1];
        printf("SourceCalFactors  Site: %d  Value: %f dB\n", int(*site_iter), double(SrcOffset[*site_iter]));
        printf("MeasureCalFactors Site: %d  Value: %f dB\n", int(*site_iter), double(MsrOffset[*site_iter]));
        printf("LjcCalFactors     Site: %d  Value: %f dB\n", int(*site_iter), double(LjcOffset[*site_iter]));
    }

    SourceCF.Value()    =  SrcOffset;
    MeasureCF.Value()   =  MsrOffset;
    LjcCF.Value()       =  LjcOffset;

}

void CalFactorNH::GetCalFactor_LB_SRC ( PinM nh_port, FloatS nh_frequency,  FloatM &nh_port_calfactor)
{
    nh_port_calfactor   = SourceCF;
}
void CalFactorNH::GetCalFactor_LB_MSR ( PinM nh_port, FloatS nh_frequency,  FloatM &nh_port_calfactor)
{
    nh_port_calfactor   = MeasureCF;
}
void CalFactorNH::GetCalFactor_LB_LJC ( PinM nh_port, FloatS nh_frequency,  FloatM &nh_port_calfactor)
{
    nh_port_calfactor   = LjcCF;
}
void CalFactorNH::SetCalFactor_LB_SRC ( PinM nh_port, FloatS nh_frequency,  FloatM nh_port_calfactor)
{
    SourceCF.Value()    =  nh_port_calfactor;
}
void CalFactorNH::SetCalFactor_LB_MSR ( PinM nh_port, FloatS nh_frequency,  FloatM nh_port_calfactor)
{
    MeasureCF.Value()   =  nh_port_calfactor;
}
void CalFactorNH::SetCalFactor_LB_LJC ( PinM nh_port, FloatS nh_frequency,  FloatM nh_port_calfactor)
{
    LjcCF.Value()   =  nh_port_calfactor;
}
