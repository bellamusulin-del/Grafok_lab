# include <iostream>
# include <string>
# include <chrono> // Időméréshez használt könyvtár

// Segédfüggvények (írásjelek, szóközök kiszűrése, kisbetűssé alakítás)
bool is_alpha_numeric(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
}

char to_lower(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + ('a' - 'A');
    }
    return c;
}

# define MAX_SIZE 100


// A FELADAT: Statikus Verem & Dinamikus Sor

class StaticStack {
private:
    char data[MAX_SIZE];
    int topIdx;
public:
    StaticStack() : topIdx(-1) {}
    bool push(char c) {
        if (topIdx >= MAX_SIZE - 1) return false;
        data[++topIdx] = c;
        return true;
    }
    char pop() {
        if (isEmpty()) return '\\0';
        return data[topIdx--];
    }
    bool isEmpty() const {
        return topIdx == -1;
    }
};

struct QueueNode {
    char data;
    QueueNode* next;
    QueueNode(char c) : data(c), next(nullptr) {}
};

class DynamicQueue {
private:
    QueueNode* frontNode;
    QueueNode* rearNode;
public:
    DynamicQueue() : frontNode(nullptr), rearNode(nullptr) {}
    ~DynamicQueue() {
        while (!isEmpty()) {
            dequeue();
        }
    }
    void enqueue(char c) {
        QueueNode* temp = new QueueNode(c);
        if (rearNode == nullptr) {
            frontNode = rearNode = temp;
            return;
        }
        rearNode->next = temp;
        rearNode = temp;
    }
    char dequeue() {
        if (isEmpty()) return '\\0';
        QueueNode* temp = frontNode;
        char val = temp->data;
        frontNode = frontNode->next;
        if (frontNode == nullptr) {
            rearNode = nullptr;
        }
        delete temp;
        return val;
    }
    bool isEmpty() const {
        return frontNode == nullptr;
    }
};


// B FELADAT: Dinamikus Verem & Statikus Sor

struct StackNode {
    char data;
    StackNode* next;
    StackNode(char c) : data(c), next(nullptr) {}
};

class DynamicStack {
private:
    StackNode* topNode;
public:
    DynamicStack() : topNode(nullptr) {}
    ~DynamicStack() {
        while (!isEmpty()) {
            pop();
        }
    }
    void push(char c) {
        StackNode* temp = new StackNode(c);
        temp->next = topNode;
        topNode = temp;
    }
    char pop() {
        if (isEmpty()) return '\\0';
        StackNode* temp = topNode;
        char val = temp->data;
        topNode = topNode->next;
        delete temp;
        return val;
    }
    bool isEmpty() const {
        return topNode == nullptr;
    }
};

class StaticQueue {
private:
    char data[MAX_SIZE];
    int frontIdx;
    int rearIdx;
    int count;
public:
    StaticQueue() : frontIdx(0), rearIdx(0), count(0) {}
    bool enqueue(char c) {
        if (count >= MAX_SIZE) return false;
        data[rearIdx] = c;
        rearIdx = (rearIdx + 1) % MAX_SIZE;
        count++;
        return true;
    }
    char dequeue() {
        if (isEmpty()) return '\\0';
        char val = data[frontIdx];
        frontIdx = (frontIdx + 1) % MAX_SIZE;
        count--;
        return val;
    }
    bool isEmpty() const {
        return count == 0;
    }
};

int main() {
    std::string input;
    std::cout << "Adj meg egy szot / mondatot: ";
    if (!std::getline(std::cin, input)) {
        return 0;
    }

    // Időmérés indítása
    auto start_time = std::chrono::high_resolution_clock::now();

    // Adatszerkezetek inicializálása
    StaticStack stackA;
    DynamicQueue queueA;

    DynamicStack stackB;
    StaticQueue queueB;

    int cleanLength = 0;
    for (size_t i = 0; i < input.length(); ++i) {
        char c = input[i];
        if (is_alpha_numeric(c)) {
            char cleanChar = to_lower(c);
            cleanLength++;

            // A eset feltöltése
            stackA.push(cleanChar);
            queueA.enqueue(cleanChar);

            // B eset feltöltése
            stackB.push(cleanChar);
            queueB.enqueue(cleanChar);
        }
    }

    // Ellenőrzés - A eset (műveletszámlálóval)
    int loopCountA = 0;
    bool isPalindromeA = true;
    while (!stackA.isEmpty() && !queueA.isEmpty()) {
        loopCountA++;
        if (stackA.pop() != queueA.dequeue()) {
            isPalindromeA = false;
            break;
        }
    }

    // Ellenőrzés - B eset (műveletszámlálóval)
    int loopCountB = 0;
    bool isPalindromeB = true;
    while (!stackB.isEmpty() && !queueB.isEmpty()) {
        loopCountB++;
        if (stackB.pop() != queueB.dequeue()) {
            isPalindromeB = false;
            break;
        }
    }

    // Időmérés vége
    auto end_time = std::chrono::high_resolution_clock::now();
    auto elapsed_us = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time).count();

    std::cout << "\\n--- Eredmenyek ---\\n";
    std::cout << "A) eset (Statikus Verem + Dinamikus Sor): " << (isPalindromeA ? "Palindrom!" : "Nem palindrom!") << "\\n";
    std::cout << "   - Elvegzett osszehasonlitasok szama (Ciklusok): " << loopCountA << "\\n";

    std::cout << "B) eset (Dinamikus Verem + Statikus Sor): " << (isPalindromeB ? "Palindrom!" : "Nem palindrom!") << "\\n";
    std::cout << "   - Elvegzett osszehasonlitasok szama (Ciklusok): " << loopCountB << "\\n";

    std::cout << "\\n--- Teljesitmeny es Bonyolultsag ---\\n";
    std::cout << "Mert futasi ido: " << elapsed_us << " mikroszekundum (us)\\n";
    std::cout << "Hasznalt konyvtarak: <iostream>, <string>, <chrono>\\n";
    std::cout << "Elmeleti komplexitas:\\n";
    std::cout << "   - Idoigeny (Time Complexity): O(N) - ahol N a tiszta karakterek szama (linearis ellenorzes)\\n";
    std::cout << "   - Terigeny (Space Complexity): O(N) - a tarolt karakterek szama a veremben es sorban\\n";

    // Konzolos ablak nyitva tartása futás után
    std::cout << "\\nNyomj meg egy gombot a kilepeshez...";
    std::cin.get();

    return 0;
}