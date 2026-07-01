#include <iostream>
#include <ctime>

using namespace std;

struct Node
{
    char symbol;
    Node* next;
};

void add(Node*& head, char s)
{
    Node* temp = new Node;
    temp->symbol = s;

    if (head == nullptr)
    {
        head = temp;
        temp->next = head;
    }
    else
    {
        Node* p = head;
        while (p->next != head)
            p = p->next;

        p->next = temp;
        temp->next = head;
    }
}

char getSymbol(Node* head, int k)
{
    Node* p = head;

    while (k--)
        p = p->next;

    return p->symbol;
}
unsigned int seed = (unsigned int)time(0);

int myRand()
{
    seed = seed * 1103515245 + 12345;
    return seed % 30 + 1;
}

int main()
{
    Node* drum = nullptr;
    add(drum, 'A');
    add(drum, 'B');
    add(drum, 'C');
    add(drum, 'D');
    add(drum, '$');
    add(drum, '@');

    cout << "===== SLOT MACHINE =====" << endl;
    cout << "Press Enter to spin...";
    cin.get();

    int spin1 = myRand();
    int spin2 = myRand();
    int spin3 = myRand();

    char d1 = getSymbol(drum, spin1);
    char d2 = getSymbol(drum, spin2);
    char d3 = getSymbol(drum, spin3);

    cout << "\nResult:" << endl;
    cout << "-------------" << endl;
    cout << "| " << d1 << " | " << d2 << " | " << d3 << " |" << endl;
    cout << "-------------" << endl;

    if (d1 == '$' && d2 == '$' && d3 == '$')
        cout << "SUPER JACKPOT!" << endl;
    else if (d1 == d2 && d2 == d3)
        cout << "JACKPOT!" << endl;
    else if (d1 == d2 || d2 == d3 || d1 == d3)
        cout << "YOU WIN!" << endl;
    else
        cout << "YOU LOSE!" << endl;
    Node* current = drum->next;

    while (current != drum)
    {
        Node* temp = current;
        current = current->next;
        delete temp;
    }

    delete drum;

    return 0;
}