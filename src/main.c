#include <stdio.h>   
#include <stdlib.h>  
#include <string.h>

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



