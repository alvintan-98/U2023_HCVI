#include "BaseSymbolLookupImpl.h"
#include "TestProg.hxx"
#include "UBIBaseSymbolCommon.h"

using namespace LTXC::UBI;
using namespace std;

ExpressionValue LTXC::UBI::GetExpressionValues(Expr const* expr, GetDataContext const& context)
{
    ExpressionValue ret{};
    if (!expr)
    {
        ret.Valid = false;
        return (ret);
    }

    ret.Name  = expr->DisplayCell(ev_ShowExprName) ?: "";
    ret.Expr  = expr->DisplayCell(ev_ShowExpr) ?: "";
    ret.Units = expr->DisplayCell(ev_ShowUnits) ?: "";

    // format site range
    //    int numSites = context.sites.size();
    int numSites = 1;
    if (numSites == 1)
    {
        //// empty site implives active site
        //if (context.sites[0] == SITE::NO_SITES ||
        //    context.sites[0] == SITE::LOADED_SITES)
        //    ret.Range = expr->FormatRange(EV_CURTP->GetLoadedSites());
        //else if (context.sites[0] == SITE::ACTIVE_SITES)
        ret.Range = expr->FormatRange(EV_CURTP->GetActiveSites());
        //// else use current site
        //else
        //{
        //    ev_SiteInfo site(ev_SiteNumber(context.sites[0]));
        //    ret.Range = expr->FormatRange(site);
        //}
    }
    else
    {
        //ev_SiteInfo sites;
        //for (int i = 0; i < numSites; ++i)
        //{
        //    sites.AddSite(ev_SiteNumber(context.sites[i]));
        //}
        //ret.Range = expr->FormatRange(sites);
    }

    ret.Valid = true;
    // If we see ?? or ???, expr is not valid
    size_t size = ret.Range.size();
    if ((size == 2 || size == 3) && ret.Range.find_first_not_of('?') == std::string::npos)
        ret.Valid = false;

    return (ret);
}
