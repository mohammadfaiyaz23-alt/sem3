/*                  PRN : 123B1B192
                    Name : Mohammad Faiyaz
                    Division : C
                    Batch : C3
*/

#include <iostream>
#include <string>
using namespace std;

class Student
{
    int roll;
    string name;
    int mark;

    

public:
    void read(Student s[], int n);
    void shell_sort(Student s[], int n);
    void insertion_sort(Student s[],int n);
    void display(Student s[], int n);
};

void Student::read(Student s[], int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << "Enter The Roll Number Of Student " << (i + 1) << ": ";
        cin >> s[i].roll;
        cout << "Enter The Name Of Student " << (i + 1) << ": ";
        cin >> s[i].name;
        cout << "Enter The Mark Of Student " << (i + 1) << ": ";
        cin >> s[i].mark;
    }
}
void Student::insertion_sort(Student s[],int n){
    int i;
    for(i=1;i<n;i++){
        Student current=s[i];
        int j=i-1;
        while(j>=0 && s[j].roll> current.roll){
            s[j+1].roll=s[j].roll;
            j--;
        }
        s[j+1].roll=current.roll;
    }

    
}

void Student::shell_sort(Student s[], int n)
{
   
    for (int gap = n / 2; gap > 0; gap /= 2)
    {
        
        for (int i = gap; i < n; i++)
        {
            Student temp = s[i];
            int j;
            
            for (j = i; j >= gap && s[j - gap].name > temp.name; j -= gap)
            {
                s[j] = s[j - gap];
            }
            
            s[j] = temp;
        }
    }
}

void Student::display(Student s[], int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << "Roll: " << s[i].roll << ", Name: " << s[i].name << ", Marks: " << s[i].mark << endl;
    }
}

int main()
{
    const int MAX_STUDENTS = 100;
    Student s[MAX_STUDENTS];
    int n;

    cout << "Enter the number of students: ";
    cin >> n;
    int c;
    do
    {
        cout << "\n1. Enter The Data" << endl;
        cout << "2. insertion Sort The Data by roll number" << endl;
        cout << "3. shell Sort The Data by name" << endl;
        cout << "4. Display The Student Data" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter Your Choice: ";

        cin >> c;

        switch (c)
        {
        case 1:
            s[0].read(s, n);
            break;
        case 2:
            s[0].insertion_sort(s, n);
            cout << "Data sorted by roll numbers." << endl;
            break;
        case 3:
            s[0].shell_sort(s, n);
            cout << "Data sorted by name." << endl;
            break;
        case 4:
            s[0].display(s, n);
            break;
        case 5:
            cout << "***THANK YOU FOR VISITING***" << endl;
            return 0;
        default:
            cout << "Option Not Matched" << endl;
            break;
        }

    } while (c <= 5);

    return 0;
}