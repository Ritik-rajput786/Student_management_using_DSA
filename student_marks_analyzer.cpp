#include <iostream>
using namespace std;

void inputMarks(int marks[], int n) {
    for (int i = 0; i < n; i++) {
        cout << "Enter marks of student " << (i + 1) << ": ";
        cin >> marks[i];
    }
}

void displayMarks(int marks[], int n) {
    cout << "Marks of students: ";
    for (int i = 0; i < n; i++) {
        cout << marks[i] << " ";
    }
    cout << endl;
}

void analyzeMarks(int marks[], int n) {
    int maxMarks = marks[0];
    int minMarks = marks[0];
    int sum = 0;

    for (int i = 0; i < n; i++) {
        if (marks[i] > maxMarks) maxMarks = marks[i];
        if (marks[i] < minMarks) minMarks = marks[i];
        sum += marks[i];
    }

    double average = (double)sum / n;
    cout << "Average Marks: " << average << endl;
    cout << "Maximum Marks: " << maxMarks << endl;
    cout << "Minimum Marks: " << minMarks << endl;
}

void bubbleSort(int marks[], int n, bool ascending = true) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            bool condition = ascending ? (marks[j] > marks[j + 1]) : (marks[j] < marks[j + 1]);
            if (condition) {
                int temp = marks[j];
                marks[j] = marks[j + 1];
                marks[j + 1] = temp;
            }
        }
    }
}

void linearSearch(int marks[], int n, int target) {
    bool found = false;
    for (int i = 0; i < n; i++) {
        if (marks[i] == target) {
            cout << "Marks " << target << " found at position " << (i + 1) << endl;
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "Marks " << target << " not found.\n";
    }
}

void binarySearch(int marks[], int n, int target) {
    int left = 0, right = n - 1, mid;
    bool found = false;

    while (left <= right) {
        mid = left + (right - left) / 2;
        if (marks[mid] == target) {
            cout << "Marks " << target << " found at position " << (mid + 1) << " (in sorted list)\n";
            found = true;
            break;
        } else if (marks[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    if (!found) {
        cout << "Marks " << target << " not found in sorted list.\n";
    }
}

int main() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;

    int marks[100]; 
    int choice, target;
    bool sorted = false;

    do {
        cout << "\n--- Student Marks Analyzer Menu ---\n";
        cout << "1. Input Marks\n";
        cout << "2. Display Marks\n";
        cout << "3. Analyze Marks (Average, Max, Min)\n";
        cout << "4. Sort Marks (Ascending)\n";
        cout << "5. Sort Marks (Descending)\n";
        cout << "6. Linear Search\n";
        cout << "7. Binary Search (requires sorted marks)\n";
        cout << "8. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                inputMarks(marks, n);
                sorted = false;
                break;
            case 2:
                displayMarks(marks, n);
                break;
            case 3:
                analyzeMarks(marks, n);
                break;
            case 4:
                bubbleSort(marks, n, true);
                cout << "Marks sorted in ascending order.\n";
                sorted = true;
                break;
            case 5:
                bubbleSort(marks, n, false);
                cout << "Marks sorted in descending order.\n";
                sorted = true;
                break;
            case 6:
                cout << "Enter marks to search: ";
                cin >> target;
                linearSearch(marks, n, target);
                break;
            case 7:
                if (!sorted) {
                    cout << "Please sort marks in ascending order before binary search.\n";
                } else {
                    cout << "Enter marks to search: ";
                    cin >> target;
                    binarySearch(marks, n, target);
                }
                break;
            case 8:
                cout << "Exiting program...\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 8);

    return 0;
}
