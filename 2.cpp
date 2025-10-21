#include <iostream>
#include <string>

using namespace std;

class Dictionary {
private:
    string* keys;       // Dynamic array for keys
    string* values;     // Dynamic array for values
    int capacity;       // Current capacity
    int size;           // Current size
    
    // Private helper method for validation
    bool isValidKey(const string& key) const {
        return !key.empty();
    }
    
    bool isValidValue(const string& value) const {
        return !value.empty();
    }

public:
    // Constructor
    Dictionary() : capacity(10), size(0) {
        keys = new string[capacity];
        values = new string[capacity];
        cout << "Dictionary created - empty dictionary initialized" << endl;
    }
    
    // Destructor
    ~Dictionary() {
        delete[] keys;
        delete[] values;
        cout << "Dictionary destroyed" << endl;
    }
    
    // Insert or update a key-value pair
    void insert(const string& key, const string& value) {
        if (!isValidKey(key)) {
            cout << "Error: Key cannot be empty" << endl;
            return;
        }
        if (!isValidValue(value)) {
            cout << "Error: Value cannot be empty" << endl;
            return;
        }
        
        // Check if key already exists
        for (int i = 0; i < size; i++) {
            if (keys[i] == key) {
                values[i] = value;
                cout << "Updated key '" << key << "' with value '" << value << "'" << endl;
                return;
            }
        }
        
        // Add new key-value pair
        if (size >= capacity) {
            resize();
        }
        keys[size] = key;
        values[size] = value;
        size++;
        cout << "Inserted key '" << key << "' with value '" << value << "'" << endl;
    }
    
    // Search for a key and return its value
    string search(const string& key) const {
        for (int i = 0; i < size; i++) {
            if (keys[i] == key) {
                cout << "Found key '" << key << "' with value '" << values[i] << "'" << endl;
                return values[i];
            }
        }
        cout << "Key '" << key << "' not found" << endl;
        return "";
    }
    
    // Check if key exists
    bool contains(const string& key) const {
        for (int i = 0; i < size; i++) {
            if (keys[i] == key) {
                return true;
            }
        }
        return false;
    }
    
    // Remove a key-value pair
    void remove(const string& key) {
        for (int i = 0; i < size; i++) {
            if (keys[i] == key) {
                cout << "Removed key '" << key << "' with value '" << values[i] << "'" << endl;
                // Shift elements to fill the gap
                for (int j = i; j < size - 1; j++) {
                    keys[j] = keys[j + 1];
                    values[j] = values[j + 1];
                }
                size--;
                return;
            }
        }
        cout << "Key '" << key << "' not found for removal" << endl;
    }
    
    // Display all key-value pairs
    void display() const {
        cout << "Dictionary contents:" << endl;
        if (size == 0) {
            cout << "  (empty dictionary)" << endl;
        } else {
            for (int i = 0; i < size; i++) {
                cout << "  '" << keys[i] << "' : '" << values[i] << "'" << endl;
            }
        }
    }
    
    // Get the number of key-value pairs
    int getSize() const {
        return size;
    }
    
    // Check if dictionary is empty
    bool isEmpty() const {
        return size == 0;
    }
    
    // Clear all key-value pairs
    void clear() {
        int count = size;
        size = 0;
        cout << "Cleared " << count << " key-value pairs from dictionary" << endl;
    }
    
    // Get all keys
    void getKeys() const {
        cout << "Keys in dictionary: ";
        if (size == 0) {
            cout << "(none)" << endl;
        } else {
            for (int i = 0; i < size; i++) {
                cout << "'" << keys[i] << "' ";
            }
            cout << endl;
        }
    }
    
    // Get all values
    void getValues() const {
        cout << "Values in dictionary: ";
        if (size == 0) {
            cout << "(none)" << endl;
        } else {
            for (int i = 0; i < size; i++) {
                cout << "'" << values[i] << "' ";
            }
            cout << endl;
        }
    }
    
    // Resize the arrays when needed
    void resize() {
        capacity *= 2;
        string* newKeys = new string[capacity];
        string* newValues = new string[capacity];
        for (int i = 0; i < size; i++) {
            newKeys[i] = keys[i];
            newValues[i] = values[i];
        }
        delete[] keys;
        delete[] values;
        keys = newKeys;
        values = newValues;
    }
};

int main() {
    cout << "=== Q2: Dictionary Class Demonstration ===" << endl;
    cout << "Creating a Dictionary object..." << endl;
    
    Dictionary myDict;
    
    cout << "\n--- Inserting key-value pairs ---" << endl;
    myDict.insert("name", "John Doe");
    myDict.insert("age", "25");
    myDict.insert("city", "New York");
    myDict.insert("occupation", "Software Engineer");
    
    cout << "\n--- Displaying dictionary ---" << endl;
    myDict.display();
    cout << "Dictionary size: " << myDict.getSize() << endl;
    
    cout << "\n--- Searching for keys ---" << endl;
    myDict.search("name");
    myDict.search("age");
    myDict.search("salary");  // Non-existent key
    
    cout << "\n--- Checking if keys exist ---" << endl;
    cout << "Contains 'city': " << (myDict.contains("city") ? "Yes" : "No") << endl;
    cout << "Contains 'country': " << (myDict.contains("country") ? "Yes" : "No") << endl;
    
    cout << "\n--- Getting keys and values ---" << endl;
    myDict.getKeys();
    myDict.getValues();
    
    cout << "\n--- Updating existing key ---" << endl;
    myDict.insert("age", "26");  // Update existing key
    myDict.display();
    
    cout << "\n--- Removing key ---" << endl;
    myDict.remove("occupation");
    myDict.display();
    cout << "Dictionary size after removal: " << myDict.getSize() << endl;
    
    cout << "\n--- Testing validation ---" << endl;
    myDict.insert("", "invalid");     // Empty key
    myDict.insert("valid", "");       // Empty value
    
    cout << "\n--- Final dictionary state ---" << endl;
    myDict.display();
    cout << "Is empty: " << (myDict.isEmpty() ? "Yes" : "No") << endl;
    
    cout << "\n=== Explanation ===" << endl;
    cout << "Encapsulation is important in this implementation because:" << endl;
    cout << "1. Data Hiding: The internal map structure is private and cannot be accessed directly" << endl;
    cout << "2. Controlled Access: All operations go through public methods with validation" << endl;
    cout << "3. Data Integrity: Methods can validate input before modifying the dictionary" << endl;
    cout << "4. Implementation Independence: Internal structure can be changed without affecting client code" << endl;
    cout << "5. Security: Prevents unauthorized access and modification of dictionary data" << endl;
    
    return 0;
}
