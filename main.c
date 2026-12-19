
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


