#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <windows.h>
#include <cstring>
#include <cstdlib>
#include <ctime>
using namespace std;

#define uint unsigned int

class String {
    char* text = nullptr;
    uint length = 0;
    uint capacity = 80;

    void ensure_capacity(uint n_cap)
    {
        if (n_cap <= capacity)
            return;

        uint new_cap = capacity * 2;
        if (new_cap < n_cap)
            new_cap = n_cap + 10;

        char* temp = new char[new_cap];

        if (text != nullptr) {
            strcpy(temp, text);
        }

        delete[] text;
        text = temp;
        capacity = new_cap;
    }

public:
    String() : String("", 80) {}

    String(const char* text) : String(text, 80) {}

    String(uint capacity) : String("", capacity) {}

    String(const String& original) : String(original.text, original.capacity) {}

    String(const char* text, uint capacity) {
        set_string(text, capacity);
    }
    ~String() {
        if (text != nullptr) {
            delete[] text;
            text = nullptr;
        }
    }
    String get_string() const {
        String copy = text;
        return copy;
    }
    String& operator=(const String& other)
    {
        if (this == &other)
            return *this;

        delete[] text;

        length = other.length;
        capacity = other.capacity;

        text = new char[capacity];

        strcpy(text, other.text);

        return *this;
    }
    void trim_to_size() {
        capacity = length + 1;
        char* temp = new char[capacity];
        strcpy(temp, text);
        delete[] text;
        text = temp;
    }
    void append(const char* s) {
        uint add_l = strlen(s);
        ensure_capacity(length + add_l + 1);

        for (uint i = 0; i < add_l; i++) {
            text[length + i] = s[i];
        }
        length += add_l;
        text[length] = NULL;
    }
    void prepend(const char* s) {
        uint add_l = strlen(s);
        ensure_capacity(length + add_l + 1);

        for (int i = length; i >= 0; i--) {
            text[i + add_l] = text[i];
        }
        for (uint i = 0; i < add_l; i++) {
            text[i] = s[i];
        }
        length += add_l;
    }
    void insert(const char* s, int position) {
        if (position > length) {
            position = length;
        }
        int add_l = strlen(s);
        ensure_capacity(length + add_l + 1);
        for (int i = length; i >= (int)position; i--) {
            text[i + add_l] = text[i];
        }
        for (int i = 0; i < add_l; i++) {
            text[position + i] = s[i];
        }
        length += add_l;
    }
    void insert(char ch, uint position) {
        if (position > length) position = length;
        ensure_capacity(length + 2);

        for (int i = length; i >= (int)position; i--) {
            text[i + 1] = text[i];
        }
        text[position] = ch;
        length++;
    }
    void set_string(const char* text, uint capacity = 80) {
        length = strlen(text);

        if (capacity <= length)
            capacity = length + 1;
        this->capacity = capacity;
        delete[] this->text;
        this->text = new char[capacity];
        strcpy_s(this->text, length + 1, text);
    }
    int get_length() const {
        return length;
    }
    int get_capacity() const {
        return capacity;
    }
    void erase_at(uint index) {
        if (index >= length) return;
        for (uint i = index; i < length; i++) {
            text[i] = text[i + 1];
        }
        length--;
    }
    bool remove(char ch) {
        int idx = index_of(ch);
        if (idx == -1) return false;
        erase_at((uint)idx);
        return true;
    }
    int remove_all(char ch) {
        int removed = 0;
        for (uint i = 0; i < length; ) {
            if (text[i] == ch) {
                erase_at(i);
                removed++;
            }
            else {
                i++;
            }
        }
        return removed;
    }
    void pop_front() {
        if (length == 0) return;
        erase_at(0);
    }
    void pop_back() {
        if (length == 0) return;
        length--;
        text[length] = NULL;
    }
    bool is_empty() const { return length == 0; }
    int index_of(char ch) const {
        for (uint i = 0; i < length; i++) {
            if (text[i] == ch) return i;
        }
        return -1;
    }
    int index_of(const char* s) const {
        uint s_l = strlen(s);
        if (s_l == 0) return 0;
        if (s_l > length) return -1;

        for (uint i = 0; i <= length - s_l; i++) {
            bool found = true;
            for (uint j = 0; j < s_l; j++) {
                if (text[i + j] != s[j]) {
                    found = false;
                    break;
                }
            }
            if (found) return i;
        }
        return -1;
    }
    int last_index_of(char ch) const {
        for (int i = length - 1; i >= 0; i--) {
            if (text[i] == ch) return i;
        }
        return -1;
    }
    int last_index_of(const char* s) const {
        int s_l = strlen(s);
        if (s_l == 0) return length;
        for (int i = length - s_l; i >= 0; i--) {
            bool found = true;
            for (int j = 0; j < s_l; j++) {
                if (text[i + j] != s[j]) {
                    found = false;
                    break;
                }
            }
            if (found) return i;
        }
        return -1;
    }
    char get_at(uint index) const {
        if (index >= length) return NULL;
        return text[index];
    }
    void reverse() {
        for (uint i = 0; i < length / 2; i++) {
            char temp = text[i];
            text[i] = text[length - 1 - i];
            text[length - 1 - i] = temp;
        }
    }
    void sort_up() {
        for (uint i = 0; i < length - 1; i++) {
            for (uint j = i + 1; j < length; j++) {
                if (text[i] > text[j]) {
                    char temp = text[i];
                    text[i] = text[j];
                    text[j] = temp;
                }
            }
        }
    }
    void sort_down() {
        for (uint i = 0; i < length - 1; i++) {
            for (uint j = i + 1; j < length; j++) {
                if (text[i] < text[j]) {
                    char temp = text[i];
                    text[i] = text[j];
                    text[j] = temp;
                }
            }
        }
    }
    void shuffle() {
        for (uint i = length - 1; i > 0; i--) {
            uint j = rand() % (i + 1);
            char temp = text[i];
            text[i] = text[j];
            text[j] = temp;
        }
    }
    void random_fill(char from = 'a', char to = 'z') {
        if (from > to) return;
        for (uint i = 0; i < length; i++) {
            text[i] = from + rand() % (to - from + 1);
        }
    }
    bool equals(const String& other) const {
        if (length != other.length) return false;
        for (uint i = 0; i < length; i++) {
            if (text[i] != other.text[i]) return false;
        }
        return true;
    }
    String clone() const {
        return String(text, capacity);
    }
    void clear() {
        text[0] = 0;
        length = 0;
    }
    void shrink_to_fit() {
        if (length + 1 <= capacity) {
            return;
        }
        capacity = length + 1;
        char* temp = new char[capacity];
        strcpy_s(temp, capacity, text);
        delete[] text;
        text = temp;
    }
    void print() const {
        cout << "Рядок тексту: " << text << "\n";
        cout << "Довжина: " << length << "\n";
        cout << "Резервна пам'ять: " << capacity << "\n";
    }
};
int main() {
    srand((unsigned int)time(nullptr));
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    String a;
    a.print();
    String b("Alex");
    b.print();
    /*додавання*/
    b.append(" love WinRar!");
    b.print();
    b.prepend("I think: ");
    b.print();
    b.insert("!", -1);
    b.print();
    /*видалення*/
    b.erase_at(0);
    b.print();
    b.remove('!');
    b.print();
    b.append("rrrrrr");
    b.print();
    b.remove_all('r');
    b.print();
    b.pop_front();
    b.print();
    b.pop_back();
    b.print();
    /*пошук*/
    cout << "Індекс l перш: " << b.index_of('l') << "\n";
    cout << "Індекс r ост: " << b.last_index_of('r') << "\n";
    cout << "get_at(5): " << b.get_at(5) << "\n";
    /*рандомка*/
    b.reverse();
    b.print();
    b.shuffle();
    b.print();
    b.random_fill('w', 'r');
    b.print();
    /*сорт*/
    b.sort_up();
    b.print();
    b.sort_down();
    b.print();
    String c(75);
    c.print();
    String d("Alex", 20);
    d.print();
    String e = d;
    e.print();
    String f(100);
    f.print();
    String g;
    g.print();
    //тест
    cout << "Пустота 1: " << b.is_empty() << "\n";
    cout << "Пустота 2: " << g.is_empty() << "\n";
    g = String("Parapa-pa-pa");
    g.print();
    String g2 = g.clone();
    cout << "Клон: " << g.equals(g2) << "\n";
    String fr(1);
    fr.clear();
    cout << "Очищення: " << fr.is_empty() << "\n";
    fr.pop_back();
    fr.pop_front();
    fr.print();
    return 0;
}