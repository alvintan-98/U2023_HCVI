#ifndef UOD_TS_PATTERN_H_
#define UOD_TS_PATTERN_H

#include <dev/PinSupport.h>
#include "UTL_BaseTranslator.h"

// ***************************************************************************** 
// TS_Pattern.h - Tester Specific base class for other tester pattern classes
// to inherit from.
// ***************************************************************************** 


typedef std::vector<std::vector<int> > IdLookup;


class TSPattern {
    public:
        virtual ~TSPattern();

	int GetNumDomains() const;
        int GetNumTranslations(int domain_index) const;

        void AddTranslationId(int domain_index, int translaton_id);
	int GetTranslationId(int domain_index, int index) const;
	int GetTranslationIndex(int domain_index, int translation_id) const;
        IdLookup GetTranslationIds() const { return _translation_ids; }
	bool IsTranslationRequired(int domain_index, int trans_index) const;
	void SetTranslationRequiredFlag(int domain_index, int trans_index, bool flag_value);

	bool IsTranslationRequired(int domain_index) const;
	void SetTranslationRequiredFlag(int domain_index, bool flag_value);

	void StoreTranslator(int domain_index, int trans_index, UTLBaseTranslator* translator);
	UTLBaseTranslator* GetTranslatorByIndex(int domain_index, int index);
        void DestroyTranslators();
	int GetSendPipeline() { return  _SendPipeline; }
	int GetMatchPipeline() { return _MatchPipeline; }

	bool CheckPatternPinCompilation(const int digital_type_id, const utl_HWAttr& digital_type_attr) const;

    protected:
        TSPattern(int pId, int send_pipeline, int match_pipeline) : _pId(pId), _SendPipeline(send_pipeline), _MatchPipeline(match_pipeline) {}
        virtual int SetupPatternTranslation() = 0; 
	virtual int InitTranslation(int domain_index, int trans_index) = 0;
        virtual int CreateTranslator(int domain_index, int trans_index) = 0;
	virtual int TranslateDomain(int domain_index) = 0;
        virtual int Translate() = 0;
        virtual int TranslationComplete(int domain_index, int trans_index, boolean trans_error) = 0;
	virtual void DebugDump(FILE* file, int indent) const = 0;
	virtual bool VerifyPattern(int hwType) const = 0;

    private:
        // disallow default constructor and copy constructor

        TSPattern();
        TSPattern(const TSPattern&);
        TSPattern& operator=(const TSPattern&);

        std::vector<std::vector<UTLBaseTranslator*> > _translators;
        IdLookup                                     _translation_ids;
	std::vector<bool>                            _domain_translation_req;
	std::vector<std::vector<bool> >              _translation_req;
        int                                          _pId;       // unique ID for object
	int                                          _SendPipeline;
	int                                          _MatchPipeline;

};

#endif // UOD_TS_PATTERN_H







