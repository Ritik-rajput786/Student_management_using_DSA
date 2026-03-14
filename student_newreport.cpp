#include<iostream>
#include<iomanip>
#include<stack>
#include<queue>

using namespace std;

// ================= STUDENT CLASS =================

class student
{
    int rollno;
    char name[50];
    int p_marks, c_marks, m_marks, e_marks, cs_marks;
    double per;
    char grade;

public:
    student() {}

    void calculate()
    {
        per = (p_marks + c_marks + m_marks + e_marks + cs_marks) / 5.0;

        if(per >= 60) grade = 'A';
        else if(per >= 50) grade = 'B';
        else if(per >= 33) grade = 'C';
        else grade = 'F';
    }

    void getdata()
    {
        cout<<"\nEnter Roll No: ";
        cin>>rollno;

        cout<<"Enter Name: ";
        cin.ignore();
        cin.getline(name,50);

        cout<<"Physics: "; cin>>p_marks;
        cout<<"Chemistry: "; cin>>c_marks;
        cout<<"Maths: "; cin>>m_marks;
        cout<<"English: "; cin>>e_marks;
        cout<<"Computer Science: "; cin>>cs_marks;

        calculate();
    }

    void showdata() const
    {
        cout<<"\nRoll No: "<<rollno;
        cout<<"\nName: "<<name;
        cout<<"\nPhysics: "<<p_marks;
        cout<<"\nChemistry: "<<c_marks;
        cout<<"\nMaths: "<<m_marks;
        cout<<"\nEnglish: "<<e_marks;
        cout<<"\nCS: "<<cs_marks;
        cout<<"\nPercentage: "<<per;
        cout<<"\nGrade: "<<grade<<endl;
    }

    int retrollno() const
    {
        return rollno;
    }
};

// ================= LINKED LIST NODE =================

struct Node
{
    student data;
    Node* next;

    Node(student s)
    {
        data = s;
        next = NULL;
    }
};

// ================= STUDENT LIST =================

class StudentList
{
    Node* head;

public:
    stack<student> undoStack;     // For Undo
    queue<student> resultQueue;   // For FIFO processing

    StudentList()
    {
        head = NULL;
    }

    // INSERT (Linked List)
    void insert(student s)
    {
        Node* newNode = new Node(s);

        if(head == NULL)
        {
            head = newNode;
            return;
        }

        Node* temp = head;
        while(temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }

    // DISPLAY (Recursion)
    void displayRecursive(Node* temp)
    {
        if(temp == NULL)
            return;

        temp->data.showdata();
        cout<<"---------------------\n";

        displayRecursive(temp->next);
    }

    void display()
    {
        if(head == NULL)
        {
            cout<<"\nNo Records Found\n";
            return;
        }

        displayRecursive(head);
    }

    // SEARCH (Recursion)
    Node* searchRecursive(Node* temp, int roll)
    {
        if(temp == NULL)
            return NULL;

        if(temp->data.retrollno() == roll)
            return temp;

        return searchRecursive(temp->next, roll);
    }

    void search(int roll)
    {
        Node* result = searchRecursive(head, roll);

        if(result != NULL)
            result->data.showdata();
        else
            cout<<"\nRecord Not Found\n";
    }

    // DELETE (Linked List + Stack)
    void deleteStudent(int roll)
    {
        Node* temp = head;
        Node* prev = NULL;

        while(temp != NULL)
        {
            if(temp->data.retrollno() == roll)
            {
                if(prev == NULL)
                    head = temp->next;
                else
                    prev->next = temp->next;

                undoStack.push(temp->data);   // Save for undo
                delete temp;

                cout<<"\nRecord Deleted\n";
                return;
            }

            prev = temp;
            temp = temp->next;
        }

        cout<<"\nRecord Not Found\n";
    }

    // UNDO DELETE (Stack)
    void undoDelete()
    {
        if(!undoStack.empty())
        {
            student s = undoStack.top();
            undoStack.pop();
            insert(s);

            cout<<"\nUndo Successful\n";
        }
        else
        {
            cout<<"\nNothing to Undo\n";
        }
    }

    // QUEUE PROCESSING
    void processResults()
    {
        if(head == NULL)
        {
            cout<<"\nNo Records Available\n";
            return;
        }

        Node* temp = head;

        while(temp != NULL)
        {
            resultQueue.push(temp->data);
            temp = temp->next;
        }

        cout<<"\nProcessing Students (FIFO Order)\n";

        while(!resultQueue.empty())
        {
            student s = resultQueue.front();
            resultQueue.pop();

            s.showdata();
            cout<<"-------------------\n";
        }
    }
};

// ================= MAIN FUNCTION =================

int main()
{
    StudentList list;
    int choice, roll;

    do
    {
        cout<<"\n\n===== STUDENT MANAGEMENT SYSTEM (DSA - No File) =====";
        cout<<"\n1. Add Student";
        cout<<"\n2. Display All (Recursive)";
        cout<<"\n3. Search Student (Recursive)";
        cout<<"\n4. Delete Student";
        cout<<"\n5. Undo Delete (Stack)";
        cout<<"\n6. Process Results (Queue)";
        cout<<"\n7. Exit";
        cout<<"\nEnter Choice: ";
        cin>>choice;

        switch(choice)
        {
            case 1:
            {
                student s;
                s.getdata();
                list.insert(s);
                break;
            }

            case 2:
                list.display();
                break;

            case 3:
                cout<<"Enter Roll No: ";
                cin>>roll;
                list.search(roll);
                break;

            case 4:
                cout<<"Enter Roll No to Delete: ";
                cin>>roll;
                list.deleteStudent(roll);
               

            case 5:
                list.undoDelete();
                break;

            case 6:
                list.processResults();
                

            case 7:
                cout<<"Exiting...\n";
                break;

            default:
                cout<<"Invalid Choice\n";
        }

    } while(choice != 7);

    return 0;
}