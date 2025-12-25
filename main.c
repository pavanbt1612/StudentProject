#include <stdio.h>
#include <stdlib.h>
#include "sqlite3.h"

// Function to execute SQL
int callback(void *NotUsed, int argc, char **argv, char **azColName) {
    for (int i = 0; i < argc; i++) {
        printf("%s: %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("-------------------------\n");
    return 0;
}

int main() {
    sqlite3 *db;
    char *errMsg = 0;
    int choice;

    sqlite3_open("student.db", &db);

    // Create table
    char *createTable =
        "CREATE TABLE IF NOT EXISTS students ("
        "id INTEGER PRIMARY KEY,"
        "name TEXT,"
        "age INTEGER,"
        "course TEXT,"
        "marks INTEGER);";

    sqlite3_exec(db, createTable, callback, 0, &errMsg);

    do {
        printf("\n--- Student Management System ---\n");
        printf("1. Add Student\n");
        printf("2. View Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            int id, age, marks;
            char name[50], course[50];
            printf("Enter ID: ");
            scanf("%d", &id);
            printf("Enter Name: ");
            scanf("%s", name);
            printf("Enter Age: ");
            scanf("%d", &age);
            printf("Enter Course: ");
            scanf("%s", course);
            printf("Enter Marks: ");
            scanf("%d", &marks);

            char sql[200];
            sprintf(sql,
                "INSERT INTO students VALUES (%d,'%s',%d,'%s',%d);",
                id, name, age, course, marks);

            sqlite3_exec(db, sql, callback, 0, &errMsg);
            printf("Student Added Successfully!\n");
        }

        else if (choice == 2) {
            char *sql = "SELECT * FROM students;";
            sqlite3_exec(db, sql, callback, 0, &errMsg);
        }

        else if (choice == 3) {
            int id;
            printf("Enter Student ID: ");
            scanf("%d", &id);

            char sql[100];
            sprintf(sql, "SELECT * FROM students WHERE id=%d;", id);
            sqlite3_exec(db, sql, callback, 0, &errMsg);
        }

        else if (choice == 4) {
            int id, marks;
            printf("Enter ID to update: ");
            scanf("%d", &id);
            printf("Enter new marks: ");
            scanf("%d", &marks);

            char sql[100];
            sprintf(sql,
                "UPDATE students SET marks=%d WHERE id=%d;",
                marks, id);

            sqlite3_exec(db, sql, callback, 0, &errMsg);
            printf("Student Updated!\n");
        }

        else if (choice == 5) {
            int id;
            printf("Enter ID to delete: ");
            scanf("%d", &id);

            char sql[100];
            sprintf(sql, "DELETE FROM students WHERE id=%d;", id);
            sqlite3_exec(db, sql, callback, 0, &errMsg);
            printf("Student Deleted!\n");
        }

    } while (choice != 6);

    sqlite3_close(db);
    return 0;
}
