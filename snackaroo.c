/*Program name: snackaroo
Progran author: Mark Ziza, ID: 251442316
Program purpose: Program creates database of different foods
and edits it according to the users input*/

#include <stdio.h>
#include <string.h>

#define MAXSIZE 100//macro for max size of strings and # of meals that can be added

//structure of meal that can be added
struct order {
        int dishCode;
        char dishName[MAXSIZE];
        char restaurantName[MAXSIZE];
        float rating;
        float price;
};

struct order buildOrder(struct order orderList[], int size);
void searchOrder(struct order orderList[], int size);
void updateOrder(struct order orderList[], int size);
void printOrders(struct order orderList[], int size);

//summary: makes an order depending on user input
//param size: size of orderList array
//param orderList[] array of order structs
//return new struct order that user made
struct order buildOrder(struct order orderList[], int size){
    struct order newOrder;

    printf("\nenter dish code\n");
    scanf("%d", &newOrder.dishCode);

    //checking for positive dish code
    if(newOrder.dishCode < 0){
        newOrder.dishCode = -1;//always going to set dish code to -1 to show
        //invalid dish code
        printf("dish code must be positive\n");
        return newOrder;
    }

    //checking for no duplicate dish code
    for (int i = 0; i < size; i++){
        if (newOrder.dishCode == orderList[i].dishCode){
            newOrder.dishCode = -1;
            printf("dish code already exists\n");
            return newOrder;
        }
    }

    printf("enter dish name\n");
    while(getchar() != '\n');//used chatGPT for this line https://chatgpt.com/share/6913ce10-5874-8004-9987-b1252e332262
    fgets(newOrder.dishName, MAXSIZE, stdin);//used https://www.tutorialspoint.com/c_standard_library/c_function_fgets.htm to understand fgets parameters
    newOrder.dishName[strcspn(newOrder.dishName, "\n")] = '\0';//Same GPT prompt

    printf("enter restaurant name\n");
    fgets(newOrder.restaurantName, MAXSIZE, stdin);
    newOrder.restaurantName[strcspn(newOrder.restaurantName, "\n")] = '\0';

    printf("enter dish rating\n");
    scanf("%f", &newOrder.rating);

    //check for invalid rating
    if(newOrder.rating < 0 || newOrder.rating > 10){
        newOrder.dishCode = -1;
        printf("dish rating must be between 0 and 10\n");
        return newOrder;
    }

    printf("enter dish price\n");
    scanf("%f", &newOrder.price);

    //check for invalid dish price
    if(newOrder.price < 0){
        newOrder.dishCode = -1;
        printf("dish price must be positive\n");
        return newOrder;
    }
    return newOrder;//return order
}

//summary: prints out order in database that matches users dishCode
//param size: size of orderList array
//param orderList[] array of order structs
void searchOrder(struct order orderList[], int size){
    int codeSearch;//dishCode that will be compared to ones in database

    printf("\nenter dish code to search for\n");
    scanf("%d", &codeSearch);

    //looking through for dishCode that matches
    for(int i = 0; i < MAXSIZE; i++){
        //if we reach the empty positions skip rest of loops
        if (orderList[i].dishCode == -1){
            printf("no orders match dish code\n");
            return;
        }
        //if we find the match, print it out
        if (orderList[i].dishCode == codeSearch){
           printf("%-10s %-60s %-60s %-10s %-10s\n",
           "DishCode", "Dish Name", "Restaurant Name", "Rating", "Price");

            printf("%-10d %-60s %-60s %-10.1f %-10.1f\n",
            orderList[i].dishCode,
            orderList[i].dishName,
            orderList[i].restaurantName,
            orderList[i].rating,
            orderList[i].price);
            return;
        }
    }
    //if database is full and no match
    printf("no orders match dish code\n");
}

//summary: updates an order that the user chosses
//param size: size of orderList array
//param orderList[] array of order structs
void updateOrder(struct order orderList[], int size){
    int codeUpdate;//user dish code corresponding to one they want to update
    struct order updatedOrder;//the order that will replace the old one
    int tmpDishCode;//a temporary dish code used so that the user can
    //enter the same dish Code when updating without it getting flagged

    printf("\nenter dish code to update\n");
    scanf("%d", &codeUpdate);

    //looking for matching dish code
    for(int i = 0; i < MAXSIZE; i++){
        //if we reach the empty positions skip rest of loops
        if (orderList[i].dishCode == -1){
            printf("no orders match dish code\n");
            return;
        }
        //if we find ,atching code
        if (orderList[i].dishCode == codeUpdate){
            //changing dish code to -1 so user can enter any dish code
            //then setting the original code back if they enter
            //an invalid input so nothing is changed
            tmpDishCode = orderList[i].dishCode;
            orderList[i].dishCode = -1;
            updatedOrder = buildOrder(orderList, size);
            orderList[i].dishCode = tmpDishCode;
            if(updatedOrder.dishCode != -1) orderList[i] = updatedOrder;
            else printf("\norder was not updated\n");
            return;
        }
    }
    //if database is full and no match
    printf("no orders match dish code\n");
}

//summary: prints all orders in database
//param size: size of orderList array
//param orderList[] array of order structs
void printOrders(struct order orderList[], int size){
    //looking if database is empty
    if (orderList[0].dishCode == -1){
        printf("\nno orders in database\n");
        return;
    }

    //printing all orders
    printf("%-10s %-60s %-60s %-10s %-10s\n",
    "DishCode", "Dish Name", "Restaurant Name", "Rating", "Price");

    for(int i = 0; i < MAXSIZE; i++){
        if (orderList[i].dishCode == -1) return;

        printf("%-10d %-60s %-60s %-10.1f %-10.1f\n",
            orderList[i].dishCode,
            orderList[i].dishName,
            orderList[i].restaurantName,
            orderList[i].rating,
            orderList[i].price);
    }
}

int main(void){
    char operation;//operation user wants to do
    int orderCount = 0;//number of orders in database

    struct order orderList[MAXSIZE];

    //setting all dish codes to -1 as the empty value
    for (int i = 0; i < MAXSIZE; i++){
        orderList[i].dishCode = -1;
    }

    while(1){
        //asking for operation
        printf("Enter operation code\n");
        printf("i: insert new dish\n");
        printf("s: search for dish\n");
        printf("u: update a dish in the database\n");
        printf("p: print list of all dishes\n");
        printf("q: quit\n");

        scanf(" %c",&operation);

        if (operation == 'i'){
            //add new order if database is not full
            if(orderCount < 100){
                struct order newOrder = buildOrder(orderList, MAXSIZE);
                //if the new built order is valid add it to database
                if(newOrder.dishCode != -1){
                    orderList[orderCount] = newOrder;
                    orderCount++;
                }
            }else{
                printf("at max number of dishes\n");
            }
        }else if(operation == 's'){
            searchOrder(orderList, MAXSIZE);
        }else if(operation == 'u'){
            updateOrder(orderList, MAXSIZE);
        }else if(operation == 'p'){
            printOrders(orderList, MAXSIZE);
        }else if(operation == 'q'){
            //break out of program if user wants to quit
            printf("Have a good day\n");
            break;
        }else{
            printf("Not a valid input\n");
        }
    }
    return 0;
}