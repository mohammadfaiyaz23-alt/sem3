#include <iostream>
using namespace std;
class node
{
public:
    int coeff, exp;
    node *next;
    node()
    {
        coeff = 0;
        exp = 0;
        next = NULL;
    }
    
};
class ll
{
public:
    node *head;
    ll()
    {
        head = NULL;
    }
    void insert(int x, int y);
    void display();
    void add(ll L1, ll L2);
};
void ll ::insert(int x, int y)
{
    node *nn = new node();
    node *temp = new node();
    nn->coeff = x;
    nn->exp = y;
    if (head == NULL)
    {
        head = nn;
    }
    else
    {

        temp = head;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        temp->next = nn;
    }
}
void ll ::display()
{
    node *temp;
    if (head == NULL)
    {
        cout << "Linked List is Empty\n";
    }
    else
    {
        temp = head;
        while (temp->next != NULL)
        {
            cout << temp->coeff << temp->exp << "+";
            temp = temp->next;
        }
        cout << temp->coeff << temp->exp << endl;
    }
}
void ll ::add(ll L1, ll L2)
{
    node *temp1 = new node();
    node *temp2 = new node();
    node *result = new node();
    node *current = result;
    temp1 = L1.head;
    temp2 = L2.head;
    while (temp1 != NULL && temp2 != NULL)
    {
        node *nn = new node();
        if (temp1->exp > temp2->exp)
        {
            nn->coeff = temp1->coeff;
            nn->exp = temp1->exp;
            temp1 = temp1->next;
        }
        else if (temp1->exp < temp2->exp)
        {
            nn->coeff = temp2->coeff;
            nn->exp = temp2->exp;
            temp2 = temp2->next;
        }
        else
        {
            nn->exp = temp1->exp;
            nn->coeff = temp1->coeff + temp2->coeff;
            temp1 = temp1->next;
            temp2 = temp2->next;
        }
        current->next = nn;
        current = current->next;
    }
    while (temp1 != NULL)
    {
        current->next = temp1;
        current = current->next;
        temp1 = temp1->next;
    }
    while (temp2 != NULL)
    {
        current->next = temp2;
        current = current->next;
        temp2 = temp2->next;
    }
    head = result->next;
}
int main()
{
    ll L1, L2, L3;
    L1.insert(41, 6);
    L1.insert(41, 5);
    L1.insert(41, 2);
    L1.insert(41, 0);
    L1.display();
    L2.insert(21, 5);
    L2.insert(10, 1);
    L2.insert(4, 0);
    L2.display();
    L3.add(L1, L2);
    L3.display();
    return 0;
}