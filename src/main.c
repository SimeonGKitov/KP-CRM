#include <stdio.h>   
#include <stdlib.h>  
#include <string.h>
#include <windows.h>
#include <locale.h>


#define MAX_USERS 100
#define MAX_PRODUCTS 100
#define MAX_ORDERS 500
#define MAX_LINE 256

//id,name,visits,experimental_index,feedback_status
typedef struct {
    int user_id;
    char name[50];
    int visits;
    float experimental_index;
    char feedback_status[20];
} User;

//order_id,user_id,product_id,feedback
typedef struct {
    int order_id;
    int user_id;
    int product_id;
    char feedback[20];
} Order;

//id,name,price,points,sales_count
typedef struct {
    int product_id;
    char name[50];
    float price;
    int points;
    int sales_count;
} Product;

User users[MAX_USERS];
int user_count = 0;

Order orders[MAX_ORDERS];
int order_count = 0;

Product products[MAX_PRODUCTS];
int product_count = 0;

void load_users(const char *filename) 
{
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Грешка при отваряне на %s\n", filename);
        return;
    }

    char line[MAX_LINE];
    user_count = 0;

    
    if (fgets(line, sizeof(line), file) == NULL)
    {
        fclose(file);
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL && user_count < MAX_USERS)
    {
        line[strcspn(line, "\r\n")] = 0;
        if (line[0] == '\0') {
            continue;
        }

        int parsed = sscanf(
            line,
            "%d,%49[^,],%d,%f,%19s",
            &users[user_count].user_id,
            users[user_count].name,
            &users[user_count].visits,
            &users[user_count].experimental_index,
            users[user_count].feedback_status
        );

        if (parsed == 5)
        {
            user_count++;
        }
    }

    fclose(file);
}
void load_products(const char *filename) 
{
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Грешка при отваряне на %s\n", filename);
        return;
    }

    char line[MAX_LINE];
    product_count = 0;

    
    if (fgets(line, sizeof(line), file) == NULL)
    {
        fclose(file);
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL && product_count < MAX_PRODUCTS)
    {
        line[strcspn(line, "\r\n")] = 0;
        if (line[0] == '\0') {
            continue;
        }

        int parsed = sscanf(
            line,
            "%d,%49[^,],%f,%d,%d",
            &products[product_count].product_id,
            products[product_count].name,
            &products[product_count].price,
            &products[product_count].points,
            &products[product_count].sales_count
        );

        if (parsed == 5)
        {
            product_count++;
        }
    }

    fclose(file);
}
void load_orders(const char *filename) 
{
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Грешка при отваряне на %s\n", filename);
        return;
    }

    char line[MAX_LINE];
    order_count = 0;

    
    if (fgets(line, sizeof(line), file) == NULL)
    {
        fclose(file);
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL && order_count < MAX_ORDERS)
    {
        line[strcspn(line, "\r\n")] = 0;
        if (line[0] == '\0') {
            continue;
        }

        int parsed = sscanf(
            line,
            "%d,%d,%d,%19s",
            &orders[order_count].order_id,
            &orders[order_count].user_id,
            &orders[order_count].product_id,
            orders[order_count].feedback
        );

        if (parsed == 4)
        {
            order_count++;
        }
    }

    fclose(file);
}


void save_orders(const char *filename)
{
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Грешка при записване на %s\n", filename);
        return;
    }

    fprintf(file, "order_id,user_id,product_id,feedback\n");
    for (int i = 0; i < order_count; i++) {
        fprintf(file, "%d,%d,%d,%s\n",
                orders[i].order_id,
                orders[i].user_id,
                orders[i].product_id,
                orders[i].feedback);
    }

    fclose(file);
}
void save_products(const char *filename)
{
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Грешка при записване на %s\n", filename);
        return;
    }

    fprintf(file, "id,name,price,points,sales_count\n");
    for (int i = 0; i < product_count; i++) {
        fprintf(file, "%d,%s,%.2f,%d,%d\n",
                products[i].product_id,
                products[i].name,
                products[i].price,
                products[i].points,
                products[i].sales_count);
    }

    fclose(file);
}
void save_users(const char *filename)
{
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Грешка при записване на %s\n", filename);
        return;
    }

    fprintf(file, "id,name,visits,experimental_index,feedback_status\n");
    for (int i = 0; i < user_count; i++) {
        fprintf(file, "%d,%s,%d,%.2f,%s\n",
                users[i].user_id,
                users[i].name,
                users[i].visits,
                users[i].experimental_index,
                users[i].feedback_status);
    }

    fclose(file);
}





int main() 
{
    // За Кирилица в конзолата
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    setlocale(LC_ALL, ".UTF-8");

    load_users("data/users.csv");
    load_products("data/products.csv");
    load_orders("data/orders.csv");
    
    printf("Заредени %d потребители, %d продукта и %d поръчки.\n", user_count, product_count, order_count);
     
    
    return 0;
}





