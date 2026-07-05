#include <iostream>
#include <fstream>
#include <cstdio>
using namespace std;

struct Student
{
    int id;
    char name[30];
    int age;
    char course[30];
    float marks;
};

Student s;

void addStudent()
{
    ofstream file("students.txt", ios::binary | ios::app);

    cout << "\nEnter Student ID: ";
    cin >> s.id;

    cout << "Enter Name: ";
    cin >> s.name;

    cout << "Enter Age: ";
    cin >> s.age;

    cout << "Enter Course: ";
    cin >> s.course;

    cout << "Enter Marks: ";
    cin >> s.marks;

    file.write((char*)&s, sizeof(s));
    file.close();

    cout << "\nStudent Added Successfully!\n";
}

void displayStudents()
{
    ifstream file("students.txt", ios::binary);

    cout << "\n===== Student Records =====\n";

    while(file.read((char*)&s, sizeof(s)))
    {
        cout << "\nStudent ID : " << s.id;
        cout << "\nName       : " << s.name;
        cout << "\nAge        : " << s.age;
        cout << "\nCourse     : " << s.course;
        cout << "\nMarks      : " << s.marks;
        cout << "\n---------------------------";
    }

    file.close();
}

void searchStudent()
{
    ifstream file("students.txt", ios::binary);

    int id;
    bool found = false;

    cout << "\nEnter Student ID to Search: ";
    cin >> id;

    while(file.read((char*)&s, sizeof(s)))
    {
        if(s.id == id)
        {
            cout << "\nStudent Found";
            cout << "\nID     : " << s.id;
            cout << "\nName   : " << s.name;
            cout << "\nAge    : " << s.age;
            cout << "\nCourse : " << s.course;
            cout << "\nMarks  : " << s.marks << endl;

            found = true;
            break;
        }
    }

    if(!found)
        cout << "\nStudent Not Found!\n";

    file.close();
}

void updateStudent()
{
    fstream file("students.txt", ios::binary | ios::in | ios::out);

    int id;
    bool found = false;

    cout << "\nEnter Student ID to Update: ";
    cin >> id;

    while(file.read((char*)&s, sizeof(s)))
    {
        if(s.id == id)
        {
            cout << "\nEnter New Name: ";
            cin >> s.name;

            cout << "Enter New Age: ";
            cin >> s.age;

            cout << "Enter New Course: ";
            cin >> s.course;

            cout << "Enter New Marks: ";
            cin >> s.marks;

            file.seekp(-sizeof(s), ios::cur);
            file.write((char*)&s, sizeof(s));

            found = true;
            break;
        }
    }

    file.close();

    if(found)
        cout << "\nStudent Updated Successfully!\n";
    else
        cout << "\nStudent Not Found!\n";
}

void deleteStudent()
{
    ifstream file("students.txt", ios::binary);
    ofstream temp("temp.txt", ios::binary);

    int id;
    bool found = false;

    cout << "\nEnter Student ID to Delete: ";
    cin >> id;

    while(file.read((char*)&s, sizeof(s)))
    {
        if(s.id != id)
        {
            temp.write((char*)&s, sizeof(s));
        }
        else
        {
            found = true;
        }
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if(found)
        cout << "\nStudent Deleted Successfully!\n";
    else
        cout << "\nStudent Not Found!\n";
}

int main()
{
    int choice;

    do
    {
        cout << "\n==============================";
        cout << "\n STUDENT MANAGEMENT SYSTEM";
        cout << "\n==============================";
        cout << "\n1. Add Student";
        cout << "\n2. Display Students";
        cout << "\n3. Search Student";
        cout << "\n4. Update Student";
        cout << "\n5. Delete Student";
        cout << "\n6. Exit";
        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while(choice != 6);

    return 0;
}
