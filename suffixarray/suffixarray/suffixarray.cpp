#include <iostream>
using namespace std;
struct Suffix
{
    int id;
    int tag1;
    int tag2;
    int r1;
};
void mergeByID(Suffix* a, Suffix* temp, int left, int mid, int right)
{
    int i = left;
    int j = mid;
    int k;
    for (k = left; k < right; k++)
    {
        if (i >= mid) temp[k] = a[j++];
        else if (j >= right) temp[k] = a[i++];
        else if (a[i].id <= a[j].id) temp[k] = a[i++];
        else temp[k] = a[j++];
    }
    for (k = left; k < right; k++) a[k] = temp[k];
}
void mergeSortByIDRec(Suffix* a, Suffix* temp, int left, int right)
{
    int mid;
    if (right - left <= 1) return;
    mid = (left + right) / 2;
    mergeSortByIDRec(a, temp, left, mid);
    mergeSortByIDRec(a, temp, mid, right);
    mergeByID(a, temp, left, mid, right);
}
void mergeSortByID(Suffix* a, int n)
{
    Suffix* temp = new Suffix[n];
    mergeSortByIDRec(a, temp, 0, n);
    delete[] temp;
}
void assignR2(Suffix* a, int n, int* r2)
{
    int i;
    for (i = 0; i < n; i++) r2[a[i].id] = a[i].r1;
}


int main()
{
    //int n = 15;
    //int ids[15] = { 14, 11, 12, 0, 6, 3, 9, 13, 1, 7, 4, 2, 8, 10, 5 };
    //int r1[15] = { 0, 1, 2, 3, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13 };
    //Suffix* a = new Suffix[n];
    //int* r2 = new int[n];
    //int i;
    //for (i = 0; i < n; i++)
    //{
    //    a[i].id = ids[i];
    //    a[i].r1 = r1[i];
    //}
    //mergeSortByID(a, n);
    //assignR2(a, n, r2);
    //for (i = 0; i < n; i++) cout << r2[i] << " ";
    //cout << endl;
    //delete[] a;
    //delete[] r2;
    //return 0;
}
