#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <locale.h>
#include <ctype.h>

#define USERS_FILE_NAME "users.txt"
#define ORDERS_FILE_NAME "orders.txt"

#define ROLE_ADMIN "admin"
#define ROLE_USER "user"

#define DEFAULT_ADMIN_LOGIN "admin"
#define DEFAULT_ADMIN_PASSWORD "admin"

#define MAX_LOGIN_LENGTH 50
#define MAX_PASSWORD_LENGTH 50
#define MAX_ROLE_LENGTH 20

#define MAX_SURNAME_LENGTH 50
#define MAX_ADDRESS_LENGTH 120
#define MAX_TIME_LENGTH 10
#define MAX_STATUS_LENGTH 30
#define MAX_LINE_LENGTH 512

#define INITIAL_CAPACITY 10
#define AUTH_EXIT_CODE -1

#define MENU_EXIT 0

const char MSG_FILE_NOT_FOUND[] = "Файл не найден. Будет создан новый файл.\n";
const char MSG_EMPTY_LIST[] = "Список пуст.\n";
const char MSG_SUCCESS_ADD[] = "Запись успешно добавлена.\n";
const char MSG_SUCCESS_EDIT[] = "Запись успешно изменена.\n";
const char MSG_SUCCESS_DELETE[] = "Запись успешно удалена.\n";
const char MSG_NOT_FOUND[] = "Ничего не найдено.\n";
const char MSG_INVALID_INPUT[] = "Ошибка ввода. Повторите попытку.\n";
const char MSG_CONFIRM_DELETE[] = "Вы действительно хотите удалить запись? (yes/no): ";

/* Структура учетной записи пользователя */
typedef struct
{
    char login[MAX_LOGIN_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    char role[MAX_ROLE_LENGTH];
} Account;

/* Структура заказа доставки еды */
typedef struct
{
    int order_number;
    char client_surname[MAX_SURNAME_LENGTH];
    char delivery_address[MAX_ADDRESS_LENGTH];
    char order_time[MAX_TIME_LENGTH];
    char delivery_status[MAX_STATUS_LENGTH];
} Order;

/* Динамический массив учетных записей */
typedef struct
{
    Account* items;
    size_t count;
    size_t capacity;
} AccountList;

/* Динамический массив заказов */
typedef struct
{
    Order* items;
    size_t count;
    size_t capacity;
} OrderList;

/* Прототипы общих функций */
void initializeAccountList(AccountList* accounts);
void initializeOrderList(OrderList* orders);
void freeAccountList(AccountList* accounts);
void freeOrderList(OrderList* orders);

void trimNewLine(char* text);
void copyString(char* destination, const char* source, size_t size);
void normalizeField(char* text);

void readLine(const char* prompt, char* buffer, size_t size);
void readRequiredLine(const char* prompt, char* buffer, size_t size);
int readIntInRange(const char* prompt, int min_value, int max_value);
int readPositiveInt(const char* prompt);
bool confirmAction(const char* prompt);

/* Прототипы работы с учетными записями */
bool ensureAccountCapacity(AccountList* accounts);
bool addAccountItem(AccountList* accounts, Account account);
bool loadAccountsFromFile(AccountList* accounts);
bool saveAccountsToFile(const AccountList* accounts);

void createDefaultAdmin(AccountList* accounts);
int authorizeAccount(const AccountList* accounts);
bool isLoginUnique(const AccountList* accounts, const char* login, int ignored_index);
bool isRoleValid(const char* role);
int countAdminAccounts(const AccountList* accounts);

void runAdminMenu(AccountList* accounts, OrderList* orders, const char* current_login);
void runAccountManagementMenu(AccountList* accounts, const char* current_login);
void showAccounts(const AccountList* accounts);
void addAccountInteractive(AccountList* accounts);
void deleteAccountInteractive(AccountList* accounts, const char* current_login);
void readRole(char* role, size_t size);

/* Прототипы работы с заказами */
bool ensureOrderCapacity(OrderList* orders);
bool addOrderItem(OrderList* orders, Order order);
bool loadOrdersFromFile(OrderList* orders);
bool saveOrdersToFile(const OrderList* orders);

void runAdminOrderMenu(OrderList* orders);
void runOrderEditMenu(OrderList* orders);
void runOrderProcessingMenu(OrderList* orders);
void runUserMenu(OrderList* orders);

void showOrders(const OrderList* orders);
void printOrderHeader(void);
void printOrder(const Order* order, size_t number);

void addOrderInteractive(OrderList* orders);
void editOrderInteractive(OrderList* orders);
void deleteOrderInteractive(OrderList* orders);

Order readOrderFromConsole(const OrderList* orders, int ignored_index);
bool isOrderNumberUnique(const OrderList* orders, int order_number, int ignored_index);
void readOrderTime(char* order_time, size_t size);
bool isTimeValid(const char* order_time);
void readDeliveryStatus(char* status, size_t size);

void searchOrdersMenu(const OrderList* orders);
void searchOrderByNumber(const OrderList* orders);
void searchOrdersBySurname(const OrderList* orders);

void sortOrdersByNumber(OrderList* orders);
int compareOrdersByNumber(const void* first_order, const void* second_order);

void findClientsWithSeveralOrders(const OrderList* orders);

/* Главная функция */
int main(void)
{
    AccountList accounts;
    OrderList orders;

    setlocale(LC_ALL, "");

    initializeAccountList(&accounts);
    initializeOrderList(&orders);

    loadAccountsFromFile(&accounts);
    loadOrdersFromFile(&orders);

    while (true)
    {
        int account_index;
        char current_login[MAX_LOGIN_LENGTH];

        printf("\n============================================\n");
        printf(" Система учета заказов службы доставки еды\n");
        printf("============================================\n");

        account_index = authorizeAccount(&accounts);

        if (account_index == AUTH_EXIT_CODE)
        {
            break;
        }

        copyString(current_login, accounts.items[account_index].login, sizeof(current_login));

        if (strcmp(accounts.items[account_index].role, ROLE_ADMIN) == 0)
        {
            runAdminMenu(&accounts, &orders, current_login);
        }
        else
        {
            runUserMenu(&orders);
        }
    }

    saveAccountsToFile(&accounts);
    saveOrdersToFile(&orders);

    freeAccountList(&accounts);
    freeOrderList(&orders);

    printf("Работа программы завершена.\n");

    return 0;
}

/* Инициализация списка учетных записей */
void initializeAccountList(AccountList* accounts)
{
    accounts->items = NULL;
    accounts->count = 0;
    accounts->capacity = 0;
}

/* Инициализация списка заказов */
void initializeOrderList(OrderList* orders)
{
    orders->items = NULL;
    orders->count = 0;
    orders->capacity = 0;
}

/* Освобождение памяти учетных записей */
void freeAccountList(AccountList* accounts)
{
    free(accounts->items);
    accounts->items = NULL;
    accounts->count = 0;
    accounts->capacity = 0;
}

/* Освобождение памяти заказов */
void freeOrderList(OrderList* orders)
{
    free(orders->items);
    orders->items = NULL;
    orders->count = 0;
    orders->capacity = 0;
}

/* Удаление символа новой строки */
void trimNewLine(char* text)
{
    size_t length = strlen(text);

    if (length > 0 && text[length - 1] == '\n')
    {
        text[length - 1] = '\0';
    }
}

/* Безопасное копирование строки */
void copyString(char* destination, const char* source, size_t size)
{
    if (size == 0)
    {
        return;
    }

    strncpy(destination, source, size - 1);
    destination[size - 1] = '\0';
}

/* Замена символа-разделителя файла */
void normalizeField(char* text)
{
    size_t index;

    for (index = 0; text[index] != '\0'; index++)
    {
        if (text[index] == '|')
        {
            text[index] = '-';
        }
    }
}

/* Ввод строки */
void readLine(const char* prompt, char* buffer, size_t size)
{
    printf("%s", prompt);

    if (fgets(buffer, (int)size, stdin) == NULL)
    {
        buffer[0] = '\0';
        return;
    }

    trimNewLine(buffer);
    normalizeField(buffer);
}

/* Ввод непустой строки */
void readRequiredLine(const char* prompt, char* buffer, size_t size)
{
    while (true)
    {
        readLine(prompt, buffer, size);

        if (strlen(buffer) > 0)
        {
            return;
        }

        printf("Поле не может быть пустым.\n");
    }
}

/* Ввод целого числа в диапазоне */
int readIntInRange(const char* prompt, int min_value, int max_value)
{
    char buffer[MAX_LINE_LENGTH];
    char* end_pointer;
    long value;

    while (true)
    {
        printf("%s", prompt);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
        {
            printf("%s", MSG_INVALID_INPUT);
            continue;
        }

        value = strtol(buffer, &end_pointer, 10);

        while (isspace((unsigned char)*end_pointer))
        {
            end_pointer++;
        }

        if (*end_pointer != '\0')
        {
            printf("%s", MSG_INVALID_INPUT);
            continue;
        }

        if (value < min_value || value > max_value)
        {
            printf("Число должно быть в диапазоне от %d до %d.\n", min_value, max_value);
            continue;
        }

        return (int)value;
    }
}

/* Ввод положительного целого числа */
int readPositiveInt(const char* prompt)
{
    return readIntInRange(prompt, 1, 2147483647);
}

/* Подтверждение действия */
bool confirmAction(const char* prompt)
{
    char answer[20];

    readLine(prompt, answer, sizeof(answer));

    return strcmp(answer, "yes") == 0 ||
           strcmp(answer, "YES") == 0 ||
           strcmp(answer, "y") == 0 ||
           strcmp(answer, "Y") == 0 ||
           strcmp(answer, "да") == 0 ||
           strcmp(answer, "Да") == 0;
}

/* Увеличение вместимости списка учетных записей */
bool ensureAccountCapacity(AccountList* accounts)
{
    Account* new_items;
    size_t new_capacity;

    if (accounts->count < accounts->capacity)
    {
        return true;
    }

    new_capacity = accounts->capacity == 0 ? INITIAL_CAPACITY : accounts->capacity * 2;
    new_items = (Account*)realloc(accounts->items, new_capacity * sizeof(Account));

    if (new_items == NULL)
    {
        printf("Ошибка выделения памяти.\n");
        return false;
    }

    accounts->items = new_items;
    accounts->capacity = new_capacity;

    return true;
}

/* Добавление учетной записи в массив */
bool addAccountItem(AccountList* accounts, Account account)
{
    if (!ensureAccountCapacity(accounts))
    {
        return false;
    }

    accounts->items[accounts->count] = account;
    accounts->count++;

    return true;
}

/* Загрузка учетных записей из файла */
bool loadAccountsFromFile(AccountList* accounts)
{
    FILE* file = fopen(USERS_FILE_NAME, "r");
    char line[MAX_LINE_LENGTH];

    if (file == NULL)
    {
        printf("%s", MSG_FILE_NOT_FOUND);
        createDefaultAdmin(accounts);
        saveAccountsToFile(accounts);
        return false;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        Account account;
        char* login;
        char* password;
        char* role;

        trimNewLine(line);

        login = strtok(line, "|");
        password = strtok(NULL, "|");
        role = strtok(NULL, "|");

        if (login == NULL || password == NULL || role == NULL)
        {
            continue;
        }

        copyString(account.login, login, sizeof(account.login));
        copyString(account.password, password, sizeof(account.password));
        copyString(account.role, role, sizeof(account.role));

        if (isRoleValid(account.role))
        {
            addAccountItem(accounts, account);
        }
    }

    fclose(file);

    if (accounts->count == 0)
    {
        createDefaultAdmin(accounts);
        saveAccountsToFile(accounts);
    }

    return true;
}

/* Сохранение учетных записей в файл */
bool saveAccountsToFile(const AccountList* accounts)
{
    FILE* file = fopen(USERS_FILE_NAME, "w");
    size_t index;

    if (file == NULL)
    {
        printf("Не удалось открыть файл учетных записей для записи.\n");
        return false;
    }

    for (index = 0; index < accounts->count; index++)
    {
        fprintf(file,
                "%s|%s|%s\n",
                accounts->items[index].login,
                accounts->items[index].password,
                accounts->items[index].role);
    }

    fclose(file);

    return true;
}

/* Создание администратора по умолчанию */
void createDefaultAdmin(AccountList* accounts)
{
    Account admin;

    copyString(admin.login, DEFAULT_ADMIN_LOGIN, sizeof(admin.login));
    copyString(admin.password, DEFAULT_ADMIN_PASSWORD, sizeof(admin.password));
    copyString(admin.role, ROLE_ADMIN, sizeof(admin.role));

    addAccountItem(accounts, admin);

    printf("Создан администратор по умолчанию: login = admin, password = admin\n");
}

/* Авторизация пользователя */
int authorizeAccount(const AccountList* accounts)
{
    while (true)
    {
        char login[MAX_LOGIN_LENGTH];
        char password[MAX_PASSWORD_LENGTH];
        size_t index;
        int menu_item;

        printf("\n1. Войти\n");
        printf("0. Завершить программу\n");

        menu_item = readIntInRange("Выберите пункт: ", 0, 1);

        if (menu_item == MENU_EXIT)
        {
            return AUTH_EXIT_CODE;
        }

        readRequiredLine("Логин: ", login, sizeof(login));
        readRequiredLine("Пароль: ", password, sizeof(password));

        for (index = 0; index < accounts->count; index++)
        {
            if (strcmp(accounts->items[index].login, login) == 0 &&
                strcmp(accounts->items[index].password, password) == 0)
            {
                printf("Авторизация выполнена успешно.\n");
                return (int)index;
            }
        }

        printf("Неверный логин или пароль.\n");
    }
}

/* Проверка уникальности логина */
bool isLoginUnique(const AccountList* accounts, const char* login, int ignored_index)
{
    size_t index;

    for (index = 0; index < accounts->count; index++)
    {
        if ((int)index == ignored_index)
        {
            continue;
        }

        if (strcmp(accounts->items[index].login, login) == 0)
        {
            return false;
        }
    }

    return true;
}

/* Проверка корректности роли */
bool isRoleValid(const char* role)
{
    return strcmp(role, ROLE_ADMIN) == 0 || strcmp(role, ROLE_USER) == 0;
}

/* Подсчет администраторов */
int countAdminAccounts(const AccountList* accounts)
{
    int count = 0;
    size_t index;

    for (index = 0; index < accounts->count; index++)
    {
        if (strcmp(accounts->items[index].role, ROLE_ADMIN) == 0)
        {
            count++;
        }
    }

    return count;
}

/* Главное меню администратора */
void runAdminMenu(AccountList* accounts, OrderList* orders, const char* current_login)
{
    while (true)
    {
        int menu_item;

        printf("\n========== Меню администратора ==========\n");
        printf("1. Управление учетными записями\n");
        printf("2. Работа с заказами\n");
        printf("0. Выйти из учетной записи\n");

        menu_item = readIntInRange("Выберите пункт: ", 0, 2);

        if (menu_item == MENU_EXIT)
        {
            return;
        }

        if (menu_item == 1)
        {
            runAccountManagementMenu(accounts, current_login);
        }
        else
        {
            runAdminOrderMenu(orders);
        }
    }
}

/* Меню управления учетными записями */
void runAccountManagementMenu(AccountList* accounts, const char* current_login)
{
    while (true)
    {
        int menu_item;

        printf("\n====== Управление учетными записями ======\n");
        printf("1. Просмотреть все учетные записи\n");
        printf("2. Добавить учетную запись\n");
        printf("3. Удалить учетную запись\n");
        printf("0. Назад\n");

        menu_item = readIntInRange("Выберите пункт: ", 0, 3);

        if (menu_item == MENU_EXIT)
        {
            return;
        }

        switch (menu_item)
        {
        case 1:
            showAccounts(accounts);
            break;
        case 2:
            addAccountInteractive(accounts);
            saveAccountsToFile(accounts);
            break;
        case 3:
            deleteAccountInteractive(accounts, current_login);
            saveAccountsToFile(accounts);
            break;
        default:
            break;
        }
    }
}

/* Вывод учетных записей */
void showAccounts(const AccountList* accounts)
{
    size_t index;

    if (accounts->count == 0)
    {
        printf("%s", MSG_EMPTY_LIST);
        return;
    }

    printf("\n%-5s %-20s %-15s\n", "№", "Логин", "Роль");
    printf("---------------------------------------------\n");

    for (index = 0; index < accounts->count; index++)
    {
        printf("%-5zu %-20s %-15s\n",
               index + 1,
               accounts->items[index].login,
               accounts->items[index].role);
    }
}

/* Добавление учетной записи */
void addAccountInteractive(AccountList* accounts)
{
    Account account;

    while (true)
    {
        readRequiredLine("Введите логин: ", account.login, sizeof(account.login));

        if (isLoginUnique(accounts, account.login, -1))
        {
            break;
        }

        printf("Такой логин уже существует.\n");
    }

    readRequiredLine("Введите пароль: ", account.password, sizeof(account.password));
    readRole(account.role, sizeof(account.role));

    if (addAccountItem(accounts, account))
    {
        printf("%s", MSG_SUCCESS_ADD);
    }
}

/* Удаление учетной записи */
void deleteAccountInteractive(AccountList* accounts, const char* current_login)
{
    int number;
    int index;
    size_t move_index;

    if (accounts->count == 0)
    {
        printf("%s", MSG_EMPTY_LIST);
        return;
    }

    showAccounts(accounts);

    number = readIntInRange("Введите номер учетной записи для удаления: ",
                            1,
                            (int)accounts->count);
    index = number - 1;

    if (strcmp(accounts->items[index].login, current_login) == 0)
    {
        printf("Нельзя удалить текущую учетную запись.\n");
        return;
    }

    if (strcmp(accounts->items[index].role, ROLE_ADMIN) == 0 &&
        countAdminAccounts(accounts) == 1)
    {
        printf("Нельзя удалить последнего администратора.\n");
        return;
    }

    if (!confirmAction(MSG_CONFIRM_DELETE))
    {
        printf("Удаление отменено.\n");
        return;
    }

    for (move_index = index; move_index + 1 < accounts->count; move_index++)
    {
        accounts->items[move_index] = accounts->items[move_index + 1];
    }

    accounts->count--;

    printf("%s", MSG_SUCCESS_DELETE);
}

/* Ввод роли */
void readRole(char* role, size_t size)
{
    int menu_item;

    printf("Выберите роль:\n");
    printf("1. admin\n");
    printf("2. user\n");

    menu_item = readIntInRange("Роль: ", 1, 2);

    if (menu_item == 1)
    {
        copyString(role, ROLE_ADMIN, size);
    }
    else
    {
        copyString(role, ROLE_USER, size);
    }
}

/* Увеличение вместимости списка заказов */
bool ensureOrderCapacity(OrderList* orders)
{
    Order* new_items;
    size_t new_capacity;

    if (orders->count < orders->capacity)
    {
        return true;
    }

    new_capacity = orders->capacity == 0 ? INITIAL_CAPACITY : orders->capacity * 2;
    new_items = (Order*)realloc(orders->items, new_capacity * sizeof(Order));

    if (new_items == NULL)
    {
        printf("Ошибка выделения памяти.\n");
        return false;
    }

    orders->items = new_items;
    orders->capacity = new_capacity;

    return true;
}

/* Добавление заказа в массив */
bool addOrderItem(OrderList* orders, Order order)
{
    if (!ensureOrderCapacity(orders))
    {
        return false;
    }

    orders->items[orders->count] = order;
    orders->count++;

    return true;
}

/* Загрузка заказов из файла */
bool loadOrdersFromFile(OrderList* orders)
{
    FILE* file = fopen(ORDERS_FILE_NAME, "r");
    char line[MAX_LINE_LENGTH];

    if (file == NULL)
    {
        printf("%s", MSG_FILE_NOT_FOUND);
        return false;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        Order order;
        char* order_number;
        char* client_surname;
        char* delivery_address;
        char* order_time;
        char* delivery_status;

        trimNewLine(line);

        order_number = strtok(line, "|");
        client_surname = strtok(NULL, "|");
        delivery_address = strtok(NULL, "|");
        order_time = strtok(NULL, "|");
        delivery_status = strtok(NULL, "|");

        if (order_number == NULL ||
            client_surname == NULL ||
            delivery_address == NULL ||
            order_time == NULL ||
            delivery_status == NULL)
        {
            continue;
        }

        order.order_number = atoi(order_number);
        copyString(order.client_surname, client_surname, sizeof(order.client_surname));
        copyString(order.delivery_address, delivery_address, sizeof(order.delivery_address));
        copyString(order.order_time, order_time, sizeof(order.order_time));
        copyString(order.delivery_status, delivery_status, sizeof(order.delivery_status));

        if (order.order_number > 0)
        {
            addOrderItem(orders, order);
        }
    }

    fclose(file);

    return true;
}

/* Сохранение заказов в файл */
bool saveOrdersToFile(const OrderList* orders)
{
    FILE* file = fopen(ORDERS_FILE_NAME, "w");
    size_t index;

    if (file == NULL)
    {
        printf("Не удалось открыть файл заказов для записи.\n");
        return false;
    }

    for (index = 0; index < orders->count; index++)
    {
        fprintf(file,
                "%d|%s|%s|%s|%s\n",
                orders->items[index].order_number,
                orders->items[index].client_surname,
                orders->items[index].delivery_address,
                orders->items[index].order_time,
                orders->items[index].delivery_status);
    }

    fclose(file);

    return true;
}

/* Меню администратора для работы с заказами */
void runAdminOrderMenu(OrderList* orders)
{
    while (true)
    {
        int menu_item;

        printf("\n============ Работа с заказами ============\n");
        printf("1. Режим редактирования\n");
        printf("2. Режим обработки данных\n");
        printf("0. Назад\n");

        menu_item = readIntInRange("Выберите пункт: ", 0, 2);

        if (menu_item == MENU_EXIT)
        {
            return;
        }

        if (menu_item == 1)
        {
            runOrderEditMenu(orders);
        }
        else
        {
            runOrderProcessingMenu(orders);
        }
    }
}

/* Режим редактирования заказов */
void runOrderEditMenu(OrderList* orders)
{
    while (true)
    {
        int menu_item;

        printf("\n=========== Редактирование заказов =========\n");
        printf("1. Просмотреть все заказы\n");
        printf("2. Добавить заказ\n");
        printf("3. Редактировать заказ\n");
        printf("4. Удалить заказ\n");
        printf("0. Назад\n");

        menu_item = readIntInRange("Выберите пункт: ", 0, 4);

        if (menu_item == MENU_EXIT)
        {
            return;
        }

        switch (menu_item)
        {
        case 1:
            showOrders(orders);
            break;
        case 2:
            addOrderInteractive(orders);
            saveOrdersToFile(orders);
            break;
        case 3:
            editOrderInteractive(orders);
            saveOrdersToFile(orders);
            break;
        case 4:
            deleteOrderInteractive(orders);
            saveOrdersToFile(orders);
            break;
        default:
            break;
        }
    }
}

/* Режим обработки заказов */
void runOrderProcessingMenu(OrderList* orders)
{
    while (true)
    {
        int menu_item;

        printf("\n============= Обработка данных =============\n");
        printf("1. Найти клиентов, оформивших более одного заказа\n");
        printf("2. Поиск заказов\n");
        printf("3. Отсортировать заказы по номеру\n");
        printf("4. Просмотреть все заказы\n");
        printf("0. Назад\n");

        menu_item = readIntInRange("Выберите пункт: ", 0, 4);

        if (menu_item == MENU_EXIT)
        {
            return;
        }

        switch (menu_item)
        {
        case 1:
            findClientsWithSeveralOrders(orders);
            break;
        case 2:
            searchOrdersMenu(orders);
            break;
        case 3:
            sortOrdersByNumber(orders);
            saveOrdersToFile(orders);
            showOrders(orders);
            break;
        case 4:
            showOrders(orders);
            break;
        default:
            break;
        }
    }
}

/* Меню пользователя */
void runUserMenu(OrderList* orders)
{
    while (true)
    {
        int menu_item;

        printf("\n=============== Меню пользователя ===============\n");
        printf("1. Просмотреть все заказы\n");
        printf("2. Найти клиентов, оформивших более одного заказа\n");
        printf("3. Поиск заказов\n");
        printf("4. Отсортировать заказы по номеру\n");
        printf("0. Выйти из учетной записи\n");

        menu_item = readIntInRange("Выберите пункт: ", 0, 4);

        if (menu_item == MENU_EXIT)
        {
            return;
        }

        switch (menu_item)
        {
        case 1:
            showOrders(orders);
            break;
        case 2:
            findClientsWithSeveralOrders(orders);
            break;
        case 3:
            searchOrdersMenu(orders);
            break;
        case 4:
            sortOrdersByNumber(orders);
            showOrders(orders);
            break;
        default:
            break;
        }
    }
}

/* Вывод всех заказов */
void showOrders(const OrderList* orders)
{
    size_t index;

    if (orders->count == 0)
    {
        printf("%s", MSG_EMPTY_LIST);
        return;
    }

    printOrderHeader();

    for (index = 0; index < orders->count; index++)
    {
        printOrder(&orders->items[index], index + 1);
    }
}

/* Заголовок таблицы заказов */
void printOrderHeader(void)
{
    printf("\n%-5s %-12s %-20s %-35s %-10s %-15s\n",
           "№",
           "Заказ",
           "Фамилия",
           "Адрес",
           "Время",
           "Статус");

    printf("----------------------------------------------------------------------------------------------------\n");
}

/* Вывод одного заказа */
void printOrder(const Order* order, size_t number)
{
    printf("%-5zu %-12d %-20s %-35s %-10s %-15s\n",
           number,
           order->order_number,
           order->client_surname,
           order->delivery_address,
           order->order_time,
           order->delivery_status);
}

/* Добавление заказа */
void addOrderInteractive(OrderList* orders)
{
    Order order = readOrderFromConsole(orders, -1);

    if (addOrderItem(orders, order))
    {
        printf("%s", MSG_SUCCESS_ADD);
    }
}

/* Редактирование заказа */
void editOrderInteractive(OrderList* orders)
{
    int number;
    int index;

    if (orders->count == 0)
    {
        printf("%s", MSG_EMPTY_LIST);
        return;
    }

    showOrders(orders);

    number = readIntInRange("Введите номер записи для редактирования: ",
                            1,
                            (int)orders->count);
    index = number - 1;

    orders->items[index] = readOrderFromConsole(orders, index);

    printf("%s", MSG_SUCCESS_EDIT);
}

/* Удаление заказа */
void deleteOrderInteractive(OrderList* orders)
{
    int number;
    int index;
    size_t move_index;

    if (orders->count == 0)
    {
        printf("%s", MSG_EMPTY_LIST);
        return;
    }

    showOrders(orders);

    number = readIntInRange("Введите номер записи для удаления: ",
                            1,
                            (int)orders->count);
    index = number - 1;

    if (!confirmAction(MSG_CONFIRM_DELETE))
    {
        printf("Удаление отменено.\n");
        return;
    }

    for (move_index = index; move_index + 1 < orders->count; move_index++)
    {
        orders->items[move_index] = orders->items[move_index + 1];
    }

    orders->count--;

    printf("%s", MSG_SUCCESS_DELETE);
}

/* Ввод заказа */
Order readOrderFromConsole(const OrderList* orders, int ignored_index)
{
    Order order;

    while (true)
    {
        order.order_number = readPositiveInt("Введите номер заказа: ");

        if (isOrderNumberUnique(orders, order.order_number, ignored_index))
        {
            break;
        }

        printf("Заказ с таким номером уже существует.\n");
    }

    readRequiredLine("Введите фамилию клиента: ",
                     order.client_surname,
                     sizeof(order.client_surname));

    readRequiredLine("Введите адрес доставки: ",
                     order.delivery_address,
                     sizeof(order.delivery_address));

    readOrderTime(order.order_time, sizeof(order.order_time));
    readDeliveryStatus(order.delivery_status, sizeof(order.delivery_status));

    return order;
}

/* Проверка уникальности номера заказа */
bool isOrderNumberUnique(const OrderList* orders, int order_number, int ignored_index)
{
    size_t index;

    for (index = 0; index < orders->count; index++)
    {
        if ((int)index == ignored_index)
        {
            continue;
        }

        if (orders->items[index].order_number == order_number)
        {
            return false;
        }
    }

    return true;
}

/* Ввод времени заказа */
void readOrderTime(char* order_time, size_t size)
{
    while (true)
    {
        readRequiredLine("Введите время оформления заказа в формате HH:MM: ",
                         order_time,
                         size);

        if (isTimeValid(order_time))
        {
            return;
        }

        printf("Неверный формат времени.\n");
    }
}

/* Проверка времени */
bool isTimeValid(const char* order_time)
{
    int hours;
    int minutes;

    if (strlen(order_time) != 5)
    {
        return false;
    }

    if (!isdigit((unsigned char)order_time[0]) ||
        !isdigit((unsigned char)order_time[1]) ||
        order_time[2] != ':' ||
        !isdigit((unsigned char)order_time[3]) ||
        !isdigit((unsigned char)order_time[4]))
    {
        return false;
    }

    hours = (order_time[0] - '0') * 10 + (order_time[1] - '0');
    minutes = (order_time[3] - '0') * 10 + (order_time[4] - '0');

    return hours >= 0 && hours <= 23 && minutes >= 0 && minutes <= 59;
}

/* Ввод статуса доставки */
void readDeliveryStatus(char* status, size_t size)
{
    int menu_item;

    printf("Выберите статус доставки:\n");
    printf("1. готовится\n");
    printf("2. в пути\n");
    printf("3. доставлен\n");

    menu_item = readIntInRange("Статус: ", 1, 3);

    if (menu_item == 1)
    {
        copyString(status, "готовится", size);
    }
    else if (menu_item == 2)
    {
        copyString(status, "в пути", size);
    }
    else
    {
        copyString(status, "доставлен", size);
    }
}

/* Меню поиска */
void searchOrdersMenu(const OrderList* orders)
{
    int menu_item;

    if (orders->count == 0)
    {
        printf("%s", MSG_EMPTY_LIST);
        return;
    }

    printf("\n================ Поиск заказов ================\n");
    printf("1. Поиск по номеру заказа\n");
    printf("2. Поиск по фамилии клиента\n");
    printf("0. Назад\n");

    menu_item = readIntInRange("Выберите пункт: ", 0, 2);

    if (menu_item == 1)
    {
        searchOrderByNumber(orders);
    }
    else if (menu_item == 2)
    {
        searchOrdersBySurname(orders);
    }
}

/* Поиск заказа по номеру */
void searchOrderByNumber(const OrderList* orders)
{
    int order_number;
    size_t index;

    order_number = readPositiveInt("Введите номер заказа: ");

    for (index = 0; index < orders->count; index++)
    {
        if (orders->items[index].order_number == order_number)
        {
            printOrderHeader();
            printOrder(&orders->items[index], index + 1);
            return;
        }
    }

    printf("%s", MSG_NOT_FOUND);
}

/* Поиск заказов по фамилии */
void searchOrdersBySurname(const OrderList* orders)
{
    char surname[MAX_SURNAME_LENGTH];
    size_t index;
    bool is_found = false;

    readRequiredLine("Введите фамилию клиента: ", surname, sizeof(surname));

    for (index = 0; index < orders->count; index++)
    {
        if (strcmp(orders->items[index].client_surname, surname) == 0)
        {
            if (!is_found)
            {
                printOrderHeader();
            }

            printOrder(&orders->items[index], index + 1);
            is_found = true;
        }
    }

    if (!is_found)
    {
        printf("%s", MSG_NOT_FOUND);
    }
}

/* Сортировка заказов по номеру */
void sortOrdersByNumber(OrderList* orders)
{
    if (orders->count == 0)
    {
        printf("%s", MSG_EMPTY_LIST);
        return;
    }

    qsort(orders->items,
          orders->count,
          sizeof(Order),
          compareOrdersByNumber);

    printf("Заказы отсортированы по номеру.\n");
}

/* Функция сравнения заказов для qsort */
int compareOrdersByNumber(const void* first_order, const void* second_order)
{
    const Order* first = (const Order*)first_order;
    const Order* second = (const Order*)second_order;

    if (first->order_number < second->order_number)
    {
        return -1;
    }

    if (first->order_number > second->order_number)
    {
        return 1;
    }

    return 0;
}

/* Поиск клиентов, оформивших более одного заказа */
void findClientsWithSeveralOrders(const OrderList* orders)
{
    size_t index;
    bool is_found = false;

    if (orders->count == 0)
    {
        printf("%s", MSG_EMPTY_LIST);
        return;
    }

    printf("\nКлиенты, оформившие более одного заказа:\n");
    printf("%-20s %-10s\n", "Фамилия", "Количество");
    printf("--------------------------------\n");

    for (index = 0; index < orders->count; index++)
    {
        size_t previous_index;
        size_t next_index;
        int count = 1;
        bool was_checked = false;

        for (previous_index = 0; previous_index < index; previous_index++)
        {
            if (strcmp(orders->items[index].client_surname,
                       orders->items[previous_index].client_surname) == 0)
            {
                was_checked = true;
                break;
            }
        }

        if (was_checked)
        {
            continue;
        }

        for (next_index = index + 1; next_index < orders->count; next_index++)
        {
            if (strcmp(orders->items[index].client_surname,
                       orders->items[next_index].client_surname) == 0)
            {
                count++;
            }
        }

        if (count > 1)
        {
            printf("%-20s %-10d\n",
                   orders->items[index].client_surname,
                   count);

            is_found = true;
        }
    }

    if (!is_found)
    {
        printf("%s", MSG_NOT_FOUND);
    }
}