// FourBody.cpp : Defines the entry point for the console application.
//


#include <math.h>
#include <stdio.h>
#include <malloc.h>
#include <fstream.h>
#include <afxwin.h>


__declspec(dllimport) int fnMy5BodyIntegratorrest2(double *X, double *V, double T, double *M);

float boundary1, boundary2,E0;
float h23boundary, h14boundary;
double time12, time13, time14, time23;

double CalcEnergy(double *X,double *V, double *M);
int Integration(double x0, double y0, double C0, double E0, int *res, double *x, double *v, double *m,int *hietohie, int length);
int CheckStability(double* X, double* V);
int IdentifyHie(int *PreHie, double *x);
int HierChangeCounter(int *hietohie, int *PresentHie);
int oldmain(char *boundaryfname, char *initialfname, char *outputfname, int numofinit, int length, int first);
int findstart(int *ffile,int *first, char *ofname, int num, int numofinit);

int main()
{
	char *bfname, *ifname, *ofname;
	FILE *fp;
	int numofiles,i;
	int numofinit, length;
	int first,ffile,a1,a2,a3;

	ffile = 0;
	first = 0;

	fp = fopen("filenames.txt","rt");
	
	if(fp == NULL)
	{
		printf("No \"filenames.txt\" was found!\n");
		AfxMessageBox("No \"filenames.txt\" was found!.");
		return -1;
	}

	a1=fscanf(fp,"%i",&numofiles);
	a2=fscanf(fp,"%i",&numofinit);
	a3=fscanf(fp,"%i",&length);

	if(numofiles < 0 || numofinit < 0 || length < 0 || a1 == 0 || a1 == EOF || a2 == 0 || a2 == EOF || a3 == 0 || a3 == EOF )
	{
		printf("usage of \"filenames.txt\": numofeverything numofinitconds numofiterations filenames\n");
		AfxMessageBox("usage of \"filenames.txt\": numofeverything numofinitconds numofiterations filenames");
		return -1;
	}

	bfname = (char*)malloc(numofiles*100);
	ifname = (char*)malloc(numofiles*100);
	ofname = (char*)malloc(numofiles*100);

	for(i = 0; i < numofiles;i++)
	{
		fscanf(fp,"%s",bfname+100*i);
		fscanf(fp,"%s",ifname+100*i);
		fscanf(fp,"%s",ofname+100*i);

	}

	findstart(&ffile,&first,ofname,numofiles,numofinit);

	for(i=ffile*100;i<100*numofiles;i=i+100)
	{
		oldmain(bfname+i, ifname+i, ofname+i, numofinit, length, first);
		first = 0;
	}



	return 1;


}


int oldmain(char *boundaryfname, char *initialfname, char *outputfname, int numofinit, int length, int first)
{
	int	 stabresult=1; // it is 0 for stable 1 for unstable (symmetry breaks very
	FILE *fi;
	FILE  *init;//, *bous;
	int check;
	double X[12], V[12], M[9];
	int hietohie[15]; // it stores the hierarchy changings: 1213, 1214,1223,1312,1314,1323,1412,1413,1423,2312,2313,2314
					//											0, 1,   2,..........
	float C0;
	double x0,y0,down,top,U,A, B, c;
	float a1,a2,a3,a4,a5,a6,a7,a8;
	int i;
	char str[1000];

	down = 0.01;
	top = 0.01;
	E0 = -0.07;
	C0 = 0.02;

	init = fopen(boundaryfname,"rt");

	if(init == NULL)
	{
		printf("The file,%s was not found!\n", boundaryfname);
		sprintf(str,"The file, %s was not found!",boundaryfname);
		AfxMessageBox(str);
		return -1;
	}
	
	fscanf(init,"%f",&boundary1);// = 0.28/(-E0);//boundary1 is b1
	fscanf(init,"%f",&boundary2); //= 0.08/(-E0);//boundary2 is b2
	fscanf(init,"%f",&h23boundary); //= 0.28/(-E0);//h23boundary is b3 
	fscanf(init,"%f",&h14boundary );//= 0.08/(-E0); //h14boundary is b4

	fclose(init);

	boundary1   = boundary1/(-E0);
	boundary2   = boundary2/(-E0);
	h23boundary = h23boundary/(-E0);
	h14boundary = h14boundary/(-E0);

	if(first > 0)
	{
		fi = fopen(outputfname ,"at");
		fprintf(fi,"\n");
	}
	else
		fi = fopen(outputfname ,"wt");
	
	a1=1;

	if(fi == NULL)
	{
		printf("The file,%s could not be created!\n", outputfname);
		sprintf(str,"The file, %s could not be created!",outputfname);
		AfxMessageBox(str);
		return -1;
	}
	init = fopen(initialfname,"rt");

	if(init == NULL)
	{
		printf("The file,%s was not found!\n", initialfname);
		sprintf(str,"The file, %s was not found!",initialfname);
		AfxMessageBox(str);
		return -1;
	}

	for(i = 0 ; i < numofinit; i++)
	{
			

			fscanf(init,"%f %f %f %f %f %f %f %f",&a1,&a2,&a3,&a4,&a5,&a6,&a7,&a8);

			if(i < first)
				continue;

			if(a1 <=0 ) //|| i != 3)
				continue;

			C0 = a8;
			//C0 = 0;

			M[0] = a5;
			M[1] = a6;
			M[2] = a6;
			M[3] = a5;
			M[4] = a7;

			X[1] = 0;
			X[3] = 0;
			X[5] = 0;
			X[7] = 0;

			X[8] = 0;
			X[9] = 0;

			X[0] = a1;
			X[2] = a4;
			X[4] = -X[2];
			X[6] = -X[0];

			V[0] = 0;
			V[2] = 0;
			V[4] = 0;
			V[6] = 0;

			V[8] = 0;
			V[9] = 0;
			V[10] = 0;
			
			//E0 = CalcEnergy(X,V,M);

			if(E0 != 0)
				c = sqrt(C0/-E0);
			else
				c=0.15;

			A = X[0];
			B = X[2];


		U = M[0]*M[1]/sqrt((X[0] - X[2])*(X[0] - X[2]) + (X[1] - X[3])*(X[1] - X[3])) +
			M[0]*M[2]/sqrt((X[0] - X[4])*(X[0] - X[4]) + (X[1] - X[5])*(X[1] - X[5])) +
			M[0]*M[3]/sqrt((X[0] - X[6])*(X[0] - X[6]) + (X[1] - X[7])*(X[1] - X[7])) +
			M[0]*M[4]/sqrt((X[0] - X[8])*(X[0] - X[8]) + (X[1] - X[9])*(X[1] - X[9])) +
			M[1]*M[2]/sqrt((X[2] - X[4])*(X[2] - X[4]) + (X[3] - X[5])*(X[3] - X[5])) +
			M[1]*M[3]/sqrt((X[2] - X[6])*(X[2] - X[6]) + (X[3] - X[7])*(X[3] - X[7])) +
			M[1]*M[4]/sqrt((X[2] - X[8])*(X[2] - X[8]) + (X[3] - X[9])*(X[3] - X[9])) +
			M[2]*M[3]/sqrt((X[4] - X[6])*(X[4] - X[6]) + (X[5] - X[7])*(X[5] - X[7])) +
			M[2]*M[4]/sqrt((X[4] - X[8])*(X[4] - X[8]) + (X[5] - X[9])*(X[5] - X[9])) +
			M[3]*M[4]/sqrt((X[6] - X[8])*(X[6] - X[8]) + (X[7] - X[9])*(X[7] - X[9])) ;

			

			if( -c*c +4*(A*A*M[0]+B*B*M[1])*(E0+U) < 0)
			{
				fprintf(fi,"%f %f -9999 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0\n",a1,a4);
				continue;
			}

			V[1] = (A*c*M[0] - B*sqrt(M[0]*M[1]*(-c*c +4*(A*A*M[0]+B*B*M[1])*(E0+U))))/(2*M[0]*M[0]*A*A+2*M[1]*M[0]*B*B);
			V[3] = (B*c*M[1] + A*sqrt(M[0]*M[1]*(-c*c +4*(A*A*M[0]+B*B*M[1])*(E0+U))))/(2*M[0]*M[1]*A*A+2*M[1]*M[1]*B*B);
		    

			V[5] = -V[3];
			V[7] = -V[1];

			x0 = a1;
			y0 = a4;

			time12 = 0;
			time13 = 0;
			time14 = 0;
			time23 = 0;

			check = Integration(x0,y0, C0, E0, &stabresult, X, V, M, hietohie, length);
			
			if(check == -1)
			{
				fprintf(fi,"%f %f %i %i %i %i %i %i %i %i %i %i %i %i %i %f %f %f %f  %f %f %f %f\n",x0,y0,-999,
					hietohie[0],hietohie[1],hietohie[2],hietohie[3],hietohie[4],
					hietohie[5],hietohie[6],hietohie[7],hietohie[8],hietohie[9],
					hietohie[10],hietohie[11],time12,time13,time14,time23,X[0],X[1],X[2],X[3]); // E conv failed
				continue;
			}
			if(check == -2)
			{
				fprintf(fi,"%f %f %i %i %i %i %i %i %i %i %i %i %i %i %i %f %f %f %f  %f %f %f %f\n",x0,y0,-9999,
					hietohie[0],hietohie[1],hietohie[2],hietohie[3],hietohie[4],
					hietohie[5],hietohie[6],hietohie[7],hietohie[8],hietohie[9],
					hietohie[10],hietohie[11],time12,time13,time14,time23,X[0],X[1],X[2],X[3]); // E conv failed
				continue;
			}
			fprintf(fi,"%f %f %i %i %i %i %i %i %i %i %i %i %i %i %i %f %f %f %f  %f %f %f %f\n",x0,y0,stabresult,
				hietohie[0],hietohie[1],hietohie[2],hietohie[3],hietohie[4],
					hietohie[5],hietohie[6],hietohie[7],hietohie[8],hietohie[9],
					hietohie[10],hietohie[11],time12,time13,time14,time23,X[0],X[1],X[2],X[3]);
			fflush(fi);
		
	
	}

	fclose(init);
	fclose(fi);

	return 0;
}




int Integration(double x10, double x20, double C0, double E0, int *res, double *X, double *V, double *M,int *hietohie, int length)
{
	int i;

//	double X[12], V[12], M[9];

	double timestep,time=0.0;

	double c,E; //ang mom

	double A,B,U;
//	FILE *ki;

	int PresentHie[2]; // [0] is the old hie state and [1] at the moment hiestate

	PresentHie[0] = 12;

	E0 = CalcEnergy(X,V,M);

	for(i=0;i<16;i++)
		hietohie[i] = 0;

	if(E0 != 0)
		c = sqrt(C0/-E0);
	else
		c=0.15;
		


	A = x10;
	B = x20;
	U = M[0]*M[1]/sqrt((X[0] - X[2])*(X[0] - X[2]) + (X[1] - X[3])*(X[1] - X[3])) +
		M[0]*M[2]/sqrt((X[0] - X[4])*(X[0] - X[4]) + (X[1] - X[5])*(X[1] - X[5])) +
		M[0]*M[3]/sqrt((X[0] - X[6])*(X[0] - X[6]) + (X[1] - X[7])*(X[1] - X[7])) +
		M[0]*M[4]/sqrt((X[0] - X[8])*(X[0] - X[8]) + (X[1] - X[9])*(X[1] - X[9])) +
		M[1]*M[2]/sqrt((X[2] - X[4])*(X[2] - X[4]) + (X[3] - X[5])*(X[3] - X[5])) +
		M[1]*M[3]/sqrt((X[2] - X[6])*(X[2] - X[6]) + (X[3] - X[7])*(X[3] - X[7])) +
		M[1]*M[4]/sqrt((X[2] - X[8])*(X[2] - X[8]) + (X[3] - X[9])*(X[3] - X[9])) +
		M[2]*M[3]/sqrt((X[4] - X[6])*(X[4] - X[6]) + (X[5] - X[7])*(X[5] - X[7])) +
		M[2]*M[4]/sqrt((X[4] - X[8])*(X[4] - X[8]) + (X[5] - X[9])*(X[5] - X[9])) +
		M[3]*M[4]/sqrt((X[6] - X[8])*(X[6] - X[8]) + (X[7] - X[9])*(X[7] - X[9])) ;


	timestep = 0.001; //T/100000.0;

//	X[1] = X[1] + 0.0;
//	M[1] = M[1] + 0;

	E = CalcEnergy(X,V,M);

	IdentifyHie(PresentHie, X);
	PresentHie[1] = PresentHie[0];

//	ki = fopen("ki.txt","wt");

	for(i=0;i<length;i++)
	{
	//	if(fmod(i,100)==0)
	//	{
	//		fprintf(ki,"%.20f %.20f %.20f %.20f %.20f %.20f %.20f %.20f %.20f %.20f %.20f %.20f %.20f %.20f %.20f %.20f %.20f %.20f %i\n", time, X[0], 
	//		X[1], X[2], X[3], X[4], X[5], X[6], X[7], V[0], V[1], V[2], V[3], V[4], V[5],
	//		V[6], V[7] , CalcEnergy(X,V,M), *PresentHie);
	//	}

		fnMy5BodyIntegratorrest2(X, V, timestep, M); //c:/hierchange5body/5BodyIntegrator/5bodyint/Release/5bodyint.lib
//		fnMy5BodyIntegratorrest1(X, V, timestep, M); c:/hierchange5body/5BodyIntegratorrest1/5bodyint/Release/5bodyintrest1.lib
//		fnMy5BodyIntegratorrest2(X, V, timestep, M); c:/hierchange5body/5BodyIntegratorrest2/5bodyint/Release/5bodyintrest2.lib
		// and change the: project/settings/link change the library file!

// only in the rest2 case!!!!!

		X[4] = -X[2];
		X[5] = -X[3];
		X[6] = -X[0];
		X[7] = -X[1];
		X[8] = 0;
		X[9] = 0;

		V[4] = -V[2];
		V[5] = -V[3];
		V[6] = -V[0];
		V[7] = -V[1];
		V[8] = 0;
		V[9] = 0;


// end only in the rest2 case!!!

		V[11] = CalcEnergy(X,V,M);
 

		IdentifyHie(PresentHie, X);
		if(PresentHie[0] == 12)
			time12 = time12+timestep;
		if(PresentHie[0] == 13)
			time13 = time13+timestep;
		if(PresentHie[0] == 14)
			time14 = time14+timestep;
		if(PresentHie[0] == 23)
			time23 = time23+timestep;



		if(PresentHie[0] != -1 && PresentHie[1] != PresentHie[0])
			HierChangeCounter(hietohie, PresentHie);

		if(PresentHie[0] != -1)
			PresentHie[1] = PresentHie[0];


		if( fabs((CalcEnergy(X,V,M)-E)/E) > 0.00001 ) ///EC CRITERIA
		{
			return -1;
		}

		if( CheckStability(X,V) == 1 ) // unstable
		{
			*res = 1;
			return 0;
		}
			

         //check if the syst is still close to symm
		// if not do sg

		time=time+timestep;
	}

	*res = 0; // stable 

	//fclose(ki);
	return 0;
}

double CalcEnergy(double *x, double *v, double *m)
{
	double U, K;

	U = m[0]*m[1]/sqrt((x[0] - x[2])*(x[0] - x[2]) + (x[1] - x[3])*(x[1] - x[3])) +
		m[0]*m[2]/sqrt((x[0] - x[4])*(x[0] - x[4]) + (x[1] - x[5])*(x[1] - x[5])) +
		m[0]*m[3]/sqrt((x[0] - x[6])*(x[0] - x[6]) + (x[1] - x[7])*(x[1] - x[7])) +
		m[0]*m[4]/sqrt((x[0] - x[8])*(x[0] - x[8]) + (x[1] - x[9])*(x[1] - x[9])) +
		m[1]*m[2]/sqrt((x[2] - x[4])*(x[2] - x[4]) + (x[3] - x[5])*(x[3] - x[5])) +
		m[1]*m[3]/sqrt((x[2] - x[6])*(x[2] - x[6]) + (x[3] - x[7])*(x[3] - x[7])) +
		m[1]*m[4]/sqrt((x[2] - x[8])*(x[2] - x[8]) + (x[3] - x[9])*(x[3] - x[9])) +
		m[2]*m[3]/sqrt((x[4] - x[6])*(x[4] - x[6]) + (x[5] - x[7])*(x[5] - x[7])) +
		m[2]*m[4]/sqrt((x[4] - x[8])*(x[4] - x[8]) + (x[5] - x[9])*(x[5] - x[9])) +
		m[3]*m[4]/sqrt((x[6] - x[8])*(x[6] - x[8]) + (x[7] - x[9])*(x[7] - x[9])) ;

	K = 0.5*m[0]*(v[0]*v[0]+v[1]*v[1]) +
		0.5*m[1]*(v[2]*v[2]+v[3]*v[3]) +
		0.5*m[2]*(v[4]*v[4]+v[5]*v[5]) +
		0.5*m[3]*(v[6]*v[6]+v[7]*v[7]) +
		0.5*m[4]*(v[8]*v[8]+v[9]*v[9]);
		
	return K - U; 
}

int CheckStability(double* X, double* V)
{
// put here your symm breaking crit
	if( (X[0]+X[6])*(X[0]+X[4])+(X[1]+X[7])*(X[1]+X[7]) >= 0.1 &&
		(X[2]+X[4])*(X[2]+X[6])+(X[3]+X[5])*(X[3]+X[5]) >= 0.1)
		return 1;

	return 0;
}

int IdentifyHie(int *PreHie, double *x)
{
	double r1,r2;
	double r12, r13;
	
	r1 = sqrt(x[0]*x[0]+x[1]*x[1]);
	r2 = sqrt(x[2]*x[2]+x[3]*x[3]);
	r12 = sqrt((x[0]-x[2])*(x[0]-x[2]) + (x[3]-x[1])*(x[3]-x[1]));
	r13 = sqrt((x[0]-x[4])*(x[0]-x[4]) + (x[5]-x[1])*(x[5]-x[1]));

//	if(r1 < boundary1 && r2 < boundary2)
//	{
//		*PreHie = -1; // this is umndetermined
//		return 0;
//	}
	 
	// 23
	if(r2 < boundary2 && r1 > boundary1)
	{
		*PreHie = 23;
		return 0;
	}

	if(r1 < h14boundary && r2 > h23boundary)
	{
		*PreHie = 14;
		return 0;
	}

	
	if((r1 > boundary1 && r2 > boundary2) || r1 > h14boundary && r2 > h23boundary)
	{
		if (r12 < r13)
		{
			*PreHie = 12;
			return 0;
		}
		else
		{
			*PreHie = 13;
			return 0;
		}
	}

	*PreHie = -1; // this is umndetermined

	return 0;
}

int HierChangeCounter(int *hietohie, int *PresentHie)
{
	if(PresentHie[0] == -1)
		return 0;

	if(PresentHie[1] == PresentHie[0])
		return 0;

	if(PresentHie[1] == 12)
	{
		if(PresentHie[0] == 13)
		{
			hietohie[0]++;
			return 0;
		}
		if(PresentHie[0] == 14)
		{
			hietohie[1]++;
			return 0;
		}
		if(PresentHie[0] == 23)
		{
			hietohie[2]++;
			return 0;
		}
	}

	if(PresentHie[1] == 13)
	{
		if(PresentHie[0] == 12)
		{
			hietohie[3]++;
			return 0;
		}
		if(PresentHie[0] == 14)
		{
			hietohie[4]++;
			return 0;
		}
		if(PresentHie[0] == 23)
		{
			hietohie[5]++;
			return 0;
		}
	}

	if(PresentHie[1] == 14)
	{
		if(PresentHie[0] == 12)
		{
			hietohie[6]++;
			return 0;
		}
		if(PresentHie[0] == 13)
		{
			hietohie[7]++;
			return 0;
		}
		if(PresentHie[0] == 23)
		{
			hietohie[8]++;
			return 0;
		}
	}

	if(PresentHie[1] == 23)
	{
		if(PresentHie[0] == 12)
		{
			hietohie[9]++;
			return 0;
		}
		if(PresentHie[0] == 13)
		{
			hietohie[10]++;
			return 0;
		}
		if(PresentHie[0] == 14)
		{
			hietohie[11]++;
			return 0;
		}
	}

	return 0;
}


int findstart(int *ffile,int *first, char *ofname, int num, int numofinitconds)
{
	ifstream fp, fp1;
	int i;
	char a[1000];

	for(i=0;i<num;i++)
	{
		fp.open(ofname+i*100,ios::nocreate);
		if(!fp.good())
		{
			fp.close();
			*ffile=i-1;
			break;
		}
		fp.close();
		*ffile=i;
	}

	if(i == 0)
	{
		*ffile = 0;
		*first = 0;
		return -1;
	}

	fp1.open(ofname+(i-1)*100,ios::nocreate);

	if ( fp1.fail() )
	{
		*first = 0;
		return -1;;
	}


	for(i=0;i<numofinitconds;i++)
	{
		fp1.getline(a,1000);
		if(fp1.eof())
			break;
	}

	fp1.close();

	if(i == numofinitconds)
	{
		*first = 0;
		*ffile=*ffile+1;;
		return 0;
	}

	if(i == 0)
	{
		*first = 0;
		return 0;
	}

	*first = i;
	
	

return 1;
}

