#include <iostream>
#include <list>
#include <vector>
using namespace std;

// Key-value pair
struct KeyValuePair {
    int key;
    string value;

    KeyValuePair(int k, string v) : key(k), value(v) {}
};

// Hash Dictionary
class HashDictionary {
    int size;
    vector<list<KeyValuePair>> table;

    // Hash function
    int hashFunction(int key) {
        return key % size;
    }

public:
    // Constructor
    HashDictionary(int s) : size(s) {
        table.resize(size);
    }

    // Insert
    void insert(int key, string value) {
        int index = hashFunction(key);
        table[index].push_back(KeyValuePair(key, value));
    }

    // Delete
    void remove(int key) {
        int index = hashFunction(key);

        for (auto it = table[index].begin();
             it != table[index].end(); ++it) {

            if (it->key == key) {
                table[index].erase(it);
                cout << "Key deleted successfully\n";
                return;
            }
        }
        cout << "Key not found\n";
    }

    // Search
    string search(int key) {
        int index = hashFunction(key);

        for (auto kvp : table[index]) {
            if (kvp.key == key)
                return kvp.value;
        }
        return "Key not found";
    }

    // Display
    void print() {
        for (int i = 0; i < size; i++) {
            cout << "Bucket " << i << ": ";

            for (auto kvp : table[i]) {
                cout << "(" << kvp.key << ", "
                     << kvp.value << ") ";
            }
            cout << endl;
        }
    }
};

int main() {
    HashDictionary dictionary(10);
    int n, key, choice;
    string value;

    do {
        cout << "\n1. Insert";
        cout << "\n2. Delete";
        cout << "\n3. Search";
        cout << "\n4. Display";
        cout << "\n5. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter key: ";
                cin >> key;
                cout << "Enter value: ";
                cin >> value;
                dictionary.insert(key, value);
                break;

            case 2:
                cout << "Enter key: ";
                cin >> key;
                dictionary.remove(key);
                break;

            case 3:
                cout << "Enter key: ";
                cin >> key;
                cout << dictionary.search(key) << endl;
                break;

            case 4:
                dictionary.print();
                break;

            case 5:
                cout << "Exit\n";
                break;

            default:
                cout << "Invalid choice\n";
        }

    } while (choice != 5);

    return 0;
}