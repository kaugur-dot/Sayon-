#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for stock items
struct item {
    int id;
    char name[50];
    float price;
    int quantity;
};

// Function declarations
void addStock();
void displayStock();
void billingSystem();

// Binary file name
#define FILENAME "stock.bin"

int main() {
    int choice;
    printf("sayon change\n");
    printf("SHAW !!!!");
    while (1) {
        printf("\n====== MAIN MENU ======\n");
        printf("1. Add Stock\n");
        printf("2. Display Stock\n");
        printf("3. Billing System\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStock();
                break;
            case 2:
                displayStock();
                break;
            case 3:
                billingSystem();
                break;
            case 4:
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}

// Function to add stock items
void addStock() {
    FILE *fp;
    struct item it;
    int n, i;
    static int id_counter = 1;
    char ch;

    // Open file in append binary mode
    fp = fopen(FILENAME, "ab");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    do {
        printf("How many items do you want to add? ");
        scanf("%d", &n);

        for (i = 0; i < n; i++) {
            it.id = id_counter++;
            printf("\nEnter details for item %d:\n", i + 1);
            printf("Name: ");
            scanf("%s", it.name);
            printf("Price: ");
            scanf("%f", &it.price);
            printf("Quantity: ");
            scanf("%d", &it.quantity);

            fwrite(&it, sizeof(struct item), 1, fp);
            printf("Item added successfully with ID: %d\n", it.id);
        }

        printf("\nDo you want to add more items? (y/n): ");
        scanf(" %c", &ch);

    } while (ch == 'y' || ch == 'Y');

    fclose(fp);
    printf("Stock updated successfully!\n");
}

// Function to display stock items
void displayStock() {
    FILE *fp;
    struct item it;

    fp = fopen(FILENAME, "rb");
    if (fp == NULL) {
        printf("No stock file found!\n");
        return;
    }

    printf("\n====== CURRENT STOCK ======\n");
    printf("%-5s %-20s %-10s %-10s\n", "ID", "Name", "Price", "Quantity");
    printf("-------------------------------------------\n");

    while (fread(&it, sizeof(struct item), 1, fp)) {
        printf("%-5d %-20s %-10.2f %-10d\n", it.id, it.name, it.price, it.quantity);
    }

    fclose(fp);
}

// Function for billing system
void billingSystem() {
    FILE *fp;
    struct item it;
    int n, i, id, qty, found;
    float total = 0.0;

    fp = fopen(FILENAME, "rb+"); // open for read + write
    if (fp == NULL) {
        printf("No stock available! Please add items first.\n");
        return;
    }

    printf("Enter number of items purchased: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("\nEnter item ID: ");
        scanf("%d", &id);
        printf("Enter quantity: ");
        scanf("%d", &qty);

        rewind(fp);
        found = 0;

        while (fread(&it, sizeof(struct item), 1, fp)) {
            if (it.id == id) {
                found = 1;
                if (qty <= it.quantity) {
                    it.quantity -= qty;
                    total += qty * it.price;

                    fseek(fp, -sizeof(struct item), SEEK_CUR);
                    fwrite(&it, sizeof(struct item), 1, fp);
                    printf("Item %s x %d added to bill. Amount = %.2f\n", it.name, qty, qty * it.price);
                } else {
                    printf("Not enough stock for %s (Available: %d)\n", it.name, it.quantity);
                }
                break;
            }
        }

        if (!found)
            printf("Invalid Item ID: %d\n", id);
    }

    printf("\n====== BILL SUMMARY ======\n");
    printf("Total Amount = ₹%.2f\n", total);

    fclose(fp);
}

