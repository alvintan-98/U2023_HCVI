#include "VectorBlock.h"
#include "ScanPatternList.h"
#include "FXConst.h"
#include "vector"
#include "Pgid.hxx"
#include "map"
#include "Segments.hxx"
#include "string"

#include <sstream>

static const VectorBlock *g_cpmBlock = (const VectorBlock *) 0;
static const VectorBlock *g_dpmBlock = (const VectorBlock *) 0;
static const VectorBlock *g_firstBlock = (const VectorBlock *) 0;
