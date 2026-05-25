// 5BodyIntegrator.cpp : Defines the entry point for the DLL application.
//

#include "stdafx.h"
#include "5BodyIntegrator.h"

BOOL APIENTRY DllMain( HANDLE hModule, 
                       DWORD  ul_reason_for_call, 
                       LPVOID lpReserved
					 )
{
    switch (ul_reason_for_call)
	{
		case DLL_PROCESS_ATTACH:
		case DLL_THREAD_ATTACH:
		case DLL_THREAD_DETACH:
		case DLL_PROCESS_DETACH:
			break;
    }
    return TRUE;
}




// This is an example of an exported function.
__declspec(dllexport) int fnMy5BodyIntegrator(double *X, double *V, double T, double *M)
{
	double XL = 0.001, LL=-1;
	int NV=10, NCLASS=-2, NOR=15;

	RA15(X,V,&T,&XL,&LL,&NV, &NCLASS, &NOR, M);

	return 0;
}


