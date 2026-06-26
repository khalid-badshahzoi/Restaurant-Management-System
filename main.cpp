#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;


struct MenuItem 
{
    int id;   	      
    string name;	    
    float price;   
    string category;
};

struct Order
 {
    int orderId;             
    string customerName;     
    int itemIds[10];        
    int itemCount;           
    float totalPrice;
	        
};


/******************************************************************
           Show Menu (HUZAIFA)                                    *
*******************************************************************/

void displayMenu(MenuItem menu[], int itemCount) 
{
    cout << "\n--- Menu ---\n";
    
    for (int i = 0; i < itemCount; i++) 
	{
        cout << "ID: " << menu[i].id << " | Name: " << menu[i].name << " | Price: "
             << menu[i].price << " | Category: " << menu[i].category << endl;
    }
}

/******************************************************************
           Add item to menu (HUZAIFA)                             *
*******************************************************************/
void addMenuItem(MenuItem menu[], int &itemCount) 
{
    cout << "\nEnter details for the new menu item:\n";
    cout << "ID: ";
    cin >> menu[itemCount].id;
    cin.ignore();
    cout << "Name: ";
    getline(cin, menu[itemCount].name);
    cout << "Price: ";
    cin >> menu[itemCount].price;
    cin.ignore();
    cout << "Category: ";
    getline(cin, menu[itemCount].category);
    itemCount++;
    cout << "Item added successfully!\n";
}

/******************************************************************
        Update item to menu(KHALID BADSHAHZOI)                    *
*******************************************************************/

void updateMenuItem(MenuItem menu[], int itemCount)
 {
    int id;
    
    cout << "\nEnter the ID of the item to update: ";
    cin >> id;
    for (int i = 0; i < itemCount; i++)
	 {
        if (menu[i].id == id) 
		{
            cout << "\nUpdating item: " << menu[i].name << endl;
            cout << "New Name: ";
            cin.ignore();
            getline(cin, menu[i].name);
            cout << "New Price: ";
            cin >> menu[i].price;
            cin.ignore();
            cout << "New Category: ";
            getline(cin, menu[i].category);
            cout << "Item updated successfully!\n";
            return;
        }
    }
    cout << "Item not found!\n";
}


/******************************************************************
        Delet menu item (KHALID BADSHAHZOI)                       *
*******************************************************************/


void deleteMenuItem(MenuItem menu[], int &itemCount) 
{
    int id;
    
    cout << "\nEnter the ID of the item to delete: ";
    cin >> id;
    for (int i = 0; i < itemCount; i++) 
	{
        if (menu[i].id == id) 
		{
            for (int j = i; j < itemCount - 1; j++) 
			{
                menu[j] = menu[j + 1];
            }
            itemCount--;
            
            cout << "Item deleted successfully!\n";
            return;
        }
    }
    cout << "Item not found!\n";
}


 /******************************************************************
        Search Menu item(ABDUL NOOR)                               *
*******************************************************************/

void searchMenuItem(MenuItem menu[], int itemCount) 
{
    string query;
    cout << "\nEnter name or category to search: ";
    cin.ignore();
    getline(cin, query);
    cout << "\n--- Search Results ---\n";
    for (int i = 0; i < itemCount; i++) 
	{
        if (menu[i].name.find(query) != string::npos || menu[i].category.find(query) != string::npos)
		 {
            cout << "ID: " << menu[i].id << " | Name: " << menu[i].name << " | Price: "
                 << menu[i].price << " | Category: " << menu[i].category << endl;
        }
    }
}

 /******************************************************************
        Manage Orders (ABDUL NOOR)                                 *
*******************************************************************/


void manageOrders(Order orders[], int &orderCount, MenuItem menu[], int itemCount)
 {
    cout << "\nEnter details for the new order:\n";
    orders[orderCount].orderId = orderCount + 1;
    cout << "Customer Name: ";
    cin.ignore();
    getline(cin, orders[orderCount].customerName);
    orders[orderCount].itemCount = 0;
    orders[orderCount].totalPrice = 0;

    char choice;
    do 
	{
        int id;
        cout << "Enter Menu Item ID to add to order: ";
        cin >> id;
        for (int i = 0; i < itemCount; i++) 
		{
            if (menu[i].id == id) 
			{
                orders[orderCount].itemIds[orders[orderCount].itemCount++] = id;
                orders[orderCount].totalPrice += menu[i].price;
                cout << "Item added: " << menu[i].name << endl;
                break;
            }
        }
        cout << "Add another item? (y/n): ";
        cin >> choice;
    } 
	while (choice == 'y' || choice == 'Y');

    cout << "Order placed successfully!\n";
    orderCount++;
}

/******************************************************************
        Display Daily sales(SAFIULLAH AMINI)                                        *
*******************************************************************/


void displayDailySales(Order orders[], int orderCount) 
{
    cout << "\n--- Daily Sales ---\n";
    
    float totalSales = 0;
    for (int i = 0; i < orderCount; i++) 
	{
        cout << "Order ID: " << orders[i].orderId << " | Customer: " << orders[i].customerName
             << " | Total: " << orders[i].totalPrice << endl;
        totalSales += orders[i].totalPrice;
    }
    cout << "\nTotal Sales: " << totalSales << endl;
}


/******************************************************************
        Save data File (SAFIULLAH AMINI)                          *
*******************************************************************/

void saveDataToFile(MenuItem menu[], int itemCount, Order orders[], int orderCount) 
{
    ofstream file("data.txt");
    file << itemCount << endl;
    for (int i = 0; i < itemCount; i++) 
	{
        file << menu[i].id << "\n" << menu[i].name << "\n" << menu[i].price << "\n" << menu[i].category << "\n";
    }
    file << orderCount << endl;
    for (int i = 0; i < orderCount; i++) 
	{
        file << orders[i].orderId << "\n" << orders[i].customerName << "\n" << orders[i].itemCount << "\n";
        for (int j = 0; j < orders[i].itemCount; j++) 
		{
            file << orders[i].itemIds[j] << " ";
        }
        file << "\n" << orders[i].totalPrice << "\n";
    }
    file.close();
    
    cout << "Data saved to file successfully!\n";
}

/******************************************************************
        Lode  data File (SAFIULLAH AMINI)                          *
*******************************************************************/


void loadDataFromFile(MenuItem menu[], int &itemCount, Order orders[], int &orderCount) 
{
    ifstream file("data.txt");
    if (!file) return;

    file >> itemCount;
    file.ignore();
    for (int i = 0; i < itemCount; i++) 
	{
        file >> menu[i].id;
        file.ignore();
        getline(file, menu[i].name);
        file >> menu[i].price;
        file.ignore();
        getline(file, menu[i].category);
    }

    file >> orderCount;
    file.ignore();
    for (int i = 0; i < orderCount; i++) 
	{
        file >> orders[i].orderId;
        file.ignore();
        getline(file, orders[i].customerName);
        file >> orders[i].itemCount;
        for (int j = 0; j < orders[i].itemCount; j++) 
		{
            file >> orders[i].itemIds[j];
        }
        file >> orders[i].totalPrice;
        file.ignore();
    }
    file.close();
}


int main() 
{
    MenuItem menu[100];
    Order orders[100];
    int menuItemCount = 0;
    int orderCount = 0;


    loadDataFromFile(menu, menuItemCount, orders, orderCount);

    int choice;
    do 
	{
        cout << "\nRestaurant Management System\n";
        cout << "1. Display Menu\n";
        cout << "2. Add Menu Item\n";
        cout << "3. Update Menu Item\n";
        cout << "4. Delete Menu Item\n";
        cout << "5. Search Menu Item\n";
        cout << "6. Manage Orders\n";
        cout << "7. Display Daily Sales\n";
        cout << "8. Save Data to File\n";
        cout << "9. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) 
        
		{
            case 1: displayMenu(menu, menuItemCount); 
			break;
			
            case 2: addMenuItem(menu, menuItemCount);
			 break;
			 
            case 3: updateMenuItem(menu, menuItemCount);
			 break;
			 
            case 4: deleteMenuItem(menu, menuItemCount); 
			 break;
			 
            case 5: searchMenuItem(menu, menuItemCount); 
			 break;
			 
            case 6: manageOrders(orders, orderCount, menu, menuItemCount);
			 break;
			 
            case 7: displayDailySales(orders, orderCount);
			 break;
			 
            case 8: saveDataToFile(menu, menuItemCount, orders, orderCount);
			 break;
			 
            case 9: cout << "Exiting...\n"; 
			 break;
			
            default: cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 9);


    return 0;
}

