
#include <TestProg.hxx>

evc_Pgid::
evc_Pgid() : identifier(-1)
{
}

evc_Pgid::
evc_Pgid (int id) : identifier(id)
{
}

evc_Pgid::
evc_Pgid (const evc_Pgid  &p_id) : identifier(p_id.identifier)
{
}
boolean evc_Pgid::
IsGroup()       const
{
	return EV_Pgid(identifier).IsGroup();
}

boolean evc_Pgid::
Valid()         const
{
	return EV_Pgid(identifier).Valid();
}

evc_Pgid::
operator int()          const
{
	return EV_Pgid(identifier).operator int();
}

evc_Pgid::
operator double()          const
{
	return EV_Pgid(identifier).operator double();
}

evc_Pgid::
operator float()          const
{
	return EV_Pgid(identifier).operator float();
}

evc_Pgid &evc_Pgid::
operator= (const evc_Pgid &id)
{
	identifier = id; 
	return *this;
}

int evc_Pgid::
operator==(const evc_Pgid &pgid)    const
{
	return EV_Pgid(identifier).operator==(EV_Pgid(pgid.identifier));
}

int evc_Pgid::
operator!=(const evc_Pgid &pgid)    const
{
	return EV_Pgid(identifier).operator!=(EV_Pgid(pgid.identifier));
}

int evc_Pgid::
operator>(const evc_Pgid &pgid) const
{
	return EV_Pgid(identifier).operator>(EV_Pgid(pgid.identifier));
}

int evc_Pgid::
operator>=(const evc_Pgid &pgid)    const
{
	return EV_Pgid(identifier).operator>=(EV_Pgid(pgid.identifier));
}

int evc_Pgid::
operator<(const evc_Pgid &pgid) const
{
	return EV_Pgid(identifier).operator<(EV_Pgid(pgid.identifier));
}

int evc_Pgid::
operator<=(const evc_Pgid &pgid)    const
{
	return EV_Pgid(identifier).operator<=(EV_Pgid(pgid.identifier));
}


int evc_Pgid::
NumPins()           const
{
	return EV_Pgid(identifier).NumPins();
}


evc_Pgid evc_Pgid::
GetPgid(int which) const
{
	return (int)EV_Pgid(identifier).GetPgid(which);
}

const char *evc_Pgid::
GetName()   const
{
    if (EV_Pgid(identifier).IsGroup())
        return EV_Pgid(identifier).GetExprString();
    else
        return EV_Pgid(identifier).GetFullName();
}

int evc_Pgid::
GetTCNum(ev_SiteNumber site)
{
	return EV_Pgid(identifier).GetTCNum(site);
}

/* ***************************************************************************** */
/* ***************************************************************************** */


