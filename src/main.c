#include <stdio.h>   
#include <stdlib.h>  
#include <string.h>
#include <windows.h>
#include <locale.h>
#include <stdbool.h>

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

int find_user_by_id(int id)
{
    for (int i = 0; i < user_count; i++)
    {
        if (users[i].user_id == id)
        {
            return i;
        }
    }
    return -1;
}

int find_product_by_id(int id)
{
    for (int i = 0; i < product_count; i++)
    {
        if (products[i].product_id == id)
        {
            return i;
        }
    }
    return -1;
}

void recalculate_stats(void)
{
    
    for (int u = 0; u < user_count; u++)
    {
        users[u].visits = 0;
        users[u].experimental_index = 0.0f;
        strcpy(users[u].feedback_status, "None");
    }

    for (int p = 0; p < product_count; p++)
    {
        products[p].sales_count = 0;
    }


    for (int i = 0; i < order_count; i++)
    {
        int u_idx = find_user_by_id(orders[i].user_id);
        int p_idx = find_product_by_id(orders[i].product_id);

        if (p_idx != -1)
        {
            products[p_idx].sales_count++;
        }

        if (u_idx != -1)
        {
           
            if (strcmp(orders[i].feedback, "Pending") == 0)
            {
                strcpy(users[u_idx].feedback_status, "Pending");
            }
            else if (strcmp(users[u_idx].feedback_status, "Pending") != 0)
            {
                strcpy(users[u_idx].feedback_status, orders[i].feedback);
            }
        }
    }


    for (int u = 0; u < user_count; u++)
    {
        int uid = users[u].user_id;
        int unique_orders = 0;
        int total_order_rows = 0;
        int unique_products = 0;

        for (int i = 0; i < order_count; i++)
        {
            if (orders[i].user_id != uid)
            {
                continue;
            }
            total_order_rows++;

            
            int seen_order = 0;
            for (int j = 0; j < i; j++)
            {
                if (orders[j].user_id == uid && orders[j].order_id == orders[i].order_id)
                {
                    seen_order = 1;
                    break;
                }
            }
            if (!seen_order)
            {
                unique_orders++;
            }

            
            int seen_product = 0;
            for (int j = 0; j < i; j++)
            {
                if (orders[j].user_id == uid && orders[j].product_id == orders[i].product_id)
                {
                    seen_product = 1;
                    break;
                }
            }
            if (!seen_product)
            {
                unique_products++;
            }
        }

        users[u].visits = unique_orders;
        if (total_order_rows > 0)
        {
            users[u].experimental_index = (float)unique_products / (float)total_order_rows;
        } else
        {
            users[u].experimental_index = 0.0f;
        }
    }
}

int process_feedback(int user_id, const char *new_feedback)
{
    if (strcmp(new_feedback, "Liked") != 0 && strcmp(new_feedback, "Disliked") != 0)
    {
        printf("Невалидна обратна връзка. Използвайте 'Liked' или 'Disliked'.\n");
        return 0;
    }

    int u_idx = find_user_by_id(user_id);
    if (u_idx == -1)
    {
        printf("Потребител с ID %d не е намерен.\n", user_id);
        return 0;
    }

    for (int i = 0; i < order_count; i++)
    {
        if (orders[i].user_id == user_id && strcmp(orders[i].feedback, "Pending") == 0)
        {
            strcpy(orders[i].feedback, new_feedback);

            int p_idx = find_product_by_id(orders[i].product_id);
            if (p_idx != -1)
            {
                if (strcmp(new_feedback, "Liked") == 0)
                {
                    products[p_idx].points += 5;
                }
                else
                {
                    products[p_idx].points -= 3;
                }
            }

            recalculate_stats();
            printf("Записана е оценка '%s' за поръчка #%d на %s.\n", new_feedback, orders[i].order_id, users[u_idx].name);
            return 1;
        }
    }

    printf("Няма чакащи ('Pending') поръчки за потребител с ID %d.\n", user_id);
    return 0;
}

int get_next_order_id(void)
{
    int max_id = 0;
    for (int i = 0; i < order_count; i++)
    {
        if (orders[i].order_id > max_id)
        {
            max_id = orders[i].order_id;
        }
    }
    return max_id + 1;
}

int add_order(int user_id, int product_id, int order_id)
{
    if (order_count >= MAX_ORDERS)
    {
        printf("Достигнат е максималният брой поръчки (%d).\n", MAX_ORDERS);
        return 0;
    }

    int u_idx = find_user_by_id(user_id);
    if (u_idx == -1) {
        printf("Потребител с ID %d не е намерен.\n", user_id);
        return 0;
    }

    int p_idx = find_product_by_id(product_id);
    if (p_idx == -1)
    {
        printf("Продукт с ID %d не е намерен.\n", product_id);
        return 0;
    }

    int final_order_id = (order_id > 0) ? order_id : get_next_order_id();

    orders[order_count].order_id = final_order_id;
    orders[order_count].user_id = user_id;
    orders[order_count].product_id = product_id;
    strcpy(orders[order_count].feedback, "Pending");
    order_count++;

   
    products[p_idx].points += 1;
    recalculate_stats();

    printf("Добавена е поръчка #%d (клиент: %s, продукт: %s, статус: Pending).\n",
           final_order_id, users[u_idx].name, products[p_idx].name);
    return 1;
}

int cmp_users_by_experiment_desc(const void *a, const void *b)
{
    const User *u1 = (const User *)a;
    const User *u2 = (const User *)b;

    if (u1->experimental_index < u2->experimental_index)
    {
        return 1;
    }
    if (u1->experimental_index > u2->experimental_index)
    {
        return -1;
    }
    return 0;
}

void save_customers_experiment_report(const char *filename)
{
    if (user_count <= 0)
    {
        printf("Няма заредени потребители за справката %s\n", filename);
        return;
    }

   
    User sorted_users[MAX_USERS];
    int count = (user_count < MAX_USERS) ? user_count : MAX_USERS;
    for (int i = 0; i < count; i++)
    {
        sorted_users[i] = users[i];
    }

   
    qsort(sorted_users, count, sizeof(User), cmp_users_by_experiment_desc);

    FILE *file = fopen(filename, "w");
    if (file == NULL)
    {
        printf("Грешка при създаване на справката %s\n", filename);
        return;
    }

    fprintf(file, "user_id,name,visits,experimental_index,feedback_status,order_rows,estimated_spent\n");

    for (int u = 0; u < count; u++)
    {
        int uid = sorted_users[u].user_id;
        int order_rows = 0;
        float estimated_spent = 0.0f;

        for (int i = 0; i < order_count; i++)
        {
            if (orders[i].user_id == uid)
            {
                order_rows++;

                int p_idx = find_product_by_id(orders[i].product_id);
                if (p_idx != -1)
                {
                    estimated_spent += products[p_idx].price;
                }
            }
        }

        fprintf(file, "%d,%s,%d,%.2f,%s,%d,%.2f\n",
                sorted_users[u].user_id,
                sorted_users[u].name,
                sorted_users[u].visits,
                sorted_users[u].experimental_index,
                sorted_users[u].feedback_status,
                order_rows,
                estimated_spent);
    }

    fclose(file);
    printf("Справката е записана в %s\n", filename);
}

void clear_input_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
        
    }
}

int get_next_user_id(void)
{
    int max_id = 0;
    for (int i = 0; i < user_count; i++)
    {
        if (users[i].user_id > max_id)
        {
            max_id = users[i].user_id;
        }
    }
    return max_id + 1;
}

int add_user(const char *name)
{
    if (user_count >= MAX_USERS)
    {
        printf("Достигнат е максималният брой клиенти (%d).\n", MAX_USERS);
        return 0;
    }

    if (name == NULL || name[0] == '\0')
    {
        printf("Името на клиента не може да бъде празно.\n");
        return 0;
    }

    User new_user;
    new_user.user_id = get_next_user_id();
    strncpy(new_user.name, name, sizeof(new_user.name) - 1);
    new_user.name[sizeof(new_user.name) - 1] = '\0';
    new_user.visits = 0;
    new_user.experimental_index = 0.0f;
    strcpy(new_user.feedback_status, "None");

    users[user_count] = new_user;
    user_count++;

    printf("Добавен е нов клиент #%d: %s.\n", new_user.user_id, new_user.name);
    return 1;
}

int cmp_products_for_report(const void *a, const void *b)
{
    const Product *p1 = (const Product *)a;
    const Product *p2 = (const Product *)b;

    
    int p1_disliked = 0;
    int p1_liked = 0;
    for (int i = 0; i < order_count; i++)
    {
        if (orders[i].product_id == p1->product_id)
        {
            if (strcmp(orders[i].feedback, "Disliked") == 0) p1_disliked++;
            else if (strcmp(orders[i].feedback, "Liked") == 0) p1_liked++;
        }
    }

    int p2_disliked = 0;
    int p2_liked = 0;
    for (int i = 0; i < order_count; i++)
    {
        if (orders[i].product_id == p2->product_id)
        {
            if (strcmp(orders[i].feedback, "Disliked") == 0) p2_disliked++;
            else if (strcmp(orders[i].feedback, "Liked") == 0) p2_liked++;
        }
    }

    int p1_penalized = (p1_disliked > p1_liked && p1_disliked > 0) ? 1 : 0;
    int p2_penalized = (p2_disliked > p2_liked && p2_disliked > 0) ? 1 : 0;

    
    if (p1_penalized != p2_penalized)
    {
        return p1_penalized - p2_penalized;
    }

    
    if (p1->points < p2->points) return 1;
    if (p1->points > p2->points) return -1;

    
    if (p1->sales_count < p2->sales_count) return 1;
    if (p1->sales_count > p2->sales_count) return -1;

    return 0;
}

void save_top_products_report(const char *filename)
{
    if (product_count <= 0)
    {
        printf("Няма заредени продукти за справката %s\n", filename);
        return;
    }

    Product sorted_products[MAX_PRODUCTS];
    int count = (product_count < MAX_PRODUCTS) ? product_count : MAX_PRODUCTS;
    for (int i = 0; i < count; i++)
    {
        sorted_products[i] = products[i];
    }

    qsort(sorted_products, count, sizeof(Product), cmp_products_for_report);

    FILE *file = fopen(filename, "w");
    if (file == NULL)
    {
        printf("Грешка при създаване на справката %s\n", filename);
        return;
    }

    fprintf(file, "product_id,name,price,points,sales_count,estimated_revenue,liked_count,disliked_count,queue_position\n");

    for (int p = 0; p < count; p++) {
        int pid = sorted_products[p].product_id;
        int liked = 0;
        int disliked = 0;

        for (int i = 0; i < order_count; i++)
        {
            if (orders[i].product_id == pid)
            {
                if (strcmp(orders[i].feedback, "Liked") == 0)
                {
                    liked++;
                }
                else if (strcmp(orders[i].feedback, "Disliked") == 0)
                {
                    disliked++;
                }
            }
        }

        float revenue = sorted_products[p].price * (float)sorted_products[p].sales_count;
        const char *pos = (disliked > liked && disliked > 0) ? "Back_Disliked" : "Active";

        fprintf(file, "%d,%s,%.2f,%d,%d,%.2f,%d,%d,%s\n",
                sorted_products[p].product_id,
                sorted_products[p].name,
                sorted_products[p].price,
                sorted_products[p].points,
                sorted_products[p].sales_count,
                revenue,
                liked,
                disliked,
                pos);
    }

    fclose(file);
    printf("Справката за продуктите е записана в %s\n", filename);
}

void save_feedback_audit_report(const char *filename)
{
    FILE *file = fopen(filename, "w");
    if (file == NULL)
    {
        printf("Грешка при създаване на справката %s\n", filename);
        return;
    }

    fprintf(file, "order_id,user_id,user_name,product_id,product_name,feedback\n");

    for (int i = 0; i < order_count; i++)
    {
        int u_idx = find_user_by_id(orders[i].user_id);
        int p_idx = find_product_by_id(orders[i].product_id);

        const char *u_name = (u_idx != -1) ? users[u_idx].name : "Unknown";
        const char *p_name = (p_idx != -1) ? products[p_idx].name : "Unknown";

        fprintf(file, "%d,%d,%s,%d,%s,%s\n",
                orders[i].order_id,
                orders[i].user_id,
                u_name,
                orders[i].product_id,
                p_name,
                orders[i].feedback);
    }

    fclose(file);
    printf("Справката за отзивите е записана в %s\n", filename);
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
    recalculate_stats();

    int choice;
    while (true)
    {
        printf("\n=== KP-CRM MENU ===\n");
        printf("1. Нов клиент\n");
        printf("2. Нова поръчка\n");
        printf("3. Обратна връзка (Liked / Disliked)\n");
        printf("4. Справка клиенти (експериментиране)\n");
        printf("5. Справка продукти\n");
        printf("6. Справка отзиви\n");
        printf("0. Запис и изход\n");
        printf("Избор: ");

        scanf("%d", &choice);
        clear_input_buffer();

        switch (choice)
        {
            case 1: {
                char name[50];
                printf("Име на клиента: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\r\n")] = 0;
                add_user(name);
                break;
            }
            case 2: {
                int user_id, product_id, order_id;
                printf("ID на клиент: ");
                scanf("%d", &user_id);
                printf("ID на продукт: ");
                scanf("%d", &product_id);
                printf("Номер на поръчка (0 за нов): ");
                scanf("%d", &order_id);
                clear_input_buffer();
                add_order(user_id, product_id, order_id);
                break;
            }
            case 3: {
                int user_id;
                char feedback[20];
                printf("ID на клиент: ");
                scanf("%d", &user_id);
                printf("Оценка (Liked / Disliked): ");
                scanf("%19s", feedback);
                clear_input_buffer();
                process_feedback(user_id, feedback);
                break;
            }
            case 4:
                save_customers_experiment_report("reports/customers_experiment.csv");
                break;
            case 5:
                save_top_products_report("reports/top_products.csv");
                break;
            case 6:
                save_feedback_audit_report("reports/feedback_audit.csv");
                break;
            case 0:
                save_users("data/users.csv");
                save_products("data/products.csv");
                save_orders("data/orders.csv");
                return 0;
            default:
                printf("Невалиден избор.\n");
                break;
        }
    }
}





