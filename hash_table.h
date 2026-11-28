
#pragma once
#include<string>
using namespace std;

template<class T>
class HashTable {
    private:
        struct Node {
            T data;
            Node *next;

            Node(T value) : data(value), next(nullptr) {}
        };

        Node **table;
        int capacity, size;
        string (*getKey)(const T&);

        int hashFunction(string key) const {
            unsigned long long hash = 0;
            for (char c : key)
                hash = (hash * 31 + (int)c) % capacity;
            return hash;
        }

        void resize() {
            int oldCapacity = capacity;
            Node **oldTable = table;

            capacity = capacity * 2 + 1;
            table = new Node*[capacity]();

            for (int i = 0; i < oldCapacity; i++) {
                Node *p = oldTable[i];

                while (p) {
                    Node *q = p->next;
                    int idx = hashFunction(getKey(p->data));

                    p->next = table[idx];
                    table[idx] = p;

                    p = q;
                }
            }

            delete[] oldTable;
        }

    public:
        HashTable(string (*key)(const T&), int cap = 1067)
            : capacity(cap), size(0), getKey(key) {
            table = new Node*[capacity]();
        }

        ~HashTable() {
            clear();
            delete[] table;
        }

        HashTable(const HashTable&) = delete;
        HashTable& operator = (const HashTable&) = delete;

        int getSize() const { return size; }
        bool empty() const { return size == 0; }

        T* find(string key) {
            int idx = hashFunction(key);
            Node *p = table[idx];

            while (p) {
                if (getKey(p->data) == key) return &p->data;
                p = p->next;
            }

            return nullptr;
        }

        const T* find(string key) const {
            int idx = hashFunction(key);
            Node *p = table[idx];

            while (p) {
                if (getKey(p->data) == key) return &p->data;
                p = p->next;
            }

            return nullptr;
        }

        bool insert(T value) {
            string key = getKey(value);
            if (key.empty() || find(key)) return 0;

            int idx = hashFunction(key);
            Node *p = new Node(value);

            p->next = table[idx];
            table[idx] = p;
            size++;

            if (size * 4 > capacity * 3) resize();
            return 1;
        }

        bool update(T value) {
            string key = getKey(value);
            T *p = find(key);

            if (!p) return 0;
            *p = value;
            return 1;
        }

        bool erase(string key) {
            int idx = hashFunction(key);
            Node *p = table[idx], *pre = nullptr;

            while (p) {
                if (getKey(p->data) == key) {
                    if (pre) pre->next = p->next;
                    else table[idx] = p->next;

                    delete p;
                    size--;
                    return 1;
                }

                pre = p;
                p = p->next;
            }

            return 0;
        }

        void clear() {
            for (int i = 0; i < capacity; i++) {
                Node *p = table[i];

                while (p) {
                    Node *q = p->next;
                    delete p;
                    p = q;
                }

                table[i] = nullptr;
            }

            size = 0;
        }

        template<class F>
        void forEach(F func) {
            for (int i = 0; i < capacity; i++) {
                Node *p = table[i];

                while (p) {
                    func(p->data);
                    p = p->next;
                }
            }
        }

        template<class F>
        void forEach(F func) const {
            for (int i = 0; i < capacity; i++) {
                Node *p = table[i];

                while (p) {
                    func(p->data);
                    p = p->next;
                }
            }
        }
};
