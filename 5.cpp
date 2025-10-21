#include <iostream>
#include <string>

using namespace std;

// First base class Person
class Person {
protected:
    string name;
    int age;
    string address;
    
public:
    Person(const string& personName, int personAge, const string& personAddress)
        : name(personName), age(personAge), address(personAddress) {
        cout << "Person constructor called for " << name << endl;
    }
    
    virtual ~Person() {
        cout << "Person destructor called for " << name << endl;
    }
    
    virtual void displayInfo() const {
        cout << "=== Person Information ===" << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Address: " << address << endl;
    }
    
    virtual void introduce() const {
        cout << "Hello, I am " << name << ", " << age << " years old." << endl;
    }
    
    // Common method that might cause ambiguity
    void eat() const {
        cout << name << " is eating." << endl;
    }
    
    // Getters
    string getName() const { return name; }
    int getAge() const { return age; }
    string getAddress() const { return address; }
};

// Second base class Athlete
class Athlete {
protected:
    string sport;
    int yearsOfExperience;
    vector<string> achievements;
    double fitnessLevel;  // This might conflict with Person's data
    
public:
    Athlete(const string& athleteSport, int experience, double fitness)
        : sport(athleteSport), yearsOfExperience(experience), fitnessLevel(fitness) {
        cout << "Athlete constructor called for " << sport << " athlete" << endl;
    }
    
    virtual ~Athlete() {
        cout << "Athlete destructor called" << endl;
    }
    
    virtual void displayInfo() const {
        cout << "=== Athlete Information ===" << endl;
        cout << "Sport: " << sport << endl;
        cout << "Years of Experience: " << yearsOfExperience << endl;
        cout << "Fitness Level: " << fitnessLevel << "/10" << endl;
        cout << "Achievements: ";
        if (achievements.empty()) {
            cout << "None" << endl;
        } else {
            for (size_t i = 0; i < achievements.size(); i++) {
                cout << achievements[i];
                if (i < achievements.size() - 1) cout << ", ";
            }
            cout << endl;
        }
    }
    
    virtual void train() const {
        cout << "Athlete is training for " << sport << "." << endl;
    }
    
    // Common method that might cause ambiguity
    void eat() const {
        cout << "Athlete is eating a healthy meal." << endl;
    }
    
    void addAchievement(const string& achievement) {
        achievements.push_back(achievement);
        cout << "Achievement added: " << achievement << endl;
    }
    
    void compete() const {
        cout << "Athlete is competing in " << sport << "." << endl;
    }
    
    // Getters
    string getSport() const { return sport; }
    int getYearsOfExperience() const { return yearsOfExperience; }
    double getFitnessLevel() const { return fitnessLevel; }
    vector<string> getAchievements() const { return achievements; }
};

// Derived class with multiple inheritance
class SportsPerson : public Person, public Athlete {
private:
    string teamName;
    string position;
    bool isProfessional;
    
public:
    // Constructor - calls both base class constructors
    SportsPerson(const string& spName, int spAge, const string& spAddress,
                 const string& spSport, int spExperience, double spFitness,
                 const string& spTeam, const string& spPosition, bool spProfessional)
        : Person(spName, spAge, spAddress),
          Athlete(spSport, spExperience, spFitness),
          teamName(spTeam), position(spPosition), isProfessional(spProfessional) {
        cout << "SportsPerson constructor called for " << name << endl;
    }
    
    // Destructor
    ~SportsPerson() {
        cout << "SportsPerson destructor called for " << name << endl;
    }
    
    // Override displayInfo to show both inherited information
    void displayInfo() const override {
        Person::displayInfo();  // Explicitly call Person's displayInfo
        Athlete::displayInfo(); // Explicitly call Athlete's displayInfo
        cout << "=== SportsPerson Information ===" << endl;
        cout << "Team: " << teamName << endl;
        cout << "Position: " << position << endl;
        cout << "Professional: " << (isProfessional ? "Yes" : "No") << endl;
    }
    
    // Override introduce to combine both aspects
    void introduce() const override {
        Person::introduce();
        cout << "I am a " << sport << " athlete with " << yearsOfExperience 
             << " years of experience." << endl;
        cout << "I play for " << teamName << " as a " << position << "." << endl;
    }
    
    // Resolve ambiguity using scope resolution
    void eatAsPerson() const {
        Person::eat();  // Call Person's eat method
    }
    
    void eatAsAthlete() const {
        Athlete::eat(); // Call Athlete's eat method
    }
    
    // SportsPerson-specific methods
    void playGame() const {
        cout << name << " is playing " << sport << " for " << teamName << "." << endl;
    }
    
    void attendPractice() const {
        cout << name << " is attending practice for " << sport << "." << endl;
        train(); // Call inherited train method
    }
    
    void signContract() const {
        if (isProfessional) {
            cout << name << " signed a professional contract with " << teamName << "." << endl;
        } else {
            cout << name << " is an amateur athlete." << endl;
        }
    }
    
    // Getters
    string getTeamName() const { return teamName; }
    string getPosition() const { return position; }
    bool getIsProfessional() const { return isProfessional; }
    
    // Setters
    void setTeamName(const string& newTeam) {
        teamName = newTeam;
        cout << "Team updated to " << teamName << endl;
    }
    
    void setPosition(const string& newPosition) {
        position = newPosition;
        cout << "Position updated to " << position << endl;
    }
    
    void turnProfessional() {
        isProfessional = true;
        cout << name << " has turned professional!" << endl;
    }
};

// Example of virtual inheritance to solve diamond problem
class VirtualPerson {
protected:
    string name;
    int age;
    
public:
    VirtualPerson(const string& personName, int personAge)
        : name(personName), age(personAge) {
        cout << "VirtualPerson constructor called for " << name << endl;
    }
    
    virtual ~VirtualPerson() {
        cout << "VirtualPerson destructor called for " << name << endl;
    }
    
    virtual void display() const {
        cout << "VirtualPerson: " << name << ", " << age << " years old" << endl;
    }
};

class Student : virtual public VirtualPerson {
protected:
    string studentId;
    
public:
    Student(const string& studentName, int studentAge, const string& id)
        : VirtualPerson(studentName, studentAge), studentId(id) {
        cout << "Student constructor called for " << name << endl;
    }
    
    virtual ~Student() {
        cout << "Student destructor called for " << name << endl;
    }
    
    void display() const override {
        VirtualPerson::display();
        cout << "Student ID: " << studentId << endl;
    }
};

class Worker : virtual public VirtualPerson {
protected:
    string employeeId;
    
public:
    Worker(const string& workerName, int workerAge, const string& empId)
        : VirtualPerson(workerName, workerAge), employeeId(empId) {
        cout << "Worker constructor called for " << name << endl;
    }
    
    virtual ~Worker() {
        cout << "Worker destructor called for " << name << endl;
    }
    
    void display() const override {
        VirtualPerson::display();
        cout << "Employee ID: " << employeeId << endl;
    }
};

class StudentWorker : public Student, public Worker {
public:
    StudentWorker(const string& swName, int swAge, const string& studId, const string& empId)
        : VirtualPerson(swName, swAge),  // Only one VirtualPerson constructor call
          Student(swName, swAge, studId),
          Worker(swName, swAge, empId) {
        cout << "StudentWorker constructor called for " << name << endl;
    }
    
    ~StudentWorker() {
        cout << "StudentWorker destructor called for " << name << endl;
    }
    
    void display() const override {
        VirtualPerson::display();
        cout << "Student ID: " << studentId << endl;
        cout << "Employee ID: " << employeeId << endl;
    }
};

int main() {
    cout << "=== Q5: Multiple Inheritance Demonstration ===" << endl;
    
    cout << "\n--- Creating SportsPerson object ---" << endl;
    SportsPerson sportsPerson("Alex Johnson", 25, "123 Sports Ave", 
                             "Basketball", 8, 9.5, 
                             "Lakers", "Point Guard", true);
    
    cout << "\n--- SportsPerson operations ---" << endl;
    sportsPerson.displayInfo();
    sportsPerson.introduce();
    
    cout << "\n--- Demonstrating ambiguity resolution ---" << endl;
    cout << "Both Person and Athlete have an 'eat()' method:" << endl;
    sportsPerson.eatAsPerson();    // Call Person's eat method
    sportsPerson.eatAsAthlete();   // Call Athlete's eat method
    
    cout << "\n--- SportsPerson-specific operations ---" << endl;
    sportsPerson.playGame();
    sportsPerson.attendPractice();
    sportsPerson.compete();
    sportsPerson.signContract();
    
    cout << "\n--- Adding achievements ---" << endl;
    sportsPerson.addAchievement("MVP 2023");
    sportsPerson.addAchievement("Championship Winner");
    sportsPerson.displayInfo();
    
    cout << "\n--- Demonstrating virtual inheritance (Diamond Problem Solution) ---" << endl;
    StudentWorker studentWorker("Jane Smith", 22, "STU123", "EMP456");
    studentWorker.display();
    
    cout << "\n--- Polymorphism with multiple inheritance ---" << endl;
    Person* personPtr = &sportsPerson;
    Athlete* athletePtr = &sportsPerson;
    
    cout << "\nCalling through Person pointer:" << endl;
    personPtr->introduce();
    
    cout << "\nCalling through Athlete pointer:" << endl;
    athletePtr->train();
    
    cout << "\n=== Ambiguity and Resolution Explanation ===" << endl;
    cout << "Ambiguity arises in multiple inheritance when:" << endl;
    cout << "1. Same method names in different base classes" << endl;
    cout << "2. Diamond problem with duplicate base class instances" << endl;
    cout << "3. Ambiguous member access without scope resolution" << endl;
    
    cout << "\nSolutions demonstrated:" << endl;
    cout << "1. Scope Resolution (::): Person::eat() vs Athlete::eat()" << endl;
    cout << "2. Virtual Inheritance: Prevents duplicate base class instances" << endl;
    cout << "3. Explicit Method Calls: Person::displayInfo() vs Athlete::displayInfo()" << endl;
    
    cout << "\nBenefits of multiple inheritance:" << endl;
    cout << "1. Code Reusability: Inherit from multiple relevant classes" << endl;
    cout << "2. Interface Implementation: Implement multiple interfaces" << endl;
    cout << "3. Mixin Classes: Add specific functionality to existing classes" << endl;
    
    return 0;
}
