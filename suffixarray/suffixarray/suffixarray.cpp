#include <iostream>
#include <string>
using namespace std;

struct Suffix
{
    int id;
    int tag1;
    int tag2;
    int r1;
};
void initializeRanks(string s, int* ranks)
{
    int freq[256] = { 0 };
    int charRank[256];
    for (int i = 0; i < s.length(); i++)
    {
        unsigned char ch = s[i];
        freq[ch]++;
    }
    int rank = 0;
    for (int i = 0; i < 256; i++)
    {
        if (freq[i] > 0)
        {
            charRank[i] = rank;
            rank++;
        }
    }
    for (int i = 0; i < s.length(); i++)
    {
        unsigned char ch = s[i];
        ranks[i] = charRank[ch];
    }
}

void initializeSuffixes(Suffix* a, int* ranks, int n)
{
    for (int i = 0; i < n; i++)
    {
        a[i].id = i;
        a[i].r1 = ranks[i];
        a[i].tag1 = -1;
        a[i].tag2 = -1;
    }
}
void mergeTags(Suffix* a, int left, int mid, int right)
{
    int n1 = mid - left;
    int n2 = right - mid;

    Suffix* L = new Suffix[n1];
    Suffix* R = new Suffix[n2];

    for (int i = 0; i < n1; i++)
        L[i] = a[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = a[mid + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2)
    {
        if (L[i].tag1 < R[j].tag1 ||
            (L[i].tag1 == R[j].tag1 && L[i].tag2 <= R[j].tag2))
        {
            a[k] = L[i];
            i++;
        }
        else
        {
            a[k] = R[j];
            j++;
        }
        k++;
    }
    while (i < n1)
    {
        a[k] = L[i];
        i++;
        k++;
    }
    while (j < n2)
    {
        a[k] = R[j];
        j++;
        k++;
    }

    delete[] L;
    delete[] R;
}
void mergeSortTags(Suffix* a, int left, int right)
{
    if (right - left <= 1)
        return;

    int mid = (left + right) / 2;
    mergeSortTags(a, left, mid);
    mergeSortTags(a, mid, right);
    mergeTags(a, left, mid, right);
}

void mergeByID(Suffix* a, Suffix* temp,
    int left, int mid, int right)
{
    int i = left;
    int j = mid;
    int k;
    for (k = left; k < right; k++)
    {
        if (i >= mid)
            temp[k] = a[j++];
        else if (j >= right)
            temp[k] = a[i++];
        else if (a[i].id <= a[j].id)
            temp[k] = a[i++];
        else
            temp[k] = a[j++];
    }
    for (k = left; k < right; k++)
        a[k] = temp[k];
}

void mergeSortByIDRec(Suffix* a, Suffix* temp,
    int left, int right)
{
    int mid;
    if (right - left <= 1)
        return;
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

void assignR1(Suffix* a, int n)
{
    if (n <= 0)
        return;

    int rank = 0;
    a[0].r1 = rank;

    for (int i = 1; i < n; i++)
    {
        if (a[i].tag1 != a[i - 1].tag1 ||
            a[i].tag2 != a[i - 1].tag2)
        {
            rank++;
        }

        a[i].r1 = rank;
    }
}

void assignR2(Suffix* a, int n, int* r2)
{
    for (int i = 0; i < n; i++)
        r2[a[i].id] = a[i].r1;
}

int main()
{
    string s;

    cout << "Enter the string: ";
    cin >> s;

    if (s[s.length() - 1] != '$')
        s += '$';

    int n = s.length();

    int* ranks = new int[n];
    Suffix* a = new Suffix[n];

    initializeRanks(s, ranks);
    initializeSuffixes(a, ranks, n);

    cout << "\nString: " << s << endl;

    cout << "\nInitial Rank Array:\n";

    for (int i = 0; i < n; i++)
        cout << ranks[i] << " ";

    cout << endl;

    cout << "\nSuffix IDs:\n";

    for (int i = 0; i < n; i++)
        cout << a[i].id << " ";

    cout << endl;

    cout << "\nInitialized Suffixes:\n";

    for (int i = 0; i < n; i++)
    {
        cout << "ID: " << a[i].id
             << " | Initial Rank: " << a[i].r1
             << endl;
    }


    for (int k = 1; k < n; )
    {

        for (int i = 0; i < n; i++)
        {
            a[i].tag1 = a[i].r1;

            if (i + k < n)
            {
                a[i].tag2 = ranks[i + k];
            }
            else
            {
                a[i].tag2 = 0;
            }
        }


        mergeSortTags(a, 0, n);
        assignR1(a, n);
        mergeSortByID(a, n);
        assignR2(a, n, ranks);


        cout << "\nInverse Suffix Array (k = " << k << "):\n";

        for (int i = 0; i < n; i++)
            cout << ranks[i] << " ";

        cout << endl;


        int maxRank = 0;

        for (int i = 0; i < n; i++)
        {
            if (ranks[i] > maxRank)
                maxRank = ranks[i];
        }

        if (maxRank == n - 1)
        {
            cout << "\nAll suffixes have unique ranks. Stopping.\n";
            break;
        }


        if (k > n / 2)
            break;

        k *= 2;
    }

    // Final Suffix Array
    mergeSortTags(a, 0, n);

    cout << "\nFinal Suffix Array:\n";

    for (int i = 0; i < n; i++)
        cout << a[i].id << " ";

    cout << endl;

    delete[] ranks;
    delete[] a;

    return 0;
}
