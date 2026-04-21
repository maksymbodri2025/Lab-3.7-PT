#include <iostream>
#include <sstream>
#include <string>

using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int value) : data(value), next(nullptr) {}
};

void insertSorted(Node*& head, int value) {
    Node* newNode = new Node(value);
    if (head == nullptr || head->data >= value) {
        newNode->next = head;
        head = newNode;
        return;
    }
    Node* current = head;
    while (current->next != nullptr && current->next->data < value) {
        current = current->next;
    }
    newNode->next = current->next;
    current->next = newNode;
}

void printList(Node* head) {
    if (head == nullptr) {
        cout << "Список порожній.";
    }
    Node* temp = head;
    while (temp != nullptr) {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

void removeAndPrintNegatives(Node*& head) {
    Node* current = head;
    Node* prev = nullptr;

    cout << "Вилучені від'ємні елементи: ";
    bool found = false;

    while (current != nullptr) {
        if (current->data < 0) {
            found = true;
            cout << current->data << " ";
            Node* toDelete = current;
            if (prev == nullptr) {
                head = current->next;
                current = head;
            }
            else {
                prev->next = current->next;
                current = current->next;
            }
            delete toDelete;
        }
        else {
            prev = current;
            current = current->next;
        }
    }
    if (!found) cout << "відсутні";
    cout << endl;
}

int main() {


    Node* listHead = nullptr;
    string input;

    cout << "Введіть послідовність чисел:" << endl;
    getline(cin, input);

    stringstream ss(input);
    int number;
    while (ss >> number) {
        insertSorted(listHead, number);
    }

    cout << "\nВпорядкований список: ";
    printList(listHead);

    removeAndPrintNegatives(listHead);

    cout << "Список після видалення: ";
    printList(listHead);

    while (listHead != nullptr) {
        Node* temp = listHead;
        listHead = listHead->next;
        delete temp;
    }

    return 0;
}