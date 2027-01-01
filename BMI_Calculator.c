#include <stdio.h>
#include <string.h>
#include <mysql.h>
int main() {
    MYSQL *conn = mysql_init(NULL);
    if (conn == NULL) {
        printf("Error: Unable to initialize MySQL connection.\n");
        return 1;
    }
    if (!mysql_real_connect(conn, "127.0.0.1", "root", "dewesh", "bmi_db", 3306, NULL, 0)) { // Note :-- Write your password in place of dewesh
        printf("Database Connection Failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        return 1;
    }
    printf("\n Connected to the MySQL database successfully.\n");
    int choice, age = 0, is_calculated = 0;
    float weight = 0, height = 0, bmi = 0, avg_weight = 45.0;
    char name[50], gender[15], category[30], weight_status[30], query[512];
    while (1) {
        printf("\n===============================");
        printf("\n     BMI Calculator System     ");
        printf("\n===============================\n");
        printf("1. Calculate BMI\n");
        printf("2. Save BMI Record\n");
        printf("3. View BMI Records\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        if (choice == 1) {
            printf("Enter Name (without spaces): ");
            scanf("%49s", name);
            printf("Enter Age (in years): ");
            scanf("%d", &age);
            printf("Enter Gender (Male/Female/Other): ");
            scanf("%14s", gender);
            printf("Enter Weight (in kg): ");
            scanf("%f", &weight);
            printf("Enter Height (in meters, e.g., 1.75): ");
            scanf("%f", &height);
            if (age <= 0 || weight <= 0 || height <= 0) {
                printf("Invalid input. Age, weight, and height must be positive values.\n");
                continue;
            }
            bmi = weight / (height * height);
            if (bmi < 18.5) {
                strcpy(category, "Underweight");
            } else if (bmi < 25.0) {
                strcpy(category, "Normal Weight");
            } else if (bmi < 30.0) {
                strcpy(category, "Overweight");
            } else {
                strcpy(category, "Obese");
            }
            if (weight < avg_weight) {
                strcpy(weight_status, "Below Average");
            } else if (weight == avg_weight) {
                strcpy(weight_status, "Average Weight");
            } else {
                strcpy(weight_status, "Above Average");
            }
            is_calculated = 1;
            printf("\n--- BMI Calculation Result ---\n");
            printf("Name          : %s\n", name);
            printf("Age / Gender  : %d / %s\n", age, gender);
            printf("Average Weight: %.2f kg\n", avg_weight);
            printf("Weight Status : %s (Diff: %+.2f kg)\n", weight_status, weight - avg_weight);
            printf("Calculated BMI: %.2f\n", bmi);
            printf("BMI Category  : %s\n", category);
            printf("Note: Select Option 2 to save this record to the database.\n");
        } else if (choice == 2) {
            if (!is_calculated) {
                printf("No BMI data available to save. Please calculate BMI first.\n");
                continue;
            }
            sprintf(query, "INSERT INTO bmi_records (user_name, age, gender, weight_kg, height_m, bmi_value, bmi_category, weight_status) VALUES ('%s', %d, '%s', %.2f, %.2f, %.2f, '%s', '%s')", name, age, gender, weight, height, bmi, category, weight_status);
            if (mysql_query(conn, query)) {
                printf("Error inserting record: %s\n", mysql_error(conn));
            } else {
                printf("BMI record saved to database successfully.\n");
                is_calculated = 0;
            }
        } else if (choice == 3) {
            if (mysql_query(conn, "SELECT record_id, user_name, age, gender, weight_kg, height_m, bmi_value, bmi_category, weight_status FROM bmi_records")) {
                printf("Error retrieving records: %s\n", mysql_error(conn));
            } else {
                MYSQL_RES *res = mysql_store_result(conn);
                if (res != NULL) {
                    MYSQL_ROW row;
                    printf("\n%-4s | %-12s | %-4s | %-7s | %-7s | %-6s | %-6s | %-14s | %-14s\n", "ID", "Name", "Age", "Gender", "Weight", "Height", "BMI", "BMI Category", "Weight Status");
                    printf("-------------------------------------------------------------------------------------------------\n");
                    while ((row = mysql_fetch_row(res))) {
                        printf("%-4s | %-12s | %-4s | %-7s | %-7s | %-6s | %-6s | %-14s | %-14s\n", row[0], row[1], row[2], row[3], row[4], row[5], row[6], row[7], row[8]);
                    }
                    mysql_free_result(res);
                }
            }
        } else if (choice == 4) {
            printf("Exiting the program.\n");
            break;
        } else {
            printf("Invalid choice. Please enter a valid option.\n");
        }
    }
    mysql_close(conn);
    return 0;
}
