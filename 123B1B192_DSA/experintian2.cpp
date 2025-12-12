#include <iostream>
using namespace std;
int main()
{
    int a[5] = {1, 2, 3, 4, 5};
    int b[5];
    for (int i = 0; i <= 4; i++)
    {
        int sum = 0;
        for (int j = 0; j <= 4; j++)
        {
            if (i == j)
            {
                continue;
            }
            else
            {
                sum = sum + a[j];
            }
            b[i] = sum;
        }
    }

    for (int i = 0; i <= 4; i++)
    {
        cout << b[i] << " ";
    }
    return 0;
}