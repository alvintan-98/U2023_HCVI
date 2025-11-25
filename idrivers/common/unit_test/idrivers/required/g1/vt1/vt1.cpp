#include "../apps/g1.h"
#include "target_name.h"

using namespace LTXC;


extern UTL::FloatS             VtFloatS1;
extern UTL::FloatS1D           VtFloatS1D1;
extern STRUCT_S 			   StructVt1;

extern "C" UTL_DRIVER* get_vt1_driver_instance();

namespace {
	const	char 	*VT1_NAME         	=	"vt1";
	const	char 	*VT1_GENERIC_NAME 	=	"g1";
	const	char 	*VT1_VERSION  	  	=	BUILD_ID;
	const unsigned 	VT1_MAX_CHANNELS	= 	8;

// ***************************************************************************** 

// ##### FLOAT S #####
class VT1_PR_FLOAT_S : public UTL_PROPERTY_FLOAT_S
{
  public:
    VT1_PR_FLOAT_S (UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_S (G1_PR_FS, d, 0) {}

    void Write (const UTL::FloatS& v)                                                        
    { 
      VtFloatS1 = v; 
    }

    void Read (UTL::FloatS& v)                                                               
    { 
      v = VtFloatS1; 
    }
    
    void GetConstraints (double& mini, double& maxi) const                              
    { 
      mini = -10.0; 
      maxi = 10.0; 
    }
};

// ##### FLOAT PM1D #####
class VT1_PR_FLOAT_PM1D : public UTL_PROPERTY_FLOAT_PM1D
{
  public:
	VT1_PR_FLOAT_PM1D (UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_FLOAT_PM1D (G1_PR_FPM1D, d, 0, 0) {}

    void Write (const utl_IPinML& p, const UTL::FloatM1D& v)
    {
      utl_IPinMLIter ip;
      utl_IRWFloatM1DIter iv((UTL::FloatM1D&)v, ip);
      for (ip = p.Begin() ; !ip.End() ; ip++)
      {
    	  VtFloatS1D1[(*ip).GetInstance()] = *iv;
      }
    }

    void Read (const utl_IPinML& p, UTL::FloatM1D& v)
    {
      utl_IPinMLIter ip;
      utl_IRWFloatM1DIter iv (v, ip);
      for (ip = p.Begin() ; !ip.End() ; ip++)
        *iv = VtFloatS1D1[(*ip).GetInstance()];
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
};

// ##### STRUCT #####
class VT1_PR_STRUCT : public UTL_PROPERTY_STRUCT
{
  public:
    VT1_PR_STRUCT (UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_STRUCT (G1_PR_ST, d) {}

    void Write (const UTL_GENERIC_STRUCT& v)
    { STRUCT_S* p = (STRUCT_S*)&v; StructVt1.i = p->i; StructVt1.f = p->f; StructVt1.b = p->b;}

    void Read (UTL_GENERIC_STRUCT& v)
    { STRUCT_S* p = (STRUCT_S*)&v; p->i = StructVt1.i; p->f = StructVt1.f; p->b = StructVt1.b;}
};

// ##### STRUCT PM1D #####
class VT1_PR_STRUCT_PINML : public UTL_PROPERTY_STRUCT_PINML
{
  public:
    VT1_PR_STRUCT_PINML (UTL_PROPERTY_DESCRIPTION d) : UTL_PROPERTY_STRUCT_PINML (G1_PR_STP, d) {}

    void Write (const utl_IPinML& p, const UTL_GENERIC_STRUCT& v)
    { STRUCT_S* s = (STRUCT_S*)&v; StructVt1.i = s->i; StructVt1.f = s->f; StructVt1.b = s->b;}

    void Read (const utl_IPinML& p, UTL_GENERIC_STRUCT& v)
    { STRUCT_S* s = (STRUCT_S*)&v; s->i = StructVt1.i; s->f = StructVt1.f; s->b = StructVt1.b;}
};

	// ***************************************************************************** 
	class VT1_DRIVER : public UTL_DRIVER 
	{
	     public:
		VT1_DRIVER();
		~VT1_DRIVER();
		void Initialize(UTL_DRIVER_MODE driver_mode );
		void SetBoardIDs(UTL_BOARD_ENTRY_LIST&, bool&);
        void ProcessEvent(const UTL_DRIVER_EVENT driver_event);
	};

	VT1_DRIVER::VT1_DRIVER() :
		UTL_DRIVER(VT1_NAME, VT1_GENERIC_NAME, VT1_VERSION, UTL_DRIVER_TYPE_VIRTUAL_TEST)
	{
		std::cout << "VT1 Driver: instanciated." << std::endl;
	}

	VT1_DRIVER::~VT1_DRIVER()
	{
		std::cout << "VT1 Driver: unloaded." << std::endl;
	}

	void VT1_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload) 
	{
		OkayToUnload = false;
	}

	void VT1_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode ) 
	{
		RegisterProperty(new VT1_PR_FLOAT_S(UTL_PROPERTY_WITHOUT_CACHE));
		RegisterProperty(new VT1_PR_FLOAT_PM1D(UTL_PROPERTY_WITHOUT_CACHE));
		RegisterProperty(new VT1_PR_STRUCT((UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_VALIDATE)));
		RegisterProperty(new VT1_PR_STRUCT_PINML((UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_VALIDATE)));
	}

    void VT1_DRIVER::ProcessEvent(const UTL_DRIVER_EVENT driver_event) 
    {
        switch ( driver_event ) 
        {
            case UTL_DRIVER_EVENT_VT_SUSPEND:
                VtFloatS1 = 1.0;
                break;
            case UTL_DRIVER_EVENT_VT_RESUME:
                VtFloatS1 = 2.0;
                break;
            case UTL_DRIVER_EVENT_RESET_TEST:
                VtFloatS1 = 3.0;
                break;
        }
    }
    
}

extern "C" UTL_DRIVER* get_vt1_driver_instance() 
{
	static VT1_DRIVER* VT1Driver = new VT1_DRIVER();
	return VT1Driver;
}
