#include <iostream>
#include <unordered_map>               // Для хеш-таблиці, яка швидко шукає наступну літеру в дереві
#include <string>
#include <windows.h>
#include <fstream>

using namespace std;

//допоміжна функція для нормалізації тексту(переведення в нижній регістр)
string toLower(string str) {
    string res = "";
    for (unsigned char c : str) {
        if (c >= 'A' && c <= 'Z') res += (c + 32);             // Англійські А-Я
        else if (c >= 192 && c <= 223) res += (c + 32);        // Українські А-Я -> а-я
        else if (c == 178) res += 179;                         // І -> і
        else if (c == 170) res += 186;                         // Є -> є
        else if (c == 175) res += 191;                         // Ї -> ї
        else if (c == 165) res += 180;                         // Ґ -> ґ
        else res += c;                                         // Інші символи залишаємо як є
    }
    return res;
}

struct TrieNode {
    unordered_map<char, TrieNode*> children;
    bool isEndOfWord;

    TrieNode() {
        isEndOfWord = false;
    }
};

class Trie {
    private:
        TrieNode* root;      // вказівник на корінь
        
        void destroyTrie(TrieNode* node) {       //допоміжна функція для рекурсивного видалення
            if (node == nullptr) return;

            for (auto& pair : node->children) {
                destroyTrie(pair.second);        // рекурсивно викликаю видалення для дітей
            }

            delete node;                         // коли дітей видалено, видаляю сам корінь
        }

        void autocompleteHelper(TrieNode* node, string currentWord) {
            if (node->isEndOfWord) {
                cout << currentWord << endl;
            }
            for (auto& pair : node->children) {
                autocompleteHelper(pair.second, currentWord + pair.first);
            }

        }

    public:
        Trie() {                         // конструктор ініціалізує корінь 
            root = new TrieNode();        // створюю стартовий вузол 
        }
        ~Trie() {
            destroyTrie(root);
        }

    void insert(string word) {
            if (word == "") return;
            TrieNode* current = root;
            for (char ch : word) {
                if (current->children.count(ch) == 0) {
                    current->children[ch] = new TrieNode();     //літери немає. Створюємо новий вузол для неї
                }
                current = current->children[ch];      //переходимо на наступний вузол
            }
            current->isEndOfWord = true;
        }

    bool search(string word) {
        TrieNode* current = root;
        for (char ch : word) {
            if (current->children.count(ch) == 0) {
                return false;
            }
            current = current->children[ch];
        }
        return current->isEndOfWord;
    }

    bool startsWith(string prefix) {
        TrieNode* current = root;
        for (char ch : prefix) {
            if (current->children.count(ch) == 0) {
                return false;
            }
            current = current->children[ch];
        }
        return true;
    }

    void remove(string word) {
        TrieNode* current = root;
        for (char ch : word) {
            if (current->children.count(ch) == 0) {
                return;
            }
            current = current->children[ch];
        }
        current->isEndOfWord = false;
    }

    void autocomplete(string prefix) {
        TrieNode* current = root;
        for (char ch : prefix) {
            if (current->children.count(ch) == 0) {
                cout << "На жаль, слів з таким префіксом немає." << endl;
                return;
            }
            current = current->children[ch];
            
        }
        cout << "Знайдені варіанти:" << endl;
        autocompleteHelper(current, prefix);

    }

   
         
};



int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char repeat;
    do {
        Trie tree;
        bool isRunning = true;
        int choice;

        while (isRunning) {
            cout << "=== ГОЛОВНЕ МЕНЮ ===" << endl;
            cout << "1. Ввести власні слова до словника" << endl;
            cout << "2. Завантажити готовий словник" << endl;
            cout << "3. Знайти слова за їх початком (Підказки)" << endl;
            cout << "0. Вийти з програми" << endl;
            cout << "Оберіть дію: ";

            cin >> choice;

            switch (choice) {
                case 1: {
                    cout << "\nВводьте слова по одному. Щоб завершити, введіть 'stop':" << endl;
                    string word;
                    int count = 0;
                    ofstream outFile("dictionary.txt", ios::app);                    //відкриваємо файл для запису

                    while (true) {
                        cout << "> ";
                        cin >> word;
                        string normWord = toLower(word);
                        if (normWord == "stop") break;
                        tree.insert(normWord);
                        if (outFile.is_open()) outFile << normWord << endl;           //зберігаємо у файл
                        count++;
                    }
                    outFile.close();
                    cout << "Додано нових слів: " << count << endl;
                    break;
                }

                case 2: {
                    ifstream inFile("dictionary.txt");
                    if (inFile.is_open()) {
                        string word;
                        int count = 0;
                        while (inFile >> word) {
                            tree.insert(toLower(word));
                            count++;
                        }
                        inFile.close();
                        cout << "\nУспішно завантажено " << count << "слів з файлу 'dictionary.txt' " << endl;
                    }
                    else {
                        cout << "\nПомилка: Файл 'dictionary.txt' ще не існує. Спочатку додайте слова (Пункт 1)" << endl;
                    }
                    break;
                }

                case 3: {
                    string inputPrefix;
                    cout << "\nВведіть початок слова для пошуку: ";
                    cin >> inputPrefix;

                    string normPrefix = toLower(inputPrefix);

                    cout << "---------------------------------" << endl;
                    tree.autocomplete(inputPrefix);
                    cout << "---------------------------------" << endl;
                    break;
                }

                case 0: {
                    isRunning = false;
                    cout << "\nРобота завершена. Дякую!" << endl;
                    break;
                }

                default: {
                    cout << "\nНевідома команда. Спробуйте ще раз." << endl;
                    break;
                }

            }

            
        } 


        cout << "\nПерезапустити програму? (1 - Так, 0 - Ні): ";
        cin >> repeat;
    } while (repeat == '1');
    return 0;
}

