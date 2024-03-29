#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define CAPACITY 1000   // size of hashtable

///////////////////////////////////////////////////////////////////
/// STOCK
///
typedef struct stock {
    char date;
    double open;
    double high;
    double low;
    double close;
    double adjClose;
    double volume;
} stock;

///////////////////////////////////////////////////////////////////
/// HASH FUNCTION
/// --> function to calculate index in table
unsigned long hashFunc(char* str) {
    unsigned long i = 0;

    for (int j = 0; str[j]; j++)
        i += str[j];
    return i % CAPACITY; // return number within capacity
}
///////////////////////////////////////////////////////////////////
/// HASH ITEM
/// --> Entry in hash table that points to stock
typedef struct hashItem {
    char* key;
    char* value;
} hashItem;

// create new item
hashItem* newItem(char* key, char* value) {
    // allocate memory
    hashItem* item = (hashItem *) malloc(sizeof(hashItem));
    item->key = (char *) malloc(strlen(key) + 1);
    item->value = (char *) malloc(strlen(value) + 1);
    // assign values to item
    strcpy(item->key, key);
    strcpy(item->value, value);
    return item;
}

///////////////////////////////////////////////////////////////////
/// HASH TABLE
typedef struct hashTable {
    hashItem** items; // double pointer --> get stock
    int size;
    int count;
} hashTable;

///////////////////////////////////////////////////////////////////
/// READ CSV
///


///////////////////////////////////////////////////////////////////
/// ADD STOCKS
/// --> get name, WKN, abbr. + add to aktien.csv
void addStock() {
    FILE* stockList = fopen("aktien.csv", "a");
    if (!stockList) {
        printf("\nCouldn't open file");
        return;
    }
    // variables to write into file
    char nameInp[10];
    char abbr[5];
    int WKN;
    printf("\nEnter Name: ");
    scanf("%s", &nameInp );
    printf("\nEnter WKN: ");
    scanf("%d", &WKN);
    printf("\nEnter Abbreviation: ");
    scanf("%s", &abbr);

    // write into file if everything was added
    if (*nameInp && WKN && abbr) {
        printf("%s\t%d\t%s", nameInp, WKN, abbr);
        fprintf(stockList, "%s,%d,%s\n", nameInp, WKN, abbr);
        // close file
        fclose(stockList);
        return;
    }
    // else: error
    printf("\nError!");
}
///
///////////////////////////////////////////////////////////////////
///
/// PRINT STOCKS
void printStock(){
    // open file --> need to be in cmake folder
    FILE* stream = fopen("test.csv", "r");
    char line[1024]; // number of zeilen in file

    if (!stream) {
        printf("Can't open file\n");
    }
    // read file
    while (fgets(line, sizeof(line), stream)) {
        // get one line
        char* token = strtok(line, ","); //divide into tokens, divided by ","
        while (token != NULL) {
            printf("%s\n", token);
            token = strtok(NULL, ","); // reset to get next token in line
        }
    }
}
///////////////////////////////////////////////////////////////////

int main() {
    // menu for actions
    int input;
    do {
        //print actions
        printf("\n1: ADD\n2: DEL\n3: IMPORT\n4: SEARCH\n5: PLOT\n6: SAVE\n7: LOAD\n8: QUIT\nYour Action:");
        scanf("%d", &input);
        switch (input) {
            // breaks: get out of switch
            case 1:
                // add stock to list
                addStock();
            case 2:
                // delete stock from list
                printf("two");
                break;
            default:
                printf("\nInvalid Number!");
                break;
        }
        break; // get out of endless loop
    } while (input != 8);

    hashFunc("ab");
    hashFunc("abc");
    hashFunc("ab");
    return 0;
}
