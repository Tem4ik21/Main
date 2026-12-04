#ifndef STATIONERY_H
#define STATIONERY_H

typedef struct Stationery {
    int id;             // уникальный номер
    char name[100];     // название товара
    int price;          // цена в рублях
    char brand[50];     // производитель
    struct Stationery* next;
} Stationery;

typedef struct StationeryList {
    Stationery* first;
    Stationery* last;
    int count;
} StationeryList;

void initList(StationeryList* list);
void addItem(StationeryList* list, int id, const char* name, int price, const char* brand);
void printList(StationeryList* list);
int lengthList(StationeryList* list);
Stationery* getItem(StationeryList* list, int index);
void deleteItem(StationeryList* list, int index);
void editItem(StationeryList* list, int index);
void searchByName(StationeryList* list, const char* searchName);
void searchByPrice(StationeryList* list, int maxPrice);
void saveToFile(StationeryList* list, const char* filename);
void loadFromFile(StationeryList* list, const char* filename);
void freeList(StationeryList* list);

#endif
