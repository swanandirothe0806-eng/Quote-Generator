#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>
#define DB_HOST "localhost"
#define DB_USER "root"
#define DB_PASSWORD "Swanandi@0806"
#define DB_NAME "quote_generator"
#define DB_PORT 3306

int readChoice(void)
{
    char input[32], *end;
    long value;

    if (fgets(input, sizeof(input), stdin) == NULL)
        return 0;

    value = strtol(input, &end, 10);

    while (*end == ' ' || *end == '\t' ||
           *end == '\r' || *end == '\n')
    {
        end++;
    }

    if (end == input || *end != '\0')
        return 0;

    return (int)value;
}

MYSQL *connectDatabase(void)
{
    MYSQL *conn = mysql_init(NULL);

    if (conn == NULL) {
        printf("Could not initialize MySQL.\n");
        return NULL;
    }

    if (mysql_real_connect(conn, DB_HOST, DB_USER, DB_PASSWORD,
                           DB_NAME, DB_PORT, NULL, 0) == NULL) {
        printf("Database connection failed: %s\n", mysql_error(conn));
        printf("Check MySQL Server, username, password, database and port.\n");
        mysql_close(conn);
        return NULL;
    }

    return conn;
}

void showRandomQuote(MYSQL *conn, const char *tableName)
{
    char query[256];
    MYSQL_RES *result;
    MYSQL_ROW row;

    /* tableName comes only from the fixed menu choices below. */
    snprintf(query, sizeof(query),
             "SELECT quote_text, author FROM `%s` ORDER BY RAND() LIMIT 1",
             tableName);

    if (mysql_query(conn, query) != 0) {
        printf("Query failed: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);
    if (result == NULL) {
        printf("Could not read result: %s\n", mysql_error(conn));
        return;
    }

    row = mysql_fetch_row(result);
    if (row == NULL) {
        printf("No quotes found in the %s category.\n", tableName);
    } else {
        printf("\n========================================\n");
        printf("              YOUR RANDOM QUOTE\n");
        printf("========================================\n");
        printf("\"%s\"\n", row[0] ? row[0] : "");
        printf("\n             - %s\n", row[1] ? row[1] : "Unknown");
        printf("\n========================================\n");
    }

    mysql_free_result(result);
}

int main(void)
{
    MYSQL *conn;
    int choice, again = 1;
    const char *table = NULL;

    printf("========================================\n");
    printf("          RANDOM QUOTE GENERATOR\n");
    printf("========================================\n");

    conn = connectDatabase();
    if (conn == NULL)
        return 1;

    printf("\nConnected to quote_generator successfully!\n");

    while (again == 1) {
        table = NULL;

        printf("\nSELECT A CATEGORY\n");
        printf("1. Love\n");
        printf("2. Motivation\n");
        printf("3. Life\n");
        printf("4. Technology\n");
        printf("5. Funny\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        choice = readChoice();

        switch (choice) {
            case 1: table = "love"; break;
            case 2: table = "motivation"; break;
            case 3: table = "life"; break;
            case 4: table = "technology"; break;
            case 5: table = "funny"; break;
            case 6:
                printf("Thank you for using the program!\n");
                mysql_close(conn);
                return 0;
            default:
                printf("Invalid choice. Enter a number from 1 to 6.\n");
                continue;
        }

        showRandomQuote(conn, table);

        printf("\nWould you like another quote?\n");
        printf("1. Yes\n");
        printf("2. No (return to category menu)\n");
        printf("Enter your choice: ");
        again = readChoice();

        if (again != 1)
            again = 0;
    }

    mysql_close(conn);
    printf("Database connection closed. Goodbye!\n");
    return 0;
}
