#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct book
{
    int ID;
    char title[100];
    float price;
    int quantity;
};

struct book* allocateBooks(int n)
{
    struct book *books = malloc(n * sizeof(struct book));
    if(books == NULL)
    {
        return NULL;
    }

    return books;
}

void inputBooks(struct book* books , int n)
{
    int temp;
    for(int i = 0 ; i < n ; i++)
    {
        printf("\n--- Book %d ---\n", i + 1);
        printf("Enter book ID: ");
        scanf("%d" , &books[i].ID);

        printf("Enter book title: ");
        while((temp = getchar()) != '\n' && temp != EOF);
        fgets(books[i].title , 100 , stdin);
        books[i].title[strcspn(books[i].title , "\n")] = '\0';

        printf("Enter book price: ");
        scanf("%f" , &books[i].price);

        printf("Enter book quantity: ");
        scanf("%d" , &books[i].quantity);
    }
}

void displayBooks(struct book* books , int n)
{
    printf("\n%-8s %-25s %-12s %s\n", "ID", "Title", "Price", "Qty");
    for(int i = 0 ; i < n ; i++)
    {
        printf("%-8d %-25s %-12.2f %d\n",
               books[i].ID, books[i].title, books[i].price, books[i].quantity);
    }
    printf("\n");
}

float calculateTotalValue(struct book* books , int n)
{
    float total = 0;
    for(int i = 0 ; i < n ; i++)
    {
        total += books[i].price * books[i].quantity;
    }
    return total;
}

int findMostExpensive(struct book* books , int n)
{
    int maxIndex = 0;
    for(int i = 1 ; i < n ; i++)
    {
        if(books[i].price > books[maxIndex].price)
        {
            maxIndex = i;
        }
    }
    return maxIndex;
}

float calculateMedianPrice(struct book* books , int n)
{
    float *temp = malloc(n * sizeof(float));
    if(temp == NULL)
    {
        printf("Could not allocate memory for median.\n");
        return 0;
    }

    for(int i = 0 ; i < n ; i++)
    {
        temp[i] = books[i].price;
    }

    for(int i = 0 ; i < n - 1 ; i++)
    {
        for(int j = 0 ; j < n - i - 1 ; j++)
        {
            if(temp[j] > temp[j + 1])
            {
                float swap = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = swap;
            }
        }
    }

    float median;
    if(n % 2 == 1)
    {
        median = temp[n / 2];
    }
    else
    {
        median = (temp[n / 2 - 1] + temp[n / 2]) / 2;
    }

    free(temp);
    return median;
}

float calculateReorderCost(struct book* books , int n , int *reorderCount)
{
    float totalCost = 0;
    *reorderCount = 0;

    for(int i = 0 ; i < n ; i++)
    {
        if(books[i].quantity < 5)
        {
            int toOrder = 10 - books[i].quantity;
            float cost = toOrder * books[i].price * 0.80f;

            printf("%s - order %d copies - Rs. %.2f\n",
                   books[i].title, toOrder, cost);

            totalCost += cost;
            (*reorderCount)++;
        }
    }
    return totalCost;
}

int main()
{
    int n;

    printf("Enter number of books: ");
    while(scanf("%d" , &n) != 1 || n <= 0)
    {
        printf("Please enter a valid positive integer: ");
        int c;
        while((c = getchar()) != '\n' && c != EOF);
    }

    struct book *bList = allocateBooks(n);

    if(bList == NULL)
    {
        printf("Could not allocate memory.\n");
        return 1;
    }

    inputBooks(bList , n);
    displayBooks(bList , n);

    float total = calculateTotalValue(bList , n);
    int maxIndex = findMostExpensive(bList , n);
    float median = calculateMedianPrice(bList , n);

    printf("Total inventory value: Rs. %.2f\n", total);
    printf("Most expensive book: %s (Rs. %.2f)\n",
           bList[maxIndex].title, bList[maxIndex].price);
    printf("Median price: Rs. %.2f\n", median);

    int reorderCount;
    printf("Reorder report (stock below 5, restock to 10 copies):\n");
    float reorderCost = calculateReorderCost(bList , n , &reorderCount);

    if(reorderCount == 0)
    {
        printf("No books need to be reordered.\n");
    }
    else
    {
        printf("Books to reorder: %d\n", reorderCount);
        printf("Total reorder cost: Rs. %.2f\n", reorderCost);
    }

    free(bList);
    bList = NULL;

    return 0;
}