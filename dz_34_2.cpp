#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

Node* addToEnd(Node* head, int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = nullptr;

    if (head == nullptr) {
        return newNode;
    }

    Node* cur = head;
    while (cur->next != nullptr) {
        cur = cur->next;
    }
    cur->next = newNode;
    return head;
}

bool hasValue(Node* head, int value) {
    Node* cur = head;
    while (cur != nullptr) {
        if (cur->data == value) {
            return true;
        }
        cur = cur->next;
    }
    return false;
}

void printList(Node* head) {
    Node* cur = head;
    while (cur != nullptr) {
        cout << cur->data << " ";
        cur = cur->next;
    }
    cout << endl;
}

class ListQ {
private:
    Node* head;

public:
    ListQ() {
        head = nullptr;
    }

    ~ListQ() {
        while (head != nullptr) {
            Node* tmp = head;
            head = head->next;
            delete tmp;
        }
    }

    void push_back(int value) {
        head = addToEnd(head, value);
    }

    void print() {
        printList(head);
    }

    bool contains(int value) {
        return hasValue(head, value);
    }

    Node* clone() {
        Node* newHead = nullptr;
        Node* cur = head;
        while (cur != nullptr) {
            newHead = addToEnd(newHead, cur->data);
            cur = cur->next;
        }
        return newHead;
    }

    Node* operator+(ListQ& other) {
        Node* newHead = nullptr;

        Node* cur = head;
        while (cur != nullptr) {
            newHead = addToEnd(newHead, cur->data);
            cur = cur->next;
        }

        cur = other.head;
        while (cur != nullptr) {
            newHead = addToEnd(newHead, cur->data);
            cur = cur->next;
        }

        return newHead;
    }

    Node* operator*(ListQ& other) {
        Node* newHead = nullptr;

        Node* cur = head;
        while (cur != nullptr) {
            if (other.contains(cur->data) && !hasValue(newHead, cur->data)) {
                newHead = addToEnd(newHead, cur->data);
            }
            cur = cur->next;
        }

        return newHead;
    }
};

int main() {
    ListQ a;
    a.push_back(1);
    a.push_back(2);
    a.push_back(3);
    a.push_back(4);

    ListQ b;
    b.push_back(3);
    b.push_back(4);
    b.push_back(5);

    cout << "Список a: ";
    a.print();
    cout << "Список b: ";
    b.print();

    Node* cloneHead = a.clone();
    cout << "Клон списку a: ";
    printList(cloneHead);

    Node* sumHead = a + b;
    cout << "a + b: ";
    printList(sumHead);

    Node* commonHead = a * b;
    cout << "a * b: ";
    printList(commonHead);

    return 0;
}
