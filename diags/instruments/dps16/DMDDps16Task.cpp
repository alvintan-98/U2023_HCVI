
#include <DCVBase.h>
#include <SYSTEMDiag.h>

using namespace UTL;
using namespace std;

class DMDDps16Task : public DCVBase
{
   public:
    void InitParams()               // Used to initialize Task data
    {

        if (DCVTrace) std::cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

        // Initialize class member data.
        const StringS DcvTestLibName = "DCV_TEST_LIB";
        if (!GetTaskParameter (DcvTestLibName, m_legacyLibraryName, "No String"))
        {
            // TODO:  replace with call to UTL_ReportError

            std::cout << "Parameter " << DcvTestLibName << " not found." << endl;

            //rval = UDS::ERROR;
        }
        else
        {
            m_legacyLibraryName += ".so";

            if (DCVTrace) std::cout << "Parameter " << DcvTestLibName  << ":" << m_legacyLibraryName << endl;

        }
        const StringS DcvTestClassName = "DCV_TEST_CLASS";
        if (!GetTaskParameter (DcvTestClassName, m_legacyClassName, "No String"))
        {

            std::cout << "Parameter " << DcvTestClassName << " not found." << endl;
	    
            //rval = UDS::ERROR;
        }
        else
        {
            if (DCVTrace) std::cout << "Parameter " << DcvTestClassName  << ":" << m_legacyClassName << endl;

        }


        // Parse the char parameter list to add the parameter to the char
        // parameter table.
        const StringS DcvCharParamList = "DCV_CHAR_PARAM_LIST";
        StringS     CharParamList;
        if (GetTaskParameter (DcvCharParamList, CharParamList, "No String"))
        {
            IntS    position;
            IntS    start;
            IntS    total_len;
            IntS    current_len;
            IntS    space;
            StringS substr;

            if (DCVTrace) std::cout << "Parameter " << DcvCharParamList  << ":" << CharParamList << endl;

            position    = -1;
            start       = 0;
            total_len   = CharParamList.Length();

            do {
                IntS        int_data;
                UnsignedS   unsign_data;
                FloatS      float_data;
                BoolS       bool_data;
                StringS     string_data;

                if (total_len == 0) break;

                position = CharParamList.Find(",", position + 1);
                if (position == -1) current_len = total_len - start + 1;
                else                current_len = position - start;

                substr = CharParamList.Substring(start, current_len);
                while (1)
                {   
                    space = substr.Find(" ", 0);
                    if (space == -1) break;
                    substr.Erase(space, 1);
                }
                start  = position + 1;

                if(DCVTrace) std::cout << "CharParameter=" << substr << endl;

                if (substr != "")
                {
                    UTL::SV_TYPE    par_type;

                    if (GetTaskParamType(substr, par_type))
                    {
                        switch (par_type)
                        {
                            case SV_INT:
                            default:
                                if (GetTaskParameter (substr, int_data, 0))
                                {
                                    AddCharParameter (substr, substr, int_data);
                                }
                                break;
                            case SV_UINT:
                                if (GetTaskParameter (substr, unsign_data, 0))
                                {
                                    AddCharParameter (substr, substr, unsign_data);
                                }
                                break;
                            case SV_FLOAT:
                                if (GetTaskParameter (substr, float_data, 0.0))
                                {
                                    AddCharParameter (substr, substr, float_data);
                                }
                                break;
                            case SV_BOOL:
                                if (GetTaskParameter (substr, bool_data, 0))
                                {
                                    AddCharParameter (substr, substr, bool_data);
                                }
                                break;
                            case SV_STRING:
                                if (GetTaskParameter (substr, string_data, 0))
                                {
                                    AddCharParameter (substr, substr, string_data);
                                }
                                break;
                        }
                    }
                    else
                    {
                        if (DCVTrace) std::cout << "Failed to find match char parameter " << substr << endl;
                    }
                }
            } while (position != -1);
        }

        UTL_SYSTEMDIAG::InitDcvTask(m_legacyClassName, m_legacyLibraryName,
                                    UTL_SYSTEMDIAG::dcv_Legacy_DMD);  // Pins s/b irrelevant at task init time.
    }

    void TaskSetup()                // Hardware setup
    {
        // Hardware setup should be done here.

        if (DCVTrace) std::cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    }
    void DCVTaskExecute()
    {
        //
        // Basic task attributes
        if (DCVTrace)
        {	
            std::cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
            std::cout << endl << "BASIC TASK ATTRIBUTES" << endl;
            std::cout << "InternalName: " << GetInternalName() << endl;
            std::cout << "ExternalName: " << GetExternalName() << endl;
            std::cout << "Description: " << GetDescription() << endl;
            std::cout << "StdfName: " << GetSTDFName() << endl;
        }

      for (int i = 0; i < (UTL_RESOURCE_MANAGER::instance())->GetHardwareTypeNum(); i++)
      {

          if (DCVTrace) std::cout << (UTL_RESOURCE_MANAGER::instance())->GetHardwareTypeName(i) << endl;

      } 

        // Get all pins that match the Hardware Type Attribute in Task Description
        const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();
        PinML pins = convertIPinML_to_PinML(taskConfiguredIPinML);
        UTL_SYSTEMDIAG::CallDcvTask(m_legacyClassName, m_legacyLibraryName,
                                    UTL_SYSTEMDIAG::dcv_Legacy_DMD, pins);
    }
      // The parameter is commented out to avoid compiler warnings re: unused args.
     void TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
     {
	 //
	 // Undo your hardware setup here. This function will be called in case of a user reset.

	 if (DCVTrace) std::cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

     }
     void UpdateCharParams()         // Used to update Char parameters
     {
	 //
	 // This function is called when the characterization parameters are
	 // modified and should be used to validate the input values for the
	 // characterization parameters.
	 
	 if (DCVTrace) std::cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

     }
private:
   StringS m_legacyClassName;
   StringS m_legacyLibraryName;
};

UDSTASK_CLASS(DMDDps16Task)


