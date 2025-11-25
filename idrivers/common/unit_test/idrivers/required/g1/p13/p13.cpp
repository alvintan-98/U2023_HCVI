#include "../apps/g1.h"
#include "target_name.h"
#include "BaseObjSupport.h"
#include "instrument_generic/generic/Instrument.h"

using namespace LTXC;

extern "C" UTL_DRIVER* get_p13_driver_instance();

namespace {
	const	char 	*P13_NAME         	=	"p13";
	const	char 	*P13_GENERIC_NAME 	=	"g1";
	const	char 	*P13_VERSION  	   	=	BUILD_ID;
	const unsigned 	P13_MAX_CHANNELS	= 	8;

// ***************************************************************************** 

// ##### FLOAT S #####
class P13_PR_FLOAT_S : public UTL_PROPERTY_FLOAT_S
{
  public:
    P13_PR_FLOAT_S (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_S (G1_PR_FS, d, 0)  
    {}

    //void Write (const FloatS& v)                                                      
    //{ FloatS13 = v; }

    //void Read (FloatS& v)                                                             
    //{ v = FloatS13; }

    //void GetConstraints (FloatS& min, FloatS& max) const                              
    //{ min = -10.0; max = 10.0;}
};

class P13_PR_FLOAT_M : public UTL_PROPERTY_FLOAT_M
{
  public:
    P13_PR_FLOAT_M (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_M (G1_PR_FM, d, 0)  
    {}

    //void Write (const FloatM& v)                                                      
    //{ FloatM13 = v; }

    //void Read (FloatM& v)                                                             
    //{ v = FloatM13; }

    //void GetConstraints (FloatM& min, FloatM& max) const                              
    //{ min[SITE_1] = -10.0; min[SITE_2] = -12.0; max[SITE_1] = 10.0;  max[SITE_2] = 12.0; }
};

class P13_PR_FLOAT_PM1D : public UTL_PROPERTY_FLOAT_PM1D
{
  public:
    P13_PR_FLOAT_PM1D (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : 
		UTL_PROPERTY_FLOAT_PM1D (G1_PR_FPM1D, d, typI.getInstrumentList()[0]->getResourceSpaceSize(), 0) 
    {}

    /*void Write (const utl_IPinML& p, const UTL::FloatM1D& v)                                     
    { 
      for (utl_IPinMLIter i = p.Begin() ; !i.End() ; i++)
        FloatS1D13[(*i).GetInstance()] = v[(*i).GetSite()][(*i).GetPinIndex()]; 
    }

    void Read (const utl_IPinML& p, UTL::FloatM1D& v)                                            
    { 
      for (utl_IPinMLIter i = p.Begin() ; !i.End() ; i++)
        v[(*i).GetSite()][(*i).GetPinIndex()] = FloatS1D13[(*i).GetInstance()]; 
    }*/

    void GetConstraints (const utl_IPinML& p, UTL::FloatM1D& min, UTL::FloatM1D& max) const           
    { 
      min = -1.0; 
      max = 1.0;
    }
};

class P13_PR_FLOAT_PM2D : public UTL_PROPERTY_FLOAT_PM2D
{
  public:
    P13_PR_FLOAT_PM2D (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_PM2D (G1_PR_FPM2D, d) 
    {}

    /*void Write (const utl_IPinML& p, const UTL::FloatM2D& v)                                     
    { 
      for (utl_IPinMLIter i = p.Begin() ; !i.End() ; i++)
        for (short j = 0 ; j < v.GetSize(2) ; j++)
          FloatS2D13[(*i).GetInstance()][j] = v[(*i).GetSite()][(*i).GetPinIndex()][j]; 
    }

    void Read (const utl_IPinML& p, UTL::FloatM2D& v)
    { 
      for (utl_IPinMLIter i = p.Begin() ; !i.End() ; i++)
        for (short j = 0 ; j < v.GetSize(2) ; j++)
          v[(*i).GetSite()][(*i).GetPinIndex()][j] = FloatS2D13[(*i).GetInstance()][j]; 
    }

    void GetConstraints (const utl_IPinML& p, UTL::FloatM1D& min, UTL::FloatM1D& max) const           
    { 
      min = -10.0; 
      max = 10.0; 
    }*/
};

class P13_PR_FLOAT_S_EMPTY : public UTL_PROPERTY_FLOAT_S
{
  public:
    P13_PR_FLOAT_S_EMPTY (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_S (G1_PR_EFS, d, 0)  
    {
    }
};

class P13_PR_FLOAT_M_EMPTY : public UTL_PROPERTY_FLOAT_M
{
  public:
    P13_PR_FLOAT_M_EMPTY (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_M (G1_PR_EFM, d, 0)  
    {
    }
};

class P13_PR_FLOAT_PM1D_EMPTY : public UTL_PROPERTY_FLOAT_PM1D
{
  public:
    P13_PR_FLOAT_PM1D_EMPTY (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : 
		UTL_PROPERTY_FLOAT_PM1D (G1_PR_EFM1D, d, typI.getInstrumentList()[0]->getResourceSpaceSize(), 0)  
    {
    }
};

class P13_PR_FLOAT_PM2D_EMPTY : public UTL_PROPERTY_FLOAT_PM2D
{
  public:
    P13_PR_FLOAT_PM2D_EMPTY (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_PM2D (G1_PR_EFM2D, d)  
    {
    }
};

class P13_PR_STRING_S : public UTL_PROPERTY_STRING_S
{
  public:
    P13_PR_STRING_S (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_STRING_S (G1_PR_SS, d, "")  
    {}

    /*void Write (const UTL::StringS& v)                                                      
    { StringS13 = v; }

    void Read (UTL::StringS& v)                                                             
    { v = StringS13; }

    bool Validate (const UTL::StringS& v) const
    {
      if (v != "ALFA" && v != "BETA" && v != "GAMA" && v != "DELTA")
      {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, 
                        "Out of range", 
                        UTL::UTL_VOID, 
                        UTL::NO_SITES, 
                        ValueList(GetDriver()->GetPropertyManager()->GetPropertyUnits(GetID()),
                                  "Property", StringS(GetDriver()->GetPropertyManager()->GetPropertyName(GetID())),
                                  "Value",    v),
                        __FILE__, __LINE__);
        return false;
      }
      return true;
    }*/
};

class P13_PR_PIN_ML : public UTL_PROPERTY_PIN_ML
{
  public:
    P13_PR_PIN_ML (const Core::InstrumentTypeInfo &typI, UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_PIN_ML (G1_PR_PML, d)  
    {}
    /*void Write (const UTL::PinML& v)                                                      
    {}

    void Read (UTL::PinML& v)                                                             
    {}

    bool Validate (const UTL::PinML& v) const
    {
      if (false)
      {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, 
                        "Out of range", 
                        UTL::UTL_VOID, 
                        UTL::NO_SITES, 
                        ValueList(GetDriver()->GetPropertyManager()->GetPropertyUnits(GetID()),
                                  "Property", StringS(GetDriver()->GetPropertyManager()->GetPropertyName(GetID())),
                                  "Value",    v),
                        __FILE__, __LINE__);
        return false;
      }
      return true;
    }*/
};

/*class P13_PR_BASICVAR_S : public UTL_PROPERTY_BASICVAR_S
{
  public:
    P13_PR_BASICVAR_S (UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_BASICVAR_S (G1_PR_BS, d, UTL::SV_TYPE_NONE)  
    {}

    void Write (const UTL::BasicVar& v)                                                      
    { BasicVarS13 = v; }

    void Read (UTL::BasicVar& v)                                                             
    { v = BasicVarS13; }
};*/

// *************************** MT Properties ***********************************
class P13_PR_MT: public UTL_PROPERTY_INT_PM1D
{
	bool Report;
public:
    P13_PR_MT (const Core::InstrumentTypeInfo &typI, G1_PROPERY_ENUM prop_id, UTL_PROPERTY_DESCRIPTION desc, bool report): 
        UTL_PROPERTY_INT_PM1D (prop_id, desc, (typI.getInstrumentList()[0]->getResourceSpaceSize() * 
                                               typI.getInstrumentList().size()), 0), 
        Report (report) {}

    void GetConstraints (int& min, int& max) const 
    {
        min = -100;
        max = 216;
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
        get_p13_driver_instance()->GetDelayManager()->QueueSystemDelay (1e-6);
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

    // ***************************************************************************** 
    class P13_DRIVER : public UTL_DRIVER {
		const Core::InstrumentTypeInfo *_typeInfo;
		int HWType1;
		int HWType2;

	public:
		P13_DRIVER();
		~P13_DRIVER();
		void  Initialize(UTL_DRIVER_MODE driver_mode );
		void SetBoardIDs(UTL_BOARD_ENTRY_LIST&, bool&);
	};

    std::string instrName("HVVI");
    P13_DRIVER::P13_DRIVER() : 
		UTL_DRIVER(P13_NAME, P13_GENERIC_NAME, P13_VERSION, UTL_DRIVER_TYPE_PHYSICAL),
		_typeInfo(0)
	{
		HWType1 = RegisterHardwareType(instrName.c_str());
		HWType2 = RegisterHardwareType("P13");
		std::cout<<"P13 Driver: instanciated.  HWType id="<<HWType1
                 <<" & "<<HWType2<<" overloading: "<<instrName<<std::endl;
	}

    P13_DRIVER::~P13_DRIVER()
	{
		std::cout<<"P13 Driver: unloaded.  HWType id="<<HWType1<<" & "<<HWType2<<std::endl;
	}

	void P13_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload) 
	{
		OkayToUnload = true;
		Core::Resource myRsrcs(instrName);
		if (myRsrcs.empty()) {
			std::cout<<" **** P13 GPerf driver: Did not find any "<<instrName<<" resources: "<<myRsrcs<<std::endl;
			return;
		}
		if (!myRsrcs.isSimMode()) {
			std::cout<<" **** P13 GPerf driver: On real HW testHarness not usable: "<<myRsrcs<<std::endl;
			return;
		}

		// Piggyback driver setup.
		const Core::InstrumentInfo &firstBrd(myRsrcs.getFirstResourceItem().getInstrInfo());
		_typeInfo = &firstBrd.getTypeInfo();

		UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, _typeInfo->getTypeName().c_str());
	}

    void P13_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode ) 
	{
		Core::Resource myRsrcs(instrName);
		if (myRsrcs.empty()) {
			std::cout<<" **** P13 GPerf driver: Did not find any "<<instrName<<" resources: "<<myRsrcs<<std::endl;
			return;
		}

		// Piggyback driver setup.
		const Core::InstrumentInfo &firstBrd(myRsrcs.getFirstResourceItem().getInstrInfo());
		_typeInfo = &firstBrd.getTypeInfo();

		std::cout<<"P13 Driver: Initialized, Mode="<<driver_mode
				 <<" TypeInfo="<<_typeInfo->getTypeName()
				 <<" active on slots: "<<_typeInfo->getSlotList()
                 <<" Rsrcs:" <<myRsrcs
				 <<std::endl;

		if (UTL_DRIVER_MODE_RUNTIME == driver_mode) { // Define P13 resources.
			UTL_RESOURCE_DESCRIPTOR *resource = new UTL_RESOURCE_DESCRIPTOR("P13", P13_MAX_CHANNELS, 1, 1, EVc_AnalogPin, PINTYPE_POWER_PIN );

			UTL_RESOURCE_BOARD_INFO	boardInfo;
			boardInfo.HardwareType  = HWType1;
			boardInfo.BoardName     = "PHX_HVVI";
			boardInfo.PartNumber    = "979-1565";
			boardInfo.Revision      = "";
			boardInfo.MinVariation  = 0;
			boardInfo.MaxVariation  = 255;
			resource->AddHardwareType( HWType1, boardInfo );

			std::vector< std::string >	p13Prefixes;
			p13Prefixes.push_back( "VI" );
			resource->SetPrefixes( p13Prefixes );
			std::vector< std::string >  p13Suffixes;
			p13Suffixes.push_back( "A_HF" ); // Need to match HVVI adapterboard channel names exactly.
			resource->SetSuffixes( p13Suffixes );

			RegisterResource(resource);
		}

		// normal
		RegisterProperty(new P13_PR_FLOAT_S(*_typeInfo, UTL_PROPERTY_NORMAL));
		RegisterProperty(new P13_PR_FLOAT_M(*_typeInfo, UTL_PROPERTY_NORMAL));
		RegisterProperty(new P13_PR_FLOAT_PM1D(*_typeInfo, UTL_PROPERTY_NORMAL));
		RegisterProperty(new P13_PR_FLOAT_PM2D(*_typeInfo, UTL_PROPERTY_NORMAL));

		// empty
		RegisterProperty(new P13_PR_FLOAT_S_EMPTY(*_typeInfo, UTL_PROPERTY_NORMAL));
		RegisterProperty(new P13_PR_FLOAT_M_EMPTY(*_typeInfo, UTL_PROPERTY_NORMAL));
		RegisterProperty(new P13_PR_FLOAT_PM1D_EMPTY(*_typeInfo, UTL_PROPERTY_NORMAL));
		RegisterProperty(new P13_PR_FLOAT_PM2D_EMPTY(*_typeInfo, UTL_PROPERTY_NORMAL));

		// string and basicvar
		RegisterProperty(new P13_PR_STRING_S(*_typeInfo, UTL_PROPERTY_NORMAL));
		RegisterProperty(new P13_PR_PIN_ML(*_typeInfo, UTL_PROPERTY_NORMAL));
		//RegisterProperty(new P13_PR_BASICVAR_S(*_typeInfo, UTL_PROPERTY_NORMAL));

		// MT  
		RegisterProperty(new P13_PR_MT(*_typeInfo, G1_PR_MTREPORT_ALL, 	UTL_PROPERTY_THREAD_SAFE, 	true));
		RegisterProperty(new P13_PR_MT(*_typeInfo, G1_PR_MTREPORT_ONE, 	UTL_PROPERTY_NORMAL, 		true));
		RegisterProperty(new P13_PR_MT(*_typeInfo, G1_PR_MT_ALL,  	 	UTL_PROPERTY_THREAD_SAFE, 	false));

	}
}

extern "C" UTL_DRIVER* get_p13_driver_instance() {
	static P13_DRIVER* P13Driver = new P13_DRIVER(); // Compiler will make this a thread safe 1-time execution.
	return P13Driver;
}

