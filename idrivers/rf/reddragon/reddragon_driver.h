#pragma  once

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include <UnisonDiag.h>
#include <UnisonDriverDiag.h>

// legacy
#include "SystemInit.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACE REDDRAGON
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace REDDRAGON
{

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // class REDDRAGON_DRIVER
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class REDDRAGON_DRIVER : public UTL_DRIVER
    {
    public:
        static std::ostream &getDebugLog();

        // hardware type
        int HWTypeREDDRAGON;

        // constructor creates single object
        REDDRAGON_DRIVER();

        // destructor
        ~REDDRAGON_DRIVER();

        // create and register resource and properties
        void Initialize(UTL_DRIVER_MODE driver_mode);

        // handle each event accordingly
        void ProcessEvent(UTL_DRIVER_EVENT driver_event);

        // initialize properties cache
        void InitializeEntirePropertyCache();

        // set board IDs
        void SetBoardIDs(UTL_BOARD_ENTRY_LIST& crate_board_info, bool& OkayToUnload);

        // register apps properties
        void RegisterAppsProperties(int maxChannels);

        // register autocal properties
        void RegisterAutoCalProperties(int maxChannels);

        // register read cal properties
        void RegisterReadCalProperties(int maxChannels);

        // register cal support properties
        void RegisterCalSupportProperties(int maxChannels);

        // register diagproperties
        void RegisterDiagProperties(int maxChannels);

        // returns true if diag program
        bool IsDiag() { return UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) == UTL_DRIVER_TYPE_GENERIC_DIAG; }

        // license status
        int HBFrequency() { return HB_Frequency; };
        int HBChannels() { return HB_Channels; };

        // index for common properties
        int ID() { return _rfs_id; }

        //get a bool list of bricks (true = being used)
        bool * GetBrickList() { return _brick_list; }
        
        // get useolddelays flag
        int GetOldDelaysFlag() { return useolddelays; }
        
        static REDDRAGON_DRIVER *GetRDDriver();
        
    private:
    
        // find extend delay option in options.cfg
        void FindExtendDelay();
        
        // find local_options.cfg in .una folder to overwrite options.cfg
        std::string FindLocalConfig();

        // HB licenses
        int HB_Frequency;
        int HB_Channels;

        // index for comon properties
        int _rfs_id;
        
        // use extend delays flag
        int useolddelays = 0;
        
        bool _brick_list[4]; //simple array to determine whether we have brick1 and/or brick, brick 3 or 4 = test brick
    };


    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // class REDDRAGON_GDT_Instrument
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class REDDRAGON_GDT_Instrument : public UTL_RF_GDT_Instrument
    {
    public:

        REDDRAGON_GDT_Instrument(int hw_type) : UTL_RF_GDT_Instrument(hw_type) { /* Intentionally left blank */ };
        ~REDDRAGON_GDT_Instrument() { /* Intentionally left blank */ }

        virtual void InitializeSpecific(void);
        virtual void GetGeneratorSettings(const RF_GENERATOR genNum, double& frequency, double& level);
        void GetMeasure(const RF_PORT portNum, RF_PORT& msrPort, RF_PORT_RCV_MODE& msrMode, RF_PORT_GAIN& msrGain);
        void GetIFFilter(const RF_PORT portNum, FloatS& ifFilter, UnsignedS& filterType);
        void GetPortModuleDiscriminator(const RF_PORT portNum, RF_PORT_DISCRIMINATOR& discriminator);
        void GetPortModuleDiplexer(const RF_PORT portNum, RF_PORT_DIPLEXER& diplexer);
        PinML GetNoiseSourcePins(void);
        double GetDSA(int port, const unsigned short index);
        bool IsDigitizerHighGain(int port);
        virtual bool DigitizerSet(int side) { return true; }
        virtual bool ExternalSet(int side) { return false; }
    };

    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // class X_SYSTEM_WRAPPER
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class X_SYSTEM_WRAPPER
    {
    public:

        X_SYSTEM_WRAPPER(bool DMDxTester) : isSystemStarted(false), TesterIsDMDx(DMDxTester) { /* Intentionally left blank */ }

        ~X_SYSTEM_WRAPPER()
        {
            if (isSystemStarted)
                ::SystemShutdown();
        }

        bool SystemStartup()
        {
            isSystemStarted = true;
            if (TesterIsDMDx)
                return ::PHX_XSystemStartup(false, 0, NULL);
            else
                return ::SystemStartup();
        }

        int StartEmulation(int slots, void* param)
        {
            isSystemStarted = true;
            return ::StartEmulation(slots, param);
        }

    private:
        bool isSystemStarted;
        bool TesterIsDMDx;

    };

}

