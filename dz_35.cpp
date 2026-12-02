#include <iostream>
#include <list>
#include <string>
using namespace std;

struct Violation {
    string date;
    string description;
    int fine;
};

struct TreeNode {
    string carNumber;
    list<Violation> violations;
    TreeNode* left;
    TreeNode* right;
};

TreeNode* makeNode(const string& carNumber, const Violation& v) {
    TreeNode* node = new TreeNode;
    node->carNumber = carNumber;
    node->violations.push_back(v);
    node->left = nullptr;
    node->right = nullptr;
    return node;
}

void printNode(TreeNode* node) {
    cout << "Номер машини: " << node->carNumber << endl;
    if (node->violations.empty()) {
        cout << "  Порушень немає" << endl;
    }
    for (list<Violation>::iterator it = node->violations.begin(); it != node->violations.end(); ++it) {
        cout << "  Дата: " << it->date
             << " | Порушення: " << it->description
             << " | Штраф: " << it->fine << " грн" << endl;
    }
}

void destroyTree(TreeNode* node) {
    if (node == nullptr) {
        return;
    }
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

void printAllTree(TreeNode* node) {
    if (node == nullptr) {
        return;
    }
    printAllTree(node->left);
    printNode(node);
    printAllTree(node->right);
}

void printRangeTree(TreeNode* node, const string& from, const string& to, int& found) {
    if (node == nullptr) {
        return;
    }
    printRangeTree(node->left, from, to, found);
    if (node->carNumber >= from && node->carNumber <= to) {
        printNode(node);
        found++;
    }
    printRangeTree(node->right, from, to, found);
}

class FineDatabase {
private:
    TreeNode* root;

public:
    FineDatabase() {
        root = nullptr;
    }

    ~FineDatabase() {
        destroyTree(root);
    }

    void addFine(const string& carNumber, const string& date, const string& description, int fine) {
        Violation v;
        v.date = date;
        v.description = description;
        v.fine = fine;

        if (root == nullptr) {
            root = makeNode(carNumber, v);
            return;
        }

        TreeNode* cur = root;
        while (true) {
            if (carNumber == cur->carNumber) {
                cur->violations.push_back(v);
                return;
            }
            if (carNumber < cur->carNumber) {
                if (cur->left == nullptr) {
                    cur->left = makeNode(carNumber, v);
                    return;
                }
                cur = cur->left;
            } else {
                if (cur->right == nullptr) {
                    cur->right = makeNode(carNumber, v);
                    return;
                }
                cur = cur->right;
            }
        }
    }

    void printAll() {
        if (root == nullptr) {
            cout << "База даних порожня" << endl;
            return;
        }
        printAllTree(root);
    }

    void printByNumber(const string& carNumber) {
        TreeNode* cur = root;
        while (cur != nullptr) {
            if (carNumber == cur->carNumber) {
                printNode(cur);
                return;
            }
            if (carNumber < cur->carNumber) {
                cur = cur->left;
            } else {
                cur = cur->right;
            }
        }
        cout << "Машину з номером " << carNumber << " не знайдено" << endl;
    }

    void printByRange(const string& from, const string& to) {
        int found = 0;
        printRangeTree(root, from, to, found);
        if (found == 0) {
            cout << "У діапазоні від " << from << " до " << to << " записів немає" << endl;
        }
    }
};

int main() {
    FineDatabase db;

    db.addFine("AA1234BB", "01.09.2026", "Перевищення швидкості", 340);
    db.addFine("KA5678CE", "03.09.2026", "Паркування в недозволеному місці", 510);
    db.addFine("AA1234BB", "15.10.2026", "Проїзд на червоний сигнал", 680);
    db.addFine("BC0001XY", "20.10.2026", "Відсутність страховки", 1020);
    db.addFine("AA9999ZZ", "22.10.2026", "Перевищення швидкості", 340);
    db.addFine("KA5678CE", "05.11.2026", "Не пристебнутий ремінь", 340);

    cout << "=== Повна база ===" << endl;
    db.printAll();

    cout << endl << "=== Пошук за номером AA1234BB ===" << endl;
    db.printByNumber("AA1234BB");

    cout << endl << "=== Пошук за номером XX0000XX ===" << endl;
    db.printByNumber("XX0000XX");

    cout << endl << "=== Діапазон від AA0000AA до AA9999ZZ ===" << endl;
    db.printByRange("AA0000AA", "AA9999ZZ");

    cout << endl << "=== Діапазон від ZZ0000ZZ до ZZ9999ZZ ===" << endl;
    db.printByRange("ZZ0000ZZ", "ZZ9999ZZ");

    return 0;
}
