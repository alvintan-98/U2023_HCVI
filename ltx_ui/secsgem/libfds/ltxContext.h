class ltxContext
{
public:
	void 
	FSMError
	(
		const char * a, 
		const char * b
	);

	void 
	handleResume
	(
		void
	);

	void 
	handleRestart
	(
		void
	);


	void 
	reportTSEMChange
	(
		int					iOld,
		int					iNew,
		int					iEvent
	);

	class CClientIf
	{
	public:
		virtual ~CClientIf() {}

		virtual void 
		handleResume
		(
			void
		) = 0;

		virtual void 
		handleRestart
		(
			void
		) = 0;

		virtual void 
		reportTSEMChange
		(
			int					iOld,
			int					iNew,
			int					iEvent
		) = 0;
	};

	void
	setClient
	(
		CClientIf *			pClient
	);

private:
	CClientIf *			m_pClient;
};
