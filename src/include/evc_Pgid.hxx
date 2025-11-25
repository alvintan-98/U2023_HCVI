#ifndef EVC_PIN_GROUP_ID_HXX
#define EVC_PIN_GROUP_ID_HXX
/*******************************************************************************
      
	Copyright:	(C) Trillium a division of LTX 1991. All rights reserved
      
	Filename:	EVC_Pgid.hxx
	Purpose:
*******************************************************************************/
    
#include <tr_typedefs.h>
#include <Multisite.hxx>
#include <evc_EnumTypes.hxx>




/*******************************************************************************
		evc_Pgid()
 *******************************************************************************/
class evc_Pgid
{
  private:
    int identifier;
  public:
    evc_Pgid ();
    evc_Pgid (int id);
    evc_Pgid (const evc_Pgid  &p_id);
    
    boolean IsPin() 		const;
    boolean IsGroup()		const;
    boolean Valid()			const;

    operator double()		const;
    operator float()		const;
    operator int()			const;
    
    evc_Pgid &operator= (const evc_Pgid &id);
    int operator==(const evc_Pgid &pgid)	const;
    int operator!=(const evc_Pgid &pgid)	const;
    int operator>(const evc_Pgid &pgid)	const;
    int operator>=(const evc_Pgid &pgid)	const;
    int operator<(const evc_Pgid &pgid)	const;
    int operator<=(const evc_Pgid &pgid)	const;

    int NumPins()			const;
    
        /* if `which` is out of range of the number of pins in the particular
        pin group specified, a -1 is returned. */
    evc_Pgid GetPgid(int which)	const;
        /* Identical to GetPin, except has a different return type. */
    
    const char *GetName()		const;
        /* Note that an ActiveLoadboard must be defined on EV_CURTP, and the pin
        number must be a valid index onto that loadboard, otherwise NULL is
        returned */

    int GetTCNum(ev_SiteNumber site = 1);
        /* Note that an ActiveLoadboard must be defined on EV_CURTP, and the
        pins number must be a valid index onto that loadboard, otherwise
        TR_NULL_PIN is returned */
    
}; /* class evc_Pgid */


#endif
