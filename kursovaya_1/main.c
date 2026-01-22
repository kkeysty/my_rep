#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define T 0.0100
#define T_1 0.0
#define N 1000
#define PARAM_FOR_UVX 0.0
#define PARAM_FOR_UVIX 20.0
/*void asking_for_parametrs(double *t, double * Uvx_array, double * Uvix_array)
{
    printf("\nn = ");
    int n;
    scanf("%d", &n);
    t = (double *)malloc(sizeof(double)*(n));
    Uvx_array = (double *)malloc(sizeof(double)*(n));
    Uvix_array = (double *)malloc(sizeof(double)*(n));
    while(getchar() != '\n'); //очистка буфера
    form_t(T_1,T,n,t);
    Uvx(n,t,Uvx_array);
    Uvix(Uvix_array, Uvx_array, n);
}
*/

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
    for (int i = 0; i<=n; i++)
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


int main()
{
    system("chcp 65001 > nul");
    read_title();
    char answer[10];
    strcpy(answer,"да");
    while (strcmp(answer,"да") == 0)
    {
        char choice;
        printf("\n\n\nПожалуйста, выберите \n");
        printf("1 -  контрольный расчет для n точек \n"
                "2 – расчет параметра с заданной точностью \n"
                "3 – запись данных в файл\n"
                "4 - вывод графика в среде wxMaxima\n");
        int max_count = 10;
        int count = 0;

        double * Uvx_array; //массив значений функции входного сигнала
        double * Uvix_array; //массив значений функции выходного сигнала
        double * t; //массив значений времени
        char flag = 1;
        while (flag)
        {

            choice = getchar();
            while(getchar() != '\n');
            flag = 1;
            int n;
            double t_n,t_k;
            if (choice == '1' || choice == '2' || choice == '3' || choice == '4')
            {
                    flag = 0;
                    printf("Ваш выбор - %c\n",choice);
                    char changes[10];
                    strcpy(changes,""); //при повторении внещнего цикла переменная должна
                    printf("Начальные данные: n = 1, время начала = 0, время конца = 0.01.\n"
                    "Вы хотели бы изменить эти параметры? (да/нет): ");
                    char flag = 0; // переменная, указывающая, что ответ был введён неправильно
                    while (strcmp(changes, "да") != 0 && strcmp(changes, "нет") != 0 )
                        {
                            if (flag) printf("Пожалуйста, введите 'да' или 'нет': ");
                            scanf("%s", changes);
                            while(getchar() != '\n');
                            flag = 1;
                            count += 1;
                            if (count > max_count)
                            {
                                printf("Слишком много неверных попыток. Выход.\n");
                                return 0;
                            }
                        }
                    count = 0;
                    if (strcmp(changes, "да") == 0 )
                    {
                        printf("\nn = ");
                        scanf("%d", &n);
                        while(getchar() != '\n');
                        printf("\nВремя начала = ");
                        scanf("%lf", &t_n);
                        while(getchar() != '\n'); //очистка буфера
                        printf("\nВремя окончания = ");
                        scanf("%lf", &t_k);
                    }
                    else
                    {
                        n = 11;
                        t_n = 0.0;
                        t_k = 0.01;
                    }
                    //while(getchar() != '\n');
                    t = (double *)malloc(sizeof(double)*(n));
                    Uvx_array = (double *)malloc(sizeof(double)*(n));
                    Uvix_array = (double *)malloc(sizeof(double)*(n));
                    form_t(t_n,t_k,n,t);
                    Uvx(n,t,Uvx_array);
                    Uvix(Uvix_array, Uvx_array, n);
            }
            switch(choice)
            {

            case('1'):
                {
                    output_result(t,Uvx_array,Uvix_array,n);
                    break;
                }
            case('2'):
                {
                    int safe_n = n;
                    double p1=1.0;
                    double p2=1.0;		 // текущая погрешность
                    double eps=0.01;	// заданная погрешность
                    printf("Заданная погрешность: %.5lf",eps);
                    double par1=pow(10,6);  // начальное значение параметра (очень большое число)
                    double par2=pow(10,6);
                    while((p1>eps) && (n<N))
                    {
                        t = (double *)malloc(sizeof(double)*(n));
                        Uvx_array = (double *)malloc(sizeof(double)*(n));
                        Uvix_array = (double *)malloc(sizeof(double)*(n));
                        double h = (t_k - t_n) / (n-1);
                        form_t(t_n,t_k,n,t);
                        Uvx(n,t,Uvx_array);
                        Uvix(Uvix_array, Uvx_array, n);
                        double params_Uvx = params(Uvx_array, n, h, PARAM_FOR_UVX);
                        if (params_Uvx == 0.0) p1 = 0.0;
                        else p1 = fabs(par1-params_Uvx)/params_Uvx;
                        printf("\nПараметр Uvx = %lf, погрешность = %lf, n = %d\n",params_Uvx,p1,n);
                        par1=params_Uvx;
                        n = 2*n;
                    }
                    n = safe_n;
                    printf("____________________________________________________\n");
                    while((p2>eps) && (n<N))
                    {
                            double h = (t_k - t_n) / (n-1);
                            form_t(t_n,t_k,n,t);
                            Uvx(n,t,Uvx_array);
                            Uvix(Uvix_array, Uvx_array, n);
                            double params_Uvix = params(Uvix_array,n, h,PARAM_FOR_UVIX);
                            if (params_Uvix == 0.0) p2 = 0.0;
                            else p2 = fabs(par2-params_Uvix)/params_Uvix;
                            printf("\nПараметр = %lf, погрешность = %lf, n = %d\n",
                            params_Uvix,p2,n);
                            par2=params_Uvix;
                            n=2*n;
                    }
                    //output_result(t,Uvx_array,Uvix_array,n); //?
                    printf("\n\nПараметр Uvx меньше %.2lf %.4lf секунд(ы)\n",PARAM_FOR_UVX, par1);
                    printf("\n\nПараметр  Uvix меньше %.2lf %.4lf секунд(ы)\n",PARAM_FOR_UVIX, par2);
                    break;
                    }
            case('3'):
                {
                    FILE *f1,*f2,*f3; 		 //Объявление указателя на файловую переменную
                    f1=fopen("massiv_t.txt","w");
                    f2=fopen("massiv_Uvx.txt", "w");  //Открытие файлов на запись
                    f3=fopen("massiv_Uvix.txt", "w");
                    for (int i=0;i<n;i++)
                     {
                        fprintf(f1,"%10.5f\n",t[i]); //важно, чтобы цифр после запятой было много, иначе данные слишком маленькие
                        fprintf(f2,"%6.3f\n", Uvx_array[i]);         //Запись данных в файл
                        fprintf(f3,"%6.3f\n",Uvix_array[i]);
                      }
                      fclose(f1);
                      fclose(f2);                                       //Закрытие файлов
                      fclose(f3);
                    //output_result(t,Uvx_array,Uvix_array,n);
                    break;
                }
            case('4'):
                {
                    FILE *f1,*f2,*f3; 		 //Объявление указателя на файловую переменную
                    f1=fopen("massiv_t1.txt","w");
                    f2=fopen("massiv_Uvx1.txt", "w");  //Открытие файлов на запись
                    f3=fopen("massiv_Uvix1.txt", "w");
                    for (int i=0;i<n;i++)
                     {
                        fprintf(f1,"%10.5lf\n",t[i]); //важно, чтобы цифр после запятой было много, иначе данные слишком неточные
                        fprintf(f2,"%6.3lf\n", Uvx_array[i]);         //Запись данных в файл
                        fprintf(f3,"%6.3lf\n",Uvix_array[i]);
                      }
                      fclose(f1);
                      fclose(f2);                                       //Закрытие файлов
                      fclose(f3);
                    //output_result(t,Uvx_array,Uvix_array,n);
                    system("start C:/maxima-5.47.0/bin/wxmaxima.exe /e C:/Users/katya/OneDrive/Desktop/labs/kursovaya/Graph_from_file.wxmx");
                    break;

                }
            default:
                {
                    printf("Пожалуйста, введите 1, 2 или 3: ");
                    //while(getchar() != '\n'); //очистка буфера
                    count += 1;  //счётчик раз, когда пользователь ответил неправильно для контроля выхода из цикла
                    if (count > max_count)
                    {
                        printf("\nСлишком много неверных попыток. Выход.\n");
                        flag = 0;
                    }
                }
            }
        }
        printf("\nПродолжить работу? да/нет\n");
        flag = 1;
        /*free(Uvx_array); //освобождение памяти перед новым возможным циклом
        free(Uvix_array);
        free(t);*/
        char count_answer = 0; //счётчик раз, когда пользователь ответил неправильно для контроля выхода из цикла
        while (flag)
            {
            scanf("%s", answer);
            while(getchar() != '\n'); //очистка буфера
            answer[0] = tolower(answer[0]);
            if ((strcmp(answer,"нет") != 0) && (strcmp(answer,"да") != 0))
                {
                printf("Пожалуйста, введите да или нет: ");
                count_answer++;
                }
            else flag = 0;
            if (count_answer > max_count)
                {
                printf("Слишком много неверных попыток. Выход.\n");
                flag = 0;
                }
            }
    }

    //output_array(t,n);
    //printf("%lf",M_PI);

}
