#include "VarSerializeSupport.h"

namespace boost_unison {
namespace serialization {

template void serialize<boost::archive::binary_oarchive>(boost::archive::binary_oarchive & ar, UTL::BasicVar &var, const unsigned int version);
template void serialize<boost::archive::binary_iarchive>(boost::archive::binary_iarchive & ar, UTL::BasicVar &var, const unsigned int version);

template void serialize<boost::archive::text_oarchive>(boost::archive::text_oarchive & ar, UTL::BasicVar &var, const unsigned int version);
template void serialize<boost::archive::text_iarchive>(boost::archive::text_iarchive & ar, UTL::BasicVar &var, const unsigned int version);

}
}
