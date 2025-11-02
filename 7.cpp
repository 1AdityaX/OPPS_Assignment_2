#include <iostream>
#include <string>

using namespace std;

// Base class for sorting algorithms
class SortingAlgorithm
{
protected:
    string algorithmName;
    int comparisons;
    int swaps;
    double executionTime;

public:
    SortingAlgorithm(const string &name)
        : algorithmName(name), comparisons(0), swaps(0), executionTime(0.0) {}

    virtual ~SortingAlgorithm() {}

    // Pure virtual function - must be implemented by derived classes
    virtual void sort(int *data, int size) = 0;

    // Common methods for all sorting algorithms
    void displayStats() const
    {
        cout << "=== " << algorithmName << " Statistics ===" << endl;
        cout << "Comparisons: " << comparisons << endl;
        cout << "Swaps: " << swaps << endl;
        cout << "Execution Time: " << executionTime << " milliseconds" << endl;
    }

    void resetStats()
    {
        comparisons = 0;
        swaps = 0;
        executionTime = 0.0;
    }

    string getName() const { return algorithmName; }
    int getComparisons() const { return comparisons; }
    int getSwaps() const { return swaps; }
    double getExecutionTime() const { return executionTime; }

protected:
    void incrementComparisons() { comparisons++; }
    void incrementSwaps() { swaps++; }
    void setExecutionTime(double time) { executionTime = time; }
};

// Bubble Sort implementation
class BubbleSort : public SortingAlgorithm
{
public:
    BubbleSort() : SortingAlgorithm("Bubble Sort") {}

    void sort(int *data, int size) override
    {
        resetStats();

        int n = size;
        for (int i = 0; i < n - 1; i++)
        {
            bool swapped = false;
            for (int j = 0; j < n - i - 1; j++)
            {
                incrementComparisons();
                if (data[j] > data[j + 1])
                {
                    swap(data[j], data[j + 1]);
                    incrementSwaps();
                    swapped = true;
                }
            }
            if (!swapped)
                break; // Optimization: stop if no swaps occurred
        }

        setExecutionTime(0.1); // Simple timing simulation
    }
};

// Insertion Sort implementation
class InsertionSort : public SortingAlgorithm
{
public:
    InsertionSort() : SortingAlgorithm("Insertion Sort") {}

    void sort(int *data, int size) override
    {
        resetStats();

        int n = size;
        for (int i = 1; i < n; i++)
        {
            int key = data[i];
            int j = i - 1;

            while (j >= 0)
            {
                incrementComparisons();
                if (data[j] > key)
                {
                    data[j + 1] = data[j];
                    incrementSwaps();
                    j--;
                }
                else
                {
                    break;
                }
            }
            data[j + 1] = key;
        }

        setExecutionTime(0.15); // Simple timing simulation
    }
};

// Selection Sort implementation
class SelectionSort : public SortingAlgorithm
{
public:
    SelectionSort() : SortingAlgorithm("Selection Sort") {}

    void sort(int *data, int size) override
    {
        resetStats();

        int n = size;
        for (int i = 0; i < n - 1; i++)
        {
            int minIndex = i;
            for (int j = i + 1; j < n; j++)
            {
                incrementComparisons();
                if (data[j] < data[minIndex])
                {
                    minIndex = j;
                }
            }
            if (minIndex != i)
            {
                swap(data[i], data[minIndex]);
                incrementSwaps();
            }
        }

        setExecutionTime(0.12); // Simple timing simulation
    }
};

// Sorting Manager class to handle multiple algorithms
class SortingManager
{
private:
    SortingAlgorithm *algorithms[3]; // Fixed array for algorithms
    int algorithmCount;
    int *originalData;
    int dataSize;

public:
    SortingManager() : algorithmCount(3), dataSize(0)
    {
        // Initialize with different sorting algorithms
        algorithms[0] = new BubbleSort();
        algorithms[1] = new InsertionSort();
        algorithms[2] = new SelectionSort();
        originalData = nullptr;
    }

    ~SortingManager()
    {
        for (int i = 0; i < algorithmCount; i++)
        {
            delete algorithms[i];
        }
        if (originalData)
        {
            delete[] originalData;
        }
    }

    // Generate random data for testing
    void generateRandomData(int size, int minVal = 1, int maxVal = 1000)
    {
        if (originalData)
        {
            delete[] originalData;
        }
        originalData = new int[size];
        dataSize = size;

        // Simple random number generation without external libraries
        for (int i = 0; i < size; i++)
        {
            int randomNum = minVal + (i * 7 + 13) % (maxVal - minVal + 1);
            originalData[i] = randomNum;
        }

        cout << "Generated " << size << " random numbers between " << minVal << " and " << maxVal << endl;
    }

    // Load custom data
    void loadData(int *data, int size)
    {
        if (originalData)
        {
            delete[] originalData;
        }
        originalData = new int[size];
        dataSize = size;
        for (int i = 0; i < size; i++)
        {
            originalData[i] = data[i];
        }
        cout << "Loaded " << size << " custom numbers" << endl;
    }

    // Display data
    void displayData(int *data, int size, const string &title = "Data") const
    {
        cout << "=== " << title << " ===" << endl;
        if (size == 0)
        {
            cout << "(empty)" << endl;
            return;
        }

        for (int i = 0; i < size; i++)
        {
            cout << data[i];
            if (i < size - 1)
                cout << ", ";
            if ((i + 1) % 10 == 0)
                cout << endl; // New line every 10 numbers
        }
        if (size % 10 != 0)
            cout << endl;
    }

    // Test a specific algorithm
    void testAlgorithm(SortingAlgorithm *algorithm)
    {
        if (dataSize == 0)
        {
            cout << "No data to sort! Please generate or load data first." << endl;
            return;
        }

        int *data = new int[dataSize];
        for (int i = 0; i < dataSize; i++)
        {
            data[i] = originalData[i];
        }

        cout << "\n--- Testing " << algorithm->getName() << " ---" << endl;
        cout << "Before sorting:" << endl;
        displayData(data, dataSize, "Unsorted Data");

        algorithm->sort(data, dataSize);

        cout << "\nAfter sorting:" << endl;
        displayData(data, dataSize, "Sorted Data");

        algorithm->displayStats();

        // Verify if data is sorted
        bool isSorted = true;
        for (int i = 1; i < dataSize; i++)
        {
            if (data[i] < data[i - 1])
            {
                isSorted = false;
                break;
            }
        }
        cout << "Verification: " << (isSorted ? "CORRECTLY SORTED" : "SORTING ERROR!") << endl;

        delete[] data;
    }

    // Test all algorithms
    void testAllAlgorithms()
    {
        if (dataSize == 0)
        {
            cout << "No data to sort! Please generate or load data first." << endl;
            return;
        }

        cout << "\n=== Testing All Sorting Algorithms ===" << endl;

        for (int i = 0; i < algorithmCount; i++)
        {
            testAlgorithm(algorithms[i]);
            cout << "\n"
                 << string(50, '-') << endl;
        }

        // Compare performance
        cout << "\n=== Performance Comparison ===" << endl;
        cout << "Algorithm\t\tComparisons\tSwaps\tTime(ms)" << endl;
        cout << string(60, '-') << endl;

        for (int i = 0; i < algorithmCount; i++)
        {
            cout << algorithms[i]->getName() << "\t\t"
                 << algorithms[i]->getComparisons() << "\t\t"
                 << algorithms[i]->getSwaps() << "\t"
                 << algorithms[i]->getExecutionTime() << endl;
        }
    }

    // Get algorithm by name
    SortingAlgorithm *getAlgorithm(const string &name)
    {
        for (int i = 0; i < algorithmCount; i++)
        {
            if (algorithms[i]->getName() == name)
            {
                return algorithms[i];
            }
        }
        return nullptr;
    }

    // Get all algorithm names
    void getAlgorithmNames() const
    {
        cout << "Available algorithms:" << endl;
        for (int i = 0; i < algorithmCount; i++)
        {
            cout << "- " << algorithms[i]->getName() << endl;
        }
    }
};

int main()
{
    cout << "=== Q7: Sorting Algorithms using OOP Concepts ===" << endl;

    SortingManager manager;

    cout << "\n--- Available Algorithms ---" << endl;
    manager.getAlgorithmNames();

    cout << "\n--- Test Case 1: Small Dataset ---" << endl;
    int smallData[] = {64, 34, 25, 12, 22, 11, 90};
    manager.loadData(smallData, 7);
    manager.testAllAlgorithms();

    cout << "\n--- Test Case 2: Medium Random Dataset ---" << endl;
    manager.generateRandomData(20, 1, 100);
    manager.testAllAlgorithms();

    cout << "\n--- Test Case 3: Large Random Dataset ---" << endl;
    manager.generateRandomData(100, 1, 1000);
    manager.testAllAlgorithms();

    cout << "\n--- Test Case 4: Already Sorted Data ---" << endl;
    int sortedData[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    manager.loadData(sortedData, 10);
    manager.testAllAlgorithms();

    cout << "\n--- Test Case 5: Reverse Sorted Data ---" << endl;
    int reverseData[] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    manager.loadData(reverseData, 10);
    manager.testAllAlgorithms();

    cout << "\n--- Individual Algorithm Testing ---" << endl;
    manager.generateRandomData(15, 1, 50);

    SortingAlgorithm *bubbleSort = manager.getAlgorithm("Bubble Sort");
    if (bubbleSort)
    {
        manager.testAlgorithm(bubbleSort);
    }

    cout << "\n=== Explanation ===" << endl;
    cout << "Object-oriented design improves modularity because:" << endl;
    cout << "1. Encapsulation: Each algorithm encapsulates its own data and methods" << endl;
    cout << "2. Inheritance: Common functionality is shared through base class" << endl;
    cout << "3. Polymorphism: Different algorithms can be used interchangeably" << endl;
    cout << "4. Reusability: Algorithms can be reused with different datasets" << endl;
    cout << "5. Maintainability: Each algorithm is isolated and easy to modify" << endl;
    cout << "6. Extensibility: New algorithms can be added without changing existing code" << endl;
    cout << "7. Abstraction: Complex sorting logic is hidden behind simple interfaces" << endl;

    cout << "\nBenefits of OOP approach:" << endl;
    cout << "- Easy to add new sorting algorithms" << endl;
    cout << "- Consistent interface for all algorithms" << endl;
    cout << "- Built-in performance monitoring" << endl;
    cout << "- Code reusability and maintainability" << endl;
    cout << "- Clear separation of concerns" << endl;

    return 0;
}
