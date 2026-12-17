#include <iostream>
#include <cmath>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <Windows.h>
using namespace std;

enum LevelMode { LEVEL_RANDOM = 0, LEVEL_DETERMINISTIC = 1 };
enum MaxLevelMode { LEVEL_FIXED = 0, LEVEL_UNBOUNDED = 1, FUNCTION_OF_N = 2 };

struct Node {
    int key;
    int value;
    int level;
    vector<Node*> forward;

    Node(int k, int v, int lvl)
        : key(k), value(v), level(lvl), forward(lvl + 1, nullptr) {
    }
};

class SkipList {
private:
    int MAX_LEVEL;
    double P;
    LevelMode level_mode;
    MaxLevelMode max_level_mode;
    Node* header;
    int current_level;
    int capacity;

public:
    SkipList(int maxLevel = 4, double p = 0.5,
        LevelMode lm = LEVEL_RANDOM,
        MaxLevelMode mmax = LEVEL_FIXED)
        : MAX_LEVEL(maxLevel), P(p), level_mode(lm), max_level_mode(mmax),
        current_level(0), capacity(0)
    {
        header = new Node(-1, -1, MAX_LEVEL);
        srand((unsigned)time(nullptr));
    }

    ~SkipList() {
        clear();
        delete header;
    }

    void updateMaxLevel() {
        if (max_level_mode == FUNCTION_OF_N) {
            if (capacity > 0)
                MAX_LEVEL = static_cast<int>(log2((double)capacity));
            if ((int)header->forward.size() < MAX_LEVEL + 1)
                header->forward.resize(MAX_LEVEL + 1, nullptr);
        }
        else if (max_level_mode == LEVEL_UNBOUNDED) {
            if (capacity > pow(2, MAX_LEVEL)) {
                MAX_LEVEL++;
                header->forward.push_back(nullptr);
            }
        }
    }

    int chooseLevel(int position = 1) {
        if (level_mode == LEVEL_RANDOM) {
            int lvl = 0;
            while (((double)rand() / RAND_MAX) < P && lvl < MAX_LEVEL)
                lvl++;
            return lvl;
        }
        else {
            int lvl = 0;
            int v = position;
            while (v % 2 == 0 && lvl < MAX_LEVEL) {
                v /= 2;
                lvl++;
            }
            return lvl;
        }
    }

    bool insert(int key, int value) {
        capacity++;
        updateMaxLevel();

        vector<Node*> update(MAX_LEVEL + 1, nullptr);
        Node* x = header;

        for (int i = current_level; i >= 0; i--) {
            while (x->forward[i] && x->forward[i]->key < key)
                x = x->forward[i];
            update[i] = x;
        }

        x = x->forward[0];
        if (x && x->key == key) return false;

        int new_level = chooseLevel(capacity + 1);
        if (new_level > current_level) {
            for (int i = current_level + 1; i <= new_level; i++)
                update[i] = header;
            current_level = new_level;
        }

        Node* new_node = new Node(key, value, new_level);
        for (int i = 0; i <= new_level; i++) {
            new_node->forward[i] = update[i]->forward[i];
            update[i]->forward[i] = new_node;
        }

        updateMaxLevel();
        return true;
    }

    bool remove(int key) {
        if (capacity == 0) return false;

        vector<Node*> update(MAX_LEVEL + 1, nullptr);
        Node* x = header;
        for (int i = current_level; i >= 0; i--) {
            while (x->forward[i] && x->forward[i]->key < key)
                x = x->forward[i];
            update[i] = x;
        }

        x = x->forward[0];
        if (!x || x->key != key) return false;

        for (int i = 0; i <= current_level; i++) {
            if (update[i]->forward[i] != x) continue;
            update[i]->forward[i] = x->forward[i];
        }

        delete x;

        while (current_level > 0 && !header->forward[current_level])
            current_level--;

        capacity--;
        updateMaxLevel();
        return true;
    }

    Node* find(int key) {
        if (capacity == 0) return nullptr;
        Node* x = header;
        for (int i = current_level; i >= 0; i--) {
            while (x->forward[i] && x->forward[i]->key < key)
                x = x->forward[i];
        }
        x = x->forward[0];
        if (x && x->key == key)
            return x;
        return nullptr;
    }

    void clear() {
        Node* x = header->forward[0];
        while (x) {
            Node* next = x->forward[0];
            delete x;
            x = next;
        }
        header->forward.assign(MAX_LEVEL + 1, nullptr); 
        current_level = 0;
        capacity = 0;
    }


    SkipList* clone() {
        SkipList* newList = new SkipList(MAX_LEVEL, P, level_mode, max_level_mode);
        Node* x = header->forward[0];
        while (x) {
            newList->insert(x->key, x->value);
            x = x->forward[0];
        }
        return newList;
    }

    void display() {
        cout << "SkipList size=" << capacity
            << ", current_level=" << current_level
            << ", max_level=" << MAX_LEVEL << endl;
        for (int i = current_level; i >= 0; i--) {
            Node* x = header->forward[i];
            cout << "Level " << i << ": ";
            while (x) {
                cout << "(" << x->key << ":" << x->value << ") ";
                x = x->forward[i];
            }
            cout << endl;
        }
    }
};

int main() {
    SetConsoleOutputCP(1251); 
    SetConsoleCP(1251);
    srand((unsigned)time(nullptr));

    cout << "\nСтворення SkipList\n";
    int maxL;
    double p;
    cout << "Введіть початковий MaxLevel (наприклад, 4): ";
    cin >> maxL;
    cout << "Введіть P (0..1, за замовчуванням 0.5): ";
    if (!(cin >> p)) p = 0.5;

    cout << "Оберіть режим LevelMode:\n 0 = RANDOM\n 1 = DETERMINISTIC\n";
    int mode; cin >> mode;
    LevelMode lm = (mode == 1 ? LEVEL_DETERMINISTIC : LEVEL_RANDOM);

    cout << "Оберіть режим MaxLevelMode:\n 0 = FIXED\n 1 = UNBOUNDED\n 2 = FUNCTION_OF_N\n";
    int mm; cin >> mm;
    MaxLevelMode mmax = (mm == 0 ? LEVEL_FIXED : (mm == 1 ? LEVEL_UNBOUNDED : FUNCTION_OF_N));

    SkipList list(maxL, p, lm, mmax);

    int choice;
    do {
        cout << "\n===== МЕНЮ =====\n";
        cout << "1. Додати елемент\n";
        cout << "2. Видалити елемент\n";
        cout << "3. Знайти елемент\n";
        cout << "4. Вивести SkipList\n";
        cout << "5. Очистити SkipList\n";
        cout << "6. Створити копію SkipList\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            int key, value;
            cout << "Введіть ключ і значення: ";
            cin >> key >> value;
            cout << (list.insert(key, value) ? "Елемент додано" : "Ключ вже існує") << endl;
            break;
        }
        case 2: {
            int key;
            cout << "Введіть ключ для видалення: ";
            cin >> key;
            cout << (list.remove(key) ? "Елемент видалено" : "Не знайдено") << endl;
            break;
        }
        case 3: {
            int key;
            cout << "Введіть ключ для пошуку: ";
            cin >> key;
            Node* found = list.find(key);
            if (found)
                cout << "Значення: " << found->value << endl;
            else
                cout << "Елемент не знайдено\n";
            break;
        }
        case 4:
            list.display();
            break;
        case 5:
            list.clear();
            cout << "SkipList очищено\n";
            break;
        case 6: {
            SkipList* clone = list.clone();
            cout << "Копія створена:\n";
            clone->display();
            delete clone;
            break;
        }
        case 0:
            cout << "Вихід з програми...\n";
            break;
        default:
            cout << "Невірний вибір!\n";
        }
    } while (choice != 0);

    return 0;
}
