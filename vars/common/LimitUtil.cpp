////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <sstream>
#include "EnumSupport.h"
#include "UTL_LimitTable.h"
#include "Unison.h"
#include "BasicVarInterface.h"
#include "BaseObjSupport.h"

using namespace std;

namespace LimitUtil
{
  inline int getNumGB(const FloatArray *gb) { return (gb ? gb->LargestDefined() + 1 : 0); }

  //--------------------------------------------------------------------------
  inline void convBool(std::ostringstream &strm, bool val)
  {
    strm << (val ? "TRUE" : "FALSE");
  }

  //--------------------------------------------------------------------------
  inline void convTMResult(std::ostringstream &strm, int val)
  {
    strm << "TM_RESULT:" << LTXC::SVEnumMap::GetValueName("TM_RESULT", val);
  }

  //--------------------------------------------------------------------------
  inline void convToExprStr(std::ostringstream &strm, const BoolM &var)
  {
    strm << "Site(";
    // use loaded sites and set false for inactive sites
    for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ) {
      convBool(strm, utl_Sites::ValidActiveSite(*siteItr) ? (bool)var[*siteItr] : false);
      if (!(++siteItr).End()) strm << ",";
    }
    strm << ")";
  }

  //--------------------------------------------------------------------------
  inline void convToExprStr(std::ostringstream &strm, const TMResultM &var)
  {
    strm << "Site(";
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ) {
      convTMResult(strm, var[*siteItr]);
      if (!(++siteItr).End()) strm << ",";
    }
    strm << ")";
  }

  //--------------------------------------------------------------------------
  inline void convToExprStr(std::ostringstream &strm, const IntM &var)
  {
    strm << "Site(";
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ) {
      strm << (int)var[*siteItr];
      if (!(++siteItr).End()) strm << ",";
    }
    strm << ")";
  }

  //--------------------------------------------------------------------------
  inline void convToExprStr(std::ostringstream &strm, const UnsignedM &var)
  {
    strm << "Site(";
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ) {
      strm << (unsigned)var[*siteItr];
      if (!(++siteItr).End()) strm << ",";
    }
    strm << ")";
  }

  //--------------------------------------------------------------------------
  inline void convToExprStr(std::ostringstream &strm, const FloatM &var)
  {
    strm << "Site(";
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ) {
      strm << (double)var[*siteItr];
      if (!(++siteItr).End()) strm << ",";
    }
    strm << ")";
  }

  //--------------------------------------------------------------------------
  void convToExprStr(std::ostringstream &strm, const IntM1D &var)
  {
    strm << "Site(";
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ) {
      strm << "Array(";
      IntS1D ivar = var[*siteItr];
      for (RIntS1DIter itr = ivar.Begin(); !itr.End(); ) {
        strm << (int)*itr;
        if (!(++itr).End()) strm << ",";
      }
      strm << ")";
      if (!(++siteItr).End()) strm << ",";
    }
    strm << ")";
  }

  //--------------------------------------------------------------------------
  void convToExprStr(std::ostringstream &strm, const UnsignedM1D &var)
  {
    strm << "Site(";
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ) {
      strm << "Array(";
      UnsignedS1D uvar = var[*siteItr];
      for (RUnsignedS1DIter itr = uvar.Begin(); !itr.End(); ) {
        strm << (unsigned)*itr;
        if (!(++itr).End()) strm << ",";
      }
      strm << ")";
      if (!(++siteItr).End()) strm << ",";
    }
    strm << ")";
  }

  //--------------------------------------------------------------------------
  void convToExprStr(std::ostringstream &strm, const FloatM1D &var)
  {
    strm << "Site(";
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ) {
      strm << "Array(";
      FloatS1D fvar = var[*siteItr];
      for (RFloatS1DIter itr = fvar.Begin(); !itr.End(); ) {
        strm << (double)*itr;
        if (!(++itr).End()) strm << ",";
      }
      strm << ")";
      if (!(++siteItr).End()) strm << ",";
    }
    strm << ")";
  }

  //--------------------------------------------------------------------------
  void applyGB(FloatM1D &fvar, const FloatArray *gb, bool subtractGB)
  {
    if (getNumGB(gb) == 1) {
      fvar += gb->GetData(0);
      return;
    }

    // if # of gb is less than fvar size, only apply upto # of gb
    int num = min(fvar.GetSize(), getNumGB(gb));
    for (int idx = 0; idx < num; ++idx) {
      FloatM val = fvar[idx];
      if (subtractGB) val -= gb->GetData(idx);
      else            val += gb->GetData(idx);
      fvar.SetValue(idx, val);
    }
  }

  //--------------------------------------------------------------------------
  void applyGB(IntM1D &ivar, const FloatArray *gb, bool subtractGB)
  {
    if (getNumGB(gb) == 1) {
      ivar += static_cast<int>(gb->GetData(0));
      return;
    }

    // if # of gb is less than fvar size, only apply upto # of gb
    int num = min(ivar.GetSize(), getNumGB(gb));
    for (int idx = 0; idx < num; ++idx) {
      IntM val = ivar[idx];
      if (subtractGB) val -= static_cast<int>(gb->GetData(idx));
      else            val += static_cast<int>(gb->GetData(idx));
      ivar.SetValue(idx, val);
    }
  }

  //--------------------------------------------------------------------------
  void applyGB(UnsignedM1D &uvar, const FloatArray *gb, bool subtractGB)
  {
    if (getNumGB(gb) == 1) {
      uvar += static_cast<int>(gb->GetData(0));
      return;
    }

    // if # of gb is less than fvar size, only apply upto # of gb
    int num = min(uvar.GetSize(), getNumGB(gb));
    for (int idx = 0; idx < num; ++idx) {
      UnsignedM val = uvar[idx];
      if (subtractGB) val -= static_cast<int>(gb->GetData(idx));
      else            val += static_cast<int>(gb->GetData(idx));
      uvar.SetValue(idx, val);
    }
  }

  //--------------------------------------------------------------------------
  bool getUnitScale(const char *units, double &scale)
  {
    if (!units || units[0] == '\0' || units[0] == '=')
      return false;

    // user defined units
    UTL_UserDefinedUnit *userUnit = EV_CURTP->GetUserDefinedUnit(units);
    if (userUnit) {
      scale = userUnit->getScale();
      return (scale != 1.0);
    }

    // system defined unit
    if (isSystemDefinedUnit(units, &scale))
        return (scale != 1.0);

    return false;
  }


  //--------------------------------------------------------------------------
  bool validType(const BasicVar &var, const char *paramName = 0)
  {
    if (var == UTL_VOID)
      return false;

    // verify type
    bool valid = false;
    SV_CONFIG cfg = var.GetConfig();
    switch (var.GetType()) {
      case SV_INT: case SV_UINT: case SV_FLOAT:
        if (cfg == SV_SCALAR_M || cfg == SV_ARRAY_M1D)
          valid = true;
        break;

      case SV_BOOL:
        if (cfg == SV_SCALAR_M)
          valid = true;
        break;

      case SV_ENUM:
        if (cfg == SV_SCALAR_M && var.GetEnumM().GetEnumName() == "TM_RESULT")
          valid = true;
        break;

      default:
        break;
    }

    // invalid type
    if (!valid && paramName) {
      char buf[128];
      sprintf(buf, "Invalid parameter %s", paramName);
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, 0, __FILE__, __LINE__);
    }

    return valid;
  }

  //--------------------------------------------------------------------------
  void scaleValue(BasicVar &var, const StringS &units)
  {
    double scale;
    if (units == UTL_VOID || var == UTL_VOID || !getUnitScale(units, scale))
      return;

    // scale the value and convert the type to Float
    SV_CONFIG cfg = var.GetConfig();
    if (cfg == SV_SCALAR_M) {
      FloatM val;
      switch (var.GetType()) {
        case SV_INT:   val = var.GetIntM();      break;
        case SV_UINT:  val = var.GetUnsignedM(); break;
        case SV_FLOAT: val = var.GetFloatM();    break;
        default: return;
      }
      var = val * scale;
    }
    else if (cfg == SV_ARRAY_M1D) {
      FloatM1D val;
      switch (var.GetType()) {
        case SV_INT:   val = var.GetIntM1D();      break;
        case SV_UINT:  val = var.GetUnsignedM1D(); break;
        case SV_FLOAT: val = var.GetFloatM1D();    break;
        default: return;
      }
      var = val * scale;
    }
  }

  //--------------------------------------------------------------------------
  BasicVar convExprToBasicVar(Expr                 *expr,
                              const char           *msg,
                              const char           *units,
                              const UTL_LimitTable *limitTable,
                              const FloatArray     *gb,
                              bool                  subtractGB)
  {
    if (!expr || expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
      return UTL_VOID;

    ev_SiteInfo &activeSites = EV_CURTP->GetActiveSites();
    bool applyGuardBand = (limitTable && limitTable->GuardBandApplied() && gb);

    switch (expr->GetFundementalType()) {
      case EXPR_ARRAY: {
        const ev_ArrayId &arrId = expr->GetArrayId();
        if (arrId.IsValid()) {
          switch (arrId.GetDataType().GetType()) {
            case EXPR_REAL:
            case EXPR_ANY_REAL: {
              FloatM1D fvar;
              if (ExprToBasicVar(*expr, fvar, activeSites, 0)) {
                if (applyGuardBand)
                  applyGB(fvar, gb, subtractGB);

                // apply unit scale if necessary
                double scale;
                if (getUnitScale(units, scale))
                  fvar *= scale;
              }
              return fvar;
            }

            case EXPR_INTEGER: {
              IntM1D ivar;
              if (ExprToBasicVar(*expr, ivar, activeSites, 0) && applyGuardBand)
                applyGB(ivar, gb, subtractGB);
              return ivar;
            }

            case EXPR_UNSIGNED: {
              UnsignedM1D uvar;
              if (ExprToBasicVar(*expr, uvar, activeSites, 0) && applyGuardBand)
                applyGB(uvar, gb, subtractGB);
              return uvar;
            }
            default: break;
          }
        }
        break;
      }

      case EXPR_REAL:
      case EXPR_ANY_REAL: {
        FloatM fvar;
        if (ExprToBasicVar(*expr, fvar, activeSites, 0)) {
          if (applyGuardBand) {
            if (subtractGB) fvar -= gb->GetData(0);
            else            fvar += gb->GetData(0);
          }

          // apply unit scale if necessary
          double scale;
          if (getUnitScale(units, scale))
            fvar *= scale;
        }
        return fvar;
      }

      case EXPR_INTEGER: {
        IntM ivar;
        if (ExprToBasicVar(*expr, ivar, activeSites, 0) && applyGuardBand) {
          if (subtractGB) ivar -= static_cast<int>(gb->GetData(0));
          else            ivar += static_cast<int>(gb->GetData(0));
        }
        return ivar;
      }

      case EXPR_UNSIGNED: {
        UnsignedM uvar;
        if (ExprToBasicVar(*expr, uvar, activeSites, 0) && applyGuardBand) {
          if (subtractGB) uvar -= static_cast<int>(gb->GetData(0));
          else            uvar += static_cast<int>(gb->GetData(0));
        }
        return uvar;
      }

      case EXPR_BOOLEAN: {
        BoolM bvar;
        ExprToBasicVar(*expr, bvar, activeSites, 0);
        return bvar;
      }

      case EXPR_ENUM:
        if (expr->GetExprType() == ExprType("TM_RESULT:")) {
          TMResultM tvar;
          ExprToBasicVar(*expr, tvar, activeSites, &typeid(TM_RESULT));
          return tvar;
        }
        break;

      default:
        break;
    }

    char buf[128];
    sprintf(buf, "Invalid %s expression type: %s", msg, expr->GetValue(NATURAL_FORMAT));
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, 0, __FILE__, __LINE__);

    return UTL_VOID;
  }

  //--------------------------------------------------------------------------
  std::string convBasicVarToExprStr(const BasicVar       &var,
                                    const char           *paramName,
                                    const UTL_LimitStruct &limit)
  {
    // check type
    if (!validType(var, paramName))
      return "";

    std::ostringstream strm;

    // single value
    if (var.GetConfig() == SV_SCALAR_M && var.GetDataConfig() == SV_SCALAR_S) {
      switch (var.GetType()) {
        case SV_INT  : strm << var.GetIntM().GetScalarValue();              break;
        case SV_UINT : strm << var.GetUnsignedM().GetScalarValue();         break;
        case SV_FLOAT: strm << var.GetFloatM().GetScalarValue();            break;
        case SV_BOOL : convBool(strm, var.GetBoolM().GetScalarValue());     break;
        case SV_ENUM : convTMResult(strm, var.GetEnumM().GetScalarValue()); break;
        default: break;
      }
      return strm.str();
    }

    // convert multi-site value only if ActiveSites is same as LoadedSites for now
    // it's not clear what values to set to Expr for inactive sites
    if (ActiveSites != LoadedSites) {
      UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Not allowed to set limit values when "
                      "ActiveSites is different from LoadedSites", 0, __FILE__, __LINE__);
      return "";
    }

    if (var.GetConfig() == SV_SCALAR_M) {
      switch (var.GetType()) {
        case SV_INT  : convToExprStr(strm, var.GetIntM());      break;
        case SV_UINT : convToExprStr(strm, var.GetUnsignedM()); break;
        case SV_FLOAT: convToExprStr(strm, var.GetFloatM());    break;
        case SV_BOOL : convToExprStr(strm, var.GetBoolM());     break;
        case SV_ENUM : convToExprStr(strm, (TMResultM &)var);   break;
        default: break;
      }
    }
    else { // SV_ARRAY_M1D
      switch (var.GetType()) {
        case SV_INT  : convToExprStr(strm, var.GetIntM1D());      break;
        case SV_UINT : convToExprStr(strm, var.GetUnsignedM1D()); break;
        case SV_FLOAT: convToExprStr(strm, var.GetFloatM1D());    break;
        default: break;
      }
    }

    return strm.str();
  }

  //--------------------------------------------------------------------------
  std::string convBoolMToExprStr(const BoolM &var)
  {
    std::ostringstream strm;

    if (var.GetDataConfig() == SV_SCALAR_S)
      convBool(strm, var.GetScalarValue());
    else
      convToExprStr(strm, var);

    return strm.str();
  }
}
