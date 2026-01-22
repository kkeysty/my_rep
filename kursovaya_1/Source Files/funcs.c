#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include "../Header Files/funcs.h"
#define T 0.01
#define T_1 0.0
#define N 1000
#define PARAM_FOR_UVX 0.0
#define PARAM_FOR_UVIX 20.0

void read_title()
{
    FILE *f=fopen("title.txt","r"); // Открытие файла для чтения
      char ch;
      while (!feof(f))                        // Считывание данных из файла до тех пор,
        {
           fscanf(f,"%c",&ch);             // пока не найдено значение конца файла
           printf("%c",ch);
        }
      fclose(f);

}
void Uvx(int n, double * t, double * Uvx_array)
{
    double U_j[] = {2.0,50.0,4.0,3.0}; //изначальные данные
    double sum = 0.0;
    for (int i = 0; i<n; i++)
    {
        sum = 0.0;
        for (int j = 0;j<=3;j++)
        {
            sum += U_j[j] * cos(j * 2 * M_PI * (t[i]/t[n-1]) );
        }
        Uvx_array[i] = sum;
    }

}

void form_t(double t_1,double t_2, int n, double * t)
{
        double h = (t_2-t_1) / (n-1);
        for (int j = 0; j<n; j++)
            t[j] = t_1 + h*j;
}

void Uvix(double * Uvix_array, double * Uvx_array, int n)
{
    for(int i = 0; i<n; i++)
    {
        if (Uvx_array[i] <= 0.0) Uvix_array[i] = 0.0;
        else if (Uvx_array[i] < 40.0) Uvix_array[i] = Uvx_array[i];
        else Uvix_array[i] = 40.0;
    }
}


void output_result(double * t, double * Uvx_array, double * Uvix_array, int n)
{
    printf("N         |t        |Uvx      |Uvix\n__________________________________________\n");
    for(int j=0; j<n; j++)
    {
        printf("|%8d |%8.3lf |%8.3lf |%8.3lf\n__________________________________________\n",j+1, t[j], Uvx_array[j], Uvix_array[j]);
    }
}

double params(double * U, int n, double h, double k)
{
    double t = 0.0;
    for (int i = 0; i<n; i++)
    {
        if (U[i]<k)
        {
            t += h;
        }
    }
    return t;

}


