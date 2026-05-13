#include <iostream>

using namespace std;

// Узел дерева
struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) : data(value), left(nullptr), right(nullptr) {}
};

class BinarySearchTree {
private:
    Node* root;

    Node* insert(Node* node, int value) {
        if (node == nullptr) {
            return new Node(value);
        }

        if (value < node->data) {
            node->left = insert(node->left, value);
        }
        else if (value > node->data) {
            node->right = insert(node->right, value);
        }

        return node;
    }

    bool search(Node* node, int value) const {
        if (node == nullptr) {
            return false;
        }

        if (value == node->data) {
            return true;
        }
        else if (value < node->data) {
            return search(node->left, value);
        }
        else {
            return search(node->right, value);
        }
    }

    void clear(Node* node) {
        if (node == nullptr) return;

        clear(node->left);   
        clear(node->right); 
        delete node;         
    }

    void printInOrder(Node* node) const {
        if (node == nullptr) return;

        printInOrder(node->left);
        cout << node->data << " ";
        printInOrder(node->right);
    }

public:
    BinarySearchTree() : root(nullptr) {}

    ~BinarySearchTree() {
        clearTree();
    }

    // Вставка
    void insert(int value) {
        if (value == 0) return;
        root = insert(root, value);
    }

    // Поиск
    bool search(int value) const {
        if (value == 0) return false;
        return search(root, value);
    }

    // Очистка
    void clearTree() {
        clear(root);
        root = nullptr;
    }

    bool isEmpty() const {
        return root == nullptr;
    }

    void print() const {
        if (isEmpty()) {
            cout << "Дерево пустое" << endl;
            return;
        }
        cout << "Содержимое дерева (in-order): ";
        printInOrder(root);
        cout << endl;
    }
};

bool safeInput(int& value) {
    cin >> value;

    if (cin.fail()) {
        cin.clear(); 
        cin.ignore(numeric_limits<streamsize>::max(), '\n');  
        return false;
    }

    return true;
}

int getValidInput(const string& prompt) {
    int value;

    while (true) {
        cout << prompt;

        if (safeInput(value)) {
            return value;
        }
        else {
            cout << "Ошибка! Пожалуйста, введите целое число." << endl;
        }
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    BinarySearchTree bst;
    int input;

    cout << "=== Построение бинарного дерева поиска ===" << endl;
    cout << "Вводите целые числа (для окончания введите 0):" << endl;

    while (true) {
        input = getValidInput("> ");

        if (input == 0) {
            break;
        }

        bst.insert(input);
    }

    cout << endl;
    bst.print();

    if (bst.isEmpty()) {
        cout << "Дерево не было построено (нет элементов)." << endl;
        return 0;
    }

    cout << "\n=== Поиск чисел в дереве ===" << endl;
    cout << "Вводите числа для поиска (для окончания введите 0):" << endl;

    while (true) {
        input = getValidInput("Поиск: ");

        if (input == 0) {
            break;
        }

        if (bst.search(input)) {
            cout << "Число " << input << " найдено в дереве!" << endl;
        }
        else {
            cout << "Число " << input << " не найдено в дереве." << endl;
        }
    }

    cout << "\nОчистка памяти..." << endl;
    bst.clearTree();
    cout << "Память очищена. Программа завершена." << endl;

    return 0;
}