#include <iostream>
#include <cstdlib>
#include <vector>
#include <fstream>


using namespace std;

void mark_task();
void delete_list();
void save_data();
void add_list();
void show_task();
void set_priority();
void load_data();

struct Task{

    string t;
    bool done;
    
};


vector<Task> tasks;

void mark_task(){
    
    if (tasks.empty()){ 
        
        cout << "No Task Available to Mark" << endl;
        cout << endl;
        return;
    
    }
    
    
    while (true){

        system("cls");
        int n;
        show_task();
        cout << "Enter the task number to done as mark" << endl;
        cin.ignore();
        cout << endl;
        cin >> n;

        if (cin.fail() || n < 1 || n > tasks.size()) {

            cout << "<INVALID...!!!>";
            cin.clear();             
            cin.ignore(1000, '\n');

        }
        else{

            if (tasks[n - 1].done) cout << "Already [DONE]" << endl;
            else{

                tasks[n - 1].done = true;
                cout << "Marked As [DONE]" << endl;
                cout << endl;

            }
        
        }

        char op;
        cout << "Want to Mark More ?... y/n" << endl;
        cout << endl;
        cin >> op;
        if (op == 'n') break;

    }
}


void delete_list(){
    
    if (tasks.empty()){
        cout << "No Tasks Available to Delete." << endl;
        cout << endl;
        return;
    }

    while(true){

        system("cls");
        show_task();

        int n;

        cout << "Enter Task No. To Delete "<< endl;
        cout << endl;
        cin.ignore();

        cin >> n;

        if (cin.fail() || n < 1 || n > tasks.size()){

            cout << "<INVALID...!!!>" << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }else{

            tasks.erase(tasks.begin() + (n - 1));
            cout << "Task Deleted Successfully." << endl;
            cout << endl;

        }

        char op;
        cout << "Want to Delete More?... y/n" << endl;
        cout << endl;
        cin >> op;

        if (op == 'n') break;


    }
    
    
}

void save_data(){
    
    if (tasks.empty()){

        cout << "No tasks to [Save]" << endl;
        return;

    } 
    system("if not exist saves mkdir saves"); // creates a save folder if doesnt exist :(

    string filename;

    cout << "Enter your Filename " << endl;
    cout << endl;
    cin >> filename;
    
    string fullpath = "saves/" + filename + ".txt";

    ofstream file(fullpath);

    if (!file){
        
        cout << "Error Opening File!" << endl;
        return;

    }

    for (int i = 0; i < tasks.size(); i++){

        file << tasks[i].done << "|" << tasks[i].t << endl;
        

    }

    file.close();

    cout << "File Saved Successfully" << endl;

}

void load_data(){

    cout << "List of Files Available" << endl;
    cout << endl;

    system("dir /b saves\\*.txt");

    cout << endl;

    string filename;

    cout << "Enter the filename to open" << endl;
    cout << endl;

    cin >> filename;

    string fullpath = "saves/" + filename + ".txt";

    ifstream file(fullpath);

    if (!file){
        cout << "File Not Found!" << endl;
        return;
    }

    tasks.clear();

    string line;

    while (getline(file, line)){

        int pos = line.find('|');

        if (pos != string::npos){

            Task temp;

            temp.done = stoi(line.substr(0, pos));
            temp.t = line.substr(pos + 1);

            tasks.push_back(temp);
        }

    }

    file.close();

    cout << "Loaded Successfully from " << filename << endl;

}

void add_list(){
    
    string task;

    char o = 'y';

    int count = 0;
    while (o =='y'){
        
        system("cls");

        cout << "Enter your task" << endl;
        cout << endl;
        cin.ignore();
        getline(cin, task);
        if (task != ""){

            Task newtask;

            newtask.t = task;
            newtask.done = false;
            tasks.push_back(newtask);
            count++;
        };
        cout << "Add more task...y/n?" << endl;
        cin >> o;

        
    }

    if (count == 1)cout << "Task Added to your list..." << endl;
    else cout << "Tasks Added to your list..." << endl;
    cout << endl; 
    
}

void show_task(){

    if (tasks.empty()){

        cout << "No task available..." << endl;
        cout << endl;
        return;

    }


    cout << "To do :-" << endl;

    for (int i = 0; i < tasks.size();i++){

        cout << i + 1 << ". " << tasks[i].t << "  ";
        if (tasks[i].done) cout << "[DONE]" << endl;
        else cout << "[PENDING]" << endl;

    }

    cout << endl;
}




void set_priority(){
    
    if (tasks.empty()){

        cout << "No Task Available" << endl;
        cout << endl;
        return;

    }
    while (true){

        system("cls");
        show_task();

        int from, to;

        cout << "Enter Task NO. to Move "<< endl;
        cin >> from;

        cout << "Enter new order NO. " << endl;
        cin >> to;

        if (cin.fail() || from < 1 || from > tasks.size() || to < 1 || to > tasks.size()){
            
            cout << "<INVALID...!!!>" << endl;
            cin.clear();
            cin.ignore(1000, '\n');

        }else{

            Task temp = tasks[from - 1];
            tasks.erase(tasks.begin() + (from - 1));
            tasks.insert(tasks.begin() + (to - 1), temp);

            cout << "Ordered Updated Successfully " << endl;
            cout << endl;

        }

        char op;
        cout << "Want to Reorder More?... y/n" << endl;
        cin >> op;

        if (op == 'n') break;

    }
     
    
}

int main(){

    
    string op;
    
    
    while (true){

        system("cls");

        cout << "====To Do List====" << endl;
        cout << endl;
        
        cout << "You can perform the following action->" << endl;
        cout << "|| save || add || del || mark || order || show || load" << endl;
        cout << endl;
        cout << "Enter the action... OR Type \"ex\" to exit" << endl;
        cout << endl;
        cin >> op;
        cout << endl;
        
        if (op == "ex"){
            
            cout << "Exiting..." << endl;
            cout << endl;
            break;
            
        }
        else if (op == "save") save_data();
        else if (op == "add") add_list();
        else if (op == "del") delete_list();
        else if (op == "mark") mark_task();
        else if (op == "show") show_task();
        else if (op == "order") set_priority();
        else if (op == "load") load_data();
        else {
            
            cout << "<Invalid Choice !>" << endl;
            cout << endl;
        }
        
        
        system("pause");
        
    }


    return 0;
}