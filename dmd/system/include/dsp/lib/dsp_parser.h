/*
 *  Copyright (c) Tektronix Inc, 1989, All Rights Reserved
 *  Copyright (c) 1991 Credence Systems Corp.
 */
#pragma once
#include "dsp_defs.h"
#include "scanner.h"

#define	MIN_YEAR	1980
#define MAX_YEAR	2100

typedef struct dimension_context {
    int     impDimSizes[MAX_DIMENSIONS];  /* sizes of implicit dimensions */
    int     expDimSizes[MAX_DIMENSIONS];  /* sizes of explicit dimensions */
} DimContext, *DimContext_ptr;

typedef struct parse_state {
    Encoded                 impDimensions[MAX_DIMENSIONS]; /* implicit dim */
    ExplicitDimensionTable  expDimTable; /* explicit dimensions */
    int                     numImpDim;   /* number of implicit dimensions */
    int                     numExpDim;   /* number of explicit dimensions */
    int                     numImpGiven; /* sizes specified */
    int                     numExpGiven; /* sizes specified */
    DimContext_ptr          context;
    int                     dimSize;     /* for explicit dimensions if by DIM */
    ScanState               scanState;
    Token                   curToken;
    LabelTable              hashTable;
    int                     numHashTableEntries;
    Trace_ptr               traces;
    Enumerated_Set          format;      /* for hexadecimal bit numbers and */
                                         /* definite length arbitrary block */
                                         /* response data */
} ParseState, *ParseState_ptr;
