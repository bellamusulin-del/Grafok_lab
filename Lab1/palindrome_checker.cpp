#include <iostream>
#include <string>
#include <chrono>

using namespace std;

const int MAX_SIZE = 100;

// ------------------------------------------------------------
// Segédfüggvények
// ------------------------------------------------------------
bool isAlphaNumeric(char character) {
    bool isLowerLetter = character >= 'a' && character <= 'z';
    bool isUpperLetter = character >= 'A' && character <= 'Z';
    bool isDigit = character >= '0' && character <= '9';
    return isLowerLetter || isUpperLetter || isDigit;
}

char toLowerCharacter(char character) {
    if (character >= 'A' && character <= 'Z') {
        return character + ('a' - 'A');
    }
    return character;
}

// ------------------------------------------------------------
// A FELADAT: Statikus Verem + Dinamikus Sor
// ------------------------------------------------------------
class StaticStack {
private:
    char stack_data[MAX_SIZE];
    int top_index;
public:
    StaticStack() {
        top_index = -1;
    }
    bool push(char character) {
        if (top_index >= MAX_SIZE - 1) return false;
        stack_data[++top_index] = character;
        return true;
    }
    char pop() {
        if (isEmpty()) return '\0';
        return stack_data[top_index--];
    }
    bool isEmpty() {
        return top_index == -1;
    }
};

struct QueueNode {
    char data;
    QueueNode* next_node;
    QueueNode(char character) {
        data = character;
        next_node = nullptr;
    }
};

class DynamicQueue {
private:
    QueueNode* front_node;
    QueueNode* rear_node;
public:
    DynamicQueue() {
        front_node = nullptr;
        rear_node = nullptr;
    }
    void enqueue(char character) {
        QueueNode* new_node = new QueueNode(character);
        if (rear_node == nullptr) {
            front_node = new_node;
            rear_node = new_node;
            return;
        }
        rear_node->next_node = new_node;
        rear_node = new_node;
    }
    char dequeue() {
        if (isEmpty()) return '\0';
        char removed_character = front_node->data;
        QueueNode* temp = front_node;
        front_node = front_node->next_node;
        if (front_node == nullptr) {
            rear_node = nullptr;
        }
        delete temp;
        return removed_character;
    }
    bool isEmpty() {
        return front_node == nullptr;
    }
};

// ------------------------------------------------------------
// B FELADAT: Dinamikus Verem + Statikus Sor
// ------------------------------------------------------------
struct StackNode {
    char data;
    StackNode* next_node;
    StackNode(char character) {
        data = character;
        next_node = nullptr;
    }
};

class DynamicStack {
private:
    StackNode* top_node;
public:
    DynamicStack() {
        top_node = nullptr;
    }
    void push(char character) {
        StackNode* new_node = new StackNode(character);
        new_node->next_node = top_node;
        top_node = new_node;
    }
    char pop() {
        if (isEmpty()) return '\0';
        char removed_character = top_node->data;
        StackNode* temp = top_node;
        top_node = top_node->next_node;
        delete temp;
        return removed_character;
    }
    bool isEmpty() {
        return top_node == nullptr;
    }
};

class StaticQueue {
private:
    char queue_data[MAX_SIZE];
    int front_index;
    int rear_index;
    int element_count;
public:
    StaticQueue() {
        front_index = 0;
        rear_index = 0;
        element_count = 0;
    }
    bool enqueue(char character) {
        if (element_count >= MAX_SIZE) return false;
        queue_data[rear_index] = character;
        rear_index = (rear_index + 1) % MAX_SIZE;
        element_count++;
        return true;
    }
    char dequeue() {
        if (isEmpty()) return '\0';
        char removed_character = queue_data[front_index];
        front_index = (front_index + 1) % MAX_SIZE;
        element_count--;
        return removed_character;
    }
    bool isEmpty() {
        return element_count == 0;
    }
};

int main() {
    // Szöveg bekérése
    string input_text;
    cout << "Adj meg egy szot / mondatot: ";
    getline(cin, input_text);
    cout << "Beolvasott szoveg: " << input_text << endl;

    auto start_time = chrono::high_resolution_clock::now();

    StaticStack stack_a;
    DynamicQueue queue_a;
    DynamicStack stack_b;
    StaticQueue queue_b;

    int clean_length = 0;
    for (char current_character : input_text) {
        if (isAlphaNumeric(current_character)) {
            char clean_character = toLowerCharacter(current_character);
            clean_length++;

            stack_a.push(clean_character);
            queue_a.enqueue(clean_character);

            stack_b.push(clean_character);
            queue_b.enqueue(clean_character);
        }
    }

    int target_cycles = clean_length / 2;

    // A eset ellenorzese
    int loop_count_a = 0;
    bool is_palindrome_a = true;
    while (loop_count_a < target_cycles && !stack_a.isEmpty() && !queue_a.isEmpty()) {
        loop_count_a++;
        char char_from_stack = stack_a.pop();
        char char_from_queue = queue_a.dequeue();
        if (char_from_stack != char_from_queue) {
            is_palindrome_a = false;
            break;
        }
    }

    // B eset ellenorzese
    int loop_count_b = 0;
    bool is_palindrome_b = true;
    while (loop_count_b < target_cycles && !stack_b.isEmpty() && !queue_b.isEmpty()) {
        loop_count_b++;
        char char_from_stack = stack_b.pop();
        char char_from_queue = queue_b.dequeue();
        if (char_from_stack != char_from_queue) {
            is_palindrome_b = false;
            break;
        }
    }

    auto end_time = chrono::high_resolution_clock::now();
    auto elapsed_microseconds = chrono::duration_cast<chrono::microseconds>(end_time - start_time).count();

    cout << endl << "--- Eredmenyek ---" << endl;
    cout << "A) eset (Statikus Verem + Dinamikus Sor): " << (is_palindrome_a ? "Palindrom!" : "Nem palindrom!") << endl;
    cout << "   - Elvegzett osszehasonlitasok szama (Ciklusok): " << loop_count_a << endl;
    cout << "B) eset (Dinamikus Verem + Statikus Sor): " << (is_palindrome_b ? "Palindrom!" : "Nem palindrom!") << endl;
    cout << "   - Elvegzett osszehasonlitasok szama (Ciklusok): " << loop_count_b << endl << endl;
    cout << "Mert futasi ido: " << elapsed_microseconds << " mikroszekundum (us)" << endl;

    return 0;
}