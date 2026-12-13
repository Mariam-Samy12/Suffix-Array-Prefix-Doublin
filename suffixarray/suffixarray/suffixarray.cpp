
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
    delete[] ranks;
    delete[] a;

    return 0;
}
