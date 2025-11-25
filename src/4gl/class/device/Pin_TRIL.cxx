//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney
// Module: Pin_TRIL.cxx
// Created: Mar 06, 1995
// Description:
// History:
//     12-16-02  vas  Pin expansion above 1024 pins (SPR LTXun23525)
//

#include <Device.hxx>

void EVO_Pin::
DebugDump__vtl(FILE *file, unsigned int indent, const char *) const
{
    fprintf(file, "%sDebugDump of EVO_Pin %s\n", EV_NS(Indent(indent)), EV_NS(GetFullName()));
    BaseSymbol::DebugDump__vtl(file, indent + 2);
    // dump pin expressions
    fprintf(file, "%sPin expressions:", EV_NS(Indent(indent)));
    Expr *cell = Pin.dref();
    if (cell)
        fprintf(file, "%sPin=%s/n", EV_NS(Indent(indent + 1)), cell->GetString());
    fprintf(file, "%sEnd of DebugDump of EVO_Pin %s\n",
            EV_NS(Indent(indent)), EV_NS(GetFullName()));
}

