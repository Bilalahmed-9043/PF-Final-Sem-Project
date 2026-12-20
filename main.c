
#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_SALES 1000
#define TAX_RATE 0.18

struct Product
{
    int id;
    char name[50];
    float price;
    float cost;
    int quantity;
};

struct Sale
{
    int transactionID;
    int productID;
    char productName[50];
    int quantity;
    float totalAmount;
    float profit;
};

struct Product products[MAX_PRODUCTS];
struct Sale sales[MAX_SALES];

int productCount = 0;
int salesCount = 0;

int nextProductID = 1001;
int nextTransactionID = 5001;

void loadProducts();
void loadSales();
void saveProducts();

void mainMenu();
void showDashboard();

void addProduct();
void viewProducts();
void deleteProduct();

void restockProduct();

void recordSale();

void generateReports();

void loadProducts()
{
    FILE *fp;

    fp = fopen("products.txt", "r");

    if (fp == NULL)
    {
        return;
    }

    productCount = 0;

    while (productCount < MAX_PRODUCTS &&
           fscanf(fp, "%d|%49[^|]|%f|%f|%d\n",
                  &products[productCount].id,
                  products[productCount].name,
                  &products[productCount].price,
                  &products[productCount].cost,
                  &products[productCount].quantity) == 5)
    {
        if (products[productCount].id >= nextProductID)
        {
            nextProductID = products[productCount].id + 1;
        }

        productCount++;
    }

    fclose(fp);
}

void loadSales()
{
    FILE *fp;

    fp = fopen("sales.txt", "r");

    if (fp == NULL)
    {
        return;
    }

    salesCount = 0;

    while (salesCount < MAX_SALES &&
           fscanf(fp, "%d|%d|%49[^|]|%d|%f|%f\n",
                  &sales[salesCount].transactionID,
                  &sales[salesCount].productID,
                  sales[salesCount].productName,
                  &sales[salesCount].quantity,
                  &sales[salesCount].totalAmount,
                  &sales[salesCount].profit) == 6)
    {
        if (sales[salesCount].transactionID >= nextTransactionID)
        {
            nextTransactionID =
                sales[salesCount].transactionID + 1;
        }

        salesCount++;
    }

    fclose(fp);
}

void saveProducts()
{
    FILE *fp;

    fp = fopen("products.txt", "w");

    if (fp == NULL)
    {
        printf("Error saving products!\n");
        return;
    }

    for (int i = 0; i < productCount; i++)
    {
        fprintf(fp, "%d|%s|%.2f|%.2f|%d\n",
                products[i].id,
                products[i].name,
                products[i].price,
                products[i].cost,
                products[i].quantity);
    }

    fclose(fp);
}


int main()
{
    loadProducts();
    loadSales();

    mainMenu();

    return 0;
}
void mainMenu()
{
    int choice;

    do
    {
        printf("\n====================================\n");
        printf("   INVENTORY AND SALES MANAGEMENT\n");
        printf("====================================\n");

        printf("1. Dashboard\n");
        printf("2. Product Management\n");
        printf("3. Inventory Management\n");
        printf("4. Sales and Billing\n");
        printf("5. Business Reports\n");
        printf("0. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                showDashboard();
                break;

            case 2:
            {
                int option;

                printf("\n--- PRODUCT MANAGEMENT ---\n");
                printf("1. Add Product\n");
                printf("2. View Products\n");
                printf("3. Delete Product\n");
                printf("Enter choice: ");

                scanf("%d", &option);

                switch (option)
                {
                    case 1:
                        addProduct();
                        break;

                    case 2:
                        viewProducts();
                        break;

                    case 3:
                        deleteProduct();
                        break;

                    default:
                        printf("Invalid choice!\n");
                }

                break;
            }

            case 3:
                restockProduct();
                break;

            case 4:
                recordSale();
                break;

            case 5:
                generateReports();
                break;

            case 0:
                printf("\nProgram closed successfully.\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 0);
}
void showDashboard()
{
    float inventoryValue = 0;

    for (int i = 0; i < productCount; i++)
    {
        inventoryValue +=
            products[i].cost * products[i].quantity;
    }

    printf("\n========== DASHBOARD ==========\n");

    printf("Total Products: %d\n", productCount);
    printf("Total Sales Records: %d\n", salesCount);

    printf("Inventory Value: Rs. %.2f\n",
           inventoryValue);

    printf("================================\n");
}

void addProduct()
{
    if (productCount >= MAX_PRODUCTS)
    {
        printf("\nProduct storage is full!\n");
        return;
    }

    printf("\n========== ADD PRODUCT ==========\n");

    products[productCount].id = nextProductID;

    printf("Enter Product Name: ");
    scanf(" %49[^\n]", products[productCount].name);

    printf("Enter Selling Price: ");
    scanf("%f", &products[productCount].price);

    printf("Enter Purchase Cost: ");
    scanf("%f", &products[productCount].cost);

    printf("Enter Quantity: ");
    scanf("%d", &products[productCount].quantity);

    if (products[productCount].price < 0 ||
        products[productCount].cost < 0 ||
        products[productCount].quantity < 0)
    {
        printf("Invalid product information!\n");
        return;
    }

    printf("\nProduct Added Successfully!\n");
    printf("Product ID: %d\n", nextProductID);

    productCount++;
    nextProductID++;

    saveProducts();
}

void viewProducts()
{
    printf("\n============== PRODUCT LIST ==============\n");

    if (productCount == 0)
    {
        printf("No products available.\n");
        return;
    }

    printf("%-8s %-20s %-12s %-12s %-10s\n",
           "ID", "Name", "Price", "Cost", "Quantity");

    for (int i = 0; i < productCount; i++)
    {
        printf("%-8d %-20s %-12.2f %-12.2f %-10d\n",
               products[i].id,
               products[i].name,
               products[i].price,
               products[i].cost,
               products[i].quantity);
    }

    printf("==========================================\n");
}

void deleteProduct()
{
    int id;
    int found = -1;

    printf("\nEnter Product ID to delete: ");
    scanf("%d", &id);

    for (int i = 0; i < productCount; i++)
    {
        if (products[i].id == id)
        {
            found = i;
            break;
        }
    }

    if (found == -1)
    {
        printf("Product not found!\n");
        return;
    }

    for (int i = found; i < productCount - 1; i++)
    {
        products[i] = products[i + 1];
    }

    productCount--;

    saveProducts();

    printf("Product deleted successfully!\n");
}
void restockProduct()
{
    int id;
    int amount;
    int found = -1;

    printf("\n========== RESTOCK PRODUCT ==========\n");

    viewProducts();

    printf("\nEnter Product ID: ");
    scanf("%d", &id);

    for (int i = 0; i < productCount; i++)
    {
        if (products[i].id == id)
        {
            found = i;
            break;
        }
    }

    if (found == -1)
    {
        printf("Product not found!\n");
        return;
    }

    printf("Current Quantity: %d\n",
           products[found].quantity);

    printf("Enter Quantity to Add: ");
    scanf("%d", &amount);

    if (amount <= 0)
    {
        printf("Enter a valid quantity!\n");
        return;
    }

    products[found].quantity += amount;

    saveProducts();

    printf("Stock Restocked Successfully!\n");
    printf("New Quantity: %d\n",
           products[found].quantity);
}

void recordSale()
{
    int id;
    int quantity;
    int found = -1;

    float subtotal;
    float tax;
    float total;
    float profit;

    FILE *fp;

    if (productCount == 0)
    {
        printf("\nNo products available for sale.\n");
        return;
    }

    if (salesCount >= MAX_SALES)
    {
        printf("\nSales storage is full!\n");
        return;
    }

    printf("\n========== SALES AND BILLING ==========\n");

    viewProducts();

    printf("\nEnter Product ID: ");
    scanf("%d", &id);

    for (int i = 0; i < productCount; i++)
    {
        if (products[i].id == id)
        {
            found = i;
            break;
        }
    }

    if (found == -1)
    {
        printf("Product not found!\n");
        return;
    }

    printf("Enter Quantity: ");
    scanf("%d", &quantity);

    if (quantity <= 0)
    {
        printf("Invalid quantity!\n");
        return;
    }

    if (quantity > products[found].quantity)
    {
        printf("Not enough stock available!\n");
        return;
    }

    subtotal = products[found].price * quantity;

    tax = subtotal * TAX_RATE;

    total = subtotal + tax;

    profit = (products[found].price -
              products[found].cost) * quantity;
    sales[salesCount].transactionID = nextTransactionID;

    sales[salesCount].productID = products[found].id;

    strcpy(sales[salesCount].productName,
           products[found].name);

    sales[salesCount].quantity = quantity;

    sales[salesCount].totalAmount = total;

    sales[salesCount].profit = profit;

    fp = fopen("sales.txt", "a");

    if (fp == NULL)
    {
        printf("Error saving sale!\n");
        return;
    }

    fprintf(fp, "%d|%d|%s|%d|%.2f|%.2f\n",
            sales[salesCount].transactionID,
            sales[salesCount].productID,
            sales[salesCount].productName,
            sales[salesCount].quantity,
            sales[salesCount].totalAmount,
            sales[salesCount].profit);

    fclose(fp);

    products[found].quantity -= quantity;

    saveProducts();

    printf("\n========== SALES RECEIPT ==========\n");

    printf("Transaction ID: %d\n", nextTransactionID);

    printf("Product: %s\n", products[found].name);

    printf("Quantity: %d\n", quantity);

    printf("Unit Price: Rs. %.2f\n",
           products[found].price);

    printf("Subtotal: Rs. %.2f\n", subtotal);

    printf("Tax (18%%): Rs. %.2f\n", tax);

    printf("-----------------------------------\n");

    printf("TOTAL: Rs. %.2f\n", total);

    printf("===================================\n");

    salesCount++;
    nextTransactionID++;
}

