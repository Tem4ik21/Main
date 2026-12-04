#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stationery.h"

void initList(StationeryList* list) {
    list->first = NULL;
    list->last = NULL;
    list->count = 0;
}

void addItem(StationeryList* list, int id, const char* name, int price, const char* brand) {
    Stationery* newItem = (Stationery*)calloc(1, sizeof(Stationery));
    newItem->id = id;
    strcpy(newItem->name, name);
    newItem->price = price;
    strcpy(newItem->brand, brand);
    newItem->next = NULL;

    if (!list->first) {
        list->first = newItem;
        list->last = newItem;
    } else {
        list->last->next = newItem;
        list->last = newItem;
    }
    list->count++;
}

void printList(StationeryList* list) {
    Stationery* current = list->first;
    if (!current) {
        printf("Список пуст.\n");
        return;
    }
    printf("ID | Название | Цена | Производитель\n");
    while (current) {
        printf("%d | %s | %d | %s\n", current->id, current->name, current->price, current->brand);
        current = current->next;
    }
}

int lengthList(StationeryList* list) {
    int n = 0;
    Stationery* current = list->first;
    while (current) {
        current = current->next;
        n++;
    }
    return n;
}

Stationery* getItem(StationeryList* list, int index) {
    if (index < 0 || index >= list->count)
        return NULL;

    Stationery* current = list->first;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    return current;
}

void deleteItem(StationeryList* list, int index) {
    if (!list->first)
        return;

    if (index == 0) {
        Stationery* temp = list->first;
        list->first = temp->next;
        if (list->first == NULL)
            list->last = NULL;
        free(temp);
        list->count--;
        return;
    }

    Stationery* prev = getItem(list, index - 1);
    if (!prev)
        return;

    Stationery* current = prev->next;
    prev->next = current->next;
    if (current == list->last)
        list->last = prev;
    free(current);
    list->count--;
}

void editItem(StationeryList* list, int index) {
    Stationery* item = getItem(list, index);
    if (!item) {
        printf("Элемент не найден.\n");
        return;
    }

    printf("Введите новое название (текущее: %s): ", item->name);
    char newName[100];
    scanf("%s", newName);
    strcpy(item->name, newName);

    printf("Введите новую цену (текущая: %d): ", item->price);
    scanf("%d", &item->price);

    printf("Введите нового производителя (текущий: %s): ", item->brand);
    char newBrand[50];
    scanf("%s", newBrand);
    strcpy(item->brand, newBrand);

    printf("Элемент обновлен.\n");
}

void searchByName(StationeryList* list, const char* searchName) {
    Stationery* current = list->first;
    int found = 0;
    while (current) {
        if (strstr(current->name, searchName) != NULL) {
            printf("Найдено: ID=%d, %s, цена=%d, производитель=%s\n",
                   current->id, current->name, current->price, current->brand);
            found = 1;
        }
        current = current->next;
    }
    if (!found) {
        printf("Товары с таким названием не найдены.\n");
    }
}

void searchByPrice(StationeryList* list, int maxPrice) {
    Stationery* current = list->first;
    int found = 0;
    while (current) {
        if (current->price <= maxPrice) {
            printf("Найдено: ID=%d, %s, цена=%d, производитель=%s\n",
                   current->id, current->name, current->price, current->brand);
            found = 1;
        }
        current = current->next;
    }
    if (!found) {
        printf("Товары с такой ценой не найдены.\n");
    }
}

void saveToFile(StationeryList* list, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Ошибка открытия файла для записи.\n");
        return;
    }

    Stationery* current = list->first;
    while (current) {
        fprintf(file, "%d %s %d %s\n", current->id, current->name, current->price, current->brand);
        current = current->next;
    }
    fclose(file);
    printf("Данные сохранены в файл %s\n", filename);
}

void loadFromFile(StationeryList* list, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Файл %s не найден. Создана пустая база.\n", filename);
        return;
    }

    int id, price;
    char name[100], brand[50];
    while (fscanf(file, "%d %s %d %s", &id, name, &price, brand) == 4) {
        addItem(list, id, name, price, brand);
    }
    fclose(file);
}

void freeList(StationeryList* list) {
    Stationery* current = list->first;
    while (current) {
        Stationery* temp = current->next;
        free(current);
        current = temp;
    }
    list->first = NULL;
    list->last = NULL;
    list->count = 0;
}
