#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;
struct Student
{
    int rollNo;
    string name;
    float marks[5];
    float total;
    float average;
    char grade;
};
// Calculate total, average and grade
void calculateResult(Student &s)
{
    s.total = 0;
    for (int i = 0; i < 5; i++)
	{
        s.total += s.marks[i];
    }
    s.average = s.total / 5.0;
    if (s.average >= 80) s.grade = 'A';
    else if (s.average >= 60) s.grade = 'B';
    else if (s.average >= 40) s.grade = 'C';
    else s.grade = 'F';
}
// Add a new student
void addStudent()
{
    ofstream fout("students.txt", ios::app);
    Student s;
    cout << "\n--- Add New Student ---\n";
    cout << "Enter Roll Number: ";
    cin >> s.rollNo;
    cin.ignore();
    cout << "Enter Full Name: ";
    getline(cin, s.name);
    cout << "Enter marks for 5 subjects (out of 100):\n";
    for (int i = 0; i < 5; i++) 
	{
        cout << " Subject " << i + 1 << ": ";
        cin >> s.marks[i];
    }
    calculateResult(s);
    fout << s.rollNo << "|" << s.name << "|";
    for (int i = 0; i < 5; i++) fout << s.marks[i] << " ";
    fout << "|" << s.total << "|" << s.average << "|" << s.grade << "\n";
    fout.close();
    cout << "\n? Student record for " << s.name << " added successfully.\n";
}
// View all student records
void viewStudents()
{
    ifstream fin("students.txt");
    if (!fin) 
	{
        cout << "\n?? No records found. Please add students first.\n";
        return;
    }
    cout << "\n--- All Student Records ---\n";
    cout << left << setw(8) << "RollNo"
         << setw(20) << "Name"
         << setw(8) << "M1"
         << setw(8) << "M2"
         << setw(8) << "M3"
         << setw(8) << "M4"
         << setw(8) << "M5"
         << setw(10) << "Total"
         << setw(10) << "Average"
         << setw(6) << "Grade" << endl;
    cout << string(90, '-') << endl;
    string line;
    while (getline(fin, line)) 
	{
        Student s;
        string marksStr;
	    size_t pos1 = line.find("|");
        size_t pos2 = line.find("|", pos1 + 1);
        size_t pos3 = line.find("|", pos2 + 1);
        size_t pos4 = line.find("|", pos3 + 1);
        size_t pos5 = line.find("|", pos4 + 1);
        s.rollNo = stoi(line.substr(0, pos1));
        s.name = line.substr(pos1 + 1, pos2 - pos1 - 1);
        marksStr = line.substr(pos2 + 1, pos3 - pos2 - 1);
        int idx = 0; string temp = "";
        for (char c : marksStr)
		{
            if (c == ' ') { s.marks[idx++] = stof(temp); temp = ""; }
            else temp += c;
        }
        s.total = stof(line.substr(pos3 + 1, pos4 - pos3 - 1));
        s.average = stof(line.substr(pos4 + 1, pos5 - pos4 - 1));
        s.grade = line[pos5 + 1];
        cout << left << setw(8) << s.rollNo
             << setw(20) << s.name
             << setw(8) << s.marks[0]
             << setw(8) << s.marks[1]
             << setw(8) << s.marks[2]
             << setw(8) << s.marks[3]
             << setw(8) << s.marks[4]
             << setw(10) << s.total
             << setw(10) << fixed << setprecision(2) << s.average
             << setw(6) << s.grade << endl;
    }
    cout << string(90, '-') << endl;
    cout << "? Display complete.\n";
    fin.close();
}
// Search a student by Roll No
void searchStudent()
{
    ifstream fin("students.txt");
    if (!fin) 
	{
        cout << "\n?? No student records available.\n";
        return;
    }
    int roll;
    cout << "\nEnter Roll Number to search: ";
    cin >> roll;
    string line; bool found = false;
    while (getline(fin, line)) 
	{
        int storedRoll = stoi(line.substr(0, line.find("|")));
        if (storedRoll == roll) 
		{
            found = true;
            Student s;
            string marksStr;
            size_t pos1 = line.find("|");
            size_t pos2 = line.find("|", pos1 + 1);
            size_t pos3 = line.find("|", pos2 + 1);
            size_t pos4 = line.find("|", pos3 + 1);
            size_t pos5 = line.find("|", pos4 + 1);
            s.rollNo = stoi(line.substr(0, pos1));
            s.name = line.substr(pos1 + 1, pos2 - pos1 - 1);
            marksStr = line.substr(pos2 + 1, pos3 - pos2 - 1);
            int idx = 0; string temp = "";
            for (char c : marksStr) 
			{
                if (c == ' ') { s.marks[idx++] = stof(temp); temp = ""; }
                else temp += c;
            }
            s.total = stof(line.substr(pos3 + 1, pos4 - pos3 - 1));
            s.average = stof(line.substr(pos4 + 1, pos5 - pos4 - 1));
            s.grade = line[pos5 + 1];
            cout << "\n--- Student Record Found ---\n";
            cout << "Roll No   : " << s.rollNo << endl;
            cout << "Name      : " << s.name << endl;
            cout << "Marks     : ";
            for (int i = 0; i < 5; i++) cout << s.marks[i] << " ";
            cout << "\nTotal     : " << s.total;
            cout << "\nAverage   : " << s.average;
            cout << "\nGrade     : " << s.grade << endl;
            cout << "-----------------------------\n";
            break;
        }
    }
    if (!found) cout << "\n? No student found with Roll Number " << roll << ".\n";
    fin.close();
}
// Main Menu
int main()
{
    int choice;
    cout << "=============================================\n";
    cout << " Welcome to the Student Result Management System\n";
    cout << "=============================================\n";
    while (true) 
	{
        cout << "\nPlease select an option:\n";
        cout << "1. Add New Student\n";
        cout << "2. View All Students\n";
        cout << "3. Search Student by Roll Number\n";
        cout << "4. Exit\n";
        cout << "---------------------------------------------\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) 
		{
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: cout << "\nThank you for using the system. Goodbye!\n"; return 0;
            default: cout << "\n?? Invalid choice. Please try again.\n";
        }
    }
}

