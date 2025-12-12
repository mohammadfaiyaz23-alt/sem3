#include <iostream>
#include <string>
using namespace std;

class inventory
{
    int stock;
    string category;
    string date;

public:
    void quick_sort(inventory a[], int l, int h);
    void merge_sort(inventory a[], int l, int h);
    void shell_sort(inventory a[], int n);
    void read(inventory a[], int n);
    void show(inventory a[], int n);
    int partition(inventory a[], int l, int h);
    void merge(inventory a[], int l, int mid, int h);
};

void inventory::read(inventory a[], int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << "Enter category: ";
        cin >> a[i].category;
        cout << "Enter stock level: ";
        cin >> a[i].stock;
        cout << "Enter the recorded date (YYYY/MM/DD): ";
        cin >> a[i].date;
    }
}

void inventory::quick_sort(inventory a[], int l, int h)
{
    if (l < h)
    {
        int p = partition(a, l, h);
        quick_sort(a, l, p - 1);
        quick_sort(a, p + 1, h);
    }
}

int inventory::partition(inventory a[], int l, int h)
{
    int pivot = a[l].stock;
    int i = l + 1;
    int j = h;
    while (true)
    {
        while (i <= h && a[i].stock < pivot)
            i++;
        while (j >= l && a[j].stock > pivot)
            j--;
        if (i < j)
        {
            swap(a[i], a[j]);
        }
        else
        {
            swap(a[l], a[j]);
            return j;
        }
    }
}

void inventory::merge_sort(inventory a[], int l, int h)
{
    if (l < h)
    {
        int mid = (l + h) / 2;
        merge_sort(a, l, mid);
        merge_sort(a, mid + 1, h);
        merge(a, l, mid, h);
    }
}

void inventory::merge(inventory a[], int l, int mid, int h)
{
    int n1 = mid - l + 1;
    int n2 = h - mid;
    inventory *left = new inventory[n1];
    inventory *right = new inventory[n2];

    for (int i = 0; i < n1; i++)
        left[i] = a[l + i];
    for (int i = 0; i < n2; i++)
        right[i] = a[mid + 1 + i];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2)
    {
        if (left[i].date <= right[j].date)
        {
            a[k] = left[i];
            i++;
        }
        else
        {
            a[k] = right[j];
            j++;
        }
        k++;
    }

    while (i < n1)
    {
        a[k] = left[i];
        i++;
        k++;
    }

    while (j < n2)
    {
        a[k] = right[j];
        j++;
        k++;
    }

    delete[] left;
    delete[] right;
}

void inventory::shell_sort(inventory a[], int n)
{
    for (int gap = n / 2; gap > 0; gap /= 2)
    {
        for (int i = gap; i < n; i++)
        {
            inventory temp = a[i];
            int j;
            for (j = i; j >= gap && a[j - gap].category > temp.category; j -= gap)
            {
                a[j] = a[j - gap];
            }
            a[j] = temp;
        }
    }
}

void inventory::show(inventory a[], int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << "Category: " << a[i].category << ", Stock: " << a[i].stock << ", Date: " << a[i].date << endl;
    }
}

int main()
{
    inventory z;
    int n;
    cout << "Enter the size of the list: ";
    cin >> n;
    inventory a[n];
    int c;
    do
    {
        cout << "\n1. Enter The Data" << endl;
        cout << "2. Sorted by stock level using quick sort" << endl;
        cout << "3. Sorted by Date using merge sort" << endl;
        cout << "4. Sorted by category using shell sort" << endl;
        cout << "5. Display the inventory" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter Your Choice: ";
        cin >> c;

        switch (c)
        {
        case 1:
            z.read(a, n);
            break;
        case 2:
            z.quick_sort(a, 0, n - 1);
            cout << "Sorted by stock level using quick sort." << endl;
            break;
        case 3:
            z.merge_sort(a, 0, n - 1);
            cout << "Sorted by Date using merge sort." << endl;
            break;
        case 4:
            z.shell_sort(a, n);
            cout << "Sorted by category using shell sort." << endl;
            break;
        case 5:
            z.show(a, n);
            break;
        case 6:
            cout << "***THANK YOU FOR VISITING***" << endl;
            return 0;
        default:
            cout << "Option Not Matched" << endl;
            break;
        }

    } while (c != 6);

    return 0;
}
