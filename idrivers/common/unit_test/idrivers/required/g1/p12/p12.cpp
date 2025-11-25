#include "../apps/g1.h"
#include "target_name.h"
#include "BaseObjSupport.h"
#include "instrument_generic/generic/Instrument.h"

using namespace LTXC;

extern UTL::FloatS             FloatS12;
extern UTL::FloatS1D           FloatS1D12;
extern UTL::FloatS2D           FloatS2D12;
extern UTL::FloatM             FloatM12;
extern UTL::FloatM1D           FloatM1D12;
extern UTL::FloatM2D           FloatM2D12;
extern UTL::StringS            StringS12;
extern UTL::StringM            StringM12;
extern UTL::StringS1D          StringS1D12;
extern UTL::StringS2D          StringS2D12;
extern EnumS1D<ENUM_M1D>  EnumS1D12;
extern UTL::BasicVar           BasicVarS12;
extern "C" UTL_DRIVER* get_p12_driver_instance();

namespace {
	const	char 	*P12_NAME         	=	"p12";
	const	char 	*P12_GENERIC_NAME	=	"g1";
	const	char 	*P12_VERSION  	   	=	BUILD_ID;
	const unsigned 	P12_MAX_CHANNELS	= 	16;
	STRUCT_S Struct12;

// ***************************************************************************** 

// ##### FLOAT S #####
class P12_PR_FLOAT_S : public UTL_PROPERTY_FLOAT_S
{
  public:
    P12_PR_FLOAT_S (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_S (G1_PR_FS, d, 0)  
    {
    }

    void Write (const UTL::FloatS& v)                                                        
    { 
      FloatS12 = v; SetCache(v); 
    }

    void Read (UTL::FloatS& v)                                                               
    { 
      v = FloatS12; 
    }

    void GetConstraints (double& mini, double& maxi) const                              
    { 
      mini = -10.0; 
      maxi = 10.0; 
    }
};

// ##### FLOAT S1D #####
class P12_PR_FLOAT_S1D : public UTL_PROPERTY_FLOAT_S1D
{
  public:
    P12_PR_FLOAT_S1D (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_S1D (G1_PR_FS1D, d) 
    { 
    }

    void Write (const UTL::FloatS1D& v)                                                      
    { 
      FloatS1D12 = v; 
    }

    void Read (UTL::FloatS1D& v)                                                             
    { 
      v = FloatS1D12; 
    }

    void GetConstraints (double& mini, double& maxi) const                              
    { 
      mini = -12.0; 
      maxi = 12.0; 
    }
};

// ##### FLOAT S2D #####
class P12_PR_FLOAT_S2D : public UTL_PROPERTY_FLOAT_S2D
{
  public:
    P12_PR_FLOAT_S2D (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_S2D (G1_PR_FS2D, d)
    { 
    }

    void Write (const UTL::FloatS2D& v)
    { 
      FloatS2D12 = v; 
    }

    void Read (UTL::FloatS2D& v)                                                             
    { 
      v = FloatS2D12; 
    }

    void GetConstraints (double& mini, double& maxi) const                              
    { 
      mini = -14.0; 
      maxi = 14.0; 
    }
};

// ##### FLOAT M #####
class P12_PR_FLOAT_M : public UTL_PROPERTY_FLOAT_M
{
  public:
    P12_PR_FLOAT_M (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_M (G1_PR_FM, d, 0)  
    { 
    }

    void Write (const UTL::FloatM& v)                                                        
    { 
      for (SiteIter s = ActiveSites.Begin() ; !s.End() ; ++s)
      { 
        FloatM12[*s] = v[*s]; 
        SetCache(*s, v[*s]); 
      } 
    }

    void Read (UTL::FloatM& v)                                                               
    { 
      v = FloatM12; 
    }

    void GetConstraints (UTL::FloatM& mini, UTL::FloatM& maxi) const                              
    { 
      mini[UTL::SITE_1] = -10.0; 
      mini[UTL::SITE_2] = -12.0; 
      maxi[UTL::SITE_1] = 10.0;  
      maxi[UTL::SITE_2] = 12.0; 
    }
};

// ##### FLOAT M1D #####
class P12_PR_FLOAT_M1D : public UTL_PROPERTY_FLOAT_M1D
{
  public:
    P12_PR_FLOAT_M1D (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_M1D (G1_PR_FM1D, d) 
    { 
    }

    void Write (const UTL::FloatM1D& v)                                                      
    { 
      FloatM1D12 = v; 
    }

    void Read (UTL::FloatM1D& v)                                                             
    { 
      v = FloatM1D12; 
    }

    void GetConstraints (UTL::FloatM& mini, UTL::FloatM& maxi) const                              
    { 
      mini[UTL::SITE_1] = -10.0; 
      mini[UTL::SITE_2] = -12.0; 
      maxi[UTL::SITE_1] = 10.0;  
      maxi[UTL::SITE_2] = 12.0; 
    }
};

// ##### FLOAT M2D #####
class P12_PR_FLOAT_M2D : public UTL_PROPERTY_FLOAT_M2D
{
  public:
    P12_PR_FLOAT_M2D (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_M2D (G1_PR_FM2D, d) \
    {
    }

    void Write (const UTL::FloatM2D& v)                                                      
    { 
      FloatM2D12 = v; 
    }

    void Read (UTL::FloatM2D& v)                                                             
    {
      v = FloatM2D12; 
    }

    void GetConstraints (UTL::FloatM& mini, UTL::FloatM& maxi) const                              
    { 
      mini[UTL::SITE_1] = -10.0; 
      mini[UTL::SITE_2] = -12.0; 
      maxi[UTL::SITE_1] = 10.0;  
      maxi[UTL::SITE_2] = 12.0; 
    }
};

// ##### FLOAT PM1D #####
class P12_PR_FLOAT_PM1D : public UTL_PROPERTY_FLOAT_PM1D
{
  public:
    P12_PR_FLOAT_PM1D (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) :
		UTL_PROPERTY_FLOAT_PM1D (G1_PR_FPM1D, d, typI.getInstrumentList()[0]->getResourceSpaceSize(), 0) {}

    void Write (const utl_IPinML& p, const UTL::FloatM1D& v)                                         
    { 
      utl_IPinMLIter ip;
      utl_IRWFloatM1DIter iv((UTL::FloatM1D&)v, ip);
      for (ip = p.Begin() ; !ip.End() ; ip++)
      { 
        FloatS1D12[(*ip).GetInstance()] = *iv;
        SetCache((*ip).GetInstance(), *iv); 
      } 
    }

    void Read (const utl_IPinML& p, UTL::FloatM1D& v)                                                
    { 
      utl_IPinMLIter ip;
      utl_IRWFloatM1DIter iv (v, ip);
      for (ip = p.Begin() ; !ip.End() ; ip++)
        *iv = FloatS1D12[(*ip).GetInstance()]; 
    }

    void GetConstraints (const utl_IPinML& p, UTL::FloatM1D& mini, UTL::FloatM1D& maxi) const             
    { 
      double v = 20.0;
      utl_IPinMLIter ip;
      utl_IRWFloatM1DIter imini (mini, ip);
      utl_IRWFloatM1DIter imaxi (maxi, ip);
      for (ip = p.Begin() ; !ip.End() ; ip++)
      {
        *imini = -v; 
        *imaxi = v; 
        v += 0.0;
      }
    }

    void GetConstraints (int hardware_type, double& mini, double& maxi) const             
    { 
      mini = -20.0;
      maxi = 20.0;
    }
};

// ##### FLOAT PM2D #####
class P12_PR_FLOAT_PM2D : public UTL_PROPERTY_FLOAT_PM2D
{
  public:
    P12_PR_FLOAT_PM2D (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_PM2D (G1_PR_FPM2D, d) 
    {
    }

    void Write (const utl_IPinML& p, const UTL::FloatM2D& v)
    { 
      for (utl_IPinMLIter i = p.Begin() ; !i.End() ; i++)
        FloatS2D12[(*i).GetInstance()] = v[(*i).GetSite()][(*i).GetPinIndex()]; 
    }

    void Read (const utl_IPinML& p, UTL::FloatM2D& v)
    { 
      for (utl_IPinMLIter i = p.Begin() ; !i.End() ; i++)
        v[(*i).GetSite()][(*i).GetPinIndex()] = FloatS2D12[(*i).GetInstance()]; 
    }

    void GetConstraints (double& mini, double& maxi) const
    { 
      mini = -20.0, 
      maxi = 20.0; 
    }

    void GetConstraints (int hardware_type, double& mini, double& maxi) const             
    { 
      mini = -20.0;
      maxi = 20.0;
    }
};

// ##### STRING S #####
class P12_PR_STRING_S : public UTL_PROPERTY_STRING_S
{
  public:
    P12_PR_STRING_S (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_STRING_S (G1_PR_SS, d, "")  
    {
    }

    void Write (const UTL::StringS& v)                                                      
    { 
      StringS12 = v; 
      SetCache(v);
    }

    void Read (UTL::StringS& v)                                                             
    { 
      v = StringS12; 
    }

    bool Validate (const UTL::StringS& v) const
    {
      if (v != "ALFA" && v != "BETA" && v != "GAMA" && v != "DELTA")
      {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", UTL_VOID, NO_SITES, 
						/*GetDriver()->GetPropertyManager()->GetPropertyUnits(GetID()),*/ 
						"Property", StringS(GetDriver()->GetPropertyManager()->GetPropertyName(GetID())), 
						"Value", v, __FILE__, __LINE__);
        return false;
      }
      return true;
    }
};

// ##### STRING M #####
class P12_PR_STRING_M : public UTL_PROPERTY_STRING_M
{
  public:
    P12_PR_STRING_M (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_STRING_M (G1_PR_SM, d, "")  
    {
    }

    void Write (const UTL::StringM& v)                                                      
    { 
      for (SiteIter s = ActiveSites.Begin() ; !s.End() ; ++s)
      { 
        StringM12[*s] = v[*s]; 
        SetCache(*s, v[*s]); 
      } 
    }

    void Read (UTL::StringM& v)                                                             
    {
      v = StringM12; 
    }

    bool Validate (const UTL::StringM& v) const
    {
      if (v != "ALFA" && v != "BETA" && v != "GAMA" && v != "DELTA")
      {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", UTL_VOID, NO_SITES, 
						/*GetDriver()->GetPropertyManager()->GetPropertyUnits(GetID()),*/ 
						"Property", StringS(GetDriver()->GetPropertyManager()->GetPropertyName(GetID())), 
						"Value", v, __FILE__, __LINE__);
        return false;
      }
      return true;
    }
};

// ##### STRING PM1D #####
class P12_PR_STRING_PM1D : public UTL_PROPERTY_STRING_PM1D
{
  public:
    P12_PR_STRING_PM1D (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : 
		UTL_PROPERTY_STRING_PM1D (G1_PR_SM1D, d, typI.getInstrumentList()[0]->getResourceSpaceSize(), UTL::StringS("")) 
    {}

    void Write (const utl_IPinML& p, const UTL::StringM1D& v)                                     
    { 
      for (utl_IPinMLIter i = p.Begin() ; !i.End() ; i++)
      {
        StringS1D12[(*i).GetInstance()] = v[(*i).GetSite()][(*i).GetPinIndex()]; 
        SetCache((*i).GetInstance(), v[(*i).GetSite()][(*i).GetPinIndex()]);
      }
    }

    void Read (const utl_IPinML& p, UTL::StringM1D& v)                                            
    { 
      for (utl_IPinMLIter i = p.Begin() ; !i.End() ; i++)
        v[(*i).GetSite()][(*i).GetPinIndex()] = StringS1D12[(*i).GetInstance()]; 
    }

    bool Validate (const utl_IPinML& p, const UTL::StringM1D& v) const
    {
      for (utl_IPinMLIter i = p.Begin() ; !i.End() ; i++)
        if (!(v[(*i).GetSite()][(*i).GetPinIndex()] == "ALFA" || v[(*i).GetSite()][(*i).GetPinIndex()] == "BETA" || 
              v[(*i).GetSite()][(*i).GetPinIndex()] == "GAMA" || v[(*i).GetSite()][(*i).GetPinIndex()] == "DELTA"))
        {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", UTL_VOID, NO_SITES, 
						  /*GetDriver()->GetPropertyManager()->GetPropertyUnits(GetID()),*/ 
						  "Property", StringS(GetDriver()->GetPropertyManager()->GetPropertyName(GetID())), 
						  "Value", v, __FILE__, __LINE__);
          return false;
        }
      return true;
    }

    bool Validate (int hardware_type_id, const UTL::StringM& value) const
    {
      if (!(value[UTL::SITE_1] == "ALFA" || value[SITE_1] == "BETA" || value[SITE_1] == "GAMA" || value[SITE_1] == "DELTA"))
      {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", UTL_VOID, NO_SITES, 
						/*GetDriver()->GetPropertyManager()->GetPropertyUnits(GetID()),*/ 
						"Property", StringS(GetDriver()->GetPropertyManager()->GetPropertyName(GetID())), 
						"Value", value, __FILE__, __LINE__);
        return false;
      }
      return true;
    }
};

// ##### STRING PM2D #####
class P12_PR_STRING_PM2D : public UTL_PROPERTY_STRING_PM2D
{
  public:
    P12_PR_STRING_PM2D (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_STRING_PM2D (G1_PR_SM2D, d) 
    {}

    void Write (const utl_IPinML& p, const UTL::StringM2D& v)                                     
    { 
      for (utl_IPinMLIter i = p.Begin() ; !i.End() ; i++)
        for (short j = 0 ; j < v.GetSize(2) ; j++)
          StringS2D12[(*i).GetInstance()][j] = v[(*i).GetSite()][(*i).GetPinIndex()][j]; 
    }

    void Read (const utl_IPinML& p, UTL::StringM2D& v)                                            
    { 
      for (utl_IPinMLIter i = p.Begin() ; !i.End() ; i++)
        for (short j = 0 ; j < v.GetSize(2) ; j++)
          v[(*i).GetSite()][(*i).GetPinIndex()][j] = StringS2D12[(*i).GetInstance()][j]; 
    }
    bool Validate (const utl_IPinML& p, const UTL::StringM2D& v) const
    {
      for (utl_IPinMLIter i = p.Begin() ; !i.End() ; i++)
        if (!(v[(*i).GetSite()][(*i).GetPinIndex()] == "ALFA" || v[(*i).GetSite()][(*i).GetPinIndex()] == "BETA" || 
              v[(*i).GetSite()][(*i).GetPinIndex()] == "GAMA" || v[(*i).GetSite()][(*i).GetPinIndex()] == "DELTA"))
        {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", UTL_VOID, NO_SITES, 
						  /*GetDriver()->GetPropertyManager()->GetPropertyUnits(GetID()),*/ 
						  "Property", StringS(GetDriver()->GetPropertyManager()->GetPropertyName(GetID())), 
						  "Value", v, __FILE__, __LINE__);
          return false;
        }
      return true;
    }
};

// ##### ENUM PM1D #####
class P12_PR_ENUM_PM1D : public UTL_PROPERTY_ENUM_PM1D<ENUM_M1D>
{
  public:
    P12_PR_ENUM_PM1D (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : 
		UTL_PROPERTY_ENUM_PM1D<ENUM_M1D> (G1_PR_EM1D, d, typI.getInstrumentList()[0]->getResourceSpaceSize(), ENUM1) 
    {
      AddConstraint(ENUM1);
      AddConstraint(ENUM2);
      AddConstraint(ENUM3);
      AddConstraint(ENUM4);
      AddConstraint(ENUM5);
      AddConstraint(ENUM6);
      AddConstraint(ENUM7);
      AddConstraint(ENUM8);
    }

    void Write (const utl_IPinML& p, const EnumM1D<ENUM_M1D>& v)                                     
    { 
      utl_IPinMLIter ip;
      utl_IRWEnumM1DIter iv((EnumM1D<ENUM_M1D>&)v, ip);
      for (ip = p.Begin() ; !ip.End() ; ip++)
      { 
        EnumS1D12[(*ip).GetInstance()] = (ENUM_M1D)*iv;
        SetCache((*ip).GetInstance(), *iv); 
      } 
    }

    void Read (const utl_IPinML& p, EnumM1D<ENUM_M1D>& v)                                            
    { 
      utl_IPinMLIter ip;
      utl_IRWEnumM1DIter iv (v, ip);
      for (ip = p.Begin() ; !ip.End() ; ip++)
        *iv = EnumS1D12[(*ip).GetInstance()]; 
    }
};

class P12_PR_BASICVAR_S : public UTL_PROPERTY_BASICVAR_S
{
  public:
    P12_PR_BASICVAR_S (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_BASICVAR_S (G1_PR_BS, d)  
    {}

    void Write (const UTL::BasicVar& v)                                                      
    { BasicVarS12 = v; }

    void Read (UTL::BasicVar& v)                                                             
    { v = BasicVarS12; }
};

class P12_PR_PIN_ML : public UTL_PROPERTY_PIN_ML
{
  public:
    P12_PR_PIN_ML (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_PIN_ML (G1_PR_PML, d)  
    {}

    void Write (const UTL::PinML& v)                                                      
    {}

    void Read (UTL::PinML& v)                                                             
    {}

    bool Validate (const UTL::PinML& v) const
    {
      if (false)
      {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", UTL_VOID, NO_SITES, 
						/*GetDriver()->GetPropertyManager()->GetPropertyUnits(GetID()),*/ "Property", 
						StringS(GetDriver()->GetPropertyManager()->GetPropertyName(GetID())), 
						"Value", v, __FILE__, __LINE__);
        return false;
      }
      return true;
    }
};

class P12_PR_STRUCT : public UTL_PROPERTY_STRUCT
{
  public:
    P12_PR_STRUCT (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_STRUCT (G1_PR_ST, d)  
    {}

    void Write (const UTL_GENERIC_STRUCT& v)                                                      
    { STRUCT_S* p = (STRUCT_S*)&v; 
      Struct12.i = p->i; Struct12.f = p->f; Struct12.b = p->b;}

    void Read (UTL_GENERIC_STRUCT& v)                                                             
    { STRUCT_S* p = (STRUCT_S*)&v;
      p->i = Struct12.i; p->f = Struct12.f; p->b = Struct12.b;}
};


class P12_PR_STRUCT_PINML : public UTL_PROPERTY_STRUCT_PINML
{
  public:
    P12_PR_STRUCT_PINML (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_STRUCT_PINML (G1_PR_STP, d)  
    {}

    void Write (const utl_IPinML& p, const UTL_GENERIC_STRUCT& v)                                                      
    { STRUCT_S* s = (STRUCT_S*)&v; Struct12.i = s->i; Struct12.f = s->f; Struct12.b = s->b;}

    void Read (const utl_IPinML& p, UTL_GENERIC_STRUCT& v)                                                             
    { STRUCT_S* s = (STRUCT_S*)&v; s->i = Struct12.i; s->f = Struct12.f; s->b = Struct12.b;}
};

class P12_PR_FLOAT_S_EMPTY : public UTL_PROPERTY_FLOAT_S
{
  public:
    P12_PR_FLOAT_S_EMPTY (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_S (G1_PR_EFS, d, 0)  
    {
    }
};

class P12_PR_FLOAT_M_EMPTY : public UTL_PROPERTY_FLOAT_M
{
  public:
    P12_PR_FLOAT_M_EMPTY (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_M (G1_PR_EFM, d, 0)  
    {
    }
};

class P12_PR_FLOAT_PM1D_EMPTY : public UTL_PROPERTY_FLOAT_PM1D
{
  public:
    P12_PR_FLOAT_PM1D_EMPTY (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : 
		UTL_PROPERTY_FLOAT_PM1D (G1_PR_EFM1D, d, typI.getInstrumentList()[0]->getResourceSpaceSize(), 0)  
    {
    }
};

class P12_PR_FLOAT_PM2D_EMPTY : public UTL_PROPERTY_FLOAT_PM2D
{
  public:
    P12_PR_FLOAT_PM2D_EMPTY (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_PM2D (G1_PR_EFM2D, d)  
    {
    }
};



// *************************** MT Properties ***********************************
class P12_PR_MT: public UTL_PROPERTY_INT_PM1D
{
	bool Report;
public:
    P12_PR_MT (const Core::InstrumentTypeInfo &typI, G1_PROPERY_ENUM prop_id, UTL_PROPERTY_DESCRIPTION desc, bool report): 
        UTL_PROPERTY_INT_PM1D (prop_id, desc, (typI.getInstrumentList()[0]->getResourceSpaceSize() * 
                                               typI.getInstrumentList().size()), 0), 
        Report (report) {}

    void GetConstraints (int& min, int& max) const 
    {
        min = -100;
        max = 100;
	}
    
    void ReportResources (const utl_IPinML& pins)
    {
        Cosmos::Mutex::Lock lock(G1.MTReportMutex);
        IntS2D& resource_map = G1.GetMTReport();

        // Add a row to the resource map:
        int num_sites;
        utl_Sites::GetLoadedSites(num_sites);
        int driver_index = resource_map.GetSize(2);
		resource_map.Resize (driver_index + 1, 
        	pins.GetNumPins() * num_sites, SV_CONTENT_KEEP);

		// Report the resource instances:
        int resource_index = 0;
        for (utl_IPinMLIter piter = pins.Begin() ; !piter.End() ; piter++)
            resource_map[driver_index][resource_index++] = 
            	(*piter).GetInstance();
    }
    
    void Write (const utl_IPinML& pins, const IntM1D& value)
    {
    	if (Report) ReportResources (pins);

        // Save the resource instances into the cache:
        utl_IPinMLIter piter;
        utl_IRIntM1DIter viter (value, piter);
        for (piter = pins.Begin() ; !piter.End() ; piter++)
		{
            SetCache (piter->GetInstance(), piter->GetBoardSlot()*1000+piter->GetBoardChannel());
		}
      	
        // Post some settling delay to test the delay manager's mutex:
        get_p12_driver_instance()->GetDelayManager()->QueueSystemDelay (1e-6);
    }
        
	void Read (const utl_IPinML& pins, IntM1D& value)
    {
    	if (Report) ReportResources (pins);
        
        // Return the resources through the value:
        utl_IPinMLIter piter;
        utl_IRWIntM1DIter viter (value, piter);
        for (piter = pins.Begin() ; !piter.End() ; piter++)
		{
            *viter = piter->GetBoardSlot()*1000+piter->GetBoardChannel();
		}
    }
};

// Read results per driver
class P12_PR_RESULTS_PER_DRIVER : public UTL_PROPERTY_STRUCT
{
  public:
    P12_PR_RESULTS_PER_DRIVER (const Core::InstrumentTypeInfo &typI, G1_PROPERY_ENUM prop_id, UTL_PROPERTY_DESCRIPTION prop_desc): 
    	UTL_PROPERTY_STRUCT (prop_id, prop_desc) {}

    void Read (UTL_GENERIC_STRUCT& value)
    { 
    	READ_RESULTS_STRUCT& st  = static_cast<READ_RESULTS_STRUCT&>(value); 
        RESULTS_STRUCT&      res = st.GetResultStruct(get_p12_driver_instance());
        res.Res1 = st.SetupPar1 * 100;
        res.Res2 = st.SetupPar2 * 100;
    }
};

    //**********************************************************************************************
    class P12_DRIVER : public UTL_DRIVER {
		const Core::InstrumentTypeInfo *_typeInfo;
		int HWType1;
		int HWType2;

	public:
		P12_DRIVER();
		~P12_DRIVER();
		void Initialize(UTL_DRIVER_MODE driver_mode );
		void SetBoardIDs( UTL_BOARD_ENTRY_LIST&, bool&);
        void ReceiveMessage(const UTL_DRIVER_MESSAGE& message);
	};

    std::string instrName("PD2");
    P12_DRIVER::P12_DRIVER() : 
		UTL_DRIVER(P12_NAME, P12_GENERIC_NAME, P12_VERSION, UTL_DRIVER_TYPE_PHYSICAL),
		_typeInfo(0)
	{
		HWType1	= RegisterHardwareType(instrName.c_str());
		HWType2	= RegisterHardwareType("P12");
		std::cout<<"P12 Driver: instanciated.  HWType id="<<HWType1
                 <<" & "<<HWType2<<" overloading: "<<instrName<<std::endl;
	}

    P12_DRIVER::~P12_DRIVER()
	{
		std::cout<<"P12 Driver: unloaded.  HWType id="<<HWType1<<" & "<<HWType2<<std::endl;
	}

	void P12_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload) 
	{
		OkayToUnload = true;
		Core::Resource myRsrcs(instrName);
		if (myRsrcs.empty()) {
			std::cout<<" **** P12 GPerf driver: Did not find any "<<instrName<<" resources: "<<myRsrcs<<std::endl;
			return;
		}
		if (!myRsrcs.isSimMode()) {
			std::cout<<" **** P12 GPerf driver: On real HW testHarness not usable: "<<myRsrcs<<std::endl;
			return;
		}

		// Piggyback driver setup.
		const Core::InstrumentInfo &firstBrd(myRsrcs.getFirstResourceItem().getInstrInfo());
		_typeInfo = &firstBrd.getTypeInfo();

		UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, _typeInfo->getTypeName().c_str());
	}

    void P12_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode) 
	{
		Core::Resource myRsrcs(instrName);
		if (myRsrcs.empty()) {
			std::cout<<" **** P12 GPerf driver: Did not find any "<<instrName<<" resources: "<<myRsrcs<<std::endl;
			return;
		}

		// Piggyback driver setup.
		const Core::InstrumentInfo &firstBrd(myRsrcs.getFirstResourceItem().getInstrInfo());
		_typeInfo = &firstBrd.getTypeInfo();

		std::cout<<"P12 Driver: Initialized, Mode="<<driver_mode
				 <<" TypeInfo="<<_typeInfo->getTypeName()
				 <<" active on slots: "<<_typeInfo->getSlotList()
                 <<" Rsrcs:" <<myRsrcs
				 <<std::endl;

		if (UTL_DRIVER_MODE_RUNTIME == driver_mode) { // Define P12 resources
			UTL_RESOURCE_DESCRIPTOR* resource = new UTL_RESOURCE_DESCRIPTOR("P12", P12_MAX_CHANNELS, 1, 1, EVc_AnalogPin, PINTYPE_POWER_PIN );

			UTL_RESOURCE_BOARD_INFO	boardInfo;
			boardInfo.HardwareType  = HWType1;
			boardInfo.BoardName     = "PHX_PD2x";
			boardInfo.PartNumber    = "979-1654";
			boardInfo.Revision      = "";
			boardInfo.MinVariation  = 0;
			boardInfo.MaxVariation  = 255;
			resource->AddHardwareType( HWType1, boardInfo );

			std::vector< std::string >	p12Prefixes;
			p12Prefixes.push_back( "VI" );
			resource->SetPrefixes( p12Prefixes );

			RegisterResource(resource);
		}

		// float
		RegisterProperty(new P12_PR_FLOAT_S(*_typeInfo, (UTL_PROPERTY_DESCRIPTION) ( UTL_PROPERTY_NORMAL | UTL_PROPERTY_WITH_CONCURRENT_CACHE ) ));
		RegisterProperty(new P12_PR_FLOAT_S1D(*_typeInfo, UTL_PROPERTY_NORMAL));
		RegisterProperty(new P12_PR_FLOAT_S2D(*_typeInfo, UTL_PROPERTY_NORMAL));
		RegisterProperty(new P12_PR_FLOAT_M(*_typeInfo, (UTL_PROPERTY_DESCRIPTION) ( UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS | UTL_PROPERTY_WITH_CONCURRENT_CACHE )));
		RegisterProperty(new P12_PR_FLOAT_M1D(*_typeInfo, UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS));
		RegisterProperty(new P12_PR_FLOAT_M2D(*_typeInfo, UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS));
		RegisterProperty(new P12_PR_FLOAT_PM1D(*_typeInfo, UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS));
		RegisterProperty(new P12_PR_FLOAT_PM2D(*_typeInfo, UTL_PROPERTY_NORMAL));

		// empty float
		RegisterProperty(new P12_PR_FLOAT_S_EMPTY(*_typeInfo, UTL_PROPERTY_WITHOUT_READ));
		RegisterProperty(new P12_PR_FLOAT_M_EMPTY(*_typeInfo, UTL_PROPERTY_WITHOUT_READ));
		RegisterProperty(new P12_PR_FLOAT_PM1D_EMPTY(*_typeInfo, UTL_PROPERTY_WITHOUT_READ));
		RegisterProperty(new P12_PR_FLOAT_PM2D_EMPTY(*_typeInfo, UTL_PROPERTY_WITHOUT_READ));

		// string
		RegisterProperty(new P12_PR_STRING_S(*_typeInfo, UTL_PROPERTY_NORMAL));
		RegisterProperty(new P12_PR_STRING_M(*_typeInfo, UTL_PROPERTY_NORMAL));
		RegisterProperty(new P12_PR_STRING_PM1D(*_typeInfo, UTL_PROPERTY_NORMAL));
		RegisterProperty(new P12_PR_STRING_PM2D(*_typeInfo, UTL_PROPERTY_NORMAL));

		// enum
		RegisterProperty(new P12_PR_ENUM_PM1D(*_typeInfo, UTL_PROPERTY_NORMAL));

		// pinml
		RegisterProperty(new P12_PR_PIN_ML(*_typeInfo, UTL_PROPERTY_NORMAL));

		// basicvar
		RegisterProperty(new P12_PR_BASICVAR_S(*_typeInfo, UTL_PROPERTY_WITHOUT_VALIDATE));

		// struct
		RegisterProperty(new P12_PR_STRUCT(*_typeInfo, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_VALIDATE)));
		RegisterProperty(new P12_PR_STRUCT_PINML(*_typeInfo, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_VALIDATE)));

		// MT  
		RegisterProperty(new P12_PR_MT(*_typeInfo, G1_PR_MTREPORT_ALL, 	UTL_PROPERTY_THREAD_SAFE, 	true));
		RegisterProperty(new P12_PR_MT(*_typeInfo, G1_PR_MTREPORT_ONE, 	UTL_PROPERTY_NORMAL, 		true));
		RegisterProperty(new P12_PR_MT(*_typeInfo, G1_PR_MT_ALL,  	 	UTL_PROPERTY_THREAD_SAFE, 	false));

		// Read results per driver
		RegisterProperty(new P12_PR_RESULTS_PER_DRIVER(*_typeInfo, G1_PR_RESULTS_PER_DRIVER, UTL_PROPERTY_THREAD_SAFE));

		//	RegisterGDTPanel(HWType, 0, "GDT_G1_Link1", "P12MainPanel.xml", "P12");
	}
}

void P12_DRIVER::ReceiveMessage(const UTL_DRIVER_MESSAGE& message)
{
    if (message.GetID() == UTL_DRIVER_MESSAGE_VT_WAIT_ID)
    {
        const UTL_DRIVER_MESSAGE_VT_WAIT& vt_msg = 
            dynamic_cast<const UTL_DRIVER_MESSAGE_VT_WAIT&>(message);
        FloatS12 = vt_msg.TimeNanoseconds/1.0e6; 
    }
}

extern "C" UTL_DRIVER* get_p12_driver_instance()
{
	static P12_DRIVER *P12Driver = new P12_DRIVER(); // Compiler will make this a thread safe 1-time execution.
	return P12Driver;
}

