// main.cpp

#include <iostream> 
#include <stdexcept>

// A node is the building block of the linked list.
// It holds data and pointers to the next and previous nodes.
struct Node {
    int data;
    Node* prev = nullptr;
    Node* next = nullptr;

    // The constructor sets the data and uses in-class initializers for pointers.
    // The empty brackets {} are the constructor's body.
    Node(int val) : data(val) {}
};

// Typedef for convenience (optional but common practice)
typedef struct Node node;

// The main class that manages the collection of nodes.
class DoublyLinkedList {
private:
    node* head; // Pointer to the first node
    node* tail; // Pointer to the last node
    int size;   // To keep track of the number of elements

public:
    // Constructor: Initializes an empty list.
    DoublyLinkedList() {
        head = nullptr;
        tail = nullptr;
        size = 0;
    }

    // Destructor: Cleans up all dynamically allocated memory.
    ~DoublyLinkedList() {
        node* current = head;
        while (current != nullptr) {
            node* next_node = current->next;
            delete current;
            current = next_node;
        }
        head = nullptr;
        tail = nullptr;
        size = 0;
        std::cout << "\nDoubly Linked List destroyed and all memory freed." << std::endl;
    }

    // Adds a new node with the given value to the end of the list.
    void insertAtEnd(int val) {
        node* new_node = new Node(val);
        if (head == nullptr) { // If the list is empty
            head = new_node;
            tail = new_node;
        } else {
            tail->next = new_node;
            new_node->prev = tail;
            tail = new_node;
        }
        size++;
        std::cout << "Inserted " << val << " at end." << std::endl;
    }

    // Adds a new node with the given value to the beginning of the list.
    void insertAtBeginning(int val) {
        node* new_node = new Node(val);
        if (head == nullptr) {
            head = new_node;
            tail = new_node;
        } else {
            new_node->next = head;
            head->prev = new_node;
            head = new_node;
        }
        size++;
        std::cout << "Inserted " << val << " at beginning." << std::endl;
    }

    // Inserts a new node with 'new_val' after the first occurrence of 'search_val'.
    void insertAfterNode(int search_val, int new_val) {
        node* current = head;
        while (current != nullptr && current->data != search_val) {
            current = current->next;
        }

        if (current == nullptr) {
            std::cout << "Node with value " << search_val << " not found. Cannot insert after." << std::endl;
            return;
        }

        if (current == tail) {
            insertAtEnd(new_val);
            return;
        }

        node* new_node = new Node(new_val);
        new_node->next = current->next;
        new_node->prev = current;
        current->next->prev = new_node;
        current->next = new_node;
        size++;
        std::cout << "Inserted " << new_val << " after " << search_val << "." << std::endl;
    }

    // Deletes the first node with the given value from the list.
    void deleteNode(int val) {
        node* current = head;
        while (current != nullptr && current->data != val) {
            current = current->next;
        }

        if (current == nullptr) {
            std::cout << "Node with value " << val << " not found. Cannot delete." << std::endl;
            return;
        }

        if (current->prev == nullptr) { // Deleting the head node
            head = current->next;
            if (head != nullptr) {
                head->prev = nullptr;
            } else {
                tail = nullptr; // List is now empty
            }
        } else if (current->next == nullptr) { // Deleting the tail node
            tail = current->prev;
            if (tail != nullptr) {
                tail->next = nullptr;
            } else {
                head = nullptr; // List is now empty
            }
        } else { // Deleting a middle node
            current->prev->next = current->next;
            current->next->prev = current->prev;
        }

        delete current;
        size--;
        std::cout << "Deleted node with value " << val << "." << std::endl;
    }

    // Displays the elements of the list from head to tail.
    void displayForward() const {
        node* current = head;
        if (current == nullptr) {
            std::cout << "List (Forward): List is empty." << std::endl;
            return;
        }
        std::cout << "List (Forward): ";
        while (current != nullptr) {
            std::cout << current->data;
            if (current->next != nullptr) {
                std::cout << " <-> ";
            }
            current = current->next;
        }
        std::cout << " -> nullptr" << std::endl;
    }

    // Displays the elements of the list from tail to head.
    void displayBackward() const {
        node* current = tail;
        if (current == nullptr) {
            std::cout << "List (Backward): List is empty." << std::endl;
            return;
        }
        std::cout << "List (Backward): ";
        while (current != nullptr) {
            std::cout << current->data;
            if (current->prev != nullptr) {
                std::cout << " <-> ";
            }
            current = current->prev;
        }
        std::cout << " -> nullptr" << std::endl;
    }

    // Searches for a node with the given value.
    node* search(int val) const {
        node* current = head;
        while (current != nullptr) {
            if (current->data == val) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }

    // Checks if the list is empty.
    bool isEmpty() const {
        return head == nullptr;
    }

    // Returns the current number of elements in the list.
    int getSize() const {
        return size;
    }

    // Displays the user menu for interaction.
    void displayMenu() const {
        std::cout << "\n--- Doubly Linked List Menu ---" << std::endl;
        std::cout << "1. Insert at End" << std::endl;
        std::cout << "2. Insert at Beginning" << std::endl;
        std::cout << "3. Insert after a specific node" << std::endl;
        std::cout << "4. Delete a node by value" << std::endl;
        std::cout << "5. Display list (Forward)" << std::endl;
        std::cout << "6. Display list (Backward)" << std::endl;
        std::cout << "7. Check if list is empty" << std::endl;
        std::cout << "8. Get list size" << std::endl;
        std::cout << "9. Search for a value" << std::endl;
        std::cout << "0. Exit" << std::endl;
        std::cout << "-----------------------------" << std::endl;
        std::cout << "Enter your choice: ";
    }
};

// Main function to run the application.
int main() {
    DoublyLinkedList my_list;
    int choice, val, search_val, new_val;

    do {
        my_list.displayMenu();
        std::cin >> choice;

        switch (choice) {
            case 1:
                std::cout << "Enter value to insert at end: ";
                std::cin >> val;
                my_list.insertAtEnd(val);
                break;
            case 2:
                std::cout << "Enter value to insert at beginning: ";
                std::cin >> val;
                my_list.insertAtBeginning(val);
                break;
            case 3:
                std::cout << "Enter value of node to insert after: ";
                std::cin >> search_val;
                std::cout << "Enter new value to insert: ";
                std::cin >> new_val;
                my_list.insertAfterNode(search_val, new_val);
                break;
            case 4:
                std::cout << "Enter value of node to delete: ";
                std::cin >> val;
                my_list.deleteNode(val);
                break;
            case 5:
                my_list.displayForward();
                break;
            case 6:
                my_list.displayBackward();
                break;
            case 7:
                if (my_list.isEmpty()) {
                    std::cout << "List is empty." << std::endl;
                } else {
                    std::cout << "List is NOT empty." << std::endl;
                }
                break;
            case 8:
                std::cout << "List size: " << my_list.getSize() << std::endl;
                break;
            case 9:
                std::cout << "Enter value to search for: ";
                std::cin >> val;
                if (my_list.search(val) != nullptr) {
                    std::cout << "Value " << val << " found in the list." << std::endl;
                } else {
                    std::cout << "Value " << val << " not found in the list." << std::endl;
                }
                break;
            case 0:
                std::cout << "Exiting program." << std::endl;
                break;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
        }
    } while (choice != 0);

    return 0;
}
