#include <iostream>
#include <string>

using namespace std;

class SimpleList {
private:
    int* data;         // Dynamic array for storage
    int capacity;      // Current capacity
    int size;          // Current size

public:
    // Constructor - initializes empty list
    SimpleList() : capacity(10), size(0) {
        data = new int[capacity];
        cout << "SimpleList created - empty list initialized" << endl;
    }
    
    // Constructor with initial size
    SimpleList(int initialSize) : capacity(initialSize), size(0) {
        data = new int[capacity];
        cout << "SimpleList created with capacity: " << capacity << endl;
    }
    
    // Destructor
    ~SimpleList() {
        delete[] data;
        cout << "SimpleList destroyed" << endl;
    }
    
    // Add element to the end of the list
    void add(int element) {
        if (size >= capacity) {
            resize();
        }
        data[size++] = element;
        cout << "Added " << element << " to the list" << endl;
    }
    
    // Remove element by value (removes first occurrence)
    void remove(int element) {
        for (int i = 0; i < size; i++) {
            if (data[i] == element) {
                for (int j = i; j < size - 1; j++) {
                    data[j] = data[j + 1];
                }
                size--;
                cout << "Removed " << element << " from the list" << endl;
                return;
            }
        }
        cout << "Element " << element << " not found in the list" << endl;
    }
    
    // Remove element by index
    void removeAt(int index) {
        if (index >= 0 && index < size) {
            int element = data[index];
            for (int i = index; i < size - 1; i++) {
                data[i] = data[i + 1];
            }
            size--;
            cout << "Removed element at index " << index << " (value: " << element << ")" << endl;
        } else {
            cout << "Index " << index << " is out of bounds" << endl;
        }
    }
    
    // Display all elements in the list
    void display() {
        cout << "List contents: [";
        for (int i = 0; i < size; i++) {
            cout << data[i];
            if (i < size - 1) {
                cout << ", ";
            }
        }
        cout << "]" << endl;
    }
    
    // Get the size of the list
    int getSize() const {
        return size;
    }
    
    // Check if list is empty
    bool isEmpty() const {
        return size == 0;
    }
    
    // Operator overloading for array-like access []
    int& operator[](int index) {
        if (index < 0 || index >= size) {
            cout << "Error: Index out of bounds" << endl;
            return data[0]; // Return first element as fallback
        }
        return data[index];
    }
    
    // Const version for read-only access
    const int& operator[](int index) const {
        if (index < 0 || index >= size) {
            cout << "Error: Index out of bounds" << endl;
            return data[0]; // Return first element as fallback
        }
        return data[index];
    }
    
    // Resize the array when needed
    void resize() {
        capacity *= 2;
        int* newData = new int[capacity];
        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
    }
};

int main() {
    cout << "=== Q1: SimpleList Class Demonstration ===" << endl;
    cout << "Creating a SimpleList object..." << endl;
    
    SimpleList myList;
    
    cout << "\n--- Adding elements ---" << endl;
    myList.add(10);
    myList.add(20);
    myList.add(30);
    myList.add(40);
    myList.add(50);
    
    cout << "\n--- Displaying list ---" << endl;
    myList.display();
    cout << "List size: " << myList.getSize() << endl;
    
    cout << "\n--- Accessing elements using operator[] ---" << endl;
    cout << "Element at index 0: " << myList[0] << endl;
    cout << "Element at index 2: " << myList[2] << endl;
    
    cout << "\n--- Modifying element using operator[] ---" << endl;
    myList[1] = 25;
    cout << "Modified element at index 1 to 25" << endl;
    myList.display();
    
    cout << "\n--- Removing elements ---" << endl;
    myList.remove(30);
    myList.removeAt(0);
    myList.display();
    cout << "List size after removal: " << myList.getSize() << endl;
    
    cout << "\n--- Testing edge cases ---" << endl;
    myList.remove(999);  // Remove non-existent element
    myList.removeAt(10); // Remove at invalid index
    
    cout << "\n--- Final list state ---" << endl;
    myList.display();
    cout << "Is empty: " << (myList.isEmpty() ? "Yes" : "No") << endl;
    
    cout << "\n=== Explanation ===" << endl;
    cout << "Constructor: Used to initialize the list as empty or with a specific size." << endl;
    cout << "Operator Overloading: [] operator allows intuitive array-like access to list elements." << endl;
    cout << "This makes the class behave more like Python's list with familiar syntax." << endl;
    
    return 0;
}
