#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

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
        Node* newNode = new Node;
        newNode->data = value;
        newNode->next = nullptr;

        if (head == nullptr) {
            head = newNode;
            return;
        }

        Node* cur = head;
        while (cur->next != nullptr) {
            cur = cur->next;
        }
        cur->next = newNode;
    }

    void print() {
        Node* cur = head;
        while (cur != nullptr) {
            cout << cur->data << " ";
            cur = cur->next;
        }
        cout << endl;
    }

    int size() {
        int count = 0;
        Node* cur = head;
        while (cur != nullptr) {
            count++;
            cur = cur->next;
        }
        return count;
    }

    void printAt(int pos) {
        if (pos < 0 || pos >= size()) {
            cout << "Помилка: на позиції " << pos << " немає елемента" << endl;
            return;
        }
        Node* cur = head;
        for (int i = 0; i < pos; i++) {
            cur = cur->next;
        }
        cout << "Елемент на позиції " << pos << ": " << cur->data << endl;
    }

    void insertAt(int pos, int value) {
        if (pos < 0 || pos > size()) {
            cout << "Помилка: неможливо вставити на позицію " << pos << endl;
            return;
        }

        Node* newNode = new Node;
        newNode->data = value;

        if (pos == 0) {
            newNode->next = head;
            head = newNode;
            return;
        }

        Node* prev = head;
        for (int i = 0; i < pos - 1; i++) {
            prev = prev->next;
        }
        newNode->next = prev->next;
        prev->next = newNode;
    }

    bool removeValue(int value) {
        if (head == nullptr) {
            return false;
        }

        if (head->data == value) {
            Node* tmp = head;
            head = head->next;
            delete tmp;
            return true;
        }

        Node* prev = head;
        while (prev->next != nullptr && prev->next->data != value) {
            prev = prev->next;
        }

        if (prev->next == nullptr) {
            return false;
        }

        Node* tmp = prev->next;
        prev->next = tmp->next;
        delete tmp;
        return true;
    }

    bool removeAt(int pos) {
        if (pos < 0 || pos >= size()) {
            return false;
        }

        if (pos == 0) {
            Node* tmp = head;
            head = head->next;
            delete tmp;
            return true;
        }

        Node* prev = head;
        for (int i = 0; i < pos - 1; i++) {
            prev = prev->next;
        }
        Node* tmp = prev->next;
        prev->next = tmp->next;
        delete tmp;
        return true;
    }
};

int main() {
    ListQ list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    list.push_back(40);

    cout << "Початковий список: ";
    list.print();

    list.printAt(2);
    list.printAt(10);

    list.insertAt(0, 5);
    list.insertAt(3, 25);
    list.insertAt(list.size(), 50);
    cout << "Після вставок: ";
    list.print();

    if (list.removeValue(25)) {
        cout << "Елемент 25 видалено" << endl;
    }
    if (!list.removeValue(999)) {
        cout << "Елемента 999 немає у списку" << endl;
    }
    cout << "Після видалення за значенням: ";
    list.print();

    list.removeAt(0);
    list.removeAt(1);
    cout << "Після видалення за позицією: ";
    list.print();

    return 0;
}
