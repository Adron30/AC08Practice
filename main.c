#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int number;
    int people;
    float price;
} Table;

void computeStatistics(Table* restaurant, int num_tables, float* income, int* tables, int* max_table) {
    int i = 0;
    float max_cost = 0.0;
    int used_tables = 0;

    for (i = 0; i < num_tables; i++) {
        *income = restaurant[i].price + *income;
        if (restaurant[i].people >= 1) {
            used_tables++;
        }
        if (restaurant[i].price >= max_cost) {
            *max_table = i;
            max_cost = restaurant[i].price;
        }
    }

    *tables = used_tables;
}

int main() {
    Table* restaurant = NULL;
    int tableNumber = 0;
    int i = 0;
    float income = 0.0;
    int tables = 0;
    int max_table = 0;
    float max_cost = 0.0;

    printf("** Restaurant **\n\n");

    printf("How many tables? ");
    scanf("%d", &tableNumber);
    printf("\n");

    restaurant = (Table*)malloc(sizeof(Table) * tableNumber);

    if (restaurant != NULL) {
        for (i = 0; i < tableNumber; i++) {
            printf("Table %c\n", 'A' + i);
            printf("\t - Number: ");
            scanf("%d", &restaurant[i].number);
            printf("\t - People: ");
            scanf("%d", &restaurant[i].people);
            if (restaurant[i].people >= 1) {
                printf("\t - Price: ");
                scanf("%f", &restaurant[i].price);
                printf("\n");
            } else {
                restaurant[i].price = 0;
            }
        }

        computeStatistics(restaurant, tableNumber, &income, &tables, &max_table);

        if (tables != 0) {
            printf("Statistics:\n");
            printf("* Income %.2f EUR\n", income);
            printf("* Used tables: %d\n", tables);
            printf("* Highest price: Table %d (%.2f EUR)\n", restaurant[max_table].number, restaurant[max_table].price);
        } else {
            printf("No data to compute statistics.");
        }

        free(restaurant);
        restaurant = NULL;
    }

    return 0;
}