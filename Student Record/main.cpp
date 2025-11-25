#include <iostream>
#include <bits/stdc++.h>
#include <vector>
#include <string>
#include <numeric>

using namespace std;

struct Student
{
    string name;
    int rollNumber;
    vector<double> subjectMarks;
    double TotalMarks = 0.0;
    double AverageMarks = 0.0;
    char Grade;

    void Result()
    {
        if(!subjectMarks.empty())
        {
            TotalMarks = accumulate(subjectMarks.begin(),subjectMarks.end(),0.0);
            AverageMarks = TotalMarks / subjectMarks.size();

            if(AverageMarks >=90)
            {
                Grade = 'A';
            }
            else if(AverageMarks >=75)
            {
                Grade = 'B';
            }
            else if(AverageMarks >=60)
            {
                Grade = 'C';
            }
            else if(AverageMarks >=40)
            {
                Grade = 'D';
            }
            else
            {
                Grade = 'F';

            }
        }
    }
    void display() const
    {
        cout << left << setw(15) <<name
             << setw(10) << rollNumber
             << setw(10) << TotalMarks
             << setw(10) << AverageMarks
             << setw(5) << Grade << endl;
    }
    void displayStudent()const
    {
        cout<<"\n-----------Student Details-----------\n"<<endl;
        cout<<"Name         :"<<name<<endl;
        cout<<"Roll Number  :"<<rollNumber<<endl;
        cout<<"Marks        :";
        for(double mark : subjectMarks)cout<<mark<<" ";
        cout<< "\nTotal Marks  :"<<TotalMarks
            <<"\nAverage Marks:"<<AverageMarks
            <<"\nGrade        :"<<Grade<<endl;
        cout<< "--------------------------------------\n";
        cout<<endl;
    }

};

void addStudent(vector<Student>&students)
{
    int numStudents;
    cout<<"Enter number of Student :";
    cin>>numStudents;
    for(int j=0; j<numStudents; j++)
    {
    Student newStudent;
    cout<<"Enter Student Name :";
    cin.ignore();
    getline(cin,newStudent.name);
    cout<<"Enter Roll Number :";
    cin>>newStudent.rollNumber;

    int numSubjects;
    cout<<"Enter number of subjects :";
    cin>>numSubjects;
    for(int i=0; i<numSubjects; i++)
    {
        double mark;
        cout<<"Subject "<<(i+1)<<" :";
        cin>>mark;
        newStudent.subjectMarks.push_back(mark);
    }
    newStudent.Result();
    students.push_back(newStudent);
    cout<<"Student added successfully"<<endl;
    cout<<endl;
    }

}
// Function to view all student records
void viewStudents(const vector<Student>& students)
{
    if(students.empty())
    {
        cout<<"No student records to display"<<endl;
        return;
    }
    for(const auto& student : students)
    {
        student.displayStudent();
    }
}
//Function to edit a student record
void editStudent(vector<Student>&students)
{
    int rolltoEdit;
    cout<<"Enter Roll Number of student to edit :";
    cin>>rolltoEdit;
    for(auto&student : students)
    {
        if(student.rollNumber == rolltoEdit)
        {
            cout<<"Editing record for"<<" "<<student.name<<endl;
            cout<<"Enter new Name (current: "<<student.name<<"):";
            getline(cin,student.name);

//Edit Marks
char choice;
cout<<"Do you want edit subject marks? (y/n):";
cin>>choice;
if(tolower(choice) == 'y')
{
    student.subjectMarks.clear();
    int numSubjects;
    cout<<"Enter new mark of subjects : ";
    cin>>numSubjects;
    for(int i=0; i<numSubjects; ++i)
    {
        double mark;
        cout<<"Enter mark for subject"<<(i+1)<<" :";
        cin>>mark;
        student.subjectMarks.push_back(mark);
    }
}
student.Result();
cout<<"Student record updated successfully"<<endl;
cout<<endl;
return;

        }
    }
 cout<<"Student with Roll Number "<<rolltoEdit<<"Not found"<<endl;
}
//Function to delete a student record
void deleteStudent(vector<Student>&students)
{
    int rolltodelete;
    cout<<"Enter Roll number to delete:";
    cin>>rolltodelete;

    for(auto it =students.begin();it!=students.end();++it)
    {
        if(it->rollNumber == rolltodelete)
        {
            cout<<"Delete record for"<<" "<<it->name<<endl;
            students.erase(it);
            cout<<"Student record delete successfully"<<endl;
            cout<<endl;
            return;
        }
    }
            cout<<"Student with Roll Number"<<rolltodelete<<"Not found"<<endl;
}

int main()
{
    vector<Student>students;
    int choice;
    do
    {
        cout<<"Student Management System"<<endl;
        cout<<"1. Add student"<<endl;
        cout<<"2. View students"<<endl;
        cout<<"3. Edit student"<<endl;
        cout<<"4. Delete student"<<endl;
        cout<<"5. Exit"<<endl;
        cout<<"Enter your choice :";
        cin>>choice;
        cout<<endl;

        switch(choice)
        {
        case 1:
            addStudent(students);
            break;
        case 2:
            viewStudents(students);
            break;
        case 3:
            editStudent(students);
            break;
        case 4:
            deleteStudent(students);
            break;
        case 5:
            cout<<"Exiting program"<<endl;
            break;
        default:
            cout<<"Invalid choice. please try again"<<endl;
        }
    }
    while(choice !=5);
    return 0;
}
