#include "STDFv4.h"
#include "STDFv4Records.h"
#include "STDFv4Writer.h"
#include "STDFv4Reader.h"
#include "internal/STDFv4RecordData.h"
#include "internal/STDFv4FirstRecordContext.h"
#include "internal/STDFv4ParseHelper.h"
#include "internal/STDFv4RecordDeserialize.h"
#include "internal/STDFv4RecordSerialize.h"

#include <boost/typeof/typeof.hpp>
#include <boost/iostreams/device/file.hpp>
#include <boost/iostreams/stream.hpp>
#include <boost/iostreams/concepts.hpp>
#include <boost/iostreams/filter/gzip.hpp>
