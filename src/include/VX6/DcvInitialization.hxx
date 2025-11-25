//******************************************************************************
//
//  Module : DcvInitialization.hxx
//  Purpose: Header file for Loadboard and Chicklet classes
//
//******************************************************************************

#if !defined(_DCV_INITIALIZATION_HXX_)
#define _DCV_INITIALIZATION_HXX_

// CLASS DECLARATION ***********************************************************

enum DCV_Led_OnOff    { Led_Off,    Led_On   };
enum DCV_Buffer_OnOff { Buffer_Off, Buffer_On };
enum DCV_Ovi_OnOff    { Ovi_Off,    Ovi_On   };

class DcvInitialization
{
   public:

      DcvInitialization( void ) {} ;
     ~DcvInitialization( void ) {} ;

      bool Dcv_Loadboard_ReadId(
        char         *partNumber,
        unsigned int &version);

      bool Dcv_Chicklet_ReadId(
        unsigned int  chickletSlot,
        char         *partNumber,
        int          &version,
        bool         &isTmuChicklet);

   private:

}; // class DcvInitialization */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

class DcvLoadboard
{
  public:

    static void ConnectAnalog3(int cage); // cages are 0..3
    static void DisconnectAnalog3(int cage = 0xffffffff); // default: disconnect all

}; // end class DcvLoadboard

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

class DcvChicklet
{
  public:
    static void SetPort(int chickletSlot, unsigned char portVal);

}; // end class DcvChicklet

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~


#endif // _DCV_INITIALIZATION_HXX_

