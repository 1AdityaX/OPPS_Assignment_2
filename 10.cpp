#include <iostream>
#include <string>

using namespace std;

// Abstract base class Shape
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
    
    // Virtual destructor (important for proper cleanup)
    virtual ~Shape() {
        cout << "Shape destructor called for " << name << endl;
    }
    
    // Pure virtual function - must be implemented by derived classes
    virtual double area() const = 0;
    
    // Pure virtual function - must be implemented by derived classes
    virtual double perimeter() const = 0;
    
    // Pure virtual function - must be implemented by derived classes
    virtual void displayInfo() const = 0;
    
    // Non-pure virtual function (can be overridden)
    virtual void draw() const {
        cout << "Drawing a generic " << name << " in " << color << " color." << endl;
    }
    
    // Non-pure virtual function
    virtual void resize(double factor) {
        cout << "Resizing " << name << " by factor " << factor << endl;
    }
    
    // Non-virtual function (common to all shapes)
    void setColor(const string& newColor) {
        color = newColor;
        cout << "Color changed to " << newColor << " for " << name << endl;
    }
    
    // Getters
    string getName() const { return name; }
    string getColor() const { return color; }
    
    // Pure virtual function for getting shape type
    virtual string getShapeType() const = 0;
};

// Concrete derived class Circle
class Circle : public Shape {
private:
    double radius;
    
public:
    // Constructor
    Circle(const string& circleName, const string& circleColor, double rad)
        : Shape(circleName, circleColor), radius(rad) {
        cout << "Circle constructor called for " << name << endl;
    }
    
    // Destructor
    ~Circle() {
        cout << "Circle destructor called for " << name << endl;
    }
    
    // Implementation of pure virtual functions
    double area() const override {
        double area = M_PI * radius * radius;
        cout << "Calculating circle area: π × " << radius << "² = " << area << endl;
        return area;
    }
    
    double perimeter() const override {
        double perimeter = 2 * M_PI * radius;
        cout << "Calculating circle perimeter: 2 × π × " << radius << " = " << perimeter << endl;
        return perimeter;
    }
    
    void displayInfo() const override {
        cout << "=== Circle Information ===" << endl;
        cout << "Name: " << name << endl;
        cout << "Type: " << getShapeType() << endl;
        cout << "Color: " << color << endl;
        cout << "Radius: " << radius << endl;
        cout << "Area: " << area() << endl;
        cout << "Perimeter: " << perimeter() << endl;
    }
    
    string getShapeType() const override {
        return "Circle";
    }
    
    // Override non-pure virtual function
    void draw() const override {
        cout << "Drawing a circle with radius " << radius << " in " << color << " color." << endl;
    }
    
    // Override resize function
    void resize(double factor) override {
        if (factor > 0) {
            radius *= factor;
            cout << "Circle resized. New radius: " << radius << endl;
        } else {
            cout << "Invalid resize factor!" << endl;
        }
    }
    
    // Circle-specific methods
    double getRadius() const { return radius; }
    
    void setRadius(double newRadius) {
        if (newRadius > 0) {
            radius = newRadius;
            cout << "Circle radius updated to " << radius << endl;
        } else {
            cout << "Invalid radius!" << endl;
        }
    }
    
    double getDiameter() const {
        return 2 * radius;
    }
};

// Concrete derived class Square
class Square : public Shape {
private:
    double sideLength;
    
public:
    // Constructor
    Square(const string& squareName, const string& squareColor, double side)
        : Shape(squareName, squareColor), sideLength(side) {
        cout << "Square constructor called for " << name << endl;
    }
    
    // Destructor
    ~Square() {
        cout << "Square destructor called for " << name << endl;
    }
    
    // Implementation of pure virtual functions
    double area() const override {
        double area = sideLength * sideLength;
        cout << "Calculating square area: " << sideLength << "² = " << area << endl;
        return area;
    }
    
    double perimeter() const override {
        double perimeter = 4 * sideLength;
        cout << "Calculating square perimeter: 4 × " << sideLength << " = " << perimeter << endl;
        return perimeter;
    }
    
    void displayInfo() const override {
        cout << "=== Square Information ===" << endl;
        cout << "Name: " << name << endl;
        cout << "Type: " << getShapeType() << endl;
        cout << "Color: " << color << endl;
        cout << "Side Length: " << sideLength << endl;
        cout << "Area: " << area() << endl;
        cout << "Perimeter: " << perimeter() << endl;
    }
    
    string getShapeType() const override {
        return "Square";
    }
    
    // Override non-pure virtual function
    void draw() const override {
        cout << "Drawing a square with side length " << sideLength << " in " << color << " color." << endl;
    }
    
    // Override resize function
    void resize(double factor) override {
        if (factor > 0) {
            sideLength *= factor;
            cout << "Square resized. New side length: " << sideLength << endl;
        } else {
            cout << "Invalid resize factor!" << endl;
        }
    }
    
    // Square-specific methods
    double getSideLength() const { return sideLength; }
    
    void setSideLength(double newSide) {
        if (newSide > 0) {
            sideLength = newSide;
            cout << "Square side length updated to " << sideLength << endl;
        } else {
            cout << "Invalid side length!" << endl;
        }
    }
    
    double getDiagonal() const {
        return sideLength * sqrt(2);
    }
};

// Additional concrete derived class Rectangle
class Rectangle : public Shape {
private:
    double length;
    double width;
    
public:
    Rectangle(const string& rectName, const string& rectColor, double len, double wid)
        : Shape(rectName, rectColor), length(len), width(wid) {
        cout << "Rectangle constructor called for " << name << endl;
    }
    
    ~Rectangle() {
        cout << "Rectangle destructor called for " << name << endl;
    }
    
    double area() const override {
        double area = length * width;
        cout << "Calculating rectangle area: " << length << " × " << width << " = " << area << endl;
        return area;
    }
    
    double perimeter() const override {
        double perimeter = 2 * (length + width);
        cout << "Calculating rectangle perimeter: 2 × (" << length << " + " << width << ") = " << perimeter << endl;
        return perimeter;
    }
    
    void displayInfo() const override {
        cout << "=== Rectangle Information ===" << endl;
        cout << "Name: " << name << endl;
        cout << "Type: " << getShapeType() << endl;
        cout << "Color: " << color << endl;
        cout << "Length: " << length << ", Width: " << width << endl;
        cout << "Area: " << area() << endl;
        cout << "Perimeter: " << perimeter() << endl;
    }
    
    string getShapeType() const override {
        return "Rectangle";
    }
    
    void draw() const override {
        cout << "Drawing a rectangle with length " << length << " and width " << width << " in " << color << " color." << endl;
    }
    
    void resize(double factor) override {
        if (factor > 0) {
            length *= factor;
            width *= factor;
            cout << "Rectangle resized. New dimensions: " << length << " × " << width << endl;
        } else {
            cout << "Invalid resize factor!" << endl;
        }
    }
    
    double getLength() const { return length; }
    double getWidth() const { return width; }
    
    void setDimensions(double len, double wid) {
        if (len > 0 && wid > 0) {
            length = len;
            width = wid;
            cout << "Rectangle dimensions updated to " << length << " × " << width << endl;
        } else {
            cout << "Invalid dimensions!" << endl;
        }
    }
};

// Shape Manager class to demonstrate polymorphism
class ShapeManager {
private:
    vector<Shape*> shapes;
    
public:
    ShapeManager() {}
    
    ~ShapeManager() {
        for (auto* shape : shapes) {
            delete shape;
        }
    }
    
    void addShape(Shape* shape) {
        shapes.push_back(shape);
        cout << "Added " << shape->getShapeType() << " to shape manager." << endl;
    }
    
    void displayAllShapes() const {
        cout << "\n=== All Shapes Information ===" << endl;
        for (size_t i = 0; i < shapes.size(); i++) {
            cout << "\nShape " << (i + 1) << ":" << endl;
            shapes[i]->displayInfo();
        }
    }
    
    void calculateTotalArea() const {
        double totalArea = 0.0;
        cout << "\n=== Total Area Calculation ===" << endl;
        
        for (size_t i = 0; i < shapes.size(); i++) {
            double area = shapes[i]->area();
            totalArea += area;
            cout << shapes[i]->getName() << " (" << shapes[i]->getShapeType() 
                 << ") area: " << area << endl;
        }
        
        cout << "Total area of all shapes: " << totalArea << endl;
    }
    
    void drawAllShapes() const {
        cout << "\n=== Drawing All Shapes ===" << endl;
        for (size_t i = 0; i < shapes.size(); i++) {
            cout << "Drawing " << (i + 1) << ": ";
            shapes[i]->draw();
        }
    }
    
    void resizeAllShapes(double factor) {
        cout << "\n=== Resizing All Shapes ===" << endl;
        for (size_t i = 0; i < shapes.size(); i++) {
            cout << "Resizing " << shapes[i]->getName() << ": ";
            shapes[i]->resize(factor);
        }
    }
    
    int getShapeCount() const {
        return shapes.size();
    }
};

int main() {
    cout << "=== Q10: Abstract Classes and Pure Virtual Functions Demonstration ===" << endl;
    
    cout << "\n--- Creating Concrete Shape Objects ---" << endl;
    Circle circle("My Circle", "Red", 5.0);
    Square square("My Square", "Blue", 4.0);
    Rectangle rectangle("My Rectangle", "Green", 6.0, 3.0);
    
    cout << "\n--- Individual Shape Operations ---" << endl;
    circle.displayInfo();
    cout << endl;
    square.displayInfo();
    cout << endl;
    rectangle.displayInfo();
    
    cout << "\n--- Polymorphic Behavior Demonstration ---" << endl;
    ShapeManager manager;
    manager.addShape(&circle);
    manager.addShape(&square);
    manager.addShape(&rectangle);
    
    cout << "\nTotal shapes in manager: " << manager.getShapeCount() << endl;
    
    manager.displayAllShapes();
    manager.calculateTotalArea();
    manager.drawAllShapes();
    
    cout << "\n--- Resizing Operations ---" << endl;
    manager.resizeAllShapes(1.5);
    manager.calculateTotalArea();
    
    cout << "\n--- Demonstrating Abstract Class Benefits ---" << endl;
    cout << "Creating shapes using base class pointers:" << endl;
    
    Shape* shapes[] = {&circle, &square, &rectangle};
    
    cout << "\nPolymorphic method calls:" << endl;
    for (int i = 0; i < 3; i++) {
        cout << "\nShape " << (i + 1) << ":" << endl;
        cout << "Type: " << shapes[i]->getShapeType() << endl;
        cout << "Area: " << shapes[i]->area() << endl;
        cout << "Perimeter: " << shapes[i]->perimeter() << endl;
        shapes[i]->draw();
    }
    
    cout << "\n--- Testing Shape-Specific Methods ---" << endl;
    circle.setRadius(7.0);
    cout << "Circle diameter: " << circle.getDiameter() << endl;
    
    square.setSideLength(5.0);
    cout << "Square diagonal: " << square.getDiagonal() << endl;
    
    rectangle.setDimensions(8.0, 4.0);
    
    cout << "\n--- Final Shape Information ---" << endl;
    manager.displayAllShapes();
    
    cout << "\n--- Demonstrating Abstract Class Limitations ---" << endl;
    cout << "❌ Shape abstractShape(\"Abstract\", \"Black\");  // This would cause compilation error!" << endl;
    cout << "❌ Cannot instantiate abstract classes directly" << endl;
    cout << "✅ Must create concrete derived classes that implement all pure virtual functions" << endl;
    
    cout << "\n=== Explanation ===" << endl;
    cout << "Abstract classes are useful in large-scale software design because:" << endl;
    cout << "1. Interface Definition: Defines a contract that all derived classes must follow" << endl;
    cout << "2. Polymorphism: Enables polymorphic behavior with base class pointers/references" << endl;
    cout << "3. Code Reusability: Common functionality is shared through the base class" << endl;
    cout << "4. Extensibility: New shapes can be added without modifying existing code" << endl;
    cout << "5. Type Safety: Ensures all derived classes implement required methods" << endl;
    cout << "6. Design Patterns: Foundation for Strategy, Factory, and other design patterns" << endl;
    cout << "7. Maintainability: Changes to common functionality only need to be made in one place" << endl;
    cout << "8. Consistency: Ensures all derived classes have the same interface" << endl;
    
    cout << "\nBenefits of pure virtual functions:" << endl;
    cout << "- Force derived classes to implement specific methods" << endl;
    cout << "- Prevent instantiation of incomplete classes" << endl;
    cout << "- Enable polymorphic behavior with guaranteed method availability" << endl;
    cout << "- Provide clear interface contracts for derived classes" << endl;
    
    cout << "\nReal-world applications:" << endl;
    cout << "- GUI frameworks (Widget base class with draw() pure virtual)" << endl;
    cout << "- Game engines (Entity base class with update() pure virtual)" << endl;
    cout << "- Database drivers (Connection base class with connect() pure virtual)" << endl;
    cout << "- Plugin systems (Plugin base class with execute() pure virtual)" << endl;
    
    return 0;
}
