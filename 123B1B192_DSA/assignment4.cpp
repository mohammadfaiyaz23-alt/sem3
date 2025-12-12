/*                  PRN : 123B1B192
                    Name : Mohammad Faiyaz
                    Division : C
                    Batch : C3
*/

#include <iostream>
using namespace std;
class node
{
public:
    string text;
    node *next;
    node *prev;
    node()
    {
        text = " ";
        next = NULL;
        prev = NULL;
    }
    node(string d)
    {
        text = d;
        next = NULL;
        prev = NULL;
    }
};
class text_editor
{
    node *head;

public:
    void insert_start();
    void insert_end();
    void insert_between();
    void display();
    void delete_start();
    void delete_end();
    void delete_between();
    void search();
    void reverse();
};
void text_editor::reverse()
{
    node *temp = head;
    while (temp->next != NULL)
    {
        temp = temp->next;
    }
    while (temp->prev != NULL)
    {
        cout << temp->text << " ";
        temp = temp->prev;
    }
    cout << temp->text;
}
void text_editor ::insert_start()
{
    cout << "Enter the text\n";
    string d;
    cin >> d;
    node *nn = new node(d);
    if (head == NULL)
    {
        cout << "text_editor is empty\n";
        head = nn;
    }
    else
    {
        head->prev = nn;
        nn->prev = NULL;
        nn->next = head;
        head = nn;
    }
}
void text_editor ::display()
{
    node *temp = new node;
    temp = head;
    while (temp->next != NULL)
    {
        cout << temp->text << " ";
        temp = temp->next;
    }
    cout << temp->text;
    cout << endl;
}
void text_editor ::insert_end()
{
    string d;
    cout << "Enter the text\n";
    cin >> d;
    node *nn = new node(d);
    if (head == NULL)
    {
        head = nn;
    }
    else
    {
        node *temp = new node();
        temp = head;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        temp->next = nn;
        nn->prev = temp;
        nn->next = NULL;
    }
}
void text_editor ::insert_between()
{
    string d, key;
    cout << "Enter the text after which you want to insert\n";
    cin >> key;
    cout << "Enter the text\n";
    cin >> d;
    node *nn = new node(d);
    if (head == NULL)
    {
        head = nn;
    }
    else
    {
        node *temp = new node();
        temp = head;

        while (temp->text != key && temp->next != NULL)
        {

            temp = temp->next;
        }
        nn->next = temp->next;
        nn->prev = temp;

        if (temp->next != NULL)
        {
            temp->next->prev = nn;
        }
        temp->next = nn;
    }
}
void text_editor ::delete_start()
{
    if (head == NULL)
    {
        cout << "nothing to delete";
    }
    else
    {
        node *temp = head;
        head = head->next;
        head->prev = NULL;
        delete temp;
    }
}
void text_editor ::delete_end()
{
    if (head == NULL)
    {
        cout << "nothing to delete";
    }
    else
    {
        node *temp = new node();
        node *temp2 = new node();
        temp = head;
        temp2 = NULL;
        while (temp->next != NULL)
        {
            temp2 = temp;
            temp = temp->next;
        }
        temp2->next = NULL;
        delete temp;
    }
}
void text_editor ::delete_between()
{
    string key;
    cout << "Enter the text you want to delete\n";
    cin >> key;
    if (head == NULL)
    {
        cout << "nothing to delete";
        return;
    }
    else
    {
        node *temp = head;
        node *temp2 = NULL;
        while (temp->text != key && temp->next != NULL)
        {
            temp2 = temp;
            temp = temp->next;
        }
        temp2->next = temp->next;
        temp->next->prev = temp2;
        delete temp;
    }
}
void text_editor ::search()
{
    string key;
    cout << "Enter the text you want to search\n";
    cin >> key;

    if (head == NULL)
    {
        cout << "nothing to search";
        return;
    }
    else
    {
        node *temp = new node();
        temp = head;
        while (temp->next != NULL)
        {
            if (temp->text == key)
            {
                cout << "search success";
            }
            else
            {
                temp = temp->next;
            }
        }
        if (temp->text == key)
        {
            cout << "search success\n";
        }
        else
        {
            cout << "element not found\n";
        }
    }
}
int main()
{
    text_editor list;
    int c;
    int x;
    int y;
    int z;
    int a;
    do
    {
        cout << "1.Insert text\n2.Delete text\n3.Search text\n4.Reverse text\n5.Display\n6.Exit\n";
        cout << "Enter your choice : ";

        cin >> c;
        switch (c)
        {
        case 1:
            do
            {
                cout << "1.Insert at start\n2.Insert inbetween\n3.Insert end\n4.Exit\n";

                cout << "Enter your choice : ";
                cin >> x;
                switch (x)
                {
                case 1:
                    list.insert_start();
                    list.display();
                    break;
                case 2:
                    list.insert_between();
                    list.display();
                    break;
                case 3:
                    list.insert_end();
                    list.display();
                    break;
                case 4:
                    cout << "Exiting insertion menu\n";
                    break;
                default:
                    cout << "Wrong input";
                    break;
                }

            } while (x != 4);
            break;
        case 2:

            do
            {
                cout << "1.Delete at start\n2.Delete inbetween\n3.Delete end\n4.Exit\n";

                cout << "Enter your choice : ";
                cin >> y;
                switch (y)
                {
                case 1:
                    list.delete_start();
                    list.display();
                    break;
                case 2:
                    list.delete_between();
                    list.display();
                    break;
                case 3:
                    list.delete_end();
                    list.display();
                    break;
                case 4:
                    cout << "Exiting Delete menu\n";
                    break;
                default:
                    cout << "Wrong input";
                    break;
                }

            } while (y != 4);
            break;
        case 3:
            list.search();
            break;
        case 4:
            list.reverse();
            break;
        case 5:
            list.display();
            break;
        case 6:
            cout << "Exiting ......";
            break;
            default:
            cout << "Wrong option";
        }

    } while (c != 6);

    return 0;
}
