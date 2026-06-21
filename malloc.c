#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    int *data;
    size_t size;
    size_t capacity;
} vector;

void vector_core(vector *arr)
{
    arr->capacity = 10;
    arr->size = 0;
    arr->data = malloc(arr->capacity * sizeof(int));
}

void vector_stop(vector *arr)
{
    free(arr->data);
    arr->capacity = 0;
    arr->data = nullptr;
    arr->size = 0;
    printf("Memory has been cleaned up.\n");
}

void vector_push(vector *arr, int value)
{
    if (arr->size == arr->capacity)
    {
        char x[4];

        while (1)
        {
            printf("Vector is full. Current capacity: %zu\n", arr->capacity);
            printf("Do you want to add memory? (yes or no?)\n");
            scanf("%3s", x);

            if (strcmp(x, "no") == 0){
                printf("Exiting application...\n");
                vector_stop(arr);
                exit(1);
            }
            if (strcmp(x, "yes") == 0)
            {
                size_t new_capacity = (arr->capacity == 0) ? 1 : arr->capacity * 2;
                int *ptr = realloc(arr->data, new_capacity * sizeof(int));

                if (ptr == nullptr)
                {
                    printf("Error: System out of memory!\n");
                    vector_stop(arr);
                    exit(1);
                }
                else
                {
                    arr->data = ptr;
                    arr->capacity = new_capacity;
                    printf("Memory successfully doubled! New capacity: %zu\n", arr->capacity);
                    break;
                }
            }

            printf("Invalid input. Please type exactly 'yes' or 'no'.\n\n");
        }
    }
    arr->data[arr->size] = value;
    arr->size++;
}

int vector_output(const vector *arr, size_t index)
{
    if (index >= arr->size)
    {
        printf("Error: Index %zu is out of bounds!\n", index);
        exit(1);
    }
    return arr->data[index];
}

int vector_app()
{
    vector arr;
    vector_core(&arr);

        for (int i = 1; i <= 11; i++)
        {
        vector_push(&arr, i * 10);
    }

    printf("\n--- Printing Vector Elements ---\n");
    for (size_t i = 0; i < arr.size; i++)
    {
        int current_val = vector_output(&arr, i);
        printf("Element at index %zu is: %d\n", i, current_val);
    }

    printf("Final capacity: %zu\n", arr.capacity);
    vector_stop(&arr);

    return 0;
}

int main()
{
    vector_app();
    return 0;
}
