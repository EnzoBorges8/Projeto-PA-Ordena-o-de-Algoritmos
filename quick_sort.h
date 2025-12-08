#ifndef QUICK_SORT_H
#define QUICK_SORT_H

/* Versões que usam low/high */
void Quick_Sort_V1(int arr[], int low, int high);
void Quick_Sort_V2(int arr[], int low, int high);
void Quick_Sort_V3(int arr[], int low, int high);

/* Wrappers com assinatura (int*, int) usados por main */
void quick_v1_wrapper(int arr[], int n);
void quick_v2_wrapper(int arr[], int n);
void quick_v3_wrapper(int arr[], int n);

#endif