#include <iostream>
#include <string>

using namespace std;

struct Furniture {
    string name;
    string type;
    double price;
    Furniture* next;
};

struct Supplier {
    string name;
    string phone;
    int ID;
    Supplier* next;
};

struct Assignment {
    Furniture* furniture;
    Supplier* supplier;
    Assignment* next;
};

Assignment* assignmentList = NULL;
Furniture* furnitureList = NULL;
Supplier* supplierList = NULL;


void addFurniture() {
    Furniture* newFurniture = new Furniture;
    cout << "Enter furniture name: ";
    cin >> newFurniture->name;
    cout << "Enter furniture type: ";
    cin >> newFurniture->type;
    cout << "Enter furniture price: ";
    cin >> newFurniture->price;

    newFurniture->next = furnitureList;
    furnitureList = newFurniture;

    cout << "Furniture added to inventory." << endl;
}
void addSupplier() {
    Supplier* newSupplier = new Supplier;
    cout << "Enter supplier name: ";
    cin >> newSupplier->name;
    cout << "Enter supplier phone number: ";
    cin >> newSupplier->phone;
    cout << "Enter supplier ID: ";
    cin >> newSupplier->ID;

    newSupplier->next = supplierList;
    supplierList = newSupplier;

    cout << "Supplier added to the list." << endl;
}



void FurnitureList() {
    Furniture* currentFurniture = furnitureList;

    if (!currentFurniture) {
        cout << "No furniture found." << endl;
        return;
    }

    cout << "Furniture List:" << endl;
    cout << "number	" <<"Name	"<<"Type	"<<"Price"<<endl;
    int index = 1;
    while (currentFurniture) {
        cout <<index <<"	"<<currentFurniture->name<<"	"<<currentFurniture->type<<"	"<<currentFurniture->price<<endl;
        cout << "-------------------------------"<<endl;
        currentFurniture = currentFurniture->next;
        index++;
    }
}
void SupplierList() {
    Supplier* currentSupplier = supplierList;

    if (!currentSupplier) {
        cout << "No suppliers found." << endl;
        return;
    }

    cout << "Supplier List:" << endl;
	cout << "Name	"<<"	Phone	"<<"   ID	"<<endl; 
    while (currentSupplier) {
        cout <<currentSupplier->name <<"	"<<currentSupplier->phone <<"	"<<currentSupplier->ID << endl;
       cout << "----------------------------------"<<endl;
        currentSupplier = currentSupplier->next;
    }
}
void updateSupplier() {
    Supplier* currentSupplier = supplierList;
    int supplierIndex = 1;

    cout << "Supplier List:" << endl;
    cout << "Index\tName\tPhone\tID" << endl;

    while (currentSupplier) {
        cout << supplierIndex << "\t" << currentSupplier->name << "\t" << currentSupplier->phone << "\t" << currentSupplier->ID << endl;
        currentSupplier = currentSupplier->next;
        supplierIndex++;
    }

    cout << "Enter the index of the supplier to update: ";
    int index;
    cin >> index;
	index-=1;
    currentSupplier = supplierList;
    int currentIndex = 1;

    while (currentSupplier && currentIndex < index) {
        currentSupplier = currentSupplier->next;
        currentIndex++;
    }

    if (currentSupplier) {
        cout << "Enter new supplier name: ";
        cin >> currentSupplier->name;
        cout << "Enter new supplier phone: ";
        cin >> currentSupplier->phone;
        cout << "Enter new supplier ID: ";
        cin >> currentSupplier->ID;
        cout << "Supplier updated." << endl;
    } else {
        cout << "Invalid index." << endl;
    }
}
void updateFurniture() {
    if (!furnitureList) {
        cout << "There is no furniture in the system." << endl;
        return;
    }

    FurnitureList();

    int furnitureIndex;
    cout << "Enter the index of the furniture to update: ";
    cin >> furnitureIndex;
    furnitureIndex-=1;

    Furniture* currentFurniture = furnitureList;
    int currentIndex = 1;

    while (currentFurniture && currentIndex < furnitureIndex) {
        currentFurniture = currentFurniture->next;
        currentIndex++;
    }

    if (currentFurniture) {
        cout << "Enter new furniture name: ";
        cin >> currentFurniture->name;
        cout << "Enter new furniture type: ";
        cin >> currentFurniture->type;
        cout << "Enter new furniture price: ";
        cin >> currentFurniture->price;
        cout << "Furniture updated." << endl;
    } else {
        cout << "Invalid index." << endl;
    }
}



void assignFurnitureToSupplier() {
    if (!furnitureList || !supplierList) {
        cout << "There are no furniture or suppliers in the system." << endl;
        return;
    }

    cout << "Furniture List\t\t\t\tSupplier List:" << endl;
    Furniture* currentFurniture = furnitureList;
    Supplier* currentSupplier = supplierList;
    int index = 1;

    while (currentFurniture || currentSupplier) {
        // Print furniture details
        if (currentFurniture) {
            cout << index << ". " << currentFurniture->name << " (" << currentFurniture->type << ", $" << currentFurniture->price << ")";
            currentFurniture = currentFurniture->next;
        } else {
            cout << " ";
        }

        cout << "\t\t\t\t";

        // Print supplier details
        if (currentSupplier) {
            cout << index << ". " << currentSupplier->name << " (" << currentSupplier->phone << ", ID: " << currentSupplier->ID << ")";
            currentSupplier = currentSupplier->next;
        } else {
            cout << " ";
        }

        cout << endl;
        index++;
    }

    int furnitureIndex, supplierIndex;
    cout << "Enter the index of the furniture to assign: ";
    cin >> furnitureIndex;
    furnitureIndex -= 1;
    cout << "Enter the index of the supplier to assign to: ";
    cin >> supplierIndex;
    supplierIndex -= 1;

    // Traverse to the selected furniture
    currentFurniture = furnitureList;
    int i = 0;
    while (currentFurniture && i < furnitureIndex) {
        currentFurniture = currentFurniture->next;
        i++;
    }

    // Traverse to the selected supplier
    currentSupplier = supplierList;
    i = 0;
    while (currentSupplier && i < supplierIndex) {
        currentSupplier = currentSupplier->next;
        i++;
    }

    // Check if the furniture is already assigned to a supplier
    Assignment* checkAssignment = assignmentList;
    while (checkAssignment) {
        if (checkAssignment->furniture == currentFurniture) {
            cout << "This furniture is already assigned to a supplier." << endl;
            return;
        }
        checkAssignment = checkAssignment->next;
    }

    if (currentFurniture && currentSupplier) {
        cout << currentFurniture->name << " has been assigned to " << currentSupplier->name << endl;

        // Create a new assignment
        Assignment* newAssignment = new Assignment;
        newAssignment->furniture = currentFurniture;
        newAssignment->supplier = currentSupplier;
        newAssignment->next = assignmentList;

        // Update the assignment list
        assignmentList = newAssignment;
    } else {
        cout << "Invalid index." << endl;
    }
}
void removeFurnitureFromSupplier() {
    if (!furnitureList || !supplierList) {
        cout << "There are no furniture or suppliers in the system." << endl;
        return;
    }

    cout << "Furniture List\t\t\t\tSupplier List:" << endl;
    Furniture* currentFurniture = furnitureList;
    Supplier* currentSupplier = supplierList;
    int index = 1;

    while (currentFurniture || currentSupplier) {
        // Print furniture details
        if (currentFurniture) {
            cout << index << ". " << currentFurniture->name << " (" << currentFurniture->type << ", $" << currentFurniture->price << ")";
            currentFurniture = currentFurniture->next;
        } else {
            cout << " ";
        }

        cout << "\t\t\t\t";

        // Print supplier details
        if (currentSupplier) {
            cout << index << ". " << currentSupplier->name << " (" << currentSupplier->phone << ", ID: " << currentSupplier->ID << ")";
            currentSupplier = currentSupplier->next;
        } else {
            cout << " ";
        }

        cout << endl;
        index++;
    }

    int furnitureIndex, supplierIndex;
    cout << "Enter the index of the furniture to remove: ";
    cin >> furnitureIndex;
    furnitureIndex-=1;
    cout << "Enter the index of the supplier to remove from: ";
    cin >> supplierIndex;
    supplierIndex-=1;

    int i = 1;

    // Traverse to the selected furniture
    currentFurniture = furnitureList;
    while (currentFurniture && i < furnitureIndex) {
        currentFurniture = currentFurniture->next;
        i++;
    }

    i = 1;

    // Traverse to the selected supplier
    currentSupplier = supplierList;
    while (currentSupplier && i < supplierIndex) {
        currentSupplier = currentSupplier->next;
        i++;
    }

    if (currentFurniture && currentSupplier) {
        cout << currentFurniture->name << " has been removed from " << currentSupplier->name << endl;

        // Remove the assignment from the assignment list
        Assignment* currentAssignment = assignmentList;
        Assignment* prevAssignment = NULL;

        while (currentAssignment) {
            if (currentAssignment->furniture == currentFurniture && currentAssignment->supplier == currentSupplier) {
                if (prevAssignment) {
                    prevAssignment->next = currentAssignment->next;
                } else {
                    assignmentList = currentAssignment->next;
                }

                delete currentAssignment;
                break;
            }

            prevAssignment = currentAssignment;
            currentAssignment = currentAssignment->next;
        }
    } else {
        cout << "Invalid index." << endl;
    }
}
void searchFurniture() {
    if (!furnitureList) {
        cout << "There is no furniture in the system." << endl;
        return;
    }

    cout << "Enter furniture name to search for: ";
    string name;
    cin.ignore();
    getline(cin, name);

    Furniture* currentFurniture = furnitureList;
    bool found = false;

    while (currentFurniture) {
        if (currentFurniture->name == name) {
            cout << "Furniture Found:" << endl;
            cout << "Name: " << currentFurniture->name << ", Type: " << currentFurniture->type << ", Price: " << currentFurniture->price << endl;

            // Search for supplier details for this furniture
            Supplier* currentSupplier = supplierList;
            while (currentSupplier) {
                if (currentSupplier->name == currentFurniture->name) {
                    cout << "Assigned to Supplier: " << currentSupplier->name << endl;
                    found = true;
                    break;
                }
                currentSupplier = currentSupplier->next;
            }

            break;
        }

        currentFurniture = currentFurniture->next;
    }

    if (!found) {
        cout << "Furniture not found." << endl;
    }
}
void searchSupplier() {
    if (!supplierList) {
        cout << "There are no suppliers in the system." << endl;
        return;
    }

    cout << "Enter supplier name to search for: ";
    string name;
    cin.ignore();
    getline(cin, name);

    Supplier* currentSupplier = supplierList;
    bool found = false;

    while (currentSupplier) {
        if (currentSupplier->name == name) {
            cout << "Supplier Found:" << endl;
            cout << "Name: " << currentSupplier->name << ", Phone: " << currentSupplier->phone << ", ID: " << currentSupplier->ID << endl;

            // Search for furniture details for this supplier
            Furniture* currentFurniture = furnitureList;
            while (currentFurniture) {
                if (currentFurniture->name == currentSupplier->name) {
                    cout << "Supplies Furniture: " << currentFurniture->name << endl;
                    found = true;
                    break;
                }
                currentFurniture = currentFurniture->next;
            }

            break;
        }

        currentSupplier = currentSupplier->next;
    }

    if (!found) {
        cout << "Supplier not found." << endl;
    }
}




void deleteSupplier() {
    if (!supplierList) {
        cout << "There are no suppliers in the system." << endl;
        return;
    }

    SupplierList();

    int choice;
    cout << "Choose deletion option:" << endl;
    cout << "1. Delete a specific supplier by index." << endl;
    cout << "2. Delete all suppliers." << endl;
    cout << "Enter your choice: ";
    cin >> choice;

    if (choice == 1) {
        // Delete a specific supplier by index
        int index;
        cout << "Enter the number of the supplier you want to delete: ";
        cin >> index;
        index=index-1;

        Supplier* currentSupplier = supplierList;
        Supplier* prevSupplier = NULL;
        int currentIndex = 0;

        while (currentSupplier && currentIndex < index) {
            prevSupplier = currentSupplier;
            currentSupplier = currentSupplier->next;
            currentIndex++;
        }

        if (currentSupplier) {
            if (prevSupplier) {
                prevSupplier->next = currentSupplier->next;
            } else {
                supplierList = currentSupplier->next;
            }

            delete currentSupplier;
            cout << "Supplier delete "<< endl;
        } else {
            cout << "Invalid number." << endl;
        }
    } else if (choice == 2) {
        // Delete all suppliers
        Supplier* currentSupplier = supplierList;
        while (currentSupplier) {
            Supplier* nextSupplier = currentSupplier->next;
            delete currentSupplier;
            currentSupplier = nextSupplier;
        }

        supplierList = NULL; // Update the head pointer
        cout << "All suppliers deleted." << endl;
    } else {
        cout << "Invalid choice." << endl;
    }
}
void deleteFurniture() {
    if (!furnitureList) {
        cout << "There is no furniture in the system." << endl;
        return;
    }

    cout << "Furniture List before deletion:" << endl;
    FurnitureList();

    int choice;
    cout << "Choose deletion option:" << endl;
    cout << "1. Delete a specific furniture." << endl;
    cout << "2. Delete all furniture." << endl;
    cout << "Enter your choice: ";
    cin >> choice;

    if (choice == 1) {
        // Delete a specific furniture
        int furnitureIndex;
        cout << "Enter the number of the furniture to delete: ";
        cin >> furnitureIndex;
        furnitureIndex=furnitureIndex-1;
        
        Furniture* currentFurniture = furnitureList;
        Furniture* prevFurniture = NULL;

        int i = 0;
        while (currentFurniture && i < furnitureIndex) {
            prevFurniture = currentFurniture;
            currentFurniture = currentFurniture->next;
            i++;
        }

        if (currentFurniture) {
            if (prevFurniture) {
                prevFurniture->next = currentFurniture->next;
            } else {
                furnitureList = currentFurniture->next;
            }

            delete currentFurniture;
            cout << "Furniture deleted." << endl;
        } else {
            cout << "Invalid number." << endl;
        }
    } else if (choice == 2) {
        // Delete all furniture
        Furniture* currentFurniture = furnitureList;
        while (currentFurniture) {
            Furniture* nextFurniture = currentFurniture->next;
            delete currentFurniture;
            currentFurniture = nextFurniture;
        }

        furnitureList = NULL; // Update the head pointer
        cout << "All furniture deleted." << endl;
    } else {
        cout << "Invalid choice." << endl;
    }
}



void printAssignedFurnitureToSupplier() {
    Assignment* currentAssignment = assignmentList;

    if (!currentAssignment) {
        cout << "No furniture assigned to any supplier." << endl;
        return;
    }

    cout << "Assigned Furniture To Supplier:" << endl;

    while (currentAssignment) {
        Furniture* currentFurniture = currentAssignment->furniture;
        Supplier* currentSupplier = currentAssignment->supplier;

        // Display supplier and furniture information side by side
        cout << "Supplier: " << currentSupplier->name << " (" << currentSupplier->phone << ", ID: " << currentSupplier->ID << ")";
        cout << "\tAssigned Furniture: " << currentFurniture->name << " (" << currentFurniture->type << ", $" << currentFurniture->price << ")" << endl;
        cout << "---------------------------------------------------------------------" << endl;

        currentAssignment = currentAssignment->next;
    }
}


int main() 
{
    int choice = -1;
    while (choice != 0) {
        cout << "**********************************\n";
        cout << "1. Add new furniture." << endl;
        cout << "2. Add new supplier." << endl;
        cout << "3. Assign furniture to supplier." << endl;
        cout << "4. Remove furniture from supplier." << endl;
        cout << "5. Update furniture details." << endl;
        cout << "6. Update supplier details." << endl;
        cout << "7. Show furniture list." << endl;
        cout << "8. Show supplier list." << endl;
        cout << "9. Search for furniture details." << endl;
        cout << "10. Search for supplier details." << endl;
        cout << "11. Delete furniture." << endl; 
        cout << "12. Delete supplier." << endl; 
        cout << "13. Print Assigned furniture to supplier ." << endl; 
        cout << "0. Exit." << endl;
        cout << "**********************************\n";
        cout << "Enter your choice: ";

        cin >> choice;

        switch (choice) {
            case 1:
                addFurniture();
                break;
            case 2:
                addSupplier();
                break;
            case 3:
                assignFurnitureToSupplier();
                break;
            case 4:
                removeFurnitureFromSupplier();
                break;
            case 5:
                updateFurniture();
                break;
            case 6:
                updateSupplier();
                break;
            case 7:
                FurnitureList();
                break;
            case 8:
                SupplierList();
                break;
            case 9:
                searchFurniture();
                break;
            case 10:
                searchSupplier();
                break;
            case 11: 
                deleteFurniture();
                break;
            case 12: 
                deleteSupplier();
                break;
             case 13:
   			    printAssignedFurnitureToSupplier();
    		    break;
            case 0:
                cout << "Goodbye!" << endl;
                break;
            default:
                cout << "Invalid choice." << endl;
        }
    }

    // Cleanup: Deallocate memory for linked lists
    Furniture* currentFurniture = furnitureList;
    while (currentFurniture) {
        Furniture* nextFurniture = currentFurniture->next;
        delete currentFurniture;
        currentFurniture = nextFurniture;
    }

    Supplier* currentSupplier = supplierList;
    while (currentSupplier) {
        Supplier* nextSupplier = currentSupplier->next;
        delete currentSupplier;
        currentSupplier = nextSupplier;
    }

   
}

