#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#define CAPACITY 2000   // size of hashtable
const char* line[1024]; // amount of lines in aktien.csv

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
int hashFunc(char* str) {
    unsigned long int i = 0;
    for (int j = 0; str[j]; j++) {
        i += str[j] * pow(j, strlen(str)-j);
    }
    return (int) i % CAPACITY; // return number within capacity
}
///////////////////////////////////////////////////////////////////
/// HASH ITEM
/// --> Entry in hash table that points to stock
typedef struct hashItem {
    char name[128];
    char symbol[5];     // kürzel
    char wkn[12];
    char altEntry[8];   // pointer to struct with symbol only
    char stockprice[132]; // pointer to file with last 30
    //kurswerte
} hashItem;
hashItem* newItem(char name[],char symbol[],char wkn[],char altEntry[]) {
    // allocate memory
    hashItem* item = (hashItem *) malloc(sizeof(hashItem));

    // assign values to item
    strcpy(item->name, name);
    strcpy(item->symbol, symbol);
    strcpy(item->wkn, wkn);
    strcpy(item->altEntry, altEntry);
    return item;
}

///////////////////////////////////////////////////////////////////
/// HASH TABLE
/// --> in main?
typedef struct hashTable {
    hashItem** items; // double pointer --> get stock
    int size;
    int count;
} hashTable;

///////////////////////////////////////////////////////////////////
/// READ CSV
///
///////////////////////////////////////////////////////////////////
/// 1: ADD STOCKS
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
///////////////////////////////////////////////////////////////////
/// 2: DELETE STOCK
/// --> print aktien.csv + select to be deleted
void deleteStock(){

    // open file --> need to be in cmake folder
    FILE* stockList = fopen("aktien.csv", "r");

    if (!stockList) {
        printf("Can't open file\n");
    }
    // read file
    printf("\nAvailable Stocks:\n");
    int count = 0;
    char line[1024]; // number of zeilen in file

    // print only name of stock
    while(fgets(line, sizeof(line), stockList)){
        char* token = strtok(line, ",");
        printf("%d: %s\n", ++count, token);
    }

    // select stock to delete
    printf("\nSelect stock to delete: ");
    int selectedStock;
    scanf("%d", &selectedStock);

    // reset pointer to beginning   // needed?
    fseek(stockList, 0, SEEK_SET);

    // create temp file for non-deleted stocks
    FILE* tmpFile = fopen("tmp.csv", "w");
    if(!tmpFile){
        printf("\nCouldn't create temp file!");
        fclose(stockList);
        return;
    }
    // copy from original to tmp
    int currentStock = 0;
    while(fgets(line, sizeof (line), stockList)){
        ++currentStock;
        if(currentStock != selectedStock){  // leave selected out
            fputs(line, tmpFile);
        }
    }
    // close files
    fclose(stockList);
    fclose(tmpFile);

    // delete og file + rename
    remove("aktien.csv");
    if(rename("tmp.csv", "aktien.csv") != 0){
        printf("\nCouldn't rename file!");
    } else {
        printf("\nStock deleted successfully!");
    }
}
///////////////////////////////////////////////////////////////////
/// 3: IMPORT STOCK
///
void importStock(){
    FILE* stockList = fopen("aktien.csv", "r");
    if (!stockList) {
        printf("\nCouldn't open file");
        return;
    }
    // Print available stocks for selection
    printf("\nAvailable Stocks:\n");
    char line[1024];
    int count = 0;
    while (fgets(line, sizeof(line), stockList)) {
        char* token = strtok(line, ",");
        printf("%d. %s\n", ++count, token);
    }
    // get stock selection
    printf("\nWhich stock do you want to import? ");
    int selectedStock;
    scanf("%d", &selectedStock);
}
///////////////////////////////////////////////////////////////////
/// PRINT STOCKS
void printStock(){
    // open file --> need to be in cmake folder
    FILE* stream = fopen("aktien.csv", "r");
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
/// SEARCH STOCKS
void searchstock(struct hashItem ** hashtable){
    char keyword[124];
    printf("\nWelche Aktie suchen sie?");
    scanf(" %124s",keyword);
    if(!strcmp(hashtable[hashFunc(keyword)]->name,keyword)||!strcmp(hashtable[hashFunc(keyword)]->symbol,keyword)){
        //print stocks
    } else {
        printf("\nDiese Aktie existiert nicht.");
    }
}
///////////////////////////////////////////////////////////////////
/// SAVE
void savetable(struct hashItem ** hashtable){
    char filename[124];
    printf("\nWie soll die Datei genannt werden?");
    scanf(" %s",filename);
    strcat(filename,".csv");

    FILE* savefile = fopen(filename,"w");
    for (int i = 0; i < CAPACITY; ++i) {
        if(hashtable[i]){
            fprintf(savefile,"%d,%s,%s,%s,%s,%s\n", i, hashtable[i]->name, hashtable[i]->symbol, hashtable[i]->wkn,hashtable[i]->stockprice, hashtable[i]->altEntry);
        }else{
            fprintf(savefile,"%d\n",i);
        }
    }
    fclose(savefile);
    printf("\nHashtable gespeichert.");
}
///////////////////////////////////////////////////////////////////
/// RESTORE
void loadfrombackup(struct hashItem ** hashtable){
    //clear table
    for (int i = 0; i < CAPACITY; ++i) {
        hashtable[i] = NULL;
    }
    //get info and merge to filename
    char filename[124];
    printf("\nWelche Datei soll geladen werden???");
    scanf(" %s",filename);
    strcat(filename,".csv");
    //open file and check existence
    FILE* savefile = fopen(filename,"r");
    if(!savefile){
        printf("\nDie Datei ist nicht vorhanden.");
        return;
    }
    char line1[512];
    //check each line for data and apply it.
    //i know this is ugly as hell but it took me 90 minutes
    //to find my mistake and now im too lazy to make it prettier
    //again.
    for (int i = 0; i < CAPACITY; ++i) {
        fgets(line1, sizeof(line1), savefile);
        if(strlen(line1)>4){
            hashtable[i] = newItem("fill","fill","fill","fill");
            char* token = strtok(line1,",");
            int counter = 0;
            while (token != NULL){
                switch (counter) {
                    case 1:
                        strcpy(hashtable[i]->name,token);
                        token = strtok(NULL, ",");
                        break;
                    case 2:
                        strcpy(hashtable[i]->name,token);
                        token = strtok(NULL, ",");
                        break;
                    case 3:
                        strcpy(hashtable[i]->symbol,token);
                        token = strtok(NULL, ",");
                        break;
                    case 4:
                        strcpy(hashtable[i]->wkn,token);
                        token = strtok(NULL, ",");
                        break;
                    case 5:
                        strcpy(hashtable[i]->stockprice,token);
                        token = strtok(NULL, ",");
                        break;
                    case 6:
                        strcpy(hashtable[i]->altEntry,token);
                        token = strtok(NULL, ",");
                        break;
                    default:
                        break;
                }
                counter++;
                if(counter>6){
                    counter = 0;
                }
            }
        }
    }
    printf("\nDone");
}
///////////////////////////////////////////////////////////////////

int main() {
    struct hashItem *hashtable[CAPACITY] = {NULL};
    //hashtable[50] = newItem("test","GOOG","zufall","false");
    //strcpy(hashtable[50]->stockprice, "noch nicht wichtig");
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
                break;
            case 2:
                // delete stock from list
                deleteStock();
                break;
            case 3:
                printStock();
                break;
            case 4:
                searchstock(&hashtable);
                break;
            case 6:
                savetable(&hashtable);
                break;
            case 7:
                loadfrombackup(&hashtable);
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