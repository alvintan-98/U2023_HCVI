#pragma once

#include <STDFv4Writer.h>

#include <boost/ptr_container/ptr_map.hpp>
#include <boost/optional.hpp>

namespace LTXC
{
    namespace STDFv4
    {
        template<class RT> struct FirstRecordContext_impl { };

        // First Record context for first record in PTR, MPR, and FTR situations
        // These are basic maps to pointers of records, using boost::ptr_map to store a shared_ptr so
        // no record is deleted while it's being used.
        // The key to the map is based on the spec: the TEST_NUM of the record.
        
        // As no record may be in yet, this can return an empty boost::optional<> type while
        // storing the supplied record into the map


        template<>
        struct FirstRecordContext_impl<PTR_struct>
        {
            typedef boost::ptr_map<_u4,PTR_struct> map_type;

            FirstRecordContext_impl() : _first_rec()
            {
            }

            boost::optional<PTR_struct*> first(_u4 num)
            {
                map_type::iterator lb = _first_rec.lower_bound(num);

                if(lb != _first_rec.end() && !(_first_rec.key_comp()(num, lb->first)))
                    return boost::optional<PTR_struct*>(lb->second);
                
                return boost::optional<PTR_struct*>();
            }

            boost::optional<PTR_struct*> first(const PTR_struct & ot)
            {
                _u4 num = ot.TEST_NUM;
                map_type::iterator lb = _first_rec.lower_bound(num);

                if(lb != _first_rec.end() && !(_first_rec.key_comp()(num, lb->first)))
                    return boost::optional<PTR_struct*>(lb->second);
                else
                    _first_rec.insert(num, new PTR_struct(ot));

                return boost::optional<PTR_struct*>();
            }

            map_type _first_rec;
        };

        template<>
        struct FirstRecordContext_impl<FTR_struct>
        {
            typedef boost::ptr_map<_u4,FTR_struct> map_type;

            FirstRecordContext_impl() : _first_rec()
            {
            }

            boost::optional<FTR_struct*> first(_u4 num)
            {
                map_type::iterator lb = _first_rec.lower_bound(num);

                if(lb != _first_rec.end() && !(_first_rec.key_comp()(num, lb->first)))
                    return boost::optional<FTR_struct*>(lb->second);
                
                return boost::optional<FTR_struct*>();
            }

            boost::optional<FTR_struct*> first(const FTR_struct & ot)
            {
                _u4 num = ot.TEST_NUM;
                map_type::iterator lb = _first_rec.lower_bound(num);

                if(lb != _first_rec.end() && !(_first_rec.key_comp()(num, lb->first)))
                    return boost::optional<FTR_struct*>(lb->second);
                else
                    _first_rec.insert(num, new FTR_struct(ot));

                return boost::optional<FTR_struct*>();
            }

            void setUseFRO() { _use_FRO = true; }
            bool useFRO() const { return _use_FRO; }

            map_type _first_rec;
            bool _use_FRO;
        };

        template<>
        struct FirstRecordContext_impl<MPR_struct>
        {
            typedef boost::ptr_map<_u4,MPR_struct> map_type;

            FirstRecordContext_impl() : _first_rec()
            {
            }

            boost::optional<MPR_struct*> first(_u4 num)
            {
                map_type::iterator lb = _first_rec.lower_bound(num);

                if(lb != _first_rec.end() && !(_first_rec.key_comp()(num, lb->first)))
                    return boost::optional<MPR_struct*>(lb->second);
                
                return boost::optional<MPR_struct*>();
            }

            boost::optional<MPR_struct*> first(const MPR_struct & ot)
            {
                _u4 num = ot.TEST_NUM;
                map_type::iterator lb = _first_rec.lower_bound(num);

                if(lb != _first_rec.end() && !(_first_rec.key_comp()(num, lb->first)))
                    return boost::optional<MPR_struct*>(lb->second);
                else
                    _first_rec.insert(num, new MPR_struct(ot));

                return boost::optional<MPR_struct*>();

            }

            map_type _first_rec;
        };

        // combine all implementations, provide generic way to get
        // the correct implementation for the record type
        // External interface class.
        struct FirstRecordContext :
            public FirstRecordContext_impl<PCR_struct>,
            public FirstRecordContext_impl<ATR_struct>,
            public FirstRecordContext_impl<PGR_struct>,
            public FirstRecordContext_impl<PRR_struct>,
            public FirstRecordContext_impl<PMR_struct>,
            public FirstRecordContext_impl<PIR_struct>,
            public FirstRecordContext_impl<TSR_struct>,
            public FirstRecordContext_impl<WIR_struct>,
            public FirstRecordContext_impl<EPS_struct>,
            public FirstRecordContext_impl<MIR_struct>,
            public FirstRecordContext_impl<SDR_struct>,
            public FirstRecordContext_impl<DTR_struct>,
            public FirstRecordContext_impl<MRR_struct>,
            public FirstRecordContext_impl<SBR_struct>,
            public FirstRecordContext_impl<MPR_struct>,
            public FirstRecordContext_impl<HBR_struct>,
            public FirstRecordContext_impl<PTR_struct>,
            public FirstRecordContext_impl<PLR_struct>,
            public FirstRecordContext_impl<RDR_struct>,
            public FirstRecordContext_impl<WRR_struct>,
            public FirstRecordContext_impl<FAR_struct>,
            public FirstRecordContext_impl<FTR_struct>,
            public FirstRecordContext_impl<WCR_struct>,
            public FirstRecordContext_impl<GDR_struct>,
            public FirstRecordContext_impl<BPS_struct>,
            public FirstRecordContext_impl<VUR_struct>,
            public FirstRecordContext_impl<PSR_struct>,
            public FirstRecordContext_impl<STR_struct>
        {
            template<class RT>
            FirstRecordContext_impl<RT> & get()
            {
                return static_cast<FirstRecordContext_impl<RT>&>(*this);
            }

            template<class RT>
            const FirstRecordContext_impl<RT> & get() const
            {
                return static_cast<FirstRecordContext_impl<RT>&>(*this);
            }

        };
    };
}
