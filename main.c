#include <stdio.h>
#include <windows.h>
#include "stationery.h"

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    StationeryList list;
    initList(&list);

    loadFromFile(&list, "stationery.txt");

    int choice;
    do {
        printf("\n=== КАНЦТОВАРЫ ===\n");
        printf("1. Вывести все товары\n");
        printf("2. Добавить товар\n");
        printf("3. Поиск по названию\n");
        printf("4. Поиск по цене (до)\n");
        printf("5. Удалить товар\n");
        printf("6. Редактировать товар\n");
        printf("7. Сохранить в файл\n");
        printf("0. Выход\n");
        printf("Выберите действие: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printList(&list);
                break;
            case 2: {
                int id, price;
                char name[100], brand[50];
                printf("Введите ID: ");
                scanf("%d", &id);
                printf("Введите название: ");
                scanf("%s", name);
                printf("Введите цену: ");
                scanf("%d", &price);
                printf("Введите производителя: ");
                scanf("%s", brand);
                addItem(&list, id, name, price, brand);
                printf("Товар добавлен.\n");
                break;
            }
            case 3: {
                char searchName[100];
                printf("Введите название для поиска: ");
                scanf("%s", searchName);
                searchByName(&list, searchName);
                break;
            }
            case 4: {
                int maxPrice;
                printf("Введите максимальную цену: ");
                scanf("%d", &maxPrice);
                searchByPrice(&list, maxPrice);
                break;
            }
            case 5: {
                int index;
                printf("Введите индекс для удаления (0 - первый): ");
                scanf("%d", &index);
                deleteItem(&list, index);
                printf("Товар удален.\n");
                break;
            }
            case 6: {
                int index;
                printf("Введите индекс для редактирования: ");
                scanf("%d", &index);
                editItem(&list, index);
                break;
            }
            case 7:
                saveToFile(&list, "stationery.txt");
                break;
            case 0:
                printf("Выход. Сохраняем данные...\n");
                saveToFile(&list, "stationery.txt");
                break;
            default:
                printf("Неверный ввод.\n");
        }
    } while (choice != 0);

    freeList(&list);
    return 0;
}
