#include "../apps/g1.h"
#include "target_name.h"
#include "BaseObjSupport.h"
#include "instrument_generic/generic/Instrument.h"

using namespace LTXC;


extern UTL::FloatS             FloatS11;
extern UTL::FloatS1D           FloatS1D11;
extern UTL::FloatS2D           FloatS2D11;
extern UTL::FloatM             FloatM11;
extern UTL::FloatM1D           FloatM1D11;
extern UTL::FloatM2D           FloatM2D11;
extern UTL::StringS            StringS11;
extern UTL::StringM            StringM11;
extern UTL::StringS1D          StringS1D11;
extern UTL::StringS2D          StringS2D11;
extern EnumS1D<ENUM_M1D>  EnumS1D11;
extern UTL::BasicVar           BasicVarS11;
extern "C" UTL_DRIVER* get_p11_driver_instance();

namespace {
	const	char 	*P11_NAME         	=	"p11";
	const	char 	*P11_GENERIC_NAME 	=	"g1";
	const	char 	*P11_VERSION  	  	=	BUILD_ID;
	const unsigned 	P11_MAX_CHANNELS	= 	8;
	STRUCT_S Struct11;

// ***************************************************************************** 

// ##### FLOAT S #####
class P11_PR_FLOAT_S : public UTL_PROPERTY_FLOAT_S
{
  public:
    P11_PR_FLOAT_S (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_S (G1_PR_FS, d, 0)  
    {
    }

    void Write (const UTL::FloatS& v)                                                        
    { 
      FloatS11 = v; 
      SetCache(v); 
    }

    void Read (UTL::FloatS& v)                                                               
    { 
      v = FloatS11; 
    }

    void GetConstraints (double& mini, double& maxi) const                              
    { 
      mini = -10.0; 
      maxi = 10.0; 
    }
};

// ##### FLOAT S1D #####
class P11_PR_FLOAT_S1D : public UTL_PROPERTY_FLOAT_S1D
{
  public:
    P11_PR_FLOAT_S1D (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_S1D (G1_PR_FS1D, d) 
    { 
    }

    void Write (const UTL::FloatS1D& v)                                                      
    { 
      FloatS1D11 = v; 
    }

    void Read (UTL::FloatS1D& v)                                                             
    { 
      v = FloatS1D11; 
    }

    void GetConstraints (double& mini, double& maxi) const                              
    { 
      mini = -12.0; 
      maxi = 12.0; 
    }
};

// ##### FLOAT S2D #####
class P11_PR_FLOAT_S2D : public UTL_PROPERTY_FLOAT_S2D
{
  public:
    P11_PR_FLOAT_S2D (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_S2D (G1_PR_FS2D, d)
    { 
    }

    void Write (const UTL::FloatS2D& v)
    { 
      FloatS2D11 = v; 
    }

    void Read (UTL::FloatS2D& v)                                                             
    { 
      v = FloatS2D11; 
    }

    void GetConstraints (double& mini, double& maxi) const                              
    { 
      mini = -14.0; 
      maxi = 14.0; 
    }
};

// ##### FLOAT M #####
class P11_PR_FLOAT_M : public UTL_PROPERTY_FLOAT_M
{
  public:
    P11_PR_FLOAT_M (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_M (G1_PR_FM, d, 0)  
    { 
    }

    void Write (const UTL::FloatM& v)                                                        
    { 
      for (SiteIter s = ActiveSites.Begin() ; !s.End() ; ++s)
      { 
        FloatM11[*s] = v[*s]; 
        SetCache(*s, v[*s]); 
      } 
    }

    void Read (UTL::FloatM& v)                                                               
    { 
      v = FloatM11; 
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
class P11_PR_FLOAT_M1D : public UTL_PROPERTY_FLOAT_M1D
{
  public:
    P11_PR_FLOAT_M1D (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_M1D (G1_PR_FM1D, d) 
    { 
    }

    void Write (const UTL::FloatM1D& v)                                                      
    { 
      FloatM1D11 = v; 
    }

    void Read (UTL::FloatM1D& v)                                                             
    { 
      v = FloatM1D11; 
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
class P11_PR_FLOAT_M2D : public UTL_PROPERTY_FLOAT_M2D
{
  public:
    P11_PR_FLOAT_M2D (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_M2D (G1_PR_FM2D, d) \
    {
    }

    void Write (const UTL::FloatM2D& v)                                                      
    { 
      FloatM2D11 = v; 
    }

    void Read (UTL::FloatM2D& v)                                                             
    {
      v = FloatM2D11; 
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
class P11_PR_FLOAT_PM1D : public UTL_PROPERTY_FLOAT_PM1D
{
  public:
    P11_PR_FLOAT_PM1D (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : 
		UTL_PROPERTY_FLOAT_PM1D (G1_PR_FPM1D, d, typI.getInstrumentList()[0]->getResourceSpaceSize(), 0) {}

    void Write (const utl_IPinML& p, const UTL::FloatM1D& v)                                         
    { 
      utl_IPinMLIter ip;
      utl_IRWFloatM1DIter iv((UTL::FloatM1D&)v, ip);
      for (ip = p.Begin() ; !ip.End() ; ip++)
      { 
        FloatS1D11[(*ip).GetInstance()] = *iv;
        SetCache((*ip).GetInstance(), *iv); 
      } 
    }

    void Read (const utl_IPinML& p, UTL::FloatM1D& v)                                                
    { 
      utl_IPinMLIter ip;
      utl_IRWFloatM1DIter iv (v, ip);
      for (ip = p.Begin() ; !ip.End() ; ip++)
        *iv = FloatS1D11[(*ip).GetInstance()]; 
    }

    void GetConstraints (const utl_IPinML& p, UTL::FloatM1D& mini, UTL::FloatM1D& maxi) const             
    { 
      double v = 10.0;
      utl_IPinMLIter ip;
      utl_IRWFloatM1DIter imini (mini, ip);
      utl_IRWFloatM1DIter imaxi (maxi, ip);
      for (ip = p.Begin() ; !ip.End() ; ip++)
      {
        *imini = -v; 
        *imaxi = v; 
        v += 1.0;
      }
    }

    void GetConstraints (int hardware_type, double& mini, double& maxi) const             
    { 
      mini = -14.0;
      maxi = 14.0;
    }
};

// ##### FLOAT PM2D #####
class P11_PR_FLOAT_PM2D : public UTL_PROPERTY_FLOAT_PM2D
{
  public:
    P11_PR_FLOAT_PM2D (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_PM2D (G1_PR_FPM2D, d) 
    {
    }

    void Write (const utl_IPinML& p, const UTL::FloatM2D& v)                                   
    { 
      for (utl_IPinMLIter i = p.Begin() ; !i.End() ; i++)
        FloatS2D11[(*i).GetInstance()] = v[(*i).GetSite()][(*i).GetPinIndex()]; 
    }

    void Read (const utl_IPinML& p, UTL::FloatM2D& v)                                          
    { 
      for (utl_IPinMLIter i = p.Begin() ; !i.End() ; i++)
        v[(*i).GetSite()][(*i).GetPinIndex()] = FloatS2D11[(*i).GetInstance()]; 
    }

    void GetConstraints (double& mini, double& maxi) const       
    {
      mini = -10.0; 
      maxi = 10.0; 
    }
};

// ##### STRING S #####
class P11_PR_STRING_S : public UTL_PROPERTY_STRING_S
{
  public:
    P11_PR_STRING_S (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_STRING_S (G1_PR_SS, d, "")  
    {
    }

    void Write (const UTL::StringS& v)                                                      
    { 
      StringS11 = v; 
      SetCache(v);
    }

    void Read (UTL::StringS& v)                                                             
    { 
      v = StringS11; 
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
class P11_PR_STRING_M : public UTL_PROPERTY_STRING_M
{
  public:
    P11_PR_STRING_M (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_STRING_M (G1_PR_SM, d, "")  
    {
    }

    void Write (const UTL::StringM& v)                                                      
    { 
      for (SiteIter s = ActiveSites.Begin() ; !s.End() ; ++s)
      { 
        StringM11[*s] = v[*s]; 
        SetCache(*s, v[*s]); 
      } 
    }

    void Read (UTL::StringM& v)                                                             
    {
      v = StringM11; 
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
class P11_PR_STRING_PM1D : public UTL_PROPERTY_STRING_PM1D
{
  public:
    P11_PR_STRING_PM1D (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : 
		UTL_PROPERTY_STRING_PM1D (G1_PR_SM1D, d, typI.getInstrumentList()[0]->getResourceSpaceSize(), UTL::StringS("")) 
    {}

    void Write (const utl_IPinML& p, const UTL::StringM1D& v)                                     
    { 
      for (utl_IPinMLIter i = p.Begin() ; !i.End() ; i++)
      {
        StringS1D11[(*i).GetInstance()] = v[(*i).GetSite()][(*i).GetPinIndex()]; 
        SetCache((*i).GetInstance(), v[(*i).GetSite()][(*i).GetPinIndex()]);
      }
    }

    void Read (const utl_IPinML& p, UTL::StringM1D& v)                                            
    { 
      for (utl_IPinMLIter i = p.Begin() ; !i.End() ; i++)
        v[(*i).GetSite()][(*i).GetPinIndex()] = StringS1D11[(*i).GetInstance()]; 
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
};

// ##### STRING PM2D #####
class P11_PR_STRING_PM2D : public UTL_PROPERTY_STRING_PM2D
{
  public:
    P11_PR_STRING_PM2D (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_STRING_PM2D (G1_PR_SM2D, d) 
    {
    }

    void Write (const utl_IPinML& p, const UTL::StringM2D& v)                                     
    { 
      for (utl_IPinMLIter i = p.Begin() ; !i.End() ; i++)
        for (short j = 0 ; j < v.GetSize(2) ; j++)
          StringS2D11[(*i).GetInstance()][j] = v[(*i).GetSite()][(*i).GetPinIndex()][j]; 
    }

    void Read (const utl_IPinML& p, UTL::StringM2D& v)                                            
    { 
      for (utl_IPinMLIter i = p.Begin() ; !i.End() ; i++)
        for (short j = 0 ; j < v.GetSize(2) ; j++)
          v[(*i).GetSite()][(*i).GetPinIndex()][j] = StringS2D11[(*i).GetInstance()][j]; 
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
class P11_PR_ENUM_PM1D : public UTL_PROPERTY_ENUM_PM1D<ENUM_M1D>
{
  public:
    P11_PR_ENUM_PM1D (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : 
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
        EnumS1D11[(*ip).GetInstance()] = (ENUM_M1D)*iv;
        SetCache((*ip).GetInstance(), *iv); 
      } 
    }

    void Read (const utl_IPinML& p, EnumM1D<ENUM_M1D>& v)                                            
    { 
      utl_IPinMLIter ip;
      utl_IRWEnumM1DIter iv (v, ip);
      for (ip = p.Begin() ; !ip.End() ; ip++)
        *iv = EnumS1D11[(*ip).GetInstance()]; 
    }
};

class P11_PR_PIN_ML : public UTL_PROPERTY_PIN_ML
{
  public:
    P11_PR_PIN_ML (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_PIN_ML (G1_PR_PML, d)  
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
						/*GetDriver()->GetPropertyManager()->GetPropertyUnits(GetID()),*/ 
						"Property", StringS(GetDriver()->GetPropertyManager()->GetPropertyName(GetID())), 
						"Value", v, __FILE__, __LINE__);
        return false;
      }
      return true;
    }
};

class P11_PR_BASICVAR_S : public UTL_PROPERTY_BASICVAR_S
{
  public:
    P11_PR_BASICVAR_S (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_BASICVAR_S (G1_PR_BS, d)  
    {}

    void Write (const UTL::BasicVar& v)                                                      
    { BasicVarS11 = v; }

    void Read (UTL::BasicVar& v)                                                             
    { v = BasicVarS11; }
};

//class P11_PR_STRUCT_S : public UTL_PROPERTY_GENERIC_STRUCT
class P11_PR_STRUCT : public UTL_PROPERTY_STRUCT
{
  public:
    //P11_PR_STRUCT_S (UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_GENERIC_STRUCT (G1_PR_ST, d)  
    P11_PR_STRUCT (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_STRUCT (G1_PR_ST, d)  
    {}

    void Write (const UTL_GENERIC_STRUCT& v)                                                      
    { STRUCT_S* p = (STRUCT_S*)&v; Struct11.i = p->i; Struct11.f = p->f; Struct11.b = p->b;}

    void Read (UTL_GENERIC_STRUCT& v)                                                             
    { STRUCT_S* p = (STRUCT_S*)&v; p->i = Struct11.i; p->f = Struct11.f; p->b = Struct11.b;}
};

class P11_PR_STRUCT_PINML : public UTL_PROPERTY_STRUCT_PINML
{
  public:
    P11_PR_STRUCT_PINML (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_STRUCT_PINML (G1_PR_STP, d)  
    {}

    void Write (const utl_IPinML& p, const UTL_GENERIC_STRUCT& v)                                                      
    { STRUCT_S* s = (STRUCT_S*)&v; Struct11.i = s->i; Struct11.f = s->f; Struct11.b = s->b;}

    void Read (const utl_IPinML& p, UTL_GENERIC_STRUCT& v)                                                             
    { STRUCT_S* s = (STRUCT_S*)&v; s->i = Struct11.i; s->f = Struct11.f; s->b = Struct11.b;}
};


class P11_PR_FLOAT_S_EMPTY : public UTL_PROPERTY_FLOAT_S
{
  public:
    P11_PR_FLOAT_S_EMPTY (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_S (G1_PR_EFS, d, 0) { }
};

class P11_PR_FLOAT_M_EMPTY : public UTL_PROPERTY_FLOAT_M
{
  public:
    P11_PR_FLOAT_M_EMPTY (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_M (G1_PR_EFM, d, 0) { }
};

class P11_PR_FLOAT_PM1D_EMPTY : public UTL_PROPERTY_FLOAT_PM1D
{
  public:
    P11_PR_FLOAT_PM1D_EMPTY (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : 
		UTL_PROPERTY_FLOAT_PM1D (G1_PR_EFM1D, d, typI.getInstrumentList()[0]->getResourceSpaceSize(), 0) { }
};

class P11_PR_FLOAT_PM2D_EMPTY : public UTL_PROPERTY_FLOAT_PM2D
{
  public:
    P11_PR_FLOAT_PM2D_EMPTY (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_PM2D (G1_PR_EFM2D, d) { }
};

// *************************** MT Properties ***********************************
class P11_PR_MT: public UTL_PROPERTY_INT_PM1D
{
	bool Report;
public:
    P11_PR_MT (const Core::InstrumentTypeInfo &typI, G1_PROPERY_ENUM prop_id, UTL_PROPERTY_DESCRIPTION desc, bool report): 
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
        get_p11_driver_instance()->GetDelayManager()->QueueSystemDelay (1e-6);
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
class P11_PR_RESULTS_PER_DRIVER : public UTL_PROPERTY_STRUCT
{
  public:
    P11_PR_RESULTS_PER_DRIVER (const Core::InstrumentTypeInfo &typI, G1_PROPERY_ENUM prop_id, UTL_PROPERTY_DESCRIPTION prop_desc): 
    	UTL_PROPERTY_STRUCT (prop_id, prop_desc) {}

    void Read (UTL_GENERIC_STRUCT& value)
    { 
    	READ_RESULTS_STRUCT& st  = static_cast<READ_RESULTS_STRUCT&>(value); 
        RESULTS_STRUCT&      res = st.GetResultStruct(get_p11_driver_instance());
        res.Res1 = st.SetupPar1 * 10;
        res.Res2 = st.SetupPar2 * 10;
    }
};

// Muxed cache properties
template<typename Tprop, typename Tvalue, typename Tfund>
class P11_PR_MUX_PM1D : public Tprop
{
  public:
    P11_PR_MUX_PM1D (int pid, UTL_PROPERTY_DESCRIPTION d, const Core::InstrumentTypeInfo &typI, 
                     Tfund init, unsigned mux_paths_num) : 
		Tprop (pid, d, typI.getInstrumentList()[0]->getResourceSpaceSize(), init, mux_paths_num) 
    {
    }

    void Write (const utl_IPinML& p, const Tvalue& v)                                     
    { 
      // Update the cache in one call
      this->SetCache(p, v);
    }

    bool Validate (const utl_IPinML& p, const Tvalue& v) const                                     
    { 
        return true;
    }
};

class P11_PR_FLOAT_MUX_PM1D : public UTL_PROPERTY_FLOAT_MUX_PM1D
{
  public:
    P11_PR_FLOAT_MUX_PM1D (int pid, UTL_PROPERTY_DESCRIPTION d, const Core::InstrumentTypeInfo &typI, 
                     double init, unsigned mux_paths_num) : 
		UTL_PROPERTY_FLOAT_MUX_PM1D (pid, d, typI.getInstrumentList()[0]->getResourceSpaceSize(), init, mux_paths_num) 
    {
    }

    void Write (const utl_IPinML& p, const FloatM1D& v)                                     
    { 
      // Update the cache one instance at a time
      utl_IPinMLIter ip;
      utl_IRFloatM1DIter iv(v, ip);
      for (ip = p.Begin() ; !ip.End() ; ip++)
        SetCache((*ip).GetInstance(), *iv); 
    }

    bool Validate (const utl_IPinML& p, const FloatM1D& v) const                                     
    { 
        return true;
    }
};

    // ***************************************************************************** 
    class P11_DRIVER : public UTL_DRIVER {
		const Core::InstrumentTypeInfo *_typeInfo;
		int HWType1;
		int HWType2;

	public:
		P11_DRIVER();
		~P11_DRIVER();
		void Initialize(UTL_DRIVER_MODE driver_mode );
		void SetBoardIDs(UTL_BOARD_ENTRY_LIST&, bool&);
        void ReceiveMessage(const UTL_DRIVER_MESSAGE& message);
	};

    std::string instrName("PD1");
	P11_DRIVER::P11_DRIVER() :
		UTL_DRIVER(P11_NAME, P11_GENERIC_NAME, P11_VERSION, UTL_DRIVER_TYPE_PHYSICAL),
		_typeInfo(0)
	{
		HWType1	= RegisterHardwareType(instrName.c_str());
		HWType2	= RegisterHardwareType("P11");
		std::cout<<"P11 Driver: instanciated.  HWType id="<<HWType1
                 <<" & "<<HWType2<<" overloading: "<<instrName<<std::endl;
	}

    P11_DRIVER::~P11_DRIVER()
	{
		std::cout<<"P11 Driver: unloaded.  HWType id="<<HWType1<<" & "<<HWType2<<std::endl;
	}

	void P11_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload) 
	{
		OkayToUnload = true;
		Core::Resource myRsrcs(instrName);
		if (myRsrcs.empty()) {
			std::cout<<" **** P11 GPerf driver: Did not find any "<<instrName<<" resources: "<<myRsrcs<<std::endl;
			return;
		}
		if (!myRsrcs.isSimMode()) {
			std::cout<<" **** P11 GPerf driver: On real HW testHarness not usable: "<<myRsrcs<<std::endl;
			return;
		}

		// Piggyback driver setup.
		const Core::InstrumentInfo &firstBrd(myRsrcs.getFirstResourceItem().getInstrInfo());
		_typeInfo = &firstBrd.getTypeInfo();

		UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, _typeInfo->getTypeName().c_str());
	}

	void P11_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode ) 
	{
		Core::Resource myRsrcs(instrName);
		if (myRsrcs.empty()) {
			std::cout<<" **** P11 GPerf driver: Did not find any "<<instrName<<" resources: "<<myRsrcs<<std::endl;
			return;
		}
		// Piggyback driver setup.
		const Core::InstrumentInfo &firstBrd(myRsrcs.getFirstResourceItem().getInstrInfo());
		_typeInfo = &firstBrd.getTypeInfo();

		std::cout<<"P11 Driver: Initialized, Mode="<<driver_mode
				 <<" TypeInfo="<<_typeInfo->getTypeName()
				 <<" active on slots: "<<_typeInfo->getSlotList()
                 <<" Rsrcs:" <<myRsrcs
				 <<std::endl;

		if (UTL_DRIVER_MODE_RUNTIME == driver_mode) { // Define P11 resources.
			UTL_RESOURCE_DESCRIPTOR* resource = new UTL_RESOURCE_DESCRIPTOR("P11", P11_MAX_CHANNELS, 1, 1, EVc_AnalogPin, PINTYPE_POWER_PIN );

			UTL_RESOURCE_BOARD_INFO	boardInfo;
			boardInfo.HardwareType  = HWType1;
			boardInfo.BoardName     = "PHX_PD1x";
			boardInfo.PartNumber    = "979-1633";
			boardInfo.Revision      = "";
			boardInfo.MinVariation  = 0;
			boardInfo.MaxVariation  = 255;
			resource->AddHardwareType( HWType1, boardInfo );

			std::vector< std::string >	p11Prefixes;
			p11Prefixes.push_back( "VI" );
			resource->SetPrefixes( p11Prefixes );

			RegisterResource(resource);
		}

		// float
		RegisterProperty(new P11_PR_FLOAT_S(*_typeInfo, (UTL_PROPERTY_DESCRIPTION) ( UTL_PROPERTY_NORMAL | UTL_PROPERTY_WITH_CONCURRENT_CACHE ) ));
		RegisterProperty(new P11_PR_FLOAT_S1D(*_typeInfo, UTL_PROPERTY_NORMAL));
		RegisterProperty(new P11_PR_FLOAT_S2D(*_typeInfo, UTL_PROPERTY_NORMAL));
		RegisterProperty(new P11_PR_FLOAT_M(*_typeInfo,  (UTL_PROPERTY_DESCRIPTION) ( UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS | UTL_PROPERTY_WITH_CONCURRENT_CACHE )));
		RegisterProperty(new P11_PR_FLOAT_M1D(*_typeInfo, UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS));
		RegisterProperty(new P11_PR_FLOAT_M2D(*_typeInfo, UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS));
		RegisterProperty(new P11_PR_FLOAT_PM1D(*_typeInfo, UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS));
		RegisterProperty(new P11_PR_FLOAT_PM2D(*_typeInfo, UTL_PROPERTY_NORMAL));

		// empty float
		RegisterProperty(new P11_PR_FLOAT_S_EMPTY(*_typeInfo, UTL_PROPERTY_WITHOUT_READ));
		RegisterProperty(new P11_PR_FLOAT_M_EMPTY(*_typeInfo, UTL_PROPERTY_WITHOUT_READ));
		RegisterProperty(new P11_PR_FLOAT_PM1D_EMPTY(*_typeInfo, UTL_PROPERTY_WITHOUT_READ));
		RegisterProperty(new P11_PR_FLOAT_PM2D_EMPTY(*_typeInfo, UTL_PROPERTY_WITHOUT_READ));

		// string
		RegisterProperty(new P11_PR_STRING_S(*_typeInfo, UTL_PROPERTY_NORMAL));
		RegisterProperty(new P11_PR_STRING_M(*_typeInfo, UTL_PROPERTY_NORMAL));
		RegisterProperty(new P11_PR_STRING_PM1D(*_typeInfo, UTL_PROPERTY_NORMAL));
		RegisterProperty(new P11_PR_STRING_PM2D(*_typeInfo, UTL_PROPERTY_NORMAL));

		// enum
		RegisterProperty(new P11_PR_ENUM_PM1D(*_typeInfo, UTL_PROPERTY_NORMAL));

		// pinml
		RegisterProperty(new P11_PR_PIN_ML(*_typeInfo, UTL_PROPERTY_NORMAL));

		// basicvar
		RegisterProperty(new P11_PR_BASICVAR_S(*_typeInfo, UTL_PROPERTY_WITHOUT_VALIDATE));

		// struct
		RegisterProperty(new P11_PR_STRUCT(*_typeInfo, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_VALIDATE)));
		RegisterProperty(new P11_PR_STRUCT_PINML(*_typeInfo, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_VALIDATE)));
  
		// MT  
		RegisterProperty(new P11_PR_MT(*_typeInfo, G1_PR_MTREPORT_ALL, 	UTL_PROPERTY_THREAD_SAFE, true));
		RegisterProperty(new P11_PR_MT(*_typeInfo, G1_PR_MTREPORT_ONE, 	UTL_PROPERTY_THREAD_SAFE, true));
		RegisterProperty(new P11_PR_MT(*_typeInfo, G1_PR_MT_ALL,  	 	UTL_PROPERTY_THREAD_SAFE, false));

		// Read results per driver
		RegisterProperty(new P11_PR_RESULTS_PER_DRIVER(*_typeInfo, G1_PR_RESULTS_PER_DRIVER, UTL_PROPERTY_THREAD_SAFE));

        // Register properties with muxed cache
		RegisterProperty(new P11_PR_FLOAT_MUX_PM1D
                        (G1_PR_MUX_FPM1D, UTL_PROPERTY_WITHOUT_READ, *_typeInfo, 0, 2));
		RegisterProperty(new P11_PR_MUX_PM1D<UTL_PROPERTY_INT_MUX_PM1D, IntM1D, int>
                        (G1_PR_MUX_IPM1D, UTL_PROPERTY_WITHOUT_READ, *_typeInfo, 0, 2));
		RegisterProperty(new P11_PR_MUX_PM1D<UTL_PROPERTY_UNSIGNED_MUX_PM1D, UnsignedM1D, unsigned>
                        (G1_PR_MUX_UPM1D, UTL_PROPERTY_WITHOUT_READ, *_typeInfo, 0, 2));
		RegisterProperty(new P11_PR_MUX_PM1D<UTL_PROPERTY_BOOL_MUX_PM1D, BoolM1D, bool>
                        (G1_PR_MUX_BPM1D, UTL_PROPERTY_WITHOUT_READ, *_typeInfo, false, 2));
		RegisterProperty(new P11_PR_MUX_PM1D<UTL_PROPERTY_STRING_MUX_PM1D, StringM1D, const char*>
                        (G1_PR_MUX_SPM1D, UTL_PROPERTY_WITHOUT_READ, *_typeInfo, "", 2));
		RegisterProperty(new P11_PR_MUX_PM1D<UTL_PROPERTY_ENUM_MUX_PM1D<ENUM_M1D>, EnumM1D<ENUM_M1D>, ENUM_M1D>
                        (G1_PR_MUX_EPM1D, UTL_PROPERTY_WITHOUT_READ,*_typeInfo, ENUM1, 2));
        
		//	RegisterGDTPanel(HWType, 0, "GDT_G1_Link1", "P11MainPanel.xml", "P11");
	}
}

void P11_DRIVER::ReceiveMessage(const UTL_DRIVER_MESSAGE& message)
{
    if (message.GetID() == UTL_DRIVER_MESSAGE_VT_WAIT_ID)
    {
        const UTL_DRIVER_MESSAGE_VT_WAIT& vt_msg = 
            dynamic_cast<const UTL_DRIVER_MESSAGE_VT_WAIT&>(message);
        FloatS11 = vt_msg.TimeNanoseconds/1.0e6; 
    }
}

extern "C" UTL_DRIVER* get_p11_driver_instance() {
	static P11_DRIVER* P11Driver = new P11_DRIVER(); // Compiler will make this a thread safe 1-time execution.
	return P11Driver;
}

