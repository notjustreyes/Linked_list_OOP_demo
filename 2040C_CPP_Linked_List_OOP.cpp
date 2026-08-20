#include <iostream>
using namespace std;

/*
Here we'll be programming a linked list with OOP
1. make a class listnode, this will be the blueprints each time you want to create a node in the linked list
    - the listnode will take in 2 variables:
        - a value (usually a number)
        - a pointer pointing to the next node - of class type;
2. next, define the constructors (the values that will be initialise when you create your object/instance)
    - this will initialise the values of the node whenever you create it, so you dont have to initialise it
      in another line using functions. val and ptr are encapsulated so youll need to add via a function if
      you need to change the value
*/

//create the class listnode, with parameters being int val, and listnode* next; make sure its in private
class listnode {
private:
    int val;    
    listnode* next;

public:
//initialise your constructors, you can define it here or abstract it
//constructors are automatically called when your object is created
    listnode(int); //if u're abstracting it out, just need put data type inside () if there are any

    friend class list; // declare here
};

listnode::listnode(int value) {     //remember the :: when abstracting
    val = value;
    next = nullptr;

}

/*
create another class, named list, this will be the "head" of your linkedlist always
    - it should contain:
        - item: the number of nodes you have
        - head ptr of type listnode: a pointer to the first node of the list (aka the head)
            - i.e. a class listnode pointer that points to the address of head***
    - these should be in private so that it cant be directly altered
*/

class list {
private:
    int size;
    listnode* head;
public:
//add the constructor to initialise it to item = 0; head point to null
//we'll try to define the constructor within the class
    list() {
        size = 0;
        head = nullptr;
    }

//add destructor to automatically delete all the nodes once your program ends (or when the instance is deleted)
//that way you dont have to loop through and delete the nodes b4 the program ends
//when declaring destructors, it must have:
//      - a tilda (~) infront of the destructor
//      - same name as the class
// here we'll abstract it out of the class
    ~list();

//here we'll declare methods (functions native to this class), like inserting, removing, etc.

    //we need to access next in class listnode, but its private
    //solution: use friend function to allow this class to access its private items
    //declare it in listnode, i.e. list is your friend, allow it to access your private contents
    


//add the function to insert at head:
    void inserthead(int val) {
        //create a new node ptr, and allocate memory to the new node, initalise it to val
        listnode* new_node = new listnode(val);
        //make this node -> next point to the head of the linked list
        new_node -> next = head;
        //make head point to the new_node, as this will be the NEW HEAD of the lsit
        head = new_node; //clarify why is it head = new_node and not head -> next = new_node****
        //increment size
        size++;
        cout << "successfully added " << val << " to the list!" << endl;
        cout << "currently there are " << size << " nodes " << endl;
    }
//add a function to remove at the head of the list, abstract it out
//qn, when we abstract it out, and another method uses the method, do order of defining matters??***
    void removehead();

    //create a printing output of the list
    void print_list() {
        listnode* curr_ptr = head;
        if (size != 0) {
            for (int i = 0; i < size; i++) {
                cout << curr_ptr -> val;
                if (i < size - 1) {
                    cout << " --> ";
                }
                curr_ptr = curr_ptr -> next;
            }
            cout << endl;
        }
        else if (size <= 0) cout << "nothing to print, add a node first" << endl;
    }

};


void list::removehead() {
    //create a temp listnode ptr to save the address of the head, add safety precaution for if no nodes to rm
    if (size > 0) {
        listnode* temp = head;
        head = head -> next;
        delete temp;
        size--;
    }
    else {
        cout << "no nodes to delete, add new nodes first" << endl;
        cout << endl;
    }
}

//code destructor
//this should loop through from head to tail until size == 0
list::~list() {
    while (size != 0) {
        removehead();
    }
}

//try it out

int main() {
    //create a head:
    list testing_link_list; //no need () as you are not passing anything to it i.e. no constructors

    while (true) {
        cout << endl;
        cout << R"(what would you like to do? 

        1. testing_link_list.inserthead(val)
        2. testing_link_list.removehead()
        3. testing_link_list.print_list()
        4. end program)" << endl;
        cout << endl;
        int user_input; //rmb to declare separately and initialise if using cin
        cin >> user_input;

        switch(user_input) {
            case 1:
                cout << "what integer would you like to add into the list?" << endl;
                cout << endl;
                int user_value;
                cin >> user_value;
                testing_link_list.inserthead(user_value);
                cout << endl;
                break;
            case 2:
                testing_link_list.removehead();
                cout << "Head successfully removed!" << endl;
                testing_link_list.print_list();
                cout << endl;
                break;
            case 3:
                cout << "printing list..." << endl;
                cout << endl;
                testing_link_list.print_list();
                cout << endl;
                break;
            case 4:
                cout << "ending program, goodbye" << endl;
                cout << endl;
                break;
            default:
                cout << "invalid input, please try again";
                cout << endl;
                break;
        }
        if (user_input == 4) break;
    }
}

    //create a new node
    /*
    testing_link_list.print_list();
    testing_link_list.inserthead(5);
    testing_link_list.print_list();
    testing_link_list.inserthead(20);
    testing_link_list.print_list();
    */






// general pointers: when declaring constructors/destrutcors, they must be the SAME NAME as the class