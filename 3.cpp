#include <iostream>
#include <string>

using namespace std;

// Base class Shape
class Shape {
protected:
    string name;
    string color;
    
public:
    // Constructor
    Shape(const string& shapeName, const string& shapeColor) 
        : name(shapeName), color(shapeColor) {
        cout << "Shape constructor called for " << name << endl;
    }
    
    // Virtual destructor (important for proper cleanup in inheritance)
    virtual ~Shape() {
        cout << "Shape destructor called for " << name << endl;
    }
    
    // Virtual methods (can be overridden by derived classes)
    virtual double calculateArea() const {
        cout << "Base Shape area calculation (generic)" << endl;
        return 0.0;
    }
    
    virtual double calculatePerimeter() const {
        cout << "Base Shape perimeter calculation (generic)" << endl;
        return 0.0;
    }
    
    // Non-virtual methods (common to all shapes)
    void displayInfo() const {
        cout << "Shape: " << name << ", Color: " << color << endl;
    }
    
    string getName() const {
        return name;
    }
    
    string getColor() const {
        return color;
    }
    
    void setColor(const string& newColor) {
        color = newColor;
        cout << "Color changed to " << newColor << " for " << name << endl;
    }
};

// Derived class Rectangle
class Rectangle : public Shape {
private:
    double length;
    double width;
    
public:
    // Constructor
    Rectangle(const string& rectName, const string& rectColor, double len, double wid)
        : Shape(rectName, rectColor), length(len), width(wid) {
        cout << "Rectangle constructor called for " << rectName << endl;
    }
    
    // Destructor
    ~Rectangle() {
        cout << "Rectangle destructor called for " << name << endl;
    }
    
    // Override virtual methods from base class
    double calculateArea() const override {
        double area = length * width;
        cout << "Rectangle area calculation: " << length << " × " << width << " = " << area << endl;
        return area;
    }
    
    double calculatePerimeter() const override {
        double perimeter = 2 * (length + width);
        cout << "Rectangle perimeter calculation: 2 × (" << length << " + " << width << ") = " << perimeter << endl;
        return perimeter;
    }
    
    // Additional methods specific to Rectangle
    double getLength() const {
        return length;
    }
    
    double getWidth() const {
        return width;
    }
    
    void setDimensions(double len, double wid) {
        if (len > 0 && wid > 0) {
            length = len;
            width = wid;
            cout << "Dimensions updated: length = " << length << ", width = " << width << endl;
        } else {
            cout << "Invalid dimensions! Length and width must be positive." << endl;
        }
    }
    
    bool isSquare() const {
        return length == width;
    }
    
    // Override displayInfo to include rectangle-specific information
    void displayInfo() const {
        Shape::displayInfo();  // Call base class method
        cout << "  Type: Rectangle" << endl;
        cout << "  Length: " << length << ", Width: " << width << endl;
        cout << "  Is Square: " << (isSquare() ? "Yes" : "No") << endl;
    }
};

// Additional derived class Circle to show extensibility
class Circle : public Shape {
private:
    double radius;
    
public:
    Circle(const string& circleName, const string& circleColor, double rad)
        : Shape(circleName, circleColor), radius(rad) {
        cout << "Circle constructor called for " << circleName << endl;
    }
    
    ~Circle() {
        cout << "Circle destructor called for " << name << endl;
    }
    
    double calculateArea() const override {
        double area = M_PI * radius * radius;
        cout << "Circle area calculation: π × " << radius << "² = " << area << endl;
        return area;
    }
    
    double calculatePerimeter() const override {
        double perimeter = 2 * M_PI * radius;
        cout << "Circle perimeter calculation: 2 × π × " << radius << " = " << perimeter << endl;
        return perimeter;
    }
    
    double getRadius() const {
        return radius;
    }
    
    void setRadius(double rad) {
        if (rad > 0) {
            radius = rad;
            cout << "Radius updated to " << radius << endl;
        } else {
            cout << "Invalid radius! Must be positive." << endl;
        }
    }
    
    void displayInfo() const {
        Shape::displayInfo();
        cout << "  Type: Circle" << endl;
        cout << "  Radius: " << radius << endl;
    }
};

int main() {
    cout << "=== Q3: Single Inheritance Demonstration ===" << endl;
    
    cout << "\n--- Creating Rectangle object ---" << endl;
    Rectangle rect("My Rectangle", "Blue", 5.0, 3.0);
    
    cout << "\n--- Rectangle operations ---" << endl;
    rect.displayInfo();
    cout << "\nCalculating area and perimeter:" << endl;
    double area = rect.calculateArea();
    double perimeter = rect.calculatePerimeter();
    
    cout << "\n--- Modifying rectangle ---" << endl;
    rect.setDimensions(6.0, 6.0);
    rect.displayInfo();
    cout << "Is square: " << (rect.isSquare() ? "Yes" : "No") << endl;
    
    cout << "\n--- Creating Circle object ---" << endl;
    Circle circle("My Circle", "Red", 4.0);
    
    cout << "\n--- Circle operations ---" << endl;
    circle.displayInfo();
    cout << "\nCalculating area and perimeter:" << endl;
    circle.calculateArea();
    circle.calculatePerimeter();
    
    cout << "\n--- Demonstrating polymorphism ---" << endl;
    Shape* shapes[] = {&rect, &circle};
    
    cout << "\nPolymorphic behavior:" << endl;
    for (int i = 0; i < 2; i++) {
        cout << "\nShape " << (i + 1) << ":" << endl;
        shapes[i]->displayInfo();
        cout << "Area: " << shapes[i]->calculateArea() << endl;
        cout << "Perimeter: " << shapes[i]->calculatePerimeter() << endl;
    }
    
    cout << "\n--- Changing colors ---" << endl;
    rect.setColor("Green");
    circle.setColor("Yellow");
    
    cout << "\n--- Final display ---" << endl;
    rect.displayInfo();
    cout << endl;
    circle.displayInfo();
    
    cout << "\n=== Explanation ===" << endl;
    cout << "Inheritance is preferred over writing separate classes because:" << endl;
    cout << "1. Code Reusability: Common properties (name, color) and methods are defined once" << endl;
    cout << "2. Polymorphism: All shapes can be treated uniformly through Shape* pointers" << endl;
    cout << "3. Extensibility: New shapes (Circle) can be added easily by inheriting from Shape" << endl;
    cout << "4. Maintainability: Changes to common functionality only need to be made in Shape class" << endl;
    cout << "5. Hierarchical Organization: Reflects real-world 'is-a' relationships" << endl;
    cout << "6. Virtual Functions: Enable runtime polymorphism and proper method overriding" << endl;
    
    return 0;
}
