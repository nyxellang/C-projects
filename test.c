#include <stdio.h>
#include <string.h>

float Kg_to_g(){
    float x;
    printf("Enter kg: ");
    scanf("%f", &x);
    x = x * 1000;
    printf("your wanted value in g is %f \n", x);
    return x;
}

float g_to_Kg(){
    float x;
    printf("Enter g: ");
    scanf("%f", &x);
    x = x / 1000;
    printf("your wanted value in Kg is %f \n", x);
    return x;
}

int main(){
    while (1){
        char x;
        char y[4];
        printf("Which do you want to choose?\n A) Kg to g or B) g to Kg: ");
        scanf( "%c", &x);
        if (x == 'A' || x == 'a') {Kg_to_g();}

        else if (x == 'B' || x == 'b') {g_to_Kg();}

        else {printf("Invaild choice, please choose A or B");}

        printf("Do you want to continue?\n yes or no? ");
        scanf("%3c", y);

        if (strcmp(y, "yes") == 0){
            continue;

        } else if (strcmp(y, "no") == 0) {
            printf("GoodBye");
            break;

        } else {
            printf("Please enter yes or no ");
        }

    }
    return 0;
}
