
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <cmath>

 // ============================================================================
 // PART 1, TASK 1: Base List, Stack, and Queue (Virtual Functions)
 // ============================================================================

 // Abstract Base Class for Data Structures
    class BaseList {
    protected:
        struct Node {
            int data;
            Node* next;
            Node(int d) : data(d), next(nullptr) {}
        };
        Node* head;

    public:
        BaseList() : head(nullptr) {}

        // Virtual destructor is REQUIRED when dealing with inheritance
        virtual ~BaseList() {
            while (head) {
                Node* temp = head;
                head = head->next;
                delete temp;
            }
        }

        // Pure virtual functions (makes this class abstract)
        virtual void push(int val) = 0; // Insert
        virtual int pop() = 0;          // Extract
        virtual void print() const = 0; // Display
};

// Stack implementation (LIFO - Last In, First Out)
class Stack : public BaseList {
public:
    void push(int val) override {
        Node* newNode = new Node(val);
        newNode->next = head;
        head = newNode;
    }

    int pop() override {
        if (!head) throw std::runtime_error("Stack is empty!");
        int val = head->data;
        Node* temp = head;
        head = head->next;
        delete temp;
        return val;
    }

    void print() const override {
        std::cout << "Stack (Top->Bottom): ";
        Node* curr = head;
        while (curr) {
            std::cout << curr->data << " ";
            curr = curr->next;
        }
        std::cout << "\n";
    }
};

// Queue implementation (FIFO - First In, First Out)
class Queue : public BaseList {
private:
    Node* tail;
public:
    Queue() : tail(nullptr) {}

    void push(int val) override {
        Node* newNode = new Node(val);
        if (!tail) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    int pop() override {
        if (!head) throw std::runtime_error("Queue is empty!");
        int val = head->data;
        Node* temp = head;
        head = head->next;
        if (!head) tail = nullptr; // If queue became empty
        delete temp;
        return val;
    }

    void print() const override {
        std::cout << "Queue (Front->Back): ";
        Node* curr = head;
        while (curr) {
            std::cout << curr->data << " ";
            curr = curr->next;
        }
        std::cout << "\n";
    }
};


// ============================================================================
// PART 1, TASK 2: Pet Hierarchy (Virtual Functions)
// ============================================================================

class Pet {
protected:
    std::string name;
    std::string trait;
public:
    Pet(const std::string& petName, const std::string& petTrait)
        : name(petName), trait(petTrait) {
    }

    virtual ~Pet() {} // Virtual destructor

    virtual void Sound() const = 0; // Pure virtual
    virtual void Type() const = 0;  // Pure virtual

    virtual void Show() const {
        std::cout << "Name: " << name << " | Trait: " << trait << "\n";
    }
};

class Dog : public Pet {
public:
    Dog(const std::string& n, const std::string& t) : Pet(n, t) {}
    void Sound() const override { std::cout << "Sound: Woof! Bark!\n"; }
    void Type() const override { std::cout << "Type: Dog\n"; }
};

class Cat : public Pet {
public:
    Cat(const std::string& n, const std::string& t) : Pet(n, t) {}
    void Sound() const override { std::cout << "Sound: Meow! Purr!\n"; }
    void Type() const override { std::cout << "Type: Cat\n"; }
};

class Parrot : public Pet {
public:
    Parrot(const std::string& n, const std::string& t) : Pet(n, t) {}
    void Sound() const override { std::cout << "Sound: Squawk! Hello!\n"; }
    void Type() const override { std::cout << "Type: Parrot\n"; }
};

class Hamster : public Pet {
public:
    Hamster(const std::string& n, const std::string& t) : Pet(n, t) {}
    void Sound() const override { std::cout << "Sound: Squeak squeak!\n"; }
    void Type() const override { std::cout << "Type: Hamster\n"; }
};


// ============================================================================
// PART 2, TASK 1: Employer Hierarchy (Abstract Class & Virtual Destructor)
// ============================================================================

class Employer {
public:
    virtual ~Employer() {
        // Virtual destructor ensures derived class destructors are called
    }

    // Pure virtual function
    virtual void Print() const = 0;
};

class President : public Employer {
public:
    void Print() const override {
        std::cout << "[President] Manages the entire company strategy.\n";
    }
};

class Manager : public Employer {
public:
    void Print() const override {
        std::cout << "[Manager] Oversees daily operations and teams.\n";
    }
};

class Worker : public Employer {
public:
    void Print() const override {
        std::cout << "[Worker] Executes specific technical or manual tasks.\n";
    }
};


// ============================================================================
// PART 2, TASK 2: Shapes Hierarchy (Abstract Class & Area Calculation)
// ============================================================================

class Shape {
public:
    virtual ~Shape() {}
    virtual double Area() const = 0; // Pure virtual
    virtual std::string GetName() const = 0;
};

class Rectangle : public Shape {
private:
    double width, height;
public:
    Rectangle(double w, double h) : width(w), height(h) {}
    double Area() const override { return width * height; }
    std::string GetName() const override { return "Rectangle"; }
};

class Circle : public Shape {
private:
    double radius;
public:
    Circle(double r) : radius(r) {}
    double Area() const override { return 3.14159 * radius * radius; }
    std::string GetName() const override { return "Circle"; }
};

class RightTriangle : public Shape {
private:
    double base, height;
public:
    RightTriangle(double b, double h) : base(b), height(h) {}
    double Area() const override { return 0.5 * base * height; }
    std::string GetName() const override { return "Right Triangle"; }
};

class Trapezoid : public Shape {
private:
    double a, b, height;
public:
    Trapezoid(double base1, double base2, double h) : a(base1), b(base2), height(h) {}
    double Area() const override { return ((a + b) / 2.0) * height; }
    std::string GetName() const override { return "Trapezoid"; }
};


// ============================================================================
// MAIN FUNCTION (Testing all tasks)
// ============================================================================
int main() {
    std::cout << "=== PART 1, TASK 1: STACK & QUEUE (BaseList) ===\n";
    BaseList* myStack = new Stack();
    myStack->push(10);
    myStack->push(20);
    myStack->push(30);
    myStack->print();
    std::cout << "Popped from Stack: " << myStack->pop() << "\n";
    myStack->print();

    BaseList* myQueue = new Queue();
    myQueue->push(10);
    myQueue->push(20);
    myQueue->push(30);
    myQueue->print();
    std::cout << "Popped from Queue: " << myQueue->pop() << "\n";
    myQueue->print();

    delete myStack;
    delete myQueue;

    std::cout << "\n=== PART 1, TASK 2: PETS ===\n";
    std::vector<Pet*> pets;
    pets.push_back(new Dog("Rex", "Very loyal"));
    pets.push_back(new Cat("Luna", "Sleeps 16 hours a day"));
    pets.push_back(new Parrot("Rio", "Talks constantly"));
    pets.push_back(new Hamster("Nibbles", "Runs in a wheel at night"));

    for (const auto& pet : pets) {
        pet->Type();
        pet->Show();
        pet->Sound();
        std::cout << "-------------------\n";
    }
    // Cleanup
    for (auto pet : pets) delete pet;


    std::cout << "\n=== PART 2, TASK 1: EMPLOYERS ===\n";
    std::vector<Employer*> staff;
    staff.push_back(new President());
    staff.push_back(new Manager());
    staff.push_back(new Worker());

    for (const auto& emp : staff) {
        emp->Print();
    }
    // Cleanup
    for (auto emp : staff) delete emp;


    std::cout << "\n=== PART 2, TASK 2: SHAPES ===\n";
    // Array of pointers to abstract class Shape
    Shape* shapes[4];
    shapes[0] = new Rectangle(5.0, 4.0);
    shapes[1] = new Circle(3.0);
    shapes[2] = new RightTriangle(3.0, 4.0);
    shapes[3] = new Trapezoid(2.0, 4.0, 5.0);

    for (int i = 0; i < 4; ++i) {
        std::cout << "Shape: " << shapes[i]->GetName()
            << " | Area: " << shapes[i]->Area() << "\n";
    }

    // Cleanup via Virtual Destructor
    for (int i = 0; i < 4; ++i) {
        delete shapes[i];
    }

    return 0;
}