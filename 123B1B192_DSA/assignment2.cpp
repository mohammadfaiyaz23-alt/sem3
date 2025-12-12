/*
            PRN :123B1B192
            Name : Mohammad Faiyaz
            Batch : C3
            Division : C

*/
#include <iostream>
#include <string>
using namespace std;

class employee
{
public:
    int id;
    string name;
    long salary;
    void merge_sort(employee e[], int F, int L);
    void merge(employee e[], int F, int mid, int L);
    void quick_sort(employee e[], int F, int L);
    void show(employee e[], int L);
    void read(employee e[], int L);
};

void employee::read(employee e[], int L)
{
    for (int i = 0; i < L; i++)
    {
        cout << "Enter the name of employee " << i + 1 << " : ";
        cin >> e[i].name;
        cout << "Enter the id of employee " << i + 1 << " : ";
        cin >> e[i].id;
        cout << "Enter the salary of employee " << i + 1 << " : ";
        cin >> e[i].salary;
    }
}

void employee::merge_sort(employee e[], int F, int L)
{
    if (F < L)
    {
        int mid = (F + L) / 2;
        merge_sort(e, F, mid);
        merge_sort(e, mid + 1, L);
        merge(e, F, mid, L);
    }
}

void employee::merge(employee e[], int F, int mid, int L)
{
    int x = mid - F + 1;
    int y = L - mid;
    employee b[x]; 
    employee c[y]; 

    for (int i = 0; i < x; i++)
    {
        b[i] = e[F + i];
    }
    for (int i = 0; i < y; i++)
    {
        c[i] = e[mid + i + 1 ];
    }
    int i = 0, j = 0, k = F;
    while (i < x && j < y)
    {
        if (b[i].name < c[j].name)
        {
            e[k++] = b[i++];
        }
        else
        {
            e[k++] = c[j++];
        }
    }
    while (i < x)
    {
        e[k++] = b[i++];
    }
    while (j < y)
    {
        e[k++] = c[j++];
    }
}

void employee::quick_sort(employee e[], int F, int L)
{
    if (F < L)
    {
        int pivot = e[F].id;
        int i = F + 1;
        int j = L;
        while (i <= j)
        {
            while (i <= L && e[i].id < pivot)
                i++;
            while (j >= F && e[j].id > pivot)
                j--;
            if (i < j)
            {
                
                employee temp = e[i];
                e[i] = e[j];
                e[j] = temp;
            }
        }
        
        employee temp = e[F];
        e[F] = e[j];
        e[j] = temp;

        quick_sort(e, F, j - 1);
        quick_sort(e, j + 1, L);
    }
}

void employee::show(employee e[], int L)
{
    for (int i = 0; i < L; i++) // Changed to L
    {
        cout << "Employee " << i + 1 << ": Name: " << e[i].name
             << ", ID: " << e[i].id << ", Salary: " << e[i].salary << endl;
    }
}

int main()
{
    employee e[100];
    int L;
    cout << "Enter the number of employees: ";
    cin >> L;

    int c;
    do
    {
        cout << "1. Enter the data" << endl
             << "2. Quick Sort the data" << endl
             << "3. Merge Sort the data" << endl
             << "4. Display the data" << endl
             << "5. Exit" << endl;
        cout << "Enter the operation: ";
        cin >> c;
        switch (c)
        {
        case 1:
            e[0].read(e, L);
            break;
        case 2:
            e[0].quick_sort(e, 0, L - 1);
            break; // Added break
        case 3:
            e[0].merge_sort(e, 0, L - 1);
            break; // Added break
        case 4:
            e[0].show(e, L); // Changed to L
            break;
        case 5:
            cout << "*** Thank You For Visiting ***" << endl;
            break;
        default:
            cout << "*** Option not matched ***" << endl;
            break;
        }
    } while (c != 5); // Changed to exit on option 5
    return 0;
}