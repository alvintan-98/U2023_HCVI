////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Denise Nguyen
// Module:      aio_sermap.cxx
// Created:     Monday June 7, 2010
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              06/07/10       Initial implementation, dnguyen_RF32_
//
////////////////////////////////////////////////////////////////////////////////

#ifdef LEGACY_ASCII

#include "aio.hxx"
#include "aio.tab.h"

#include "UTL_SerMap.h"

void UNA_MapRow::Load(UTL_MapRow* mrObj)
{

    if (mrObj)
    {
        for (int siteIndex = 1; siteIndex <= maxSiteNum; siteIndex++)
        {
            if (mapRowSites[siteIndex] != NULL)
            {
                int                   size = mapRowSites[siteIndex]->GetSize();
                int                   data[size];
                const UNA_MapRowSite* mrs = mapRowSites[siteIndex];
                for (int idx = 0; idx < size; ++idx)
                    data[idx] = mrs->GetValue(idx);
                mrObj->AddMapRowSite(siteIndex - 1, data, size);
            }
        }
    }
}

void UNA_PinMapRow::Load(UTL_PinMapRow* pmrObj)
{

    if (pmrObj != NULL)
    {
        if (mapRow != NULL)
        {
            int maxSite = mapRow->GetNumSites();
            for (int siteIndex = 1; siteIndex <= maxSite; siteIndex++)
            {
                const UNA_MapRowSite* mrs = mapRow->GetMapRowSite(siteIndex);
                if (mrs != NULL)
                {
                    int size = mrs->GetSize();
                    int data[size];
                    for (int idx = 0; idx < size; ++idx)
                        data[idx] = mrs->GetValue(idx);
                    pmrObj->AddMapRowSite(siteIndex - 1, data, size);
                }
            }
        }
    }
}

void UNA_PinGroupMap::Load(UTL_PinGroupMap* pgmObj)
{

    if (pgmObj != NULL)
    {
        for (int i = 0; i <= pinMapRow.get_last(); i++)
        {
            UNA_PinMapRow* PMR = pinMapRow[i];
            if (PMR != NULL)
            {
                const char* pName = PMR->GetPinName();
                if (pgmObj->InsertPinMapRow(i, pName, false) == true)
                {
                    UTL_PinMapRow* pmrObj = pgmObj->GetPinMapRow(i);
                    PMR->Load(pmrObj);
                }
            }
        }
    }
}

void UNA_SerMap::Load(UTL_SerMap* serMap)
{

    if (serMap == NULL)
        return;

    serMap->SetName(serMapName);
    serMap->SetTypeStr(serMapType);
    if (referenceExpr != NULL)
        serMap->SetReferenceExpr(referenceExpr->GetString());

    for (int i = 0; i <= userExpr.get_last(); i++)
    {
        UNA_UserExpression* uexpr = userExpr[i];
        if (uexpr != NULL)
        {
            const char* name = uexpr->GetName();
            const char* expr = uexpr->GetExpression()->GetString();
            serMap->InsertUserExpression(i, name, expr);
        }
    }

    if (serMapRow != NULL)
    {
        UTL_MapRow* mr = serMap->AddMapRow();
        serMapRow->Load(mr);
    }
    for (int i = 0; i <= pinGrpMap.get_last(); i++)
    {
        UNA_PinGroupMap* pgMap = pinGrpMap[i];
        if (pgMap != NULL)
        {
            EVA_Expr* pinGrp = pgMap->GetPinGroup();
            if (pinGrp != NULL)
            {
                const char* pinGrpStr = pinGrp->GetString();
                if (pinGrpStr)
                {
                    Expr* ee = new (BASE_SHMINFO) Expr(pinGrpStr);
                    if (ee)
                    {
                        ee->FixType(EXPR_PIN);
                        if (serMap->InsertPinGroupMap(i, ee, false) == true)
                        {
                            UTL_PinGroupMap* pgMapObj = serMap->GetPinGroupMap(i);
                            pgMap->Load(pgMapObj);
                        }
                    }
                }
            }
        }
    }
}


void UTL_UserExpression::Save(FILE* the_file, int indent) const
{


    if (!the_file)
        return;

    EVResource KeyWord(EV_KEYWORD);
    fprintf(the_file, "%s%s = %s;\n", Indent(indent + 1), EV_NS(MAKE_KEYWORD(EVA_NAME)), GetName());
    fprintf(the_file, "%s%s = ", Indent(indent + 1), EV_NS(MAKE_KEYWORD(EVA_EXPR)));
    const Expr* expr = GetExpression();
    if (expr)
        expr->Save(the_file, 0);
    fprintf(the_file, "%s}\n", Indent(indent));
}

void UTL_MapRowSite::Save(FILE* the_file, int indent) const
{
    int j;
    for (j = 0; j < NumOfInts() - 1; j++)
        fprintf(the_file, "%d, ", value[j]);
    fprintf(the_file, "%d;\n", value[j]);
}


void UTL_MapRow::Save(FILE* the_file, int indent) const
{


    if ((the_file == NULL))
        return;

    EVResource KeyWord(EV_KEYWORD);
    fprintf(the_file, "%s%s {\n", Indent(indent), EV_NS(MAKE_KEYWORD(UNA_SERMAP_MAPROW)));
    int size = NumMapRowSites();
    int i, j;
    for (i = 0; i < size; i++)
    {
        UTL_MapRowSite* mrs = mapRowSites[i].dref();
        if (mrs)
        {
            fprintf(the_file, "%s%s[%d] = ", Indent(indent + 1), EV_NS(MAKE_KEYWORD(UNA_SERMAP_MAPROW_SITE)), i + 1);
            mrs->Save(the_file, 0);
        }
    }
    fprintf(the_file, "%s}\n", Indent(indent));
}


void UTL_PinMapRow::Save(FILE* the_file, int indent) const
{


    if (!the_file)
        return;
    EVResource KeyWord(EV_KEYWORD);
    fprintf(the_file, "%s%s = %s;\n", Indent(indent), EV_NS(MAKE_KEYWORD(EVA_NAME)), GetPinName());
    if (!mapRow.IsNull())
        mapRow.dref()->Save(the_file, indent);
}

void UTL_PinGroupMap::Save(FILE* the_file, int indent) const
{


    if (!the_file)
        return;

    EVResource KeyWord(EV_KEYWORD);
    Expr*      ee = GetPinGroupExpr();
    if (ee)
        ee->Save(the_file, 0);

    int numPinsMapRows = NumPinMapRows();
    for (int j = 0; j < numPinsMapRows; j++)
    {
        UTL_PinMapRow* PMR = pinMapRows[j].dref();
        if (PMR)
        {
            fprintf(the_file, "%s%s[%d] { \n", Indent(indent), EV_NS(ev_GetAsciiTypeStr(EV_PIN)), j);
            PMR->Save(the_file, indent + 1);
            fprintf(the_file, "%s}\n", Indent(indent)); // end pin blk
        }
    }
}


void UTL_SerMap::Save(FILE* the_file, int indent) const
{

    if (the_file == NULL)
        return;
    int         i;
    EVResource  KeyWord(EV_KEYWORD);
    const char* name_str = GetName();
    fprintf(the_file, "%s%s {\n", Indent(indent), EV_NS(MAKE_KEYWORD(UNA_SERMAP)));
    fprintf(the_file, "%s%s = %s;\n", Indent(indent + 1), EV_NS(MAKE_KEYWORD(EVA_NAME)), EV_NS(name_str));
    fprintf(the_file, "%s%s = %s;\n", Indent(indent + 1), EV_NS(MAKE_KEYWORD(EVA_TYPE)), EV_NS(GetTypeStr()));
    const Expr* refExpr = GetReferenceExpr();
    if ((GetType() == REFERENCE) && refExpr)
    {
        fprintf(the_file, "%s%s = ", Indent(indent + 1), EV_NS(MAKE_KEYWORD(EVA_REFERENCE)));
        refExpr->Save(the_file, 0);
    }
    else
    {
        for (i = 0; i < NumOfUserExpressions(); i++)
        {
            fprintf(the_file, "%s%s[%d] {\n", Indent(indent + 1), EV_NS(MAKE_KEYWORD(UNA_USER_EXPRESSION)), i);
            UTL_UserExpression* uexpr = userExpr[i].dref();
            uexpr->Save(the_file, indent + 1);
        }
        if ((GetType() == SITES_ONLY) && (!serMapRow.IsNull()))
            serMapRow.dref()->Save(the_file, indent + 1);
        else
        {
            int numPGM = NumOfPinGroupMaps();
            for (i = 0; i < numPGM; i++)
            {
                UTL_PinGroupMap* pgm = pinGrpMap[i].dref();
                if (pgm)
                {
                    fprintf(the_file, "%s%s[%d]  {\n", Indent(indent + 1), EV_NS(MAKE_KEYWORD(UNA_SERMAP_PINGRPMAP)), i);
                    fprintf(the_file, "%s%s = ", Indent(indent + 2), EV_NS(ev_GetAsciiTypeStr(EV_PIN_GROUP)));
                    pgm->Save(the_file, indent + 2);
                    fprintf(the_file, "%s}\n", Indent(indent + 1)); // end grp blk
                }
            }
        }
    }
    fprintf(the_file, "%s}\n", Indent(indent));
}
#endif