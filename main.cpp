#include <iostream>
using namespace std;

class Node {
public:
    int value;
    Node* next;
};

//гарно написана робота, але варто додавати роботи у різні гілки ОДНОГО репозиторію!!! - 100/100
Node* makelist() {
    int value;
    cout << "Elements, type 0 to stop: ";
    cin >> value;
    if (value == 0) return nullptr;

    Node* newNode = new Node;
    newNode->value = value;
    newNode->next = makelist();
    return newNode;
}


void inputafter(Node* cur, int k, int newValue) {
    if (!cur) {
        cout << k << "No element" << endl;
        return;
    }
    if (cur->value == k) {
        Node* newNode = new Node;
        newNode->value = newValue;
        newNode->next = cur->next;
        cur->next = newNode;
        return;
    }
    inputafter(cur->next, k, newValue);
}


Node* inputbefore(Node* head, int k, int newValue) {
    if (!head) return nullptr;
    if (head->value == k) {
        Node* newNode = new Node;
        newNode->value = newValue;
        newNode->next = head;
        return newNode;
    }
    head->next = inputbefore(head->next, k, newValue);
    return head;
}

Node* deleteBefore(Node* head, int k) {
    if (!head) return nullptr;
    if (head->next && head->next->value == k) {
        Node* temp = head;
        head = head->next;
        delete temp;
        return head;
    }
    head->next = deleteBefore(head->next, k);
    return head;
}

void printlist(Node* head) {
    if (!head) return;
    cout << head->value << " ";
    printlist(head->next);
}

int main() {
    Node* head = makelist();
    cout << "List: ";
    printlist(head);
    cout << endl;

    int x;
    cout << "Add elemnt: 0=stop add, 1=after, 2=before, 3=delete element before " << endl;
    cin >> x;

    if (x == 1) {
        int t = 0;
        cout << "after which element add: ";
        cin >> t;

        int p = 0;
        cout << "what add: ";
        cin >> p;

        inputafter(head, t, p);
        cout << "New list: ";
        printlist(head);
        cout << endl;
    }
    else if (x == 2) {
        int t = 0;
        cout << "Before which element add: ";
        cin >> t;

        int p = 0;
        cout << "what add: ";
        cin >> p;

        head = inputbefore(head, t, p);
        cout << "New list: ";
        printlist(head);
        cout << endl;
    }

    else if (x == 3) {
        int y;
        cout << "Delete element before which element? ";
        cin >> y;
        head = deleteBefore(head, y);
        cout << "New list: ";
        printlist(head);
        cout << endl;
    }
    else if (x == 0) {
        return 0;
    }

    return 0;
}
