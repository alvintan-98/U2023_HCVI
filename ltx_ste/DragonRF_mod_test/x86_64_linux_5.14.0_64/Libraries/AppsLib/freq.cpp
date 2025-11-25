
double * readSRCFrequencies(int numCWFreqs, double startFreq, double stepFreq, double firstStepFreq,double  * cwFreq)
{
	static double tempFreq;
	int	i;

	for (i = 0; i < numCWFreqs; ++i)    // Build cwFreq list
	{		
		if (i == 0)
		{
			tempFreq = startFreq;   
			cwFreq[i] = tempFreq;
		}	
		//else if (i ==1) 
		//{
		//tempFreq= tempFreq + firstStepFreq;
		// cwFreq[i] = tempFreq;
		// }
		else
			tempFreq= tempFreq + stepFreq;

		cwFreq[i] = tempFreq;         
	} 
    return  cwFreq;
}

