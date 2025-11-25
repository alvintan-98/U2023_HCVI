#include "g1.h"
#include "target_name.h"

UTL_G1 G1;

const	char *G1_NAME	 =	"g1";
const	char *G1_VERSION = 	BUILD_ID;

class G1_DRIVER : public UTL_DRIVER
{
	public:

  	// constructor creates single object 
    G1_DRIVER() : UTL_DRIVER( G1_NAME, G1_VERSION, UTL_DRIVER_TYPE_GENERIC_APPS ) {}
  
  	// create and register resource and properties
	void Initialize( UTL_DRIVER_MODE driver_mode );
};

G1_DRIVER* G1Driver = NULL;

class G1_GDT_Instrument : public UTL_GDT_INSTRUMENT {
    public:
        G1_GDT_Instrument( const char *name, int hw_type ) : UTL_GDT_INSTRUMENT( name, hw_type ) 	{ }
        ~G1_GDT_Instrument() 							{ }
        int OnLoad( void ) 							{ return 0; }
        int OnUnload( void ) 							{ return 0; }
        int Initialize();
        void GetProperties(const PinML& pins);
        void CheckProperties(const PinM&  pin);
        void ApplyProperties(const PinM&  pin);
        void DoOperation(const PinML& pins, int operation);
    private:
};


void G1_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode )
{
  // float
  RegisterPropertyName(G1_PR_FS, "G1_FLOAT_S",    "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_S);
  RegisterPropertyName(G1_PR_FS1D, "G1_FLOAT_S1D",  "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_S1D);
  RegisterPropertyName(G1_PR_FS2D, "G1_FLOAT_S2D",  "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_S2D);
  RegisterPropertyName(G1_PR_FM, "G1_FLOAT_M",    "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_M);
  RegisterPropertyName(G1_PR_FM1D, "G1_FLOAT_M1D",  "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_M1D);
  RegisterPropertyName(G1_PR_FM2D, "G1_FLOAT_M2D",  "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_M2D);
  RegisterPropertyName(G1_PR_FPM1D, "G1_FLOAT_PM1D", "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName(G1_PR_FPM2D, "G1_FLOAT_PM2D", "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D);

  // float empty
  RegisterPropertyName(G1_PR_EFS, "G1_FLOAT_S_EMPTY",   "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_S);
  RegisterPropertyName(G1_PR_EFM, "G1_FLOAT_M_EMPTY",   "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_M);
  RegisterPropertyName(G1_PR_EFM1D, "G1_FLOAT_PM1D_EMPTY", "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName(G1_PR_EFM2D, "G1_FLOAT_PM2D_EMPTY", "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D);

  // string
  RegisterPropertyName(G1_PR_SS, "G1_STRING_S",   "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRING_S);
  RegisterPropertyName(G1_PR_SM, "G1_STRING_M",   "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRING_M);
  RegisterPropertyName(G1_PR_SM1D, "G1_STRING_PM1D", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRING_PM1D);
  RegisterPropertyName(G1_PR_SM2D, "G1_STRING_PM2D", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRING_PM2D);

  // enum
  RegisterPropertyName(G1_PR_EM1D, "G1_ENUM_PM1D", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);

  // pinml
  RegisterPropertyName(G1_PR_PML, "G1_PINML",      "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_PIN_ML);

  // basic var
  RegisterPropertyName(G1_PR_BS, "G1_BASICVAR_S", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_BASICVAR_S);

  // struct
  RegisterPropertyName(G1_PR_ST, "G1_STRUCT",       "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
  RegisterPropertyName(G1_PR_STP, "G1_STRUCT_PINML", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

  // extra
  RegisterPropertyName(G1_PR_FSE, "G1_FLOAT_S_EXTRA",   "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_S);
  RegisterPropertyName(G1_PR_FME, "G1_FLOAT_M_EXTRA",   "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_M);
  RegisterPropertyName(G1_PR_FM1DE, "G1_FLOAT_PM1D_EXTRA", "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName(G1_PR_FM2DE, "G1_FLOAT_PM2D_EXTRA", "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D);
  
  // MT
  RegisterPropertyName(G1_PR_MTREPORT_ALL, 	"G1_MT_REPORT_ALL", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_PM1D);
  RegisterPropertyName(G1_PR_MTREPORT_ONE, 	"G1_MT_REPORT_ONE", "", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_PM1D);
  RegisterPropertyName(G1_PR_MT_ALL, 		"G1_MT_ALL", 		"", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_PM1D);

  // Results per driver
  RegisterPropertyName(G1_PR_RESULTS_PER_DRIVER, 	"G1_RESULTS_PER_DRIVER", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC);
  
  
  // Register properties with muxed cache
  RegisterPropertyName(G1_PR_MUX_FPM1D, "G1_MUXED_FLOAT_PM1D",    "V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
  RegisterPropertyName(G1_PR_MUX_IPM1D, "G1_MUXED_INT_PM1D",      "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_PM1D);
  RegisterPropertyName(G1_PR_MUX_UPM1D, "G1_MUXED_UNSIGNED_PM1D", "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
  RegisterPropertyName(G1_PR_MUX_EPM1D, "G1_MUXED_ENUM_PM1D",     "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
  RegisterPropertyName(G1_PR_MUX_BPM1D, "G1_MUXED_BOOL_PM1D",     "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_BOOL_PM1D);
  RegisterPropertyName(G1_PR_MUX_SPM1D, "G1_MUXED_STRING_PM1D",   "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRING_PM1D);
  
  //	RegisterGDTInstrument(new G1_GDT_Instrument(G1_NAME) );
}

//-------------------------------------------------------------------------------------------------
// VI_GDTInstrument Class
//-------------------------------------------------------------------------------------------------

// Create the GDT properties.
// The enumerated lists are supposed to be loaded by the GDT infrastructure
// from the XML files when such a file is selected.
//
int G1_GDT_Instrument::Initialize ()    
{
  RegisterProperty (G1_GDT_PR_FM, new UTL_GDT_PROPERTY ("FloatM", GDT_PROPERTY_TYPE_FLOAT, "V", true, "FloatM Property"));
  RegisterProperty (G1_GDT_PR_FPM1D, new UTL_GDT_PROPERTY ("FloatM1D", GDT_PROPERTY_TYPE_FLOAT, "V", true, "FloatM1D Property"));
  RegisterProperty (G1_GDT_PR_SM, new UTL_GDT_PROPERTY ("StringM", GDT_PROPERTY_TYPE_STRING, "", true, "StringM Property"));
  RegisterProperty (G1_GDT_PR_SM1D, new UTL_GDT_PROPERTY ("StringM1D", GDT_PROPERTY_TYPE_STRING, "", true, "StringM1D Property"));

  return 0;
}

void G1_GDT_Instrument::GetProperties (const PinML& pins)
{
  if (PropertyExists(G1_GDT_PR_FM)) {
    G1.PID(G1_PR_FM);
    SetPropertyValueFloatM(G1_GDT_PR_FM, pins, G1.ReadM());
  }
  if (PropertyExists(G1_GDT_PR_FPM1D)) {
    G1.PID(G1_PR_FPM1D);
    SetPropertyValueStringM1D(G1_GDT_PR_FPM1D, pins, G1.ReadSPM1D(pins));
  }
  if (PropertyExists(G1_GDT_PR_SM)) {
    G1.PID(G1_PR_SM);
    SetPropertyValueStringM(G1_GDT_PR_SM, pins, G1.ReadSM());
  }
  if (PropertyExists(G1_GDT_PR_SM1D)) {
    G1.PID(G1_PR_SM1D);
    SetPropertyValueStringM1D(G1_GDT_PR_SM1D, pins, G1.ReadSPM1D(pins));
  }
}

void G1_GDT_Instrument::CheckProperties (const PinM& pin)
{
	// No dependent properties as of yet.
}

void G1_GDT_Instrument::ApplyProperties (const PinM& pin)
{
  if (PropertyExists(G1_GDT_PR_FM)) {
    G1.PID(G1_PR_FM);
    if (PropertyHasNewValue(G1_GDT_PR_FM, pin))
       G1.Write(FloatM(GetPropertyValueFloatS(G1_GDT_PR_FM, pin)));
  }
  if (PropertyExists(G1_GDT_PR_FPM1D)) {
    G1.PID(G1_PR_FPM1D);
    if (PropertyHasNewValue(G1_GDT_PR_FPM1D, pin))
       G1.Write(pin, FloatM1D(1, GetPropertyValueFloatS(G1_GDT_PR_FPM1D, pin)));
  }
  if (PropertyExists(G1_GDT_PR_SM)) {
    G1.PID(G1_PR_SM);
    if (PropertyHasNewValue(G1_GDT_PR_SM, pin))
       G1.Write(StringM(GetPropertyValueStringS(G1_GDT_PR_SM, pin)));
  }
  if (PropertyExists(G1_GDT_PR_SM1D)) {
    G1.PID(G1_PR_SM1D);
    if (PropertyHasNewValue(G1_GDT_PR_SM1D, pin))
       G1.Write(pin, StringM1D(1, GetPropertyValueStringS(G1_GDT_PR_SM1D, pin)));
  }
}

void G1_GDT_Instrument::DoOperation (const PinML& pins, int operation)
{
	// No operations yet
}

// ***************************************************************************** 

extern "C"
UTL_DRIVER* get_g1_driver_instance()
{
  return G1Driver ? G1Driver : G1Driver = new G1_DRIVER();
}

UTL_G1::UTL_G1()
{}

void UTL_G1::PID(int pid)
{
  PropID = pid;
}

// READ
FloatS    UTL_G1::ReadS ()                                            { FloatS v;                             G1Driver->GetPropertyManager()->ReadProperty(PropID, v, UTL_VOID);    return v; }
FloatS1D  UTL_G1::ReadS1D ()                                          { FloatS1D v(4);                        G1Driver->GetPropertyManager()->ReadProperty(PropID, v, UTL_VOID);    return v; }
FloatS2D  UTL_G1::ReadS2D ()                                          { FloatS2D v(4,2);                      G1Driver->GetPropertyManager()->ReadProperty(PropID, v, UTL_VOID);    return v; }
FloatM    UTL_G1::ReadM ()                                            { FloatM v;                             G1Driver->GetPropertyManager()->ReadProperty(PropID, v, UTL_VOID);    return v; }
FloatM1D  UTL_G1::ReadM1D ()                                          { FloatM1D v(2);                        G1Driver->GetPropertyManager()->ReadProperty(PropID, v, UTL_VOID);    return v; }
FloatM2D  UTL_G1::ReadM2D ()                                          { FloatM2D v(2,2);                      G1Driver->GetPropertyManager()->ReadProperty(PropID, v, UTL_VOID);    return v; }
FloatM1D  UTL_G1::ReadPM1D (const PinML& p)                           { FloatM1D v(p.GetNumPins());           G1Driver->GetPropertyManager()->ReadProperty(PropID, p, v, UTL_VOID); return v; }
FloatM1D  UTL_G1::ReadPM1DSIM (const PinML& p, const FloatM1D& s)     { FloatM1D v(p.GetNumPins());           G1Driver->GetPropertyManager()->ReadProperty(PropID, p, v, s);        return v; }
FloatM2D  UTL_G1::ReadPM2D (const PinML& p)                           { FloatM2D v(p.GetNumPins(),2);         G1Driver->GetPropertyManager()->ReadProperty(PropID, p, v, UTL_VOID); return v; }
StringS   UTL_G1::ReadSS ()                                           { StringS v;                            G1Driver->GetPropertyManager()->ReadProperty(PropID, v, UTL_VOID);    return v; }
StringM   UTL_G1::ReadSM ()                                           { StringM v;                            G1Driver->GetPropertyManager()->ReadProperty(PropID, v, UTL_VOID);    return v; }
StringM1D UTL_G1::ReadSPM1D (const PinML& p)                          { StringM1D v(p.GetNumPins());          G1Driver->GetPropertyManager()->ReadProperty(PropID, p, v, UTL_VOID); return v; }


EnumM1D<ENUM_M1D> UTL_G1::ReadEPM1D (const PinML& p)                  { EnumM1D<ENUM_M1D> v(p.GetNumPins());  G1Driver->GetPropertyManager()->ReadProperty(PropID, p, v, (EnumM1D<ENUM_M1D>)UTL_VOID); return v; }
BasicVar  UTL_G1::ReadBS ()                                           { BasicVar v;                           G1Driver->GetPropertyManager()->ReadProperty(PropID, v);              return v; }
void      UTL_G1::ReadST (int& i, float& f, bool& b)                  { STRUCT_S v;                           G1Driver->GetPropertyManager()->ReadProperty(PropID, v);    i = v.i; f = v.f; b = v.b; }
void      UTL_G1::ReadST (const PinML& p, int& i, float& f, bool& b)  { STRUCT_S v;                           G1Driver->GetPropertyManager()->ReadProperty(PropID, p, v); i = v.i; f = v.f; b = v.b; }
// GET                                                      
FloatS    UTL_G1::GetS ()                           { FloatS v;                             G1Driver->GetPropertyManager()->GetProperty(PropID, v);     return v; }
FloatS1D  UTL_G1::GetS1D ()                         { FloatS1D v(4);                        G1Driver->GetPropertyManager()->GetProperty(PropID, v);     return v; }
FloatS2D  UTL_G1::GetS2D ()                         { FloatS2D v(4,2);                      G1Driver->GetPropertyManager()->GetProperty(PropID, v);     return v; }
FloatM    UTL_G1::GetM ()                           { FloatM v;                             G1Driver->GetPropertyManager()->GetProperty(PropID, v);     return v; }
FloatM1D  UTL_G1::GetM1D ()                         { FloatM1D v(2);                        G1Driver->GetPropertyManager()->GetProperty(PropID, v);     return v; }
FloatM2D  UTL_G1::GetM2D ()                         { FloatM2D v(2,2);                      G1Driver->GetPropertyManager()->GetProperty(PropID, v);     return v; }
FloatM1D  UTL_G1::GetPM1D (const PinML& p)          { FloatM1D v(p.GetNumPins());           G1Driver->GetPropertyManager()->GetProperty(PropID, p, v);  return v; }
FloatM2D  UTL_G1::GetPM2D (const PinML& p)          { FloatM2D v(p.GetNumPins(),2);         G1Driver->GetPropertyManager()->GetProperty(PropID, p, v);  return v; }
StringS   UTL_G1::GetSS ()                          { StringS v;                            G1Driver->GetPropertyManager()->GetProperty(PropID, v);     return v; }


StringM1D UTL_G1::GetSPM1D (const PinML& p)         { StringM1D v(p.GetNumPins());          G1Driver->GetPropertyManager()->GetProperty(PropID, p, v);  return v; }


EnumM1D<ENUM_M1D> UTL_G1::GetEPM1D (const PinML& p) { EnumM1D<ENUM_M1D> v(p.GetNumPins());  G1Driver->GetPropertyManager()->GetProperty(PropID, p, v);  return v; }

IntM1D       UTL_G1::GetIPM1D (const PinML& p)      { IntM1D v(p.GetNumPins());             G1Driver->GetPropertyManager()->GetProperty(PropID, p, v);  return v; }
UnsignedM1D  UTL_G1::GetUPM1D (const PinML& p)      { UnsignedM1D v(p.GetNumPins());        G1Driver->GetPropertyManager()->GetProperty(PropID, p, v);  return v; }
BoolM1D      UTL_G1::GetBPM1D (const PinML& p)      { BoolM1D v(p.GetNumPins());            G1Driver->GetPropertyManager()->GetProperty(PropID, p, v);  return v; }


// WRITE                                                    
void UTL_G1::Write (const FloatS& v)                            {                                         G1Driver->GetPropertyManager()->WriteProperty(PropID, v);     }
void UTL_G1::Write (const FloatS1D& v)                          {                                         G1Driver->GetPropertyManager()->WriteProperty(PropID, v);     }
void UTL_G1::Write (const FloatS2D& v)                          {                                         G1Driver->GetPropertyManager()->WriteProperty(PropID, v);     }
void UTL_G1::Write (const FloatM& v)                            {                                         G1Driver->GetPropertyManager()->WriteProperty(PropID, v);     }
void UTL_G1::Write (const FloatM1D& v)                          {                                         G1Driver->GetPropertyManager()->WriteProperty(PropID, v);     }
void UTL_G1::Write (const FloatM2D& v)                          {                                         G1Driver->GetPropertyManager()->WriteProperty(PropID, v);     }
void UTL_G1::Write (const PinML& p, const FloatM& v)            { Write(p, FloatM1D(p.GetNumPins(), v));                                                                }
void UTL_G1::Write (const PinML& p, const FloatM1D& v)          {                                         G1Driver->GetPropertyManager()->WriteProperty(PropID, p, v);  }
void UTL_G1::Write (const PinML& p, const FloatM2D& v)          {                                         G1Driver->GetPropertyManager()->WriteProperty(PropID, p, v);  }
void UTL_G1::Write (const IntS& v)                              {                                         G1Driver->GetPropertyManager()->WriteProperty(PropID, v);     }


void UTL_G1::Write (const StringS& v)                           {                                         G1Driver->GetPropertyManager()->WriteProperty(PropID, v);     }
void UTL_G1::Write (const StringM& v)                           {                                         G1Driver->GetPropertyManager()->WriteProperty(PropID, v);     }
void UTL_G1::Write (const PinML& p, const StringM1D& v)         {                                         G1Driver->GetPropertyManager()->WriteProperty(PropID, p, v);  }


void UTL_G1::Write (const PinML& p, const EnumM1D<ENUM_M1D>& v) {                                         G1Driver->GetPropertyManager()->WriteProperty(PropID, p, v);  }

void UTL_G1::Write (const PinML& p, const IntM1D& v)            {                                         G1Driver->GetPropertyManager()->WriteProperty(PropID, p, v);  }
void UTL_G1::Write (const PinML& p, const UnsignedM1D& v)       {                                         G1Driver->GetPropertyManager()->WriteProperty(PropID, p, v);  }
void UTL_G1::Write (const PinML& p, const BoolM1D& v)           {                                         G1Driver->GetPropertyManager()->WriteProperty(PropID, p, v);  }


void UTL_G1::Write (int i, float f, bool b)                     { STRUCT_S v; v.i = i; v.f = f; v.b = b;  G1Driver->GetPropertyManager()->WriteProperty(PropID, v);     }
void UTL_G1::Write (const PinML& p, int i, float f, bool b)     { STRUCT_S v; v.i = i; v.f = f; v.b = b;  G1Driver->GetPropertyManager()->WriteProperty(PropID, p, v);  }
// VALIDATE
void UTL_G1::Validate (const FloatS& v)                             { G1Driver->GetPropertyManager()->ValidateProperty(PropID, v);    }
void UTL_G1::Validate (const FloatS1D& v)                           { G1Driver->GetPropertyManager()->ValidateProperty(PropID, v);    }
void UTL_G1::Validate (const FloatS2D& v)                           { G1Driver->GetPropertyManager()->ValidateProperty(PropID, v);    }
void UTL_G1::Validate (const FloatM& v)                             { G1Driver->GetPropertyManager()->ValidateProperty(PropID, v);    }
void UTL_G1::Validate (const FloatM1D& v)                           { G1Driver->GetPropertyManager()->ValidateProperty(PropID, v);    }
void UTL_G1::Validate (const FloatM2D& v)                           { G1Driver->GetPropertyManager()->ValidateProperty(PropID, v);    }
void UTL_G1::Validate (const PinML& p, const FloatM1D& v)           { G1Driver->GetPropertyManager()->ValidateProperty(PropID, p, v); }
void UTL_G1::Validate (const PinML& p, const FloatM2D& v)           { G1Driver->GetPropertyManager()->ValidateProperty(PropID, p, v); }


void UTL_G1::Validate (const PinML& p, const EnumM1D<ENUM_M1D>& v)  { G1Driver->GetPropertyManager()->ValidateProperty(PropID, p, v); }


// GET CONSTRAINTS
void UTL_G1::GetConstraints (FloatS& v1, FloatS& v2)                      { G1Driver->GetPropertyManager()->GetPropertyConstraints(PropID, v1, v2); }
void UTL_G1::GetConstraints (const PinML& p, FloatS1D& v1, FloatS1D& v2)  { G1Driver->GetPropertyManager()->GetPropertyConstraints(PropID, p, v1, v2);}
void UTL_G1::GetConstraints (int ht, double& v1, double& v2)              { G1Driver->GetPropertyManager()->GetPropertyConstraints(PropID, ht, v1, v2);}

// MULTITHREADING
void UTL_G1::WriteReportMTAll (const PinML& p, const IntM1D& v) 							{MTReport.Resize(0,0); G1Driver->GetPropertyManager()->WriteProperty(G1_PR_MTREPORT_ALL, p, v);  }
void UTL_G1::WriteReportMTOne (const PinML& p, const IntM1D& v) 							{MTReport.Resize(0,0); G1Driver->GetPropertyManager()->WriteProperty(G1_PR_MTREPORT_ONE, p, v);  }
void UTL_G1::ReadReportMTAll  (const PinML& p, UTL::IntM1D& v, const UTL::IntM1D& simv) 	{MTReport.Resize(0,0); v.Resize(p.GetNumPins(), SV_CONTENT_LOSE); G1Driver->GetPropertyManager()->ReadProperty(G1_PR_MTREPORT_ALL, p, v, simv); }
void UTL_G1::ReadReportMTOne  (const PinML& p, UTL::IntM1D& v, const UTL::IntM1D& simv) 	{MTReport.Resize(0,0); v.Resize(p.GetNumPins(), SV_CONTENT_LOSE); G1Driver->GetPropertyManager()->ReadProperty(G1_PR_MTREPORT_ONE, p, v, simv); }

void   UTL_G1::WriteMTAll (const PinML& p, const IntM1D& v) 						{MTReport.Resize(0,0); G1Driver->GetPropertyManager()->WriteProperty(G1_PR_MT_ALL, p, v);  }
void   UTL_G1::ReadMTAll  (const PinML& p, UTL::IntM1D& v, const UTL::IntM1D& simv) {MTReport.Resize(0,0); v.Resize(p.GetNumPins(), SV_CONTENT_LOSE); G1Driver->GetPropertyManager()->ReadProperty(G1_PR_MT_ALL, p, v, simv); }
IntM1D UTL_G1::GetMTAll   (const PinML& p) {IntM1D v(p.GetNumPins()); G1Driver->GetPropertyManager()->GetProperty(G1_PR_MT_ALL, p, v); return v;}

// DUMP
void UTL_G1::Dump (const PinML& p)
{
  G1Driver->GetPropertyManager()->DumpProperty(std::cout, UTL_PROPERTY_DUMP_ALL, p);
}
