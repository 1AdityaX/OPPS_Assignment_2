#include <iostream>
#include <string>

using namespace std;

// Base class Person
class Person {
protected:
    string name;
    int age;
    string address;
    
public:
    // Constructor
    Person(const string& personName, int personAge, const string& personAddress)
        : name(personName), age(personAge), address(personAddress) {
        cout << "Person constructor called for " << name << endl;
    }
    
    // Virtual destructor
    virtual ~Person() {
        cout << "Person destructor called for " << name << endl;
    }
    
    // Virtual methods
    virtual void displayInfo() const {
        cout << "=== Person Information ===" << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Address: " << address << endl;
    }
    
    virtual void introduce() const {
        cout << "Hello, I am " << name << ", " << age << " years old." << endl;
    }
    
    // Getters
    string getName() const { return name; }
    int getAge() const { return age; }
    string getAddress() const { return address; }
    
    // Setters
    void setName(const string& newName) {
        name = newName;
        cout << "Name updated to " << name << endl;
    }
    
    void setAge(int newAge) {
        if (newAge > 0) {
            age = newAge;
            cout << "Age updated to " << age << endl;
        } else {
            cout << "Invalid age!" << endl;
        }
    }
    
    void setAddress(const string& newAddress) {
        address = newAddress;
        cout << "Address updated to " << address << endl;
    }
};

// Derived class Employee (inherits from Person)
class Employee : public Person {
protected:
    int employeeId;
    string department;
    double salary;
    int yearsOfService;
    
public:
    // Constructor
    Employee(const string& empName, int empAge, const string& empAddress,
             int empId, const string& empDept, double empSalary, int empYears)
        : Person(empName, empAge, empAddress), 
          employeeId(empId), department(empDept), salary(empSalary), yearsOfService(empYears) {
        cout << "Employee constructor called for " << name << " (ID: " << employeeId << ")" << endl;
    }
    
    // Destructor
    ~Employee() {
        cout << "Employee destructor called for " << name << endl;
    }
    
    // Override virtual methods
    void displayInfo() const override {
        Person::displayInfo();  // Call base class method
        cout << "=== Employee Information ===" << endl;
        cout << "Employee ID: " << employeeId << endl;
        cout << "Department: " << department << endl;
        cout << "Salary: $" << salary << endl;
        cout << "Years of Service: " << yearsOfService << endl;
    }
    
    void introduce() const override {
        Person::introduce();
        cout << "I work in the " << department << " department as an employee." << endl;
    }
    
    // Employee-specific methods
    void work() const {
        cout << name << " is working in the " << department << " department." << endl;
    }
    
    void takeBreak() const {
        cout << name << " is taking a break." << endl;
    }
    
    double calculateAnnualSalary() const {
        return salary * 12;
    }
    
    // Getters
    int getEmployeeId() const { return employeeId; }
    string getDepartment() const { return department; }
    double getSalary() const { return salary; }
    int getYearsOfService() const { return yearsOfService; }
    
    // Setters
    void setDepartment(const string& newDept) {
        department = newDept;
        cout << "Department updated to " << department << endl;
    }
    
    void setSalary(double newSalary) {
        if (newSalary > 0) {
            salary = newSalary;
            cout << "Salary updated to $" << salary << endl;
        } else {
            cout << "Invalid salary!" << endl;
        }
    }
    
    void promote() {
        salary *= 1.1;  // 10% salary increase
        yearsOfService++;
        cout << name << " has been promoted! New salary: $" << salary << endl;
    }
};

// Derived class Manager (inherits from Employee)
class Manager : public Employee {
private:
    string teamMembers[10];  // Fixed array for team members
    int teamSize;
    string managementLevel;
    
public:
    // Constructor
    Manager(const string& mgrName, int mgrAge, const string& mgrAddress,
            int mgrId, const string& mgrDept, double mgrSalary, int mgrYears,
            const string& mgrLevel)
        : Employee(mgrName, mgrAge, mgrAddress, mgrId, mgrDept, mgrSalary, mgrYears),
          teamSize(0), managementLevel(mgrLevel) {
        cout << "Manager constructor called for " << name << " (Level: " << managementLevel << ")" << endl;
    }
    
    // Destructor
    ~Manager() {
        cout << "Manager destructor called for " << name << endl;
    }
    
    // Override virtual methods
    void displayInfo() const override {
        Employee::displayInfo();  // Call parent class method
        cout << "=== Manager Information ===" << endl;
        cout << "Management Level: " << managementLevel << endl;
        cout << "Team Size: " << teamSize << endl;
        cout << "Team Members: ";
        if (teamSize == 0) {
            cout << "None" << endl;
        } else {
            for (int i = 0; i < teamSize; i++) {
                cout << teamMembers[i];
                if (i < teamSize - 1) cout << ", ";
            }
            cout << endl;
        }
    }
    
    void introduce() const override {
        Employee::introduce();
        cout << "I am a " << managementLevel << " manager with " << teamSize << " team members." << endl;
    }
    
    // Manager-specific methods
    void manageTeam() const {
        cout << name << " is managing the team in " << department << " department." << endl;
    }
    
    void conductMeeting() const {
        cout << name << " is conducting a team meeting." << endl;
    }
    
    void addTeamMember(const string& memberName) {
        if (teamSize < 10) {
            teamMembers[teamSize] = memberName;
            teamSize++;
            cout << memberName << " added to " << name << "'s team." << endl;
        } else {
            cout << "Team is full! Cannot add more members." << endl;
        }
    }
    
    void removeTeamMember(const string& memberName) {
        for (int i = 0; i < teamSize; i++) {
            if (teamMembers[i] == memberName) {
                // Shift elements to fill the gap
                for (int j = i; j < teamSize - 1; j++) {
                    teamMembers[j] = teamMembers[j + 1];
                }
                teamSize--;
                cout << memberName << " removed from " << name << "'s team." << endl;
                return;
            }
        }
        cout << memberName << " not found in " << name << "'s team." << endl;
    }
    
    void delegateTask(const string& memberName, const string& task) const {
        cout << name << " delegates task '" << task << "' to " << memberName << "." << endl;
    }
    
    // Getters
    int getTeamSize() const { return teamSize; }
    string getManagementLevel() const { return managementLevel; }
    vector<string> getTeamMembers() const {
        vector<string> members;
        for (int i = 0; i < teamSize; i++) {
            members.push_back(teamMembers[i]);
        }
        return members;
    }
    
    // Setters
    void setManagementLevel(const string& newLevel) {
        managementLevel = newLevel;
        cout << "Management level updated to " << managementLevel << endl;
    }
    
    // Override promote method
    void promote() {
        Employee::promote();  // Call parent's promote method
        salary *= 1.2;  // Additional 20% increase for managers
        cout << name << " has been promoted to higher management level!" << endl;
    }
};

int main() {
    cout << "=== Q4: Multilevel Inheritance Demonstration ===" << endl;
    
    cout << "\n--- Creating Person object ---" << endl;
    Person person("Alice Johnson", 30, "123 Main St, City");
    person.displayInfo();
    person.introduce();
    
    cout << "\n--- Creating Employee object ---" << endl;
    Employee employee("Bob Smith", 28, "456 Oak Ave, Town", 
                     1001, "Engineering", 75000.0, 3);
    employee.displayInfo();
    employee.introduce();
    employee.work();
    cout << "Annual salary: $" << employee.calculateAnnualSalary() << endl;
    
    cout << "\n--- Creating Manager object ---" << endl;
    Manager manager("Carol Davis", 35, "789 Pine Rd, City", 
                   2001, "Engineering", 95000.0, 8, "Senior");
    manager.displayInfo();
    manager.introduce();
    manager.manageTeam();
    
    cout << "\n--- Manager team operations ---" << endl;
    manager.addTeamMember("Bob Smith");
    manager.addTeamMember("David Wilson");
    manager.addTeamMember("Eva Brown");
    manager.displayInfo();
    
    manager.delegateTask("Bob Smith", "Code Review");
    manager.conductMeeting();
    
    cout << "\n--- Demonstrating inheritance chain ---" << endl;
    cout << "Manager inherits from Employee, which inherits from Person:" << endl;
    cout << "- Manager has access to all Person data (name, age, address)" << endl;
    cout << "- Manager has access to all Employee data (ID, department, salary)" << endl;
    cout << "- Manager adds its own data (team members, management level)" << endl;
    
    cout << "\n--- Method overriding demonstration ---" << endl;
    Person* people[] = {&person, &employee, &manager};
    
    for (int i = 0; i < 3; i++) {
        cout << "\nPerson " << (i + 1) << " introduction:" << endl;
        people[i]->introduce();
    }
    
    cout << "\n--- Promotion demonstration ---" << endl;
    cout << "Before promotion:" << endl;
    manager.displayInfo();
    manager.promote();
    cout << "After promotion:" << endl;
    manager.displayInfo();
    
    cout << "\n--- Access specifiers demonstration ---" << endl;
    cout << "Public members: Accessible from anywhere" << endl;
    cout << "- getName(), getAge(), getAddress() are public" << endl;
    cout << "Protected members: Accessible within class and derived classes" << endl;
    cout << "- name, age, address are protected (accessible in Employee and Manager)" << endl;
    cout << "Private members: Accessible only within the same class" << endl;
    cout << "- teamMembers is private in Manager (only Manager can access it)" << endl;
    
    cout << "\n=== Explanation ===" << endl;
    cout << "Access specifiers matter in multilevel inheritance because:" << endl;
    cout << "1. Public: Allows external access and inheritance to derived classes" << endl;
    cout << "2. Protected: Enables inheritance while preventing external access" << endl;
    cout << "3. Private: Prevents both external access and inheritance" << endl;
    cout << "4. Data Flow: Protected members flow down the inheritance chain" << endl;
    cout << "5. Encapsulation: Private members maintain data hiding at each level" << endl;
    cout << "6. Method Overriding: Virtual functions enable polymorphic behavior" << endl;
    
    return 0;
}
