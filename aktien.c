#include <stdlib.h>
#include <string.h>

#define CAPACITY 5000   // size of hashtable
///////////////////////////////////////////////////////////////////
/// STOCK
///
typedef struct stock {
    char date;
    double open;
    double high;
    double low;
    double close;
    double volume;
} stock;

///////////////////////////////////////////////////////////////////
/// HASH FUNCTION
/// --> function to calculate index in table
unsigned long hashFunc(char* str) {
    unsigned long i = 0;

    for(int j = 0; str[j]; j++)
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
    hashItem* item = (hashItem*) malloc(sizeof(hashItem));
    item->key = (char*) malloc(strlen(key) + 1);
    item->value = (char*) malloc(strlen(value) + 1);
    // assign values to item
    strcpy(item->key, key);
    strcpy(item->value, value);
    return item;
}

///////////////////////////////////////////////////////////////////
/// HASH TABLE
typedef struct hashTable {
    hashItem** items;   // double pointer --> get stock
    int size;
    int count;
} hashTable;

///////////////////////////////////////////////////////////////////
int main() {

    hashFunc("ab");
    hashFunc("abc");
    hashFunc("ab");
    return 0;
}
