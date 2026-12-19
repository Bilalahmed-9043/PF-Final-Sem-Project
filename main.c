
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

