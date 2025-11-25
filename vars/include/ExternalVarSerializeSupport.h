#pragma once

#include "user/BasicVars.h"

#include <boost/archive/binary_oarchive.hpp>
#include <boost/archive/binary_iarchive.hpp>
#include <boost/archive/text_oarchive.hpp>
#include <boost/archive/text_iarchive.hpp>

namespace boost_unison {
namespace serialization {

template<class Archive> void serialize(Archive & ar, UTL::BasicVar &var, const unsigned int version);

extern template void serialize<boost::archive::binary_oarchive>(boost::archive::binary_oarchive & ar, UTL::BasicVar &var, const unsigned int version);
extern template void serialize<boost::archive::binary_iarchive>(boost::archive::binary_iarchive & ar, UTL::BasicVar &var, const unsigned int version);


extern template void serialize<boost::archive::text_oarchive>(boost::archive::text_oarchive & ar, UTL::BasicVar &var, const unsigned int version);
extern template void serialize<boost::archive::text_iarchive>(boost::archive::text_iarchive & ar, UTL::BasicVar &var, const unsigned int version);

}
}

