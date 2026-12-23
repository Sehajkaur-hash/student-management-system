#include<iostream>
#include<string>
#include<fstream>
using namespace std;

struct student
{
    string name;
    int rollNo;
    float marks;
};

void saveData(student students[], int count)
{
    ofstream file("students.txt");

if(!file)
{
    cout <<"Error: Unable to save data!";
    return;
}

    for (int i = 0; i < count; i++)
    {
        file << students[i].name << endl;
        file << students[i].rollNo << endl;
        file << students[i].marks << endl;
    }

    file.close();

}
void loadData(student students[], int &count)
{
    ifstream file("students.txt");

    count = 0;

    if(!file)
    {
        return;
    }

    while(count < 100 && getline(file, students[count].name))
    {
        if(!(file >> students[count].rollNo))
            break;

        if(!(file >> students[count].marks))
            break;

        file.ignore(1000, '\n');

        count++;
    }

    file.close();
}

int main()
{
    student students[100];
int count =0;
loadData(students, count);

while(true)
{
    int choice;

    cout << "===== STUDENT MANAGEMENT SYSTEM =====" << endl;

    cout << "1. Add Student" << endl;
    cout << "2. View Students" << endl;
    cout << "3. Search Student" << endl;
    cout << "4. Update Student" << endl;
    cout << "5. Delete Student" << endl;
    cout << "6. Exit" << endl;
    cout << "7. search by name" << endl;
    cout <<"8.Sort Student by Marks"<<endl;

    cout << "Enter your choice: ";
    cin >> choice;

    if(cin.fail())
{
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Invalid Input! Enter numbers only.";
    continue;
}

    switch(choice)
    {

     case 1:
{
    if(count >= 100)
    {
        cout << "Student Limit Reached!";
        break;
    }

    cout << "Enter Student Name: ";
    cin.ignore();
    getline(cin, students[count].name);

    cout << "Enter Roll Number: ";
    cin >> students[count].rollNo;

    if(cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid Roll Number!";
        break;
    }

    bool duplicate = false;

    for(int i = 0; i < count; i++)
    {
        if(students[i].rollNo == students[count].rollNo)
        {
            duplicate = true;
            break;
        }
    }

    if(duplicate)
    {
        cout << "Roll Number Already Exists!";
        break;
    }

    cout << "Enter Marks: ";
    cin >> students[count].marks;

    if(cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid Input!";
    }
    else if(students[count].marks >= 0 && students[count].marks <= 100)
    {
        count++;
        saveData(students, count);
        cout << "Student Added Successfully!";
    }
    else
    {
        cout << "Invalid Marks! Enter marks between 0 and 100.";
    }

    break;
} 
    
    
        case 2:
{
    if(count == 0)
    {
        cout << "No Student Records Found!";
    }
    else
    {
        for(int i = 0; i < count; i++)
        {
            cout << "\nStudent Name: " << students[i].name;
            cout << "\nRoll Number: " << students[i].rollNo;
            cout << "\nMarks: " << students[i].marks;
            cout << "\n-------------------";
        }
    }

    break;
}

        case 3:
{
    int searchRoll;
    bool found = false;

    cout << "Enter Roll Number to Search: ";
cin >> searchRoll;

if(cin.fail())
{
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Invalid Input! Enter numbers only.";
    break;
}

    for(int i = 0; i < count; i++)
    {
        if(students[i].rollNo == searchRoll)
        {
            cout << "\nStudent Found!";
            cout << "\nName: " << students[i].name;
            cout << "\nRoll Number: " << students[i].rollNo;
            cout << "\nMarks: " << students[i].marks;

            found = true;
            break;
        }
    }

    if(found == false)
    {
        cout << "Student Not Found!";
    }

    break;
}

case 7:
{
    string searchName;
    bool found = false;

    cin.ignore();

    cout << "Enter Student Name: ";
    getline(cin, searchName);

    for(int i = 0; i < count; i++)
    {
        if(students[i].name == searchName)
        {
            cout << "Student Found!" << endl;
            cout << "Name: " << students[i].name << endl;
            cout << "Roll No: " << students[i].rollNo << endl;
            cout << "Marks: " << students[i].marks << endl;

            found = true;
            break;
        }
    }

    if(!found)
    {
        cout << "Student Not Found!";
    }

    break;
}

        case 4:
{
    int updateRoll;
    bool found = false;

    cout << "Enter Roll Number to Update: ";
    cin >> updateRoll;

    if(cin.fail())
{
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Invalid Input! Enter numbers only.";
    break;
}

    for(int i = 0; i < count; i++)
    {
        if(students[i].rollNo == updateRoll)
        {
            cout << "Enter New Marks: ";
cin >> students[i].marks;

if(cin.fail())
{
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Invalid Input! Enter numbers only.";
}
else if(students[i].marks >= 0 && students[i].marks <= 100)
{
    saveData(students, count);
    cout << "Marks Updated Successfully!";
}
else
{
    cout << "Invalid Marks! Enter marks between 0 and 100.";
}
            found = true;
            break;
        }
    }

    if(found == false)
    {
        cout << "Student Not Found!";
    }

    break;
}

        case 5:
{
    int deleteRoll;
    bool found = false;

    cout << "Enter Roll Number to Delete: ";
    cin >> deleteRoll;

    if(cin.fail())
{
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Invalid Input! Enter numbers only.";
    break;
}

    for(int i = 0; i < count; i++)
    {
        if(students[i].rollNo == deleteRoll)
        {
            for(int j = i; j < count - 1; j++)
            {
                students[j] = students[j + 1];
            }

            count--;
saveData(students, count);
            cout << "Student Deleted Successfully!";

            found = true;
            break;
        }
    }

    if(found == false)
    {
        cout << "Student Not Found!";
    }

    break;
}

        case 6:
            cout << "Thank You for Using Student Management System";
            return 0;
            
    case 8:
{
    for(int i = 0; i < count - 1; i++)
    {
        for(int j = 0; j < count - i - 1; j++)
        {
            if(students[j].marks < students[j + 1].marks)
            {
                student temp = students[j];

                students[j] = students[j + 1];

                students[j + 1] = temp;
            }
        }
    }

    cout << "Students Sorted by Marks!" << endl;

    for(int i = 0; i < count; i++)
    {
        cout << "Name: " << students[i].name << endl;
        cout << "Roll No: " << students[i].rollNo << endl;
        cout << "Marks: " << students[i].marks << endl;
    }

    saveData(students, count);

    break;
}
default:
            cout << "Invalid Choice";
}   
}
    return 0;
}