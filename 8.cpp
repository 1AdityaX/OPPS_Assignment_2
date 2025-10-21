#include <iostream>
#include <string>

using namespace std;

// Base class for demonstrating function overriding
class Animal {
protected:
    string name;
    int age;
    
public:
    Animal(const string& animalName, int animalAge) 
        : name(animalName), age(animalAge) {
        cout << "Animal constructor called for " << name << endl;
    }
    
    virtual ~Animal() {
        cout << "Animal destructor called for " << name << endl;
    }
    
    // Virtual function - can be overridden
    virtual void makeSound() const {
        cout << name << " makes a generic animal sound." << endl;
    }
    
    // Virtual function - can be overridden
    virtual void move() const {
        cout << name << " moves in a generic way." << endl;
    }
    
    // Non-virtual function - cannot be overridden (but can be hidden)
    void eat() const {
        cout << name << " is eating." << endl;
    }
    
    // Function overloading examples
    void displayInfo() const {
        cout << "Animal: " << name << ", Age: " << age << endl;
    }
    
    void displayInfo(bool showDetails) const {
        cout << "=== Animal Details ===" << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Type: Generic Animal" << endl;
    }
    
    void displayInfo(const string& prefix) const {
        cout << prefix << " " << name << " (age " << age << ")" << endl;
    }
    
    void displayInfo(int times) const {
        for (int i = 0; i < times; i++) {
            cout << "Animal: " << name << " (display " << (i + 1) << ")" << endl;
        }
    }
    
    // Getters
    string getName() const { return name; }
    int getAge() const { return age; }
};

// Derived class demonstrating function overriding
class Dog : public Animal {
private:
    string breed;
    
public:
    Dog(const string& dogName, int dogAge, const string& dogBreed)
        : Animal(dogName, dogAge), breed(dogBreed) {
        cout << "Dog constructor called for " << name << endl;
    }
    
    ~Dog() {
        cout << "Dog destructor called for " << name << endl;
    }
    
    // Override virtual functions
    void makeSound() const override {
        cout << name << " barks: Woof! Woof!" << endl;
    }
    
    void move() const override {
        cout << name << " runs on four legs." << endl;
    }
    
    // Override non-virtual function (hiding, not overriding)
    void eat() const {
        cout << name << " eats dog food from a bowl." << endl;
    }
    
    // Function overloading in derived class
    void displayInfo() const {
        cout << "Dog: " << name << ", Age: " << age << ", Breed: " << breed << endl;
    }
    
    void displayInfo(bool showDetails) const {
        cout << "=== Dog Details ===" << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Breed: " << breed << endl;
        cout << "Type: Dog" << endl;
    }
    
    void displayInfo(const string& prefix) const {
        cout << prefix << " " << name << " (" << breed << " dog, age " << age << ")" << endl;
    }
    
    // Dog-specific methods
    void wagTail() const {
        cout << name << " wags its tail happily!" << endl;
    }
    
    void fetch() const {
        cout << name << " fetches the ball." << endl;
    }
    
    string getBreed() const { return breed; }
};

// Another derived class
class Cat : public Animal {
private:
    string color;
    
public:
    Cat(const string& catName, int catAge, const string& catColor)
        : Animal(catName, catAge), color(catColor) {
        cout << "Cat constructor called for " << name << endl;
    }
    
    ~Cat() {
        cout << "Cat destructor called for " << name << endl;
    }
    
    // Override virtual functions
    void makeSound() const override {
        cout << name << " meows: Meow! Meow!" << endl;
    }
    
    void move() const override {
        cout << name << " walks gracefully on four legs." << endl;
    }
    
    // Override non-virtual function
    void eat() const {
        cout << name << " eats cat food delicately." << endl;
    }
    
    // Function overloading in derived class
    void displayInfo() const {
        cout << "Cat: " << name << ", Age: " << age << ", Color: " << color << endl;
    }
    
    void displayInfo(bool showDetails) const {
        cout << "=== Cat Details ===" << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Color: " << color << endl;
        cout << "Type: Cat" << endl;
    }
    
    // Cat-specific methods
    void purr() const {
        cout << name << " purrs contentedly." << endl;
    }
    
    void climb() const {
        cout << name << " climbs up the tree." << endl;
    }
    
    string getColor() const { return color; }
};

// Class demonstrating extensive function overloading
class Calculator {
public:
    // Overloaded add functions
    int add(int a, int b) const {
        cout << "Adding integers: " << a << " + " << b << " = " << (a + b) << endl;
        return a + b;
    }
    
    double add(double a, double b) const {
        cout << "Adding doubles: " << a << " + " << b << " = " << (a + b) << endl;
        return a + b;
    }
    
    string add(const string& a, const string& b) const {
        string result = a + b;
        cout << "Concatenating strings: \"" << a << "\" + \"" << b << "\" = \"" << result << "\"" << endl;
        return result;
    }
    
    // Overloaded multiply functions
    int multiply(int a, int b) const {
        cout << "Multiplying integers: " << a << " × " << b << " = " << (a * b) << endl;
        return a * b;
    }
    
    double multiply(double a, double b) const {
        cout << "Multiplying doubles: " << a << " × " << b << " = " << (a * b) << endl;
        return a * b;
    }
    
    // Overloaded display functions
    void display(int value) const {
        cout << "Integer value: " << value << endl;
    }
    
    void display(double value) const {
        cout << "Double value: " << value << endl;
    }
    
    void display(const string& value) const {
        cout << "String value: " << value << endl;
    }
    
    void display(int value, const string& label) const {
        cout << label << ": " << value << endl;
    }
    
    void display(double value, const string& label) const {
        cout << label << ": " << value << endl;
    }
};

int main() {
    cout << "=== Q8: Function Overloading and Overriding Demonstration ===" << endl;
    
    cout << "\n--- Function Overloading Demonstration (Compile-time Polymorphism) ---" << endl;
    Calculator calc;
    
    cout << "\nOverloaded add functions:" << endl;
    calc.add(5, 3);
    calc.add(5.5, 3.2);
    calc.add("Hello", " World");
    
    cout << "\nOverloaded multiply functions:" << endl;
    calc.multiply(4, 7);
    calc.multiply(4.5, 7.2);
    
    cout << "\nOverloaded display functions:" << endl;
    calc.display(42);
    calc.display(3.14159);
    calc.display("Polymorphism");
    calc.display(100, "Score");
    calc.display(98.5, "Percentage");
    
    cout << "\n--- Function Overriding Demonstration (Run-time Polymorphism) ---" << endl;
    
    // Create objects
    Animal animal("Generic Animal", 5);
    Dog dog("Buddy", 3, "Golden Retriever");
    Cat cat("Whiskers", 2, "Orange");
    
    cout << "\n--- Direct method calls ---" << endl;
    animal.makeSound();
    animal.move();
    animal.eat();
    
    dog.makeSound();
    dog.move();
    dog.eat();
    dog.wagTail();
    
    cat.makeSound();
    cat.move();
    cat.eat();
    cat.purr();
    
    cout << "\n--- Polymorphic behavior using pointers ---" << endl;
    Animal* animals[] = {&animal, &dog, &cat};
    
    for (int i = 0; i < 3; i++) {
        cout << "\nAnimal " << (i + 1) << ":" << endl;
        animals[i]->makeSound();  // Virtual function - runtime polymorphism
        animals[i]->move();        // Virtual function - runtime polymorphism
        animals[i]->eat();        // Non-virtual function - no polymorphism
    }
    
    cout << "\n--- Function Overloading in Base and Derived Classes ---" << endl;
    
    cout << "\nBase class overloading:" << endl;
    animal.displayInfo();
    animal.displayInfo(true);
    animal.displayInfo("Meet");
    animal.displayInfo(2);
    
    cout << "\nDerived class overloading:" << endl;
    dog.displayInfo();
    dog.displayInfo(true);
    dog.displayInfo("Meet");
    
    cat.displayInfo();
    cat.displayInfo(true);
    cat.displayInfo("Meet");
    
    cout << "\n--- Demonstrating hiding vs overriding ---" << endl;
    cout << "Calling eat() through base class pointer:" << endl;
    for (int i = 0; i < 3; i++) {
        cout << "Animal " << (i + 1) << ": ";
        animals[i]->eat();  // Calls base class eat() - no polymorphism
    }
    
    cout << "\nCalling eat() directly on derived objects:" << endl;
    dog.eat();  // Calls Dog's eat() - hiding
    cat.eat();  // Calls Cat's eat() - hiding
    
    cout << "\n--- Virtual vs Non-virtual functions ---" << endl;
    cout << "Virtual functions (makeSound, move): Resolved at runtime" << endl;
    cout << "Non-virtual functions (eat): Resolved at compile time" << endl;
    
    cout << "\n=== Explanation ===" << endl;
    cout << "Compile-time Polymorphism (Function Overloading):" << endl;
    cout << "1. Same function name, different parameters" << endl;
    cout << "2. Resolved at compile time based on argument types" << endl;
    cout << "3. Useful for providing multiple ways to call a function" << endl;
    cout << "4. Improves code readability and usability" << endl;
    cout << "5. Examples: Calculator.add(int, int) vs Calculator.add(double, double)" << endl;
    
    cout << "\nRun-time Polymorphism (Function Overriding):" << endl;
    cout << "1. Same function signature in base and derived classes" << endl;
    cout << "2. Resolved at runtime using virtual functions" << endl;
    cout << "3. Useful for implementing different behaviors in derived classes" << endl;
    cout << "4. Enables polymorphic behavior with base class pointers" << endl;
    cout << "5. Examples: Animal.makeSound() vs Dog.makeSound() vs Cat.makeSound()" << endl;
    
    cout << "\nWhen each is useful in real-world applications:" << endl;
    cout << "Compile-time Polymorphism:" << endl;
    cout << "- Mathematical operations with different data types" << endl;
    cout << "- Input/output operations with different formats" << endl;
    cout << "- Constructor overloading for flexible object creation" << endl;
    
    cout << "\nRun-time Polymorphism:" << endl;
    cout << "- GUI frameworks with different widget behaviors" << endl;
    cout << "- Game engines with different character types" << endl;
    cout << "- Plugin systems with different implementations" << endl;
    cout << "- Database drivers with different database types" << endl;
    
    return 0;
}
