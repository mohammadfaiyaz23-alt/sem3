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
class tex_editor
{
    node *head;

public:
    void insert_start(string d);
    void insert_end(string d);
    void insert_between(string d, string key);
    void display();
    void delete_start();
    void delete_end();
    void delete_between(string key);
    bool search(string key);
};
void tex_editor ::insert_start(string d)
{
    node *nn = new node(d);
    if (head == NULL)
    {
        cout << "tex_editor is empty\n";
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
void tex_editor ::display()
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
void tex_editor ::insert_end(string d)
{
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
void tex_editor ::insert_between(string d, string key)
{
    node *nn = new node(d);
    if (head == NULL)
    {
        head = nn;
    }
    else
    {
        node *temp1 = new node();
        node *temp2 = new node();
        temp1 = head;
        temp2 = NULL;
        while (temp1->text != key)
        {
            // temp2=temp1;

            temp1 = temp1->next;
        }
        nn->next = temp1->next;
        temp1->next = nn;
        nn->prev = temp1;
    }
}
void tex_editor ::delete_start()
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
void tex_editor ::delete_end()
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
void tex_editor ::delete_between(string key)
{
    if (head == NULL)
    {
        cout << "nothing to delete";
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
        delete temp;
    }
}
bool tex_editor ::search(string key)
{

    if (head == NULL)
    {
        cout << "nothing to search";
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
                return true;
            }

            temp = temp->next;
        }
        if (temp->text == key)
        {
            cout << "search succesfull";
        }
        else
        {
            cout << "search fails";
        }
    }
}
int main()
{
    tex_editor list;
    cout << "start" << endl;
    list.insert_start("one");
    list.insert_start("two");
    list.insert_start("three");
    list.display();
    cout << endl;
    cout << "end\n";
    list.insert_end("four");
    list.insert_end("five");
    list.insert_end("six");
    list.display();
    cout << endl;
    cout << "between\n";
    list.insert_between("seven", "one");
    list.insert_between("eight", "four");
    list.display();
    cout << endl;
    cout << "delete start\n";
    list.delete_start();
    list.display();
    cout << endl;
    cout << "delete end\n";
    list.delete_end();
    list.display();
    cout << endl;
    cout << "delete between\n";
    list.delete_between("four");
    list.display();
    cout << endl;
    cout << "search \n";
    list.search("five");
    return 0;
}
