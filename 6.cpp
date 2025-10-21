#include <iostream>
#include <string>

using namespace std;

// Forward declaration
class Sports;

// Student class
class Student {
private:
    string studentName;
    int studentId;
    double academicMarks[10];  // Fixed array for marks
    int markCount;
    double averageAcademicScore;
    
public:
    // Constructor
    Student(const string& name, int id) 
        : studentName(name), studentId(id), markCount(0), averageAcademicScore(0.0) {
        cout << "Student constructor called for " << studentName << endl;
    }
    
    // Destructor
    ~Student() {
        cout << "Student destructor called for " << studentName << endl;
    }
    
    // Add academic marks
    void addAcademicMark(double mark) {
        if (mark >= 0 && mark <= 100 && markCount < 10) {
            academicMarks[markCount] = mark;
            markCount++;
            calculateAverage();
            cout << "Added academic mark " << mark << " for " << studentName << endl;
        } else {
            cout << "Invalid mark! Must be between 0 and 100, or array is full." << endl;
        }
    }
    
    // Calculate average academic score
    void calculateAverage() {
        if (markCount > 0) {
            double sum = 0.0;
            for (int i = 0; i < markCount; i++) {
                sum += academicMarks[i];
            }
            averageAcademicScore = sum / markCount;
        }
    }
    
    // Display student information
    void displayInfo() const {
        cout << "=== Student Information ===" << endl;
        cout << "Name: " << studentName << endl;
        cout << "ID: " << studentId << endl;
        cout << "Academic Marks: ";
        if (markCount == 0) {
            cout << "None" << endl;
        } else {
            for (int i = 0; i < markCount; i++) {
                cout << academicMarks[i];
                if (i < markCount - 1) cout << ", ";
            }
            cout << endl;
        }
        cout << "Average Academic Score: " << averageAcademicScore << endl;
    }
    
    // Getters
    string getName() const { return studentName; }
    int getId() const { return studentId; }
    double getAverageAcademicScore() const { return averageAcademicScore; }
    vector<double> getAcademicMarks() const {
        vector<double> marks;
        for (int i = 0; i < markCount; i++) {
            marks.push_back(academicMarks[i]);
        }
        return marks;
    }
    
    // Friend function declaration
    friend double calculateOverallScore(const Student& student, const Sports& sports);
    
    // Friend function to compare two students
    friend bool compareStudents(const Student& s1, const Student& s2);
};

// Sports class
class Sports {
private:
    string sportName;
    vector<double> sportsScores;  // Private data that friend function needs
    double averageSportsScore;
    int competitionsParticipated;
    
public:
    // Constructor
    Sports(const string& sport) 
        : sportName(sport), averageSportsScore(0.0), competitionsParticipated(0) {
        cout << "Sports constructor called for " << sportName << endl;
    }
    
    // Destructor
    ~Sports() {
        cout << "Sports destructor called for " << sportName << endl;
    }
    
    // Add sports score
    void addSportsScore(double score) {
        if (score >= 0 && score <= 100) {
            sportsScores.push_back(score);
            competitionsParticipated++;
            calculateAverage();
            cout << "Added sports score " << score << " for " << sportName << endl;
        } else {
            cout << "Invalid score! Must be between 0 and 100." << endl;
        }
    }
    
    // Calculate average sports score
    void calculateAverage() {
        if (!sportsScores.empty()) {
            double sum = 0.0;
            for (double score : sportsScores) {
                sum += score;
            }
            averageSportsScore = sum / sportsScores.size();
        }
    }
    
    // Display sports information
    void displayInfo() const {
        cout << "=== Sports Information ===" << endl;
        cout << "Sport: " << sportName << endl;
        cout << "Sports Scores: ";
        if (sportsScores.empty()) {
            cout << "None" << endl;
        } else {
            for (size_t i = 0; i < sportsScores.size(); i++) {
                cout << sportsScores[i];
                if (i < sportsScores.size() - 1) cout << ", ";
            }
            cout << endl;
        }
        cout << "Average Sports Score: " << averageSportsScore << endl;
        cout << "Competitions Participated: " << competitionsParticipated << endl;
    }
    
    // Getters
    string getSportName() const { return sportName; }
    double getAverageSportsScore() const { return averageSportsScore; }
    vector<double> getSportsScores() const { return sportsScores; }
    int getCompetitionsParticipated() const { return competitionsParticipated; }
    
    // Friend function declaration
    friend double calculateOverallScore(const Student& student, const Sports& sports);
};

// Friend function that accesses private members of both classes
double calculateOverallScore(const Student& student, const Sports& sports) {
    cout << "\n--- Friend Function: calculateOverallScore ---" << endl;
    cout << "Accessing private data from both Student and Sports classes:" << endl;
    
    // Access private members of Student class
    cout << "Student " << student.studentName << " (ID: " << student.studentId << ")" << endl;
    cout << "Academic average: " << student.averageAcademicScore << endl;
    
    // Access private members of Sports class
    cout << "Sport: " << sports.sportName << endl;
    cout << "Sports average: " << sports.averageSportsScore << endl;
    cout << "Competitions: " << sports.competitionsParticipated << endl;
    
    // Calculate weighted overall score (70% academic, 30% sports)
    double overallScore = (student.averageAcademicScore * 0.7) + (sports.averageSportsScore * 0.3);
    
    cout << "Overall Score Calculation:" << endl;
    cout << "Academic (70%): " << student.averageAcademicScore << " × 0.7 = " 
         << (student.averageAcademicScore * 0.7) << endl;
    cout << "Sports (30%): " << sports.averageSportsScore << " × 0.3 = " 
         << (sports.averageSportsScore * 0.3) << endl;
    cout << "Overall Score: " << overallScore << endl;
    
    return overallScore;
}

// Another friend function to compare two students
bool compareStudents(const Student& s1, const Student& s2) {
    cout << "\n--- Friend Function: compareStudents ---" << endl;
    cout << "Comparing " << s1.studentName << " and " << s2.studentName << endl;
    
    // Access private members of both students
    cout << s1.studentName << " average: " << s1.averageAcademicScore << endl;
    cout << s2.studentName << " average: " << s2.averageAcademicScore << endl;
    
    bool s1Better = s1.averageAcademicScore > s2.averageAcademicScore;
    cout << "Better student: " << (s1Better ? s1.studentName : s2.studentName) << endl;
    
    return s1Better;
}

// Non-friend function that cannot access private members
void displayPublicInfo(const Student& student, const Sports& sports) {
    cout << "\n--- Non-Friend Function: displayPublicInfo ---" << endl;
    cout << "This function can only access public members:" << endl;
    cout << "Student: " << student.getName() << " (ID: " << student.getId() << ")" << endl;
    cout << "Sport: " << sports.getSportName() << endl;
    cout << "Cannot access private members like academicMarks or sportsScores" << endl;
}

int main() {
    cout << "=== Q6: Friend Function Demonstration ===" << endl;
    
    cout << "\n--- Creating Student and Sports objects ---" << endl;
    Student student1("Alice Johnson", 1001);
    Student student2("Bob Smith", 1002);
    Sports basketball("Basketball");
    Sports football("Football");
    
    cout << "\n--- Adding academic marks for student1 ---" << endl;
    student1.addAcademicMark(85.5);
    student1.addAcademicMark(92.0);
    student1.addAcademicMark(78.5);
    student1.addAcademicMark(88.0);
    
    cout << "\n--- Adding academic marks for student2 ---" << endl;
    student2.addAcademicMark(90.0);
    student2.addAcademicMark(87.5);
    student2.addAcademicMark(95.0);
    
    cout << "\n--- Adding sports scores for basketball ---" << endl;
    basketball.addSportsScore(75.0);
    basketball.addSportsScore(82.5);
    basketball.addSportsScore(80.0);
    
    cout << "\n--- Adding sports scores for football ---" << endl;
    football.addSportsScore(88.0);
    football.addSportsScore(85.5);
    football.addSportsScore(90.0);
    football.addSportsScore(87.0);
    
    cout << "\n--- Displaying individual information ---" << endl;
    student1.displayInfo();
    cout << endl;
    basketball.displayInfo();
    
    cout << "\n--- Using friend function to calculate overall score ---" << endl;
    double overallScore1 = calculateOverallScore(student1, basketball);
    
    cout << "\n--- Using friend function with different objects ---" << endl;
    double overallScore2 = calculateOverallScore(student2, football);
    
    cout << "\n--- Comparing students using friend function ---" << endl;
    bool student1Better = compareStudents(student1, student2);
    
    cout << "\n--- Demonstrating non-friend function limitations ---" << endl;
    displayPublicInfo(student1, basketball);
    
    cout << "\n--- Summary of scores ---" << endl;
    cout << student1.getName() << " + " << basketball.getSportName() 
         << " overall score: " << overallScore1 << endl;
    cout << student2.getName() << " + " << football.getSportName() 
         << " overall score: " << overallScore2 << endl;
    
    cout << "\n=== Explanation ===" << endl;
    cout << "Friend function is needed instead of a member function because:" << endl;
    cout << "1. Access to Multiple Classes: Needs private data from both Student and Sports" << endl;
    cout << "2. Neutral Implementation: Not logically part of either class" << endl;
    cout << "3. Controlled Access: Maintains encapsulation while allowing specific access" << endl;
    cout << "4. Cross-Class Operations: Enables operations between different class objects" << endl;
    cout << "5. Data Sharing: Allows sharing of private data without breaking encapsulation" << endl;
    cout << "6. Flexibility: Can access private members without being a member of the class" << endl;
    
    cout << "\nBenefits of friend functions:" << endl;
    cout << "1. Selective Access: Only specific functions can access private members" << endl;
    cout << "2. Maintains Encapsulation: Private members remain private to most functions" << endl;
    cout << "3. Cross-Class Communication: Enables interaction between different classes" << endl;
    cout << "4. Performance: Direct access without getter/setter overhead" << endl;
    
    return 0;
}
